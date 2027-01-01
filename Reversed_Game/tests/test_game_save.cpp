#include "TestTemporaryDirectory.hpp"
#include "game/GameSI.hpp"
#include "game/GameUiController.hpp"
#include "game/Scene.hpp"
#include "platform/dummy/DummyVideoBackend.hpp"
#include "soft3d/GameUIDlg.hpp"
#include "soft3d/MenuDialogs.hpp"

#include <algorithm>
#include <array>
#include <cstdint>
#include <filesystem>
#include <fstream>
#include <iostream>
#include <memory>
#include <stdexcept>
#include <string>
#include <vector>

namespace {

#define CHECK(condition) Check((condition), __LINE__)

void Check(bool condition, int line)
{
    if (!condition) throw std::runtime_error("check failed at line " + std::to_string(line));
}

class TestClock final : public soft3d::EngineClock {
public:
    uint32_t NowMicroseconds() override { return 0; }
    void SleepMicroseconds(uint32_t) override {}
};

using TemporaryDirectory = soft3d_test::TemporaryDirectory;

std::vector<uint8_t> ReadFile(const std::filesystem::path& path)
{
    std::ifstream input(path, std::ios::binary);
    return std::vector<uint8_t>(std::istreambuf_iterator<char>(input), {});
}

void WriteFile(const std::filesystem::path& path, const std::vector<uint8_t>& bytes)
{
    std::ofstream output(path, std::ios::binary | std::ios::trunc);
    output.write(reinterpret_cast<const char*>(bytes.data()), static_cast<std::streamsize>(bytes.size()));
    CHECK(output.good());
}

std::size_t GunEnableOffset(const std::vector<uint8_t>& saved)
{
    const auto read32 = [&](std::size_t offset) {
        CHECK(offset + 4 <= saved.size());
        return static_cast<uint32_t>(saved[offset]) << 24 |
               static_cast<uint32_t>(saved[offset + 1]) << 16 |
               static_cast<uint32_t>(saved[offset + 2]) << 8 |
               static_cast<uint32_t>(saved[offset + 3]);
    };
    const auto skipWideString = [&](std::size_t& cursor) {
        CHECK(cursor + 2 <= saved.size());
        const uint16_t bytes = static_cast<uint16_t>(saved[cursor]) << 8 | saved[cursor + 1];
        cursor += 2 + bytes;
        CHECK(cursor <= saved.size());
    };

    std::size_t cursor = 44 + 8;
    skipWideString(cursor);
    for (int channel = 0; channel < 2; ++channel) {
        CHECK(cursor + 12 <= saved.size());
        const uint32_t count = read32(cursor + 8);
        cursor += 12;
        CHECK(count <= 4);
        for (uint32_t index = 0; index < count; ++index) skipWideString(cursor);
    }
    cursor += 2 * 0x2800;
    CHECK(cursor + 4 <= saved.size());
    return cursor;
}

struct GunPixelDifference {
    int total = 0;
    int outside = 0;
};

GunPixelDifference CompareGunFrames(const uint32_t* left, const uint32_t* right)
{
    GunPixelDifference result;
    for (int y = 0; y < 240; ++y) {
        for (int x = 0; x < 320; ++x) {
            const int index = y * 320 + x;
            if (left[index] == right[index]) continue;
            ++result.total;
            if (x < 5 || x >= 85 || y < 5 || y >= 34) ++result.outside;
        }
    }
    return result;
}

void CheckBytesAt(const std::vector<uint8_t>& data, std::size_t offset,
                  const std::vector<uint8_t>& expected)
{
    CHECK(offset + expected.size() <= data.size());
    CHECK(std::equal(expected.begin(), expected.end(), data.begin() + offset));
}

void CheckLeWordsAt(const std::vector<uint8_t>& data, std::size_t offset,
                    const std::vector<int32_t>& expected)
{
    for (const int32_t value : expected) {
        const uint32_t bits = static_cast<uint32_t>(value);
        CheckBytesAt(data, offset, {
            static_cast<uint8_t>(bits), static_cast<uint8_t>(bits >> 8),
            static_cast<uint8_t>(bits >> 16), static_cast<uint8_t>(bits >> 24),
        });
        offset += 4;
    }
}

struct GameFixture {
    explicit GameFixture(const std::filesystem::path& persistence)
        : engine(MakeConfig())
    {
        engine.SetResourceArchive(SOFT3D_TEST_ARCHIVE);
        engine.SetPersistenceDirectory(persistence.u16string());
        CHECK(engine.Init() == soft3d::S3D_OK);
        engine.LoadGameState();
        auto sceneOwner = std::make_unique<game::Scene>(engine);
        scene = sceneOwner.get();
        CHECK(sceneOwner->Initialize() == soft3d::S3D_OK);
        engine.SetSceneHost(std::move(sceneOwner));
        interface = std::make_unique<game::GameSI>();
        interface->Bind({scene, scene->GetUnitManager(), scene->GetCameraController(),
                         scene->GetPlayer(), scene->GetGameUi(), scene->GetAudio(),
                         scene->GetResources(), scene->GetBsp(), scene->GetControlMap()});
        engine.SetScriptInterface(interface.get());
        soft3d::GameplayHooks hooks;
        hooks.startNewGame = [this](const soft3d::NewGameOptions& options) {
            scene->StartNewGame(options);
        };
        hooks.loadGame = [this](int slot) { return scene->LoadSaveSlot(slot); };
        hooks.returnToMenu = [this] { scene->ReturnToMainMenu(); };
        engine.SetGameplayHooks(std::move(hooks));
        engine.Start();
    }
    ~GameFixture() { engine.SetScriptInterface(nullptr); }

    static soft3d::EngineConfig MakeConfig()
    {
        soft3d::EngineConfig config;
        config.width = 320;
        config.height = 240;
        config.clock = std::make_unique<TestClock>();
        config.videoBackend = std::make_unique<soft3d::platform::DummyVideoBackend>();
        return config;
    }

    void RunFrames(int count)
    {
        for (int index = 0; index < count; ++index) CHECK(engine.RunFrame());
    }

    soft3d::GameEngine engine;
    game::Scene* scene = nullptr;
    std::unique_ptr<game::GameSI> interface;
};

void Click(GameFixture& fixture, soft3d::Key key = soft3d::Key::Accept)
{
    fixture.engine.GetInput().KeyDown(key);
    fixture.engine.GetInput().KeyUp(key);
    fixture.RunFrames(1);
}

void CheckVec3(const soft3d::Vec3& actual, const soft3d::Vec3& expected)
{
    CHECK(actual.x == expected.x && actual.y == expected.y && actual.z == expected.z);
}

void LoadMapForWorldItemTest(GameFixture& fixture, int mapId)
{
    fixture.engine.GetScriptEngine().Unload();
    fixture.engine.GetScriptEngine().SetState(soft3d::ScriptState::Initialized);
    CHECK(fixture.scene->LoadMap(mapId) == 0);
    for (int frame = 0; frame < 50 && !fixture.scene->IsMapLoaded(); ++frame) {
        fixture.RunFrames(1);
    }
    CHECK(fixture.scene->IsMapLoaded());
    fixture.RunFrames(2);
    CHECK(fixture.scene->GetUnitManager()->IsMapReady());
}

game::Pickable* AddLinkTestPickable(game::MyGameUnitMgr& manager, int32_t id)
{
    auto* pickable = dynamic_cast<game::Pickable*>(manager.AddThing(id, 3, 1, true, u"r_ken_a",
        {}, {soft3d::fixedOne, 0, 0}, {0, soft3d::fixedOne, 0}, {0, 0, soft3d::fixedOne}));
    CHECK(pickable != nullptr);
    pickable->SetItemId(1005);
    return pickable;
}

void PopulateUnits(game::MyGameUnitMgr& manager)
{
    const soft3d::ObjectBounds bounds{{-0x10000, -0x20000, -0x30000},
                                      {0x10000, 0x20000, 0x30000}};
    manager.AddCollisionUnit(100, bounds);
    for (int8_t type = 0; type <= 3; ++type) {
        soft3d::Things* thing = manager.AddThing(200 + type, type, 1, true, u"r_ken_a",
            {type * 0x10000, 0, 0}, {soft3d::fixedOne, 0, 0},
            {0, soft3d::fixedOne, 0}, {0, 0, soft3d::fixedOne});
        CHECK(thing != nullptr);
        thing->SetVisible(false);
        if (auto* pickable = dynamic_cast<game::Pickable*>(thing)) pickable->SetItemId(1005);
    }
    manager.AddTrap(300, bounds, {1, 2, 3});
    manager.AddEventTrigger(400, 3, 26, bounds);
    manager.AddActTrigger(500, bounds)->SetOptionCount(2);
    manager.AddDoorTrigger(600, 1001, 27, 2, 2009, 1010, {1, 2, 3}, {0, 0, 1}, bounds);
    manager.AddHideTrigger(700, 2, {4, 5, 6}, {0, 0, 1}, bounds);
    manager.AddItemTrigger(800, 1002, bounds);
    auto* talk = manager.AddTalkTrigger(900, bounds, true);
    talk->AddLine(28, 12, -1);
    manager.AddPickTrigger(1000, 203, 26, bounds);
    AddLinkTestPickable(manager, 0);
    manager.AddPickTrigger(1001, 0, 26, bounds);
    manager.AddStayBox(1100, bounds);
}

void TestManagerRoundTrip()
{
    TemporaryDirectory temporary;
    GameFixture fixture(temporary.path);
    fixture.engine.StartNewGame();
    game::MyGameUnitMgr& manager = *fixture.scene->GetUnitManager();
    PopulateUnits(manager);
    soft3d::Vec3 enemyPosition{0x100000, 0, 0};
    CHECK(manager.AddEnemy(1200, 0, 50, enemyPosition, {0, 0, soft3d::fixedOne}, false));
    for (int32_t type = 1; type < 17; ++type) {
        game::Enemy* enemy = manager.GetPooledEnemy(type, 0);
        CHECK(enemy != nullptr);
        enemy->Reset();
        enemy->SetManager(&manager);
        enemy->SetPlayer(fixture.scene->GetPlayer());
        enemy->SetUnitId(1200 + type);
        enemy->SetHealth(50 + type);
        manager.AddUnit(enemy, 0);
    }
    manager.SetDoorState(10003, 0x01020304);
    manager.SetHealthPackCount(7);
    fixture.engine.GetContent().items[4].runtimeState = 0x12345678;

    auto& enemyGroups = manager.GetData().GetEnemyInfoGroups();
    game::EnemyInfoGroup enemyGroup;
    enemyGroup.mapId = 0x0102;
    game::EnemySpawnRecord enemyRecord;
    enemyRecord.position = {0x01020304, 0, 0};
    enemyRecord.direction = {0x01020305, 0, 0};
    enemyRecord.active = 0x0102;
    enemyRecord.enemyType = 0x0103;
    enemyRecord.unitId = 0x0104;
    enemyRecord.waypoints.push_back({{0x01020306, 0, 0}, 0x01020307, {0x01020308, 0, 0}});
    enemyGroup.records.push_back(enemyRecord);
    enemyGroups.push_back(enemyGroup);

    std::vector<game::GameItemGroup> itemGroups;
    game::GameItemGroup itemGroup;
    itemGroup.mapId = 0x0102;
    game::GameItemSpawnRecord itemRecord;
    itemRecord.itemId = 0x01020304;
    itemRecord.pickupTextId = 0x01020305;
    itemRecord.packedModelName = {0x00, 0x11, 0x22, 0x33, 0x44, 0x55, 0x66, 0x77,
                                  0x88, 0x99, 0xaa, 0xbb, 0xcc, 0xdd, 0xee, 0xff};
    itemRecord.position = {0x01020306, 0, 0};
    itemRecord.axisX = {0x01020307, 0, 0};
    itemRecord.axisY = {0x01020308, 0, 0};
    itemRecord.axisZ = {0x01020309, 0, 0};
    itemRecord.pickupBounds = {{0x0102030a, 0, 0}, {0x0102030b, 0, 0}};
    itemGroup.records.push_back(itemRecord);
    itemGroups.push_back(itemGroup);
    manager.GetData().RestoreGameItemGroups(std::move(itemGroups));

    soft3d::OutputDataStream first;
    CHECK(manager.SaveState(first) == soft3d::S3D_OK);
    CHECK(first.GetSize() > 0x100 + 0x1000 + 400);
    std::vector<uint8_t> original(first.GetData(), first.GetData() + first.GetSize());
    CheckBytesAt(original, 0x0000, {0xff, 0xff, 0xff, 0xff});
    CheckBytesAt(original, 0x0100, {0x00, 0x00, 0x00, 0x00});
    CheckBytesAt(original, 0x010c, {0x04, 0x03, 0x02, 0x01});
    CheckBytesAt(original, 0x1100, {0x00, 0x00, 0x00, 0x01});
    CheckBytesAt(original, 0x1104, {0x01, 0x02, 0x00, 0x01});
    CheckBytesAt(original, 0x1108, {0x01, 0x02, 0x03, 0x04});
    CheckBytesAt(original, 0x1114, {0x01, 0x02, 0x03, 0x05});
    CheckBytesAt(original, 0x1120, {0x01, 0x02, 0x01, 0x03, 0x01, 0x04, 0x00, 0x01});
    CheckBytesAt(original, 0x1128, {0x06, 0x03, 0x02, 0x01});
    CheckBytesAt(original, 0x1134, {0x07, 0x03, 0x02, 0x01});
    CheckBytesAt(original, 0x1138, {0x08, 0x03, 0x02, 0x01});
    CheckBytesAt(original, 0x1144, {0x00, 0x00, 0x00, 0x01});
    CheckBytesAt(original, 0x1148, {0x01, 0x02, 0x00, 0x01});
    CheckBytesAt(original, 0x114c, {0x04, 0x03, 0x02, 0x01});
    CheckBytesAt(original, 0x1150, {0x05, 0x03, 0x02, 0x01});
    CheckBytesAt(original, 0x1154, {0x00, 0x11, 0x22, 0x33, 0x44, 0x55, 0x66, 0x77,
                                    0x88, 0x99, 0xaa, 0xbb, 0xcc, 0xdd, 0xee, 0xff});
    CheckBytesAt(original, 0x1164, {0x06, 0x03, 0x02, 0x01});
    CheckBytesAt(original, 0x1170, {0x07, 0x03, 0x02, 0x01});
    CheckBytesAt(original, 0x117c, {0x08, 0x03, 0x02, 0x01});
    CheckBytesAt(original, 0x1188, {0x09, 0x03, 0x02, 0x01});
    CheckBytesAt(original, 0x1194, {0x0a, 0x03, 0x02, 0x01});
    CheckBytesAt(original, 0x11a0, {0x0b, 0x03, 0x02, 0x01});
    CheckBytesAt(original, 0x11b0, {0x00, 0x00, 0x00, 0x07});
    CheckBytesAt(original, 0x11bc, {0x12, 0x34, 0x56, 0x78});
    CheckBytesAt(original, 0x133c, {0x00, 0x00, 0x00, 0x1a, 0x00, 0x00, 0x04, 0xc0});

    // Native manager input establishes timer zero's start and current as LE words.
    original[0] = 4;
    original[1] = 3;
    original[2] = 2;
    original[3] = 1;
    original[4] = 2;
    original[5] = 1;
    original[6] = 0;
    original[7] = 0;
    CheckBytesAt(original, 0x0000, {0x04, 0x03, 0x02, 0x01});
    CheckBytesAt(original, 0x0004, {0x02, 0x01, 0x00, 0x00});

    soft3d::InputDataStream input;
    input.SetData(original.data(), static_cast<int32_t>(original.size()));
    CHECK(manager.LoadUnitState(input) == soft3d::S3D_OK);
    CHECK(input.IsEnd() && !input.HasError());
    CHECK(manager.GetDoorState(10003) == 0x01020304);
    CHECK(manager.GetHealthPackCount() == 7);
    CHECK(manager.GetScriptTimerElapsed(0) == 0x0102 - 0x01020304);
    const auto& restoredEnemyGroups = manager.GetData().GetEnemyInfoGroups();
    CHECK(restoredEnemyGroups.size() == 1 && restoredEnemyGroups[0].mapId == 0x0102 &&
          restoredEnemyGroups[0].records.size() == 1);
    const game::EnemySpawnRecord& restoredEnemy = restoredEnemyGroups[0].records[0];
    CHECK(restoredEnemy.position.x == 0x01020304 && restoredEnemy.direction.x == 0x01020305);
    CHECK(restoredEnemy.active == 0x0102 && restoredEnemy.enemyType == 0x0103 && restoredEnemy.unitId == 0x0104);
    CHECK(restoredEnemy.waypoints.size() == 1 && restoredEnemy.waypoints[0].position.x == 0x01020306 &&
          restoredEnemy.waypoints[0].waitTime == 0x01020307 && restoredEnemy.waypoints[0].direction.x == 0x01020308);
    const auto& restoredItemGroups = manager.GetData().GetGameItemGroups();
    CHECK(restoredItemGroups.size() == 1 && restoredItemGroups[0].mapId == 0x0102 &&
          restoredItemGroups[0].records.size() == 1);
    const game::GameItemSpawnRecord& restoredItem = restoredItemGroups[0].records[0];
    CHECK(restoredItem.itemId == 0x01020304 && restoredItem.pickupTextId == 0x01020305);
    CHECK(restoredItem.packedModelName == itemRecord.packedModelName);
    CHECK(restoredItem.position.x == 0x01020306 && restoredItem.axisX.x == 0x01020307 &&
          restoredItem.axisY.x == 0x01020308 && restoredItem.axisZ.x == 0x01020309);
    CHECK(restoredItem.pickupBounds.minimum.x == 0x0102030a && restoredItem.pickupBounds.maximum.x == 0x0102030b);
    CHECK(manager.FindStayBox(1100) != nullptr);
    CHECK(manager.FindEnemy(1200) != nullptr && manager.FindEnemy(1200)->GetEnemyType() == 0 &&
          manager.FindEnemy(1200)->GetHealth() == 50);
    for (int32_t type = 1; type < 17; ++type) {
        const game::Enemy* enemy = manager.FindEnemy(1200 + type);
        CHECK(enemy != nullptr && enemy->GetEnemyType() == type && enemy->GetHealth() == 50 + type);
        CHECK(enemy == manager.GetPooledEnemy(type, 0));
    }
    CHECK(manager.FindUnit(1, 100) != nullptr);
    for (int id = 200; id <= 203; ++id) CHECK(manager.FindUnit(2, id) != nullptr);
    for (int id : {400, 500, 600, 700, 800, 900, 1000, 1001}) {
        CHECK(manager.FindUnit(4, id) != nullptr);
    }
    auto* pick = dynamic_cast<game::PickTrigger*>(manager.FindUnit(4, 1000));
    CHECK(pick != nullptr && pick->GetPickable() != nullptr && pick->GetPickable()->GetUnitId() == 203);
    auto* zeroPick = dynamic_cast<game::PickTrigger*>(manager.FindUnit(4, 1001));
    CHECK(zeroPick != nullptr && zeroPick->GetPickable() != nullptr &&
          zeroPick->GetPickable()->GetUnitId() == 0 && zeroPick->GetPickable() == manager.FindUnit(2, 0));
    CHECK(fixture.engine.GetContent().items[4].runtimeState == 0x12345678);

    soft3d::OutputDataStream second;
    CHECK(manager.SaveState(second) == soft3d::S3D_OK);
    CHECK(second.GetSize() == first.GetSize());
    CHECK(second.GetData()[0] == 4 && second.GetData()[1] == 3 &&
          second.GetData()[2] == 2 && second.GetData()[3] == 1);
    CHECK(std::equal(original.begin(), original.end(), second.GetData()));

    AddLinkTestPickable(manager, -1);
    const soft3d::ObjectBounds omittedBounds{{-0x10000, -0x20000, -0x30000},
                                             {0x10000, 0x20000, 0x30000}};
    manager.AddPickTrigger(1002, -1, 26, omittedBounds);
    soft3d::OutputDataStream omitted;
    CHECK(manager.SaveState(omitted) == soft3d::S3D_OK);
    input.SetData(omitted.GetData(), omitted.GetSize());
    CHECK(manager.LoadUnitState(input) == soft3d::S3D_OK);
    auto* omittedPick = dynamic_cast<game::PickTrigger*>(manager.FindUnit(4, 1002));
    CHECK(omittedPick != nullptr && omittedPick->GetPickable() == nullptr &&
          manager.FindUnit(2, -1) == nullptr);

    std::vector<uint8_t> missingLink = original;
    const std::array<uint8_t, 8> pickHeader{0, 0, 0, 0x25, 0, 0, 0x03, 0xe8};
    const auto found = std::search(missingLink.begin(), missingLink.end(), pickHeader.begin(), pickHeader.end());
    CHECK(found != missingLink.end());
    const std::size_t linkOffset = static_cast<std::size_t>(found - missingLink.begin()) + 80;
    missingLink[linkOffset] = 0x7f;
    missingLink[linkOffset + 1] = 0xff;
    missingLink[linkOffset + 2] = 0xff;
    missingLink[linkOffset + 3] = 0xff;
    input.SetData(missingLink.data(), missingLink.size());
    CHECK(manager.LoadUnitState(input) == soft3d::S3D_OK);
    CHECK(input.IsEnd() && !input.HasError());
    pick = dynamic_cast<game::PickTrigger*>(manager.FindUnit(4, 1000));
    CHECK(pick != nullptr && pick->GetPickable() == nullptr);
    soft3d::OutputDataStream continued;
    CHECK(manager.SaveState(continued) == soft3d::S3D_OK);

    std::vector<uint8_t> wrongTypeLink = original;
    wrongTypeLink[linkOffset] = 0;
    wrongTypeLink[linkOffset + 1] = 0;
    wrongTypeLink[linkOffset + 2] = 0;
    wrongTypeLink[linkOffset + 3] = 200;
    input.SetData(wrongTypeLink.data(), wrongTypeLink.size());
    CHECK(manager.LoadUnitState(input) == soft3d::S3D_FORMAT);

    std::vector<uint8_t> truncatedLink = original;
    truncatedLink.resize(linkOffset + 2);
    input.SetData(truncatedLink.data(), truncatedLink.size());
    CHECK(manager.LoadUnitState(input) == soft3d::S3D_FORMAT);
}

void TestFullSceneRoundTripAndResume()
{
    TemporaryDirectory temporary;
    GameFixture fixture(temporary.path);
    fixture.engine.StartNewGame();
    fixture.RunFrames(62);
    CHECK(!fixture.scene->GetScriptName().empty());
    fixture.scene->SetEventFlag(123);
    fixture.scene->GetEventFlag(123);
    fixture.scene->GetGameUi()->SetGunHudEnabled(1);
    CHECK(fixture.scene->AddEnvironmentSound(0, u"e_wind01", 20, 7));
    fixture.scene->GetAudio()->PlayMusic(u"m_begin", true);
    fixture.scene->GetUnitManager()->SetDoorState(10001, 1);
    fixture.scene->GetPlayer()->SetVisible(true);
    PopulateUnits(*fixture.scene->GetUnitManager());
    for (int count = 0; count < 4; ++count) fixture.scene->GetPlayer()->AddItem(1, false);
    CHECK(fixture.scene->GetPlayer()->GetHealthPackCount() == 4);

    CHECK(fixture.scene->SaveSaveSlot(1));
    const auto slot1 = temporary.path / "slot1.sav";
    const auto sidecar1 = temporary.path / "spt" / "slot1.sav";
    const std::vector<uint8_t> saved = ReadFile(slot1);
    const std::vector<uint8_t> script = ReadFile(sidecar1);
    CHECK(saved.size() > 44 + 8 + 0x5000 && saved.back() == 0);
    CHECK(!script.empty());
    fixture.engine.RefreshSaveSlots();
    CHECK(fixture.engine.GetSaveSlots()[0].present);
    CHECK(fixture.engine.GetSaveSlots()[0].GetSaveNumber() == 1);
    CHECK(fixture.engine.GetSaveSlots()[0].GetPlayTime() ==
          static_cast<uint32_t>(fixture.scene->GetPlayer()->GetPlayTime()));

    fixture.scene->SetEventFlag(124);
    CHECK(fixture.engine.LoadSaveSlot(1));
    CHECK(fixture.scene->GetPlayer()->GetHealthPackCount() == 4);
    CHECK(fixture.engine.IsInGame());
    CHECK(fixture.scene->GetEventFlag(123));
    CHECK(!fixture.scene->GetEventFlag(124));
    CHECK(fixture.scene->GetGameUi()->IsGunHudEnabled() == 1);
    CHECK(fixture.scene->GetEnvironmentChannel(0).resourceCount == 1);
    CHECK(fixture.scene->GetEnvironmentChannel(0).baseDelay == 20);
    CHECK(fixture.scene->GetEnvironmentChannel(0).randomDelay == 7);
    CHECK(fixture.scene->GetUnitManager()->GetDoorState(10001) == 1);
    CHECK(fixture.scene->GetUnitManager()->FindStayBox(1100) != nullptr);

    CHECK(fixture.scene->SaveSaveSlot(2));
    const std::vector<uint8_t> restored = ReadFile(temporary.path / "slot2.sav");
    CHECK(restored.size() == saved.size());
    CHECK(std::equal(saved.begin() + 44, saved.end(), restored.begin() + 44));
    CHECK(ReadFile(temporary.path / "spt" / "slot2.sav") == script);
    CHECK(fixture.engine.GetSaveSlots()[1].GetSaveNumber() == 2);

    auto* player = fixture.scene->GetPlayer();
    player->SetHealth(50);
    CHECK(player->UseItem(0) == 1);
    CHECK(player->GetHealthPackCount() == 3 && player->HasItem(1));
    fixture.scene->GetUiController()->SynchronizeContent();
    CHECK(fixture.engine.GetContent().inventory[0] == 1);
    CHECK(fixture.engine.GetContent().healthPackCount == 3);

    fixture.RunFrames(40);
    CHECK(fixture.scene->GetMapProgress() == -1);
    CHECK(fixture.scene->GetUnitManager()->IsMapReady());
    CHECK(fixture.scene->GetPlayer()->IsVisible());
    CHECK(fixture.engine.RunFrame());
}

void TestFreshProcessHealthPackContinuation()
{
    TemporaryDirectory temporary;
    std::vector<uint8_t> saved;
    std::vector<uint8_t> script;
    {
        GameFixture fixture(temporary.path);
        fixture.engine.StartNewGame();
        fixture.RunFrames(62);
        for (int count = 0; count < 4; ++count) fixture.scene->GetPlayer()->AddItem(1, false);
        CHECK(fixture.engine.GetContent().items[1].runtimeState == 4);
        CHECK(fixture.scene->SaveSaveSlot(1));
        saved = ReadFile(temporary.path / "slot1.sav");
        script = ReadFile(temporary.path / "spt" / "slot1.sav");
    }
    {
        GameFixture fixture(temporary.path);
        CHECK(fixture.scene->GetUnitManager()->GetHealthPackCount() == 0);
        CHECK(fixture.engine.LoadSaveSlot(1));
        CHECK(fixture.scene->GetPlayer()->GetHealthPackCount() == 4);
        CHECK(fixture.engine.GetContent().items[1].runtimeState == 4);
        CHECK(fixture.scene->SaveSaveSlot(2));
        const std::vector<uint8_t> restored = ReadFile(temporary.path / "slot2.sav");
        CHECK(restored.size() == saved.size());
        CHECK(std::equal(saved.begin() + 44, saved.end(), restored.begin() + 44));
        CHECK(ReadFile(temporary.path / "spt" / "slot2.sav") == script);
        fixture.RunFrames(40);
        CHECK(fixture.scene->GetMapProgress() == -1);
        CHECK(fixture.scene->GetUnitManager()->IsMapReady());
    }
}

void TestWorldHealthPackRestoreAndNativeRespawnQuirk()
{
    TemporaryDirectory temporary;
    GameFixture fixture(temporary.path);
    fixture.engine.StartNewGame();
    fixture.RunFrames(57);
    LoadMapForWorldItemTest(fixture, 1014);

    auto* manager = fixture.scene->GetUnitManager();
    auto* player = fixture.scene->GetPlayer();
    auto* group = manager->GetData().FindGameItemGroup(1014);
    CHECK(group != nullptr && group->records.size() == 2);
    CHECK(group->records[0].itemId == 1007 && group->records[1].itemId == 1 &&
          group->records[1].pickupTextId == 26);
    auto* health = dynamic_cast<game::Pickable*>(manager->FindUnit(2, 9998));
    auto* trigger = dynamic_cast<game::PickTrigger*>(manager->FindUnit(4, 9998));
    CHECK(health != nullptr && health->GetItemId() == 1 && health->GetObject(0) != nullptr);
    CHECK(trigger != nullptr && trigger->GetPickable() == health && trigger->GetDialogTitleId() == 26);
    CHECK(manager->FindUnit(2, 9999) != nullptr && manager->GetBucketCount(2) == 2);
    CheckVec3(health->GetPosition(), group->records[1].position);
    CheckVec3(health->GetObject(0)->GetAxisX(), group->records[1].axisX);
    CheckVec3(health->GetObject(0)->GetAxisY(), group->records[1].axisY);
    CheckVec3(health->GetObject(0)->GetAxisZ(), group->records[1].axisZ);

    soft3d::OutputDataStream managerState;
    CHECK(manager->SaveState(managerState) == soft3d::S3D_OK);
    const std::vector<uint8_t> managerBytes(managerState.GetData(),
        managerState.GetData() + managerState.GetSize());
    CheckBytesAt(managerBytes, 0x1234, {0x01, 0x00, 0x00, 0x00, 0x1a, 0x00, 0x00, 0x00});

    manager->SetHealthPackCount(6);
    CHECK(player->GetHealthPackCount() == 6 && !player->HasItem(1));
    CHECK(fixture.engine.GetScriptEngine().LoadFromPak(u".\\day1\\ep0",
        fixture.engine.GetResourceManager().GetFilePak()) == soft3d::S3D_OK);
    CHECK(fixture.scene->SaveSaveSlot(1));
    CHECK(fixture.engine.LoadSaveSlot(1));
    fixture.engine.GetScriptEngine().Unload();
    fixture.engine.GetScriptEngine().SetState(soft3d::ScriptState::Initialized);

    group = manager->GetData().FindGameItemGroup(1014);
    health = dynamic_cast<game::Pickable*>(manager->FindUnit(2, 9998));
    trigger = dynamic_cast<game::PickTrigger*>(manager->FindUnit(4, 9998));
    CHECK(group != nullptr && group->records.size() == 2 && group->records[1].itemId == 1);
    CHECK(health != nullptr && health->GetItemId() == 1 && health->GetObject(0) != nullptr);
    CHECK(trigger != nullptr && trigger->GetPickable() == health);
    CHECK(player->GetHealthPackCount() == 6 && !player->HasItem(1));
    CHECK(manager->GetBucketCount(2) == 2);
    CheckVec3(health->GetPosition(), group->records[1].position);
    CheckVec3(health->GetObject(0)->GetAxisX(), group->records[1].axisX);
    CheckVec3(health->GetObject(0)->GetAxisY(), group->records[1].axisY);
    CheckVec3(health->GetObject(0)->GetAxisZ(), group->records[1].axisZ);

    fixture.RunFrames(40);
    CHECK(fixture.scene->GetMapProgress() == -1 && manager->IsMapReady());
    CHECK(manager->GetBucketCount(2) == 2 && manager->FindUnit(2, 9998) == health &&
          manager->FindUnit(4, 9998) == trigger);

    health->PickUp(player);
    CHECK(player->GetHealthPackCount() == 7 && player->HasItem(1));
    CHECK(group->records[0].itemId == 1007 && group->records[1].itemId == 1);

    LoadMapForWorldItemTest(fixture, 1014);
    group = manager->GetData().FindGameItemGroup(1014);
    health = dynamic_cast<game::Pickable*>(manager->FindUnit(2, 9998));
    trigger = dynamic_cast<game::PickTrigger*>(manager->FindUnit(4, 9998));
    CHECK(group != nullptr && group->records.size() == 2 && group->records[1].itemId == 1);
    CHECK(health != nullptr && health->GetItemId() == 1 && health->GetObject(0) != nullptr);
    CHECK(trigger != nullptr && trigger->GetPickable() == health);
    CHECK(player->GetHealthPackCount() == 7 && player->HasItem(1));
    CheckVec3(health->GetPosition(), group->records[1].position);
    CheckVec3(health->GetObject(0)->GetAxisX(), group->records[1].axisX);
    CheckVec3(health->GetObject(0)->GetAxisY(), group->records[1].axisY);
    CheckVec3(health->GetObject(0)->GetAxisZ(), group->records[1].axisZ);
}

void TestDay5ZeroHoleHealthPackRestore()
{
    TemporaryDirectory temporary;
    GameFixture fixture(temporary.path);
    fixture.engine.SetPreUpdateEnabled(true);
    fixture.engine.SetInGame(true);
    fixture.scene->GetLicense()->SetCheckPolicy(game::LicenseCheckPolicy::OfflineAuthorized);
    CHECK(fixture.scene->LoadDay(5) == soft3d::S3D_OK);
    fixture.RunFrames(57);

    auto* manager = fixture.scene->GetUnitManager();
    auto* player = fixture.scene->GetPlayer();
    auto* group = manager->GetData().FindGameItemGroup(103);
    CHECK(group != nullptr && group->records.size() == 5);
    const std::array<int32_t, 5> freshItems{1, 1, 1, 57, 1035};
    for (std::size_t index = 0; index < freshItems.size(); ++index) {
        CHECK(group->records[index].itemId == freshItems[index]);
    }
    group->records[1].itemId = 0;
    group->records[4].itemId = 0;
    LoadMapForWorldItemTest(fixture, 103);
    group = manager->GetData().FindGameItemGroup(103);

    const std::array<int32_t, 3> unitIds{9999, 9998, 9997};
    const std::array<int32_t, 3> itemIds{1, 1, 57};
    const std::array<std::size_t, 3> recordIndices{0, 2, 3};
    const auto checkSpawns = [&](const game::GameItemGroup* current) {
        CHECK(current != nullptr && current->records.size() == 5);
        CHECK(current->records[1].itemId == 0 && current->records[4].itemId == 0);
        CHECK(manager->GetBucketCount(2) == 3 && manager->GetBucketCount(4) == 3);
        for (std::size_t index = 0; index < unitIds.size(); ++index) {
            const game::GameItemSpawnRecord& record = current->records[recordIndices[index]];
            auto* pickable = dynamic_cast<game::Pickable*>(manager->FindUnit(2, unitIds[index]));
            auto* trigger = dynamic_cast<game::PickTrigger*>(manager->FindUnit(4, unitIds[index]));
            CHECK(pickable != nullptr && pickable->GetItemId() == itemIds[index] &&
                  pickable->GetObject(0) != nullptr);
            CHECK(trigger != nullptr && trigger->GetPickable() == pickable &&
                  trigger->GetDialogTitleId() == record.pickupTextId);
            if (itemIds[index] == 1) {
                CHECK(record.itemId == 1 && record.pickupTextId == 23);
                CheckVec3(pickable->GetPosition(), record.position);
                CheckVec3(pickable->GetObject(0)->GetAxisX(), record.axisX);
                CheckVec3(pickable->GetObject(0)->GetAxisY(), record.axisY);
                CheckVec3(pickable->GetObject(0)->GetAxisZ(), record.axisZ);
            }
        }
        CHECK(manager->FindUnit(2, 9996) == nullptr && manager->FindUnit(4, 9996) == nullptr);
    };
    checkSpawns(group);
    CHECK(player->GetHealthPackCount() == 0 && !player->HasItem(1));

    soft3d::OutputDataStream managerState;
    CHECK(manager->SaveState(managerState) == soft3d::S3D_OK);
    const std::vector<uint8_t> managerBytes(managerState.GetData(),
        managerState.GetData() + managerState.GetSize());
    CheckBytesAt(managerBytes, 0x16e4, {0x01, 0x00, 0x00, 0x00, 0x17, 0x00, 0x00, 0x00});
    CheckLeWordsAt(managerBytes, 0x16fc, {
        0x9bf034, -0x364f00, 0xe60000,
        0x10000, 0, 0, 0, 0x10000, 0, 0, 0, 0x10000,
        0x9b0000, -0x370000, 0xe30000, 0x9d0000, -0x360000, 0xea0000,
    });
    CheckBytesAt(managerBytes, 0x1744, {0x00, 0x00, 0x00, 0x00});
    CheckBytesAt(managerBytes, 0x17a4, {0x01, 0x00, 0x00, 0x00, 0x17, 0x00, 0x00, 0x00});
    CheckLeWordsAt(managerBytes, 0x17bc, {
        0x37f5c2, -0x2fbeab, 0x11177f0,
        -0x10000, 0, 0, 0, 0x10000, 0, 0, 0, -0x10000,
        0x3a0000, -0x370000, 0x10e0000, 0x3b0000, -0x360000, 0x1140000,
    });
    CheckBytesAt(managerBytes, 0x1804, {0x39, 0x00, 0x00, 0x00, 0x17, 0x00, 0x00, 0x00});
    CheckBytesAt(managerBytes, 0x1864, {0x00, 0x00, 0x00, 0x00});

    CHECK(fixture.engine.GetScriptEngine().LoadFromPak(u".\\day5\\ep0",
        fixture.engine.GetResourceManager().GetFilePak()) == soft3d::S3D_OK);
    CHECK(fixture.scene->SaveSaveSlot(1));
    CHECK(fixture.engine.LoadSaveSlot(1));
    fixture.engine.GetScriptEngine().Unload();
    fixture.engine.GetScriptEngine().SetState(soft3d::ScriptState::Initialized);
    group = manager->GetData().FindGameItemGroup(103);
    checkSpawns(group);
    CHECK(player->GetHealthPackCount() == 0 && !player->HasItem(1));

    fixture.RunFrames(40);
    CHECK(fixture.scene->GetMapProgress() == -1 && manager->IsMapReady());
    CHECK(manager->GetBucketCount(2) == 3 && manager->GetBucketCount(4) == 3);
    for (const int32_t unitId : unitIds) {
        CHECK(manager->FindUnit(2, unitId) != nullptr && manager->FindUnit(4, unitId) != nullptr);
    }
    CHECK(player->GetHealthPackCount() == 0 && !player->HasItem(1));
}

void TestProgressionFamilies()
{
    static constexpr std::array<std::array<int32_t, 3>, 6> combinations{{
        {17, 18, 19}, {20, 21, 14}, {27, 34, 35},
        {37, 39, 42}, {70, 75, 71}, {74, 76, 75},
    }};
    for (const auto& combination : combinations) {
        TemporaryDirectory temporary;
        GameFixture fixture(temporary.path);
        fixture.engine.StartNewGame();
        fixture.RunFrames(62);
        auto* player = fixture.scene->GetPlayer();
        player->AddItem(combination[0], false);
        player->AddItem(combination[1], false);
        CHECK(player->CombineItems(0, 1));
        CHECK(player->HasItem(combination[2]));
        CHECK(!player->HasItem(combination[0]) && !player->HasItem(combination[1]));
        CHECK(fixture.engine.GetConfiguration().unlocks.models[combination[2]] == 1);
        CHECK(fixture.scene->SaveSaveSlot(1));
        fixture.engine.SaveGameState();

        player->RemoveItem(combination[2]);
        fixture.engine.GetConfiguration().unlocks.models[combination[2]] = 0;
        fixture.engine.LoadGameState();
        CHECK(fixture.engine.GetConfiguration().unlocks.models[combination[2]] == 1);
        CHECK(fixture.engine.LoadSaveSlot(1));
        CHECK(player->HasItem(combination[2]));

        player->RemoveItem(combination[2]);
        player->AddItem(combination[1], false);
        player->AddItem(combination[0], false);
        CHECK(player->CombineItems(0, 1));
        CHECK(player->HasItem(combination[2]));
        CHECK(!player->HasItem(combination[0]) && !player->HasItem(combination[1]));

        fixture.engine.ShowMainMenu(2);
        Click(fixture);
        Click(fixture);
        CHECK(fixture.engine.GetAboutDialog()->GetPage() == 1);
        CHECK(fixture.engine.GetAboutDialog()->GetModelIndex() ==
              std::min({combination[0], combination[1], combination[2]}));
    }
    {
        TemporaryDirectory temporary;
        GameFixture fixture(temporary.path);
        fixture.engine.StartNewGame();
        fixture.RunFrames(62);
        auto* player = fixture.scene->GetPlayer();
        player->AddItem(1, false);
        player->AddItem(1, false);
        player->SetHealth(50);
        CHECK(player->UseItem(0) == 1);
        CHECK(player->GetHealth() == 100 && player->GetHealthPackCount() == 1);
        CHECK(fixture.engine.GetConfiguration().unlocks.models[1] == 1);
        CHECK(fixture.scene->SaveSaveSlot(1));
        fixture.engine.SaveGameState();
        player->SetHealth(100);
        fixture.engine.GetConfiguration().unlocks.models[1] = 0;
        fixture.engine.LoadGameState();
        CHECK(fixture.engine.LoadSaveSlot(1));
        CHECK(player->GetHealth() == 100 && player->GetHealthPackCount() == 1);
        CHECK(fixture.engine.GetConfiguration().unlocks.models[1] == 1);
    }
    {
        TemporaryDirectory temporary;
        GameFixture fixture(temporary.path);
        fixture.engine.StartNewGame();
        fixture.RunFrames(62);
        auto* player = fixture.scene->GetPlayer();
        player->AddItem(1001, false);
        player->AddItem(2001, false);
        CHECK(fixture.engine.GetConfiguration().unlocks.documents[1] == 1);
        CHECK(fixture.engine.GetConfiguration().unlocks.photos[1] == 1);
        CHECK(fixture.scene->SaveSaveSlot(1));
        fixture.engine.SaveGameState();
        fixture.engine.GetConfiguration().unlocks.documents[1] = 0;
        fixture.engine.GetConfiguration().unlocks.photos[1] = 0;
        fixture.engine.LoadGameState();
        CHECK(fixture.engine.LoadSaveSlot(1));
        CHECK(player->HasItem(1001) && player->HasItem(2001));
        CHECK(fixture.engine.GetConfiguration().unlocks.documents[1] == 1);
        CHECK(fixture.engine.GetConfiguration().unlocks.photos[1] == 1);

        fixture.engine.ShowMainMenu(2);
        Click(fixture);
        Click(fixture);
        Click(fixture, soft3d::Key::Number9);
        Click(fixture, soft3d::Key::Right);
        Click(fixture);
        CHECK(fixture.engine.GetAboutDialog()->GetPage() == 3);
        CHECK(!fixture.engine.GetAboutDialog()->IsPhotoMode());
        CHECK(fixture.engine.GetAboutDialog()->GetTextIndex() == 1);
        Click(fixture, soft3d::Key::Right);
        CHECK(fixture.engine.GetAboutDialog()->IsPhotoMode());
        CHECK(fixture.engine.GetAboutDialog()->GetTextIndex() == 1);
    }
}

void TestGunHudSuppressedDuringSaveRestore()
{
    TemporaryDirectory sourceDirectory;
    TemporaryDirectory disabledDirectory;
    TemporaryDirectory enabledDirectory;
    {
        GameFixture source(sourceDirectory.path);
        source.scene->GetLicense()->SetCheckPolicy(game::LicenseCheckPolicy::OfflineAuthorized);
        source.engine.StartNewGame();
        CHECK(source.scene->LoadDay(5) == soft3d::S3D_OK);
        for (int count = 0; count < 100 &&
             (source.scene->IsDayIntroPending() || source.scene->IsNextLevelPending()); ++count) {
            source.RunFrames(1);
        }
        CHECK(!source.scene->IsDayIntroPending() && !source.scene->IsNextLevelPending());
        source.engine.GetScriptEngine().SuspendForMenu();
        CHECK(source.scene->LoadMap(104) == 0);
        for (int count = 0; count < 400; ++count) {
            if (source.scene->GetMapProgress() == -1 && source.scene->GetTransitionStage() == 0) break;
            source.RunFrames(1);
        }
        CHECK(source.scene->GetDay() == 5 && source.scene->GetMapId() == 104);
        CHECK(source.scene->GetMapProgress() == -1 && source.scene->GetTransitionStage() == 0);
        auto* player = source.scene->GetPlayer();
        player->PrepareWeapon(source.scene->GetUnitManager()->GetData(), 3);
        player->SetWeapon(3);
        CHECK(player->GetWeapon() == 3 && player->GetGunLevel() == 0);
        source.scene->GetGameUi()->SetGunHudEnabled(0);
        CHECK(source.scene->SaveSaveSlot(1));
    }

    const auto sourceSlot = sourceDirectory.path / "slot1.sav";
    const auto sourceSidecar = sourceDirectory.path / "spt" / "slot1.sav";
    const std::vector<uint8_t> saved = ReadFile(sourceSlot);
    const std::vector<uint8_t> sidecar = ReadFile(sourceSidecar);
    const std::size_t gunOffset = GunEnableOffset(saved);
    CHECK(gunOffset + 4 <= saved.size());
    CHECK(saved[gunOffset] == 0 && saved[gunOffset + 1] == 0 &&
          saved[gunOffset + 2] == 0 && saved[gunOffset + 3] == 0);

    for (const auto* directory : {&disabledDirectory, &enabledDirectory}) {
        std::filesystem::create_directories(directory->path / "spt");
        WriteFile(directory->path / "slot1.sav", saved);
        WriteFile(directory->path / "spt" / "slot1.sav", sidecar);
    }
    std::vector<uint8_t> enabledSave = ReadFile(enabledDirectory.path / "slot1.sav");
    enabledSave[gunOffset] = 0;
    enabledSave[gunOffset + 1] = 0;
    enabledSave[gunOffset + 2] = 0;
    enabledSave[gunOffset + 3] = 1;
    WriteFile(enabledDirectory.path / "slot1.sav", enabledSave);

    GameFixture disabled(disabledDirectory.path);
    GameFixture enabled(enabledDirectory.path);
    for (GameFixture* fixture : {&disabled, &enabled}) {
        fixture->scene->GetLicense()->SetCheckPolicy(game::LicenseCheckPolicy::OfflineAuthorized);
        fixture->scene->GetUiController()->InstallHooks();
        fixture->engine.SetRandomSeedSource([] { return uint32_t{0x42}; });
        CHECK(fixture->engine.LoadSaveSlot(1));
    }
    CHECK(disabled.scene->GetGameUi()->IsGunHudEnabled() == 0);
    CHECK(enabled.scene->GetGameUi()->IsGunHudEnabled() == 1);
    CHECK(disabled.scene->GetMapProgress() == 0 && enabled.scene->GetMapProgress() == 0);
    CHECK(disabled.scene->GetTransitionTimer() == 0 && enabled.scene->GetTransitionTimer() == 0);
    CHECK(disabled.scene->GetPlayer()->GetWeapon() == 3 && enabled.scene->GetPlayer()->GetWeapon() == 3);
    CHECK(disabled.scene->GetPlayer()->GetGunLevel() == 0 && enabled.scene->GetPlayer()->GetGunLevel() == 0);

    disabled.engine.GetRenderer().Clear(0);
    enabled.engine.GetRenderer().Clear(0);
    disabled.scene->GetGameUi()->Render(0);
    enabled.scene->GetGameUi()->Render(0);
    const auto* disabledPreupdate = reinterpret_cast<const uint32_t*>(
        disabled.engine.GetRenderer().GetCurrentTexture()->GetPixels());
    const auto* enabledPreupdate = reinterpret_cast<const uint32_t*>(
        enabled.engine.GetRenderer().GetCurrentTexture()->GetPixels());
    CHECK(CompareGunFrames(disabledPreupdate, enabledPreupdate).total == 0);

    int firstVisibleFrame = -1;
    for (int frame = 0; frame < 45; ++frame) {
        CHECK(disabled.scene->GetMapProgress() == enabled.scene->GetMapProgress());
        CHECK(disabled.scene->GetTransitionTimer() == enabled.scene->GetTransitionTimer());
        CHECK(disabled.scene->GetPlayer()->GetPosition().x == enabled.scene->GetPlayer()->GetPosition().x);
        CHECK(disabled.scene->GetPlayer()->GetPosition().y == enabled.scene->GetPlayer()->GetPosition().y);
        CHECK(disabled.scene->GetPlayer()->GetPosition().z == enabled.scene->GetPlayer()->GetPosition().z);
        CHECK(disabled.scene->GetPlayer()->GetHealth() == enabled.scene->GetPlayer()->GetHealth());
        CHECK(disabled.scene->GetPlayer()->GetGunExperience() == enabled.scene->GetPlayer()->GetGunExperience());
        CHECK(disabled.engine.GetScriptEngine().GetState() == enabled.engine.GetScriptEngine().GetState());
        disabled.RunFrames(1);
        enabled.RunFrames(1);
        CHECK(disabled.scene->GetGameUi()->IsGunHudEnabled() == 0);
        CHECK(enabled.scene->GetGameUi()->IsGunHudEnabled() == 1);

        const auto* disabledBackend = dynamic_cast<const soft3d::platform::DummyVideoBackend*>(
            disabled.engine.GetVideo().GetBackend());
        const auto* enabledBackend = dynamic_cast<const soft3d::platform::DummyVideoBackend*>(
            enabled.engine.GetVideo().GetBackend());
        CHECK(disabledBackend != nullptr && enabledBackend != nullptr);
        const uint32_t* left = disabledBackend->GetPresentedPixels().data();
        const uint32_t* right = enabledBackend->GetPresentedPixels().data();
        const GunPixelDifference diff = CompareGunFrames(left, right);
        const bool nativeGunVisible = enabled.scene->GetMapProgress() == -1 &&
            enabled.scene->GetTransitionTimer() == 0 &&
            !enabled.scene->GetGameUi()->IsSubtitleActive() &&
            enabled.scene->GetPlayer()->GetWeapon() == 3 && enabled.scene->GetDay() != 7;
        CHECK((diff.total > 0) == nativeGunVisible);
        const auto* disabledCurrent = reinterpret_cast<const uint32_t*>(
            disabled.engine.GetRenderer().GetCurrentTexture()->GetPixels());
        const auto* enabledCurrent = reinterpret_cast<const uint32_t*>(
            enabled.engine.GetRenderer().GetCurrentTexture()->GetPixels());
        // Active presentation shaders can remap output, so check the native HUD bounds pre-present.
        const GunPixelDifference currentDiff = CompareGunFrames(disabledCurrent, enabledCurrent);
        CHECK((currentDiff.total > 0) == nativeGunVisible);
        CHECK(currentDiff.outside == 0);
        if (enabled.engine.GetRenderer().GetActiveShader() == nullptr) CHECK(diff.outside == 0);
        if (frame <= 34) CHECK(diff.total == 0);
        if (nativeGunVisible && firstVisibleFrame < 0) firstVisibleFrame = frame;
        CHECK(disabled.scene->GetMapProgress() == enabled.scene->GetMapProgress());
        CHECK(disabled.scene->GetTransitionTimer() == enabled.scene->GetTransitionTimer());
        CHECK(disabled.scene->GetPlayer()->GetHealth() == enabled.scene->GetPlayer()->GetHealth());
        CHECK(disabled.scene->GetPlayer()->GetGunExperience() == enabled.scene->GetPlayer()->GetGunExperience());
        CHECK(disabled.engine.GetScriptEngine().GetState() == enabled.engine.GetScriptEngine().GetState());
    }
    CHECK(firstVisibleFrame == 35);
}

void TestMalformedInputs()
{
    TemporaryDirectory temporary;
    GameFixture fixture(temporary.path);
    fixture.engine.StartNewGame();
    fixture.RunFrames(62);
    CHECK(fixture.scene->SaveSaveSlot(1));
    const auto slot = temporary.path / "slot1.sav";
    const auto sidecar = temporary.path / "spt" / "slot1.sav";
    const std::vector<uint8_t> saved = ReadFile(slot);
    const std::vector<uint8_t> script = ReadFile(sidecar);

    CHECK(!fixture.scene->LoadSaveSlot(0));
    CHECK(!fixture.scene->LoadSaveSlot(4));
    std::vector<std::size_t> truncations{0, 43, 44};
    const auto readBe16 = [&](std::size_t offset) {
        CHECK(offset + 2 <= saved.size());
        return static_cast<uint16_t>(static_cast<uint16_t>(saved[offset]) << 8 |
                                     saved[offset + 1]);
    };
    const auto readBe32 = [&](std::size_t offset) {
        CHECK(offset + 4 <= saved.size());
        return static_cast<uint32_t>(saved[offset]) << 24 |
               static_cast<uint32_t>(saved[offset + 1]) << 16 |
               static_cast<uint32_t>(saved[offset + 2]) << 8 |
               saved[offset + 3];
    };
    const auto sectionEnd = [&](std::size_t end) {
        CHECK(end > 0 && end <= saved.size());
        truncations.push_back(end - 1);
    };
    std::size_t cursor = 44;
    cursor += 4;
    sectionEnd(cursor);
    cursor += 4;
    sectionEnd(cursor);
    const auto skipWideString = [&] {
        const uint16_t bytes = readBe16(cursor);
        cursor += 2 + bytes;
        CHECK(cursor <= saved.size());
    };
    skipWideString();
    sectionEnd(cursor);
    for (int channel = 0; channel < 2; ++channel) {
        cursor += 8;
        sectionEnd(cursor);
        const uint32_t count = readBe32(cursor);
        cursor += 4;
        for (uint32_t index = 0; index < count; ++index) skipWideString();
        sectionEnd(cursor);
    }
    cursor += 0x2800;
    sectionEnd(cursor);
    cursor += 0x2800;
    sectionEnd(cursor);
    cursor += 4;
    sectionEnd(cursor);

    soft3d::OutputDataStream playerState;
    fixture.scene->GetPlayer()->SaveState(playerState);
    CHECK(cursor + playerState.GetSize() <= saved.size());
    CHECK(std::equal(playerState.GetData(), playerState.GetData() + playerState.GetSize(),
                     saved.begin() + cursor));
    cursor += playerState.GetSize();
    sectionEnd(cursor);

    const std::size_t managerStart = cursor;
    soft3d::OutputDataStream managerState;
    CHECK(fixture.scene->GetUnitManager()->SaveState(managerState) == soft3d::S3D_OK);
    CHECK(static_cast<std::size_t>(managerState.GetSize()) == saved.size() - 1 - managerStart);
    CHECK(std::equal(managerState.GetData(), managerState.GetData() + managerState.GetSize(),
                     saved.begin() + managerStart));
    cursor += 0x100;
    sectionEnd(cursor);
    cursor += 0x1000;
    sectionEnd(cursor);
    const uint32_t enemyGroups = readBe32(cursor);
    cursor += 4;
    sectionEnd(cursor);
    for (uint32_t group = 0; group < enemyGroups; ++group) {
        const uint16_t records = readBe16(cursor + 2);
        cursor += 4;
        for (uint16_t record = 0; record < records; ++record) {
            cursor += 32;
            const uint16_t waypoints = readBe16(cursor - 2);
            cursor += static_cast<std::size_t>(waypoints) * 0x1c;
        }
    }
    sectionEnd(cursor);
    const uint32_t itemGroups = readBe32(cursor);
    cursor += 4;
    sectionEnd(cursor);
    for (uint32_t group = 0; group < itemGroups; ++group) {
        const uint16_t records = readBe16(cursor + 2);
        cursor += 4 + static_cast<std::size_t>(records) * 0x60;
    }
    sectionEnd(cursor);
    cursor += 100 * 4;
    sectionEnd(cursor);
    CHECK(cursor <= saved.size() - 1);
    truncations.push_back(saved.size() - 1);
    truncations.push_back(saved.size() - 2);
    std::sort(truncations.begin(), truncations.end());
    truncations.erase(std::unique(truncations.begin(), truncations.end()), truncations.end());
    for (std::size_t size : truncations) {
        WriteFile(slot, std::vector<uint8_t>(saved.begin(), saved.begin() + size));
        CHECK(!fixture.scene->LoadSaveSlot(1));
    }

    WriteFile(slot, saved);
    std::filesystem::remove(sidecar);
    CHECK(!fixture.scene->LoadSaveSlot(1));
    WriteFile(sidecar, std::vector<uint8_t>(script.begin(), script.end() - 1));
    CHECK(!fixture.scene->LoadSaveSlot(1));
    WriteFile(sidecar, script);
    CHECK(fixture.scene->LoadSaveSlot(1));

    WriteFile(slot, std::vector<uint8_t>(saved.begin(), saved.begin() + 44));
    fixture.engine.ShowMainMenu(1);
    fixture.engine.ActivateMenuDialog(5);
    CHECK(!fixture.engine.LoadSaveSlot(1));
    CHECK(fixture.engine.GetUiManager()->GetDialogRuntime(5)->IsActive());
    CHECK(!fixture.scene->GetGameUi()->IsActive());
    WriteFile(slot, saved);

    game::MyGameUnitMgr& manager = *fixture.scene->GetUnitManager();
    soft3d::OutputDataStream valid;
    CHECK(manager.SaveState(valid) == soft3d::S3D_OK);
    std::vector<uint8_t> invalid(valid.GetData(), valid.GetData() + valid.GetSize());
    invalid.resize(0x100 + 0x1000 + 4);
    soft3d::InputDataStream input;
    input.SetData(invalid.data(), invalid.size());
    CHECK(manager.LoadUnitState(input) == soft3d::S3D_FORMAT);

    std::vector<uint8_t> badType(valid.GetData(), valid.GetData() + valid.GetSize());
    badType.insert(badType.end(), {0, 0, 0, 0x7f});
    input.SetData(badType.data(), badType.size());
    CHECK(manager.LoadUnitState(input) == soft3d::S3D_FORMAT);
}

} // namespace

int main()
{
    try {
        TestManagerRoundTrip();
        TestFullSceneRoundTripAndResume();
        TestFreshProcessHealthPackContinuation();
        TestWorldHealthPackRestoreAndNativeRespawnQuirk();
        TestDay5ZeroHoleHealthPackRestore();
        TestProgressionFamilies();
        TestGunHudSuppressedDuringSaveRestore();
        TestMalformedInputs();
    } catch (const std::exception& error) {
        std::cerr << error.what() << '\n';
        return 1;
    }
    return 0;
}
