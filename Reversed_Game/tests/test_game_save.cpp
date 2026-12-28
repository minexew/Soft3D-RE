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
    CHECK(original[0] == 0xff && original[1] == 0xff && original[2] == 0xff && original[3] == 0xff);
    CHECK(original[0x100] == 0 && original[0x103] == 0);
    CHECK(original[0x100 + 3 * 4] == 1 && original[0x100 + 3 * 4 + 1] == 2 &&
          original[0x100 + 3 * 4 + 2] == 3 && original[0x100 + 3 * 4 + 3] == 4);
    const std::vector<uint8_t> enemyBytes{0x01, 0x02, 0x00, 0x01, 0x01, 0x02, 0x03, 0x04};
    CHECK(std::search(original.begin(), original.end(), enemyBytes.begin(), enemyBytes.end()) != original.end());
    const std::vector<uint8_t> waypointBytes{0x01, 0x02, 0x03, 0x06, 0, 0, 0, 0,
                                             0, 0, 0, 0, 0x01, 0x02, 0x03, 0x07};
    CHECK(std::search(original.begin(), original.end(), waypointBytes.begin(), waypointBytes.end()) != original.end());
    const std::vector<uint8_t> itemBytes{0x01, 0x02, 0x03, 0x04, 0x01, 0x02, 0x03, 0x05};
    CHECK(std::search(original.begin(), original.end(), itemBytes.begin(), itemBytes.end()) != original.end());
    const std::vector<uint8_t> runtimeBytes{0x12, 0x34, 0x56, 0x78};
    CHECK(std::search(original.begin(), original.end(), runtimeBytes.begin(), runtimeBytes.end()) != original.end());

    // XBB-993: ARM manager payloads use big-endian scalar fields; establish one timer through input.
    original[0] = 1;
    original[1] = 2;
    original[2] = 3;
    original[3] = 4;
    original[4] = 0;
    original[5] = 0;
    original[6] = 1;
    original[7] = 2;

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
    for (int id : {400, 500, 600, 700, 800, 900, 1000}) CHECK(manager.FindUnit(4, id) != nullptr);
    auto* pick = dynamic_cast<game::PickTrigger*>(manager.FindUnit(4, 1000));
    CHECK(pick != nullptr && pick->GetPickable() != nullptr && pick->GetPickable()->GetUnitId() == 203);
    CHECK(fixture.engine.GetContent().items[4].runtimeState == 0x12345678);

    soft3d::OutputDataStream second;
    CHECK(manager.SaveState(second) == soft3d::S3D_OK);
    CHECK(second.GetSize() == first.GetSize());
    CHECK(second.GetData()[0] == 1 && second.GetData()[1] == 2 &&
          second.GetData()[2] == 3 && second.GetData()[3] == 4);
    CHECK(std::equal(original.begin(), original.end(), second.GetData()));

    std::vector<uint8_t> badLink = original;
    const std::array<uint8_t, 8> pickHeader{0, 0, 0, 0x25, 0, 0, 0x03, 0xe8};
    const auto found = std::search(badLink.begin(), badLink.end(), pickHeader.begin(), pickHeader.end());
    CHECK(found != badLink.end());
    const std::size_t linkOffset = static_cast<std::size_t>(found - badLink.begin()) + 80;
    badLink[linkOffset] = 0x7f;
    badLink[linkOffset + 1] = 0xff;
    badLink[linkOffset + 2] = 0xff;
    badLink[linkOffset + 3] = 0xff;
    input.SetData(badLink.data(), badLink.size());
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
        TestProgressionFamilies();
        TestMalformedInputs();
    } catch (const std::exception& error) {
        std::cerr << error.what() << '\n';
        return 1;
    }
    return 0;
}
