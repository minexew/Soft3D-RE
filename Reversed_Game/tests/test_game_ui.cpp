#include "TestTemporaryDirectory.hpp"
#include "game/GameSI.hpp"
#include "game/GameUiController.hpp"
#include "game/Scene.hpp"
#include "soft3d/Color.hpp"
#include "platform/dummy/DummyVideoBackend.hpp"
#include "soft3d/GameUIDlg.hpp"
#include "soft3d/MenuDialogs.hpp"

#include <array>
#include <cstdint>
#include <filesystem>
#include <iostream>
#include <memory>
#include <stdexcept>
#include <string>
#include <vector>

namespace game {

struct SceneTestAccess {
    static void SetMapProgress(Scene& scene, int32_t value) { scene.mapProgress = value; }
    static void SetTransition(Scene& scene, int32_t stage, int32_t timer)
    {
        scene.transitionStage = stage;
        scene.transitionTimer = timer;
    }
    static void SetDayPresentation(Scene& scene, bool intro, bool title)
    {
        scene.dayIntroPending = intro ? 1 : 0;
        scene.showDayTitle = title ? 1 : 0;
    }
    static void SetSpecialDoorIndex(Scene& scene, int32_t value) { scene.specialDoorIndex = value; }
    static void SetQteTime(Scene& scene, int32_t value) { scene.qteUiTime = value; }
    static void SetQteFailure(Scene& scene, int32_t value) { scene.qteUiFailure = value; }
    static void SetSaveSlotPending(Scene& scene, int32_t value) { scene.saveSlotPending = value; }
    static void SetDay(Scene& scene, int32_t value) { scene.day = value; }
};

} // namespace game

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

struct Argument {
    soft3d::ScriptValueType type = soft3d::ScriptValueType::Int;
    int32_t value = 0;

    static Argument Int(int32_t value) { return {soft3d::ScriptValueType::Int, value}; }
    static Argument Short(int16_t value) { return {soft3d::ScriptValueType::Short, value}; }
    static Argument Bool(bool value) { return {soft3d::ScriptValueType::Bool, value ? 1 : 0}; }
};

void Append16(std::vector<uint8_t>& bytes, uint16_t value)
{
    bytes.push_back(static_cast<uint8_t>(value));
    bytes.push_back(static_cast<uint8_t>(value >> 8));
}

void Append32(std::vector<uint8_t>& bytes, uint32_t value)
{
    Append16(bytes, static_cast<uint16_t>(value));
    Append16(bytes, static_cast<uint16_t>(value >> 16));
}

std::vector<uint8_t> MakeHostScript(uint16_t id, const std::vector<Argument>& arguments,
                                    bool output)
{
    std::vector<uint8_t> bytes;
    Append16(bytes, output ? 1 : 0);
    if (output) Append16(bytes, static_cast<uint16_t>(soft3d::ScriptValueType::Int));
    Append16(bytes, 0);
    Append16(bytes, 1);
    Append16(bytes, 0);
    Append16(bytes, 0);
    Append16(bytes, 1);
    Append16(bytes, id);
    Append16(bytes, 1);
    Append16(bytes, static_cast<uint16_t>(arguments.size()));
    for (const Argument& argument : arguments) {
        Append16(bytes, static_cast<uint16_t>(argument.type));
        Append16(bytes, 4);
        Append32(bytes, static_cast<uint32_t>(argument.value));
    }
    Append16(bytes, output ? 6 : 0);
    if (output) {
        Append16(bytes, 4);
        Append16(bytes, 0);
        Append16(bytes, 1);
    }
    Append16(bytes, 0);
    Append16(bytes, 0);
    return bytes;
}

struct GameFixture {
    GameFixture()
        : engine(MakeConfig())
    {
        directory = temporary.path;
        engine.SetPersistenceDirectory(directory.u16string());
        engine.SetResourceArchive(SOFT3D_TEST_ARCHIVE);
        CHECK(engine.Init() == soft3d::S3D_OK);
        engine.LoadGameState();
        auto sceneOwner = std::make_unique<game::Scene>(engine);
        scene = sceneOwner.get();
        CHECK(sceneOwner->Initialize() == soft3d::S3D_OK);
        engine.SetSceneHost(std::move(sceneOwner));
        gameInterface = std::make_unique<game::GameSI>();
        gameInterface->Bind({scene, scene->GetUnitManager(), scene->GetCameraController(),
                             scene->GetPlayer(), scene->GetGameUi(), scene->GetAudio(),
                             scene->GetResources(), scene->GetBsp(), scene->GetControlMap()});
        engine.SetScriptInterface(gameInterface.get());
        soft3d::GameplayHooks hooks;
        hooks.startNewGame = [this](const soft3d::NewGameOptions& options) {
            scene->StartNewGame(options);
        };
        hooks.loadGame = [this](int slot) { return scene->LoadSaveSlot(slot); };
        hooks.returnToMenu = [this] { scene->ReturnToMainMenu(); };
        engine.SetGameplayHooks(std::move(hooks));
        scene->GetUiController()->InstallHooks();
        engine.Start();
    }

    ~GameFixture()
    {
        engine.SetScriptInterface(nullptr);
    }

    static soft3d::EngineConfig MakeConfig()
    {
        soft3d::EngineConfig config;
        config.width = 320;
        config.height = 240;
        config.clock = std::make_unique<TestClock>();
        config.videoBackend = std::make_unique<soft3d::platform::DummyVideoBackend>();
        return config;
    }

    int32_t Execute(uint16_t id, const std::vector<Argument>& arguments = {}, bool output = false)
    {
        const auto bytes = MakeHostScript(id, arguments, output);
        soft3d::SimpleScript script;
        CHECK(script.Load(bytes.data(), bytes.size()) == soft3d::S3D_OK);
        script.SetScriptInterface(gameInterface.get());
        script.Start();
        script.SetState(soft3d::ScriptState::Running);
        script.EnableTask(0);
        script.Update();
        return output ? script.GetGlobalVariable(0)->GetInt() : 0;
    }

    void RunFrames(int count)
    {
        for (int index = 0; index < count; ++index) CHECK(engine.RunFrame());
    }

    void Start()
    {
        engine.StartNewGame();
        RunFrames(58);
        engine.GetScriptEngine().Unload();
        engine.GetScriptEngine().SetState(soft3d::ScriptState::Initialized);
        for (int count = 0; count < 50 && !scene->IsMapLoaded(); ++count) RunFrames(1);
        CHECK(scene->IsMapLoaded());
        for (int count = 0; count < 5 && scene->GetMapProgress() != -1; ++count) RunFrames(1);
        CHECK(scene->GetUnitManager()->IsMapReady());
        scene->GetPlayer()->ChangeState(game::PlayerStand);
        for (int action = 1; action <= 7; ++action) {
            engine.GetControlMap().SetActionEnabled(action, true);
        }
        engine.GetControlMap().SetEnabled(true);
    }

    void Click(soft3d::Key key = soft3d::Key::Accept)
    {
        engine.GetInput().KeyDown(key);
        engine.GetInput().KeyUp(key);
        RunFrames(1);
    }

    uint32_t FrameHash()
    {
        RunFrames(1);
        const auto* backend = dynamic_cast<const soft3d::platform::DummyVideoBackend*>(
            engine.GetVideo().GetBackend());
        CHECK(backend != nullptr);
        uint32_t hash = 2166136261U;
        for (uint32_t pixel : backend->GetPresentedPixels()) hash = (hash ^ pixel) * 16777619U;
        return hash;
    }

    soft3d_test::TemporaryDirectory temporary{"soft3d-game-ui"};
    soft3d::GameEngine engine;
    game::Scene* scene = nullptr;
    std::unique_ptr<game::GameSI> gameInterface;
    std::filesystem::path directory;
};

using PixelBuffer = std::vector<uint32_t>;

PixelBuffer CurrentPixels(GameFixture& fixture)
{
    const auto* texture = fixture.engine.GetRenderer().GetCurrentTexture();
    const auto* pixels = reinterpret_cast<const uint32_t*>(texture->GetPixels());
    return {pixels, pixels + fixture.engine.GetWidth() * fixture.engine.GetHeight()};
}

struct PixelDifference {
    int total = 0;
    int gun = 0;
    int outsideGun = 0;
};

PixelDifference Difference(const PixelBuffer& left, const PixelBuffer& right)
{
    CHECK(left.size() == right.size());
    PixelDifference result;
    for (std::size_t index = 0; index < left.size(); ++index) {
        if (left[index] == right[index]) continue;
        ++result.total;
        const int x = static_cast<int>(index % 320);
        const int y = static_cast<int>(index / 320);
        if (x >= 5 && x < 85 && y >= 5 && y < 34) ++result.gun;
        else ++result.outsideGun;
    }
    return result;
}

void ResetHudCase(GameFixture& fixture)
{
    auto* scene = fixture.scene;
    auto* ui = scene->GetGameUi();
    ui->ResetLevelState();
    scene->SetGameOverStage(0);
    game::SceneTestAccess::SetMapProgress(*scene, -1);
    game::SceneTestAccess::SetTransition(*scene, 0, 0);
    game::SceneTestAccess::SetDayPresentation(*scene, false, false);
    game::SceneTestAccess::SetSpecialDoorIndex(*scene, -1);
    game::SceneTestAccess::SetQteTime(*scene, 0);
    game::SceneTestAccess::SetQteFailure(*scene, 0);
    scene->GetPlayer()->SetHealth(100);
    scene->GetPlayer()->ClearSelectedNote();
    scene->GetPlayer()->ClearSelectedItem();
    ui->SetGunHudEnabled(0);
    fixture.engine.GetInput().ClearKey();
    fixture.engine.GetAudioManager().StopAllSounds();
    fixture.engine.GetAudioManager().ClearSoundInstances();
    fixture.engine.GetRenderer().Clear(0);
}

void PrepareGunFixture(GameFixture& fixture)
{
    fixture.Start();
    for (int count = 0; count < 50 && fixture.scene->GetTransitionStage() != 0; ++count) {
        fixture.RunFrames(1);
    }
    CHECK(fixture.scene->GetTransitionStage() == 0);
    CHECK(fixture.scene->LoadDay(5) == soft3d::S3D_OK);
    game::SceneTestAccess::SetDayPresentation(*fixture.scene, false, false);
    game::SceneTestAccess::SetMapProgress(*fixture.scene, -1);
    game::SceneTestAccess::SetTransition(*fixture.scene, 0, 0);
    game::SceneTestAccess::SetSpecialDoorIndex(*fixture.scene, -1);
    fixture.scene->SetGameOverStage(0);
    auto* player = fixture.scene->GetPlayer();
    player->PrepareWeapon(fixture.scene->GetUnitManager()->GetData(), 3);
    player->SetWeapon(3);
    fixture.scene->GetGameUi()->SetGunHudEnabled(1);
    fixture.engine.GetInput().ClearKey();
}

PixelDifference RenderGunTwin(GameFixture& fixture, int32_t enabled = 1)
{
    auto* ui = fixture.scene->GetGameUi();
    ui->SetGunHudEnabled(0);
    fixture.engine.GetRenderer().Clear(0);
    ui->Render(0);
    const PixelBuffer disabled = CurrentPixels(fixture);
    ui->SetGunHudEnabled(enabled);
    fixture.engine.GetRenderer().Clear(0);
    ui->Render(0);
    const PixelBuffer active = CurrentPixels(fixture);
    return Difference(disabled, active);
}

uint32_t ReadBe32(const std::vector<uint8_t>& bytes, std::size_t offset)
{
    CHECK(offset + 4 <= bytes.size());
    return static_cast<uint32_t>(bytes[offset]) << 24 |
           static_cast<uint32_t>(bytes[offset + 1]) << 16 |
           static_cast<uint32_t>(bytes[offset + 2]) << 8 |
           static_cast<uint32_t>(bytes[offset + 3]);
}

void WriteBe32(std::vector<uint8_t>& bytes, std::size_t offset, uint32_t value)
{
    CHECK(offset + 4 <= bytes.size());
    bytes[offset] = static_cast<uint8_t>(value >> 24);
    bytes[offset + 1] = static_cast<uint8_t>(value >> 16);
    bytes[offset + 2] = static_cast<uint8_t>(value >> 8);
    bytes[offset + 3] = static_cast<uint8_t>(value);
}

std::vector<uint8_t> SavePlayer(game::Player* player)
{
    soft3d::OutputDataStream output;
    player->SaveState(output);
    return {output.GetData(), output.GetData() + output.GetSize() + 1};
}

std::size_t VerifyGunLevelOffset(game::Player* player)
{
    soft3d::OutputDataStream visual;
    player->VisUnit::SaveState(visual);
    const std::vector<uint8_t> level0 = SavePlayer(player);
    player->AddGunExperience(100);
    const std::vector<uint8_t> level2 = SavePlayer(player);
    const std::size_t offset = static_cast<std::size_t>(visual.GetSize() + 40);
    CHECK(ReadBe32(level0, offset) == 0);
    CHECK(ReadBe32(level2, offset) == 2);
    CHECK(ReadBe32(level0, offset - 4) == 0);
    CHECK(ReadBe32(level2, offset - 4) == 100);
    return offset;
}

void LoadPatchedGunLevel(game::Player* player, std::size_t offset, int32_t level)
{
    std::vector<uint8_t> saved = SavePlayer(player);
    WriteBe32(saved, offset, static_cast<uint32_t>(level));
    soft3d::InputDataStream input(saved.data(), static_cast<int32_t>(saved.size()));
    player->LoadState(input);
    CHECK(!input.HasError());
    CHECK(player->GetGunLevel() == level);
}

int32_t ExpectedWrapProduct(int32_t left, int32_t right)
{
    return static_cast<int32_t>(static_cast<uint32_t>(left) * static_cast<uint32_t>(right));
}

const soft3d::Texture* GunTexture(GameFixture& fixture, int index)
{
    auto* resource = fixture.scene->GetGameUi()->GetGameplayTexture(index);
    CHECK(resource != nullptr && resource->GetTexture() != nullptr);
    return resource->GetTexture();
}

void BlitFull(GameFixture& fixture, const soft3d::Texture* texture, int32_t x, int32_t y,
              uint32_t blend = 0)
{
    fixture.engine.GetScreenBlitter().BlitUnscaled(texture, x, y,
        {0, 0, static_cast<int32_t>(texture->GetWidth()), static_cast<int32_t>(texture->GetHeight())}, blend);
}

PixelBuffer ExpectedGunFrame(GameFixture& fixture, int32_t level, int32_t experience)
{
    fixture.engine.GetRenderer().Clear(0);
    const soft3d::Texture* background0 = GunTexture(fixture, soft3d::UiGunBackground0);
    const soft3d::Texture* background1 = GunTexture(fixture, soft3d::UiGunBackground1);
    const soft3d::Texture* fill = GunTexture(fixture, soft3d::UiGunFill);
    const soft3d::Texture* icons = GunTexture(fixture, soft3d::UiGunLevel);
    const int32_t fillWidth = static_cast<int32_t>(fill->GetWidth());
    const int32_t bottom = static_cast<int32_t>(background0->GetHeight());
    if (level == 0) {
        BlitFull(fixture, background0, 5, 5);
        const int32_t right = ExpectedWrapProduct(experience, fillWidth) / 50;
        fixture.engine.GetScreenBlitter().BlitUnscaled(fill, 5, 5, {0, 0, right, bottom});
    } else if (level == 1) {
        BlitFull(fixture, background1, 5, 5);
        const int32_t right = ExpectedWrapProduct(experience - 50, fillWidth) / 50;
        fixture.engine.GetScreenBlitter().BlitUnscaled(fill, 5, 5, {0, 0, right, bottom});
    } else if (level == 2) {
        BlitFull(fixture, fill, 5, 5);
    }
    const int32_t fullWidth = static_cast<int32_t>(icons->GetWidth());
    const int32_t cellWidth = fullWidth / 3;
    int32_t x = 68;
    for (int32_t index = 0; index <= level; ++index) {
        const int32_t left = ExpectedWrapProduct(index, fullWidth) / 3;
        fixture.engine.GetScreenBlitter().BlitUnscaled(icons, x, 20,
            {left, 0, left + cellWidth, static_cast<int32_t>(icons->GetHeight())});
        x -= cellWidth + 2;
    }
    return CurrentPixels(fixture);
}

bool UiSoundActive(GameFixture& fixture)
{
    return !fixture.engine.GetAudioManager().IsVoiceFinished(1);
}

void TestCommandsAndStatistics()
{
    GameFixture fixture;
    auto* ui = fixture.scene->GetGameUi();
    auto* manager = fixture.scene->GetUnitManager();
    auto* player = fixture.scene->GetPlayer();
    fixture.Execute(60);
    CHECK(ui->GetMode() == 12 && ui->IsMenuOpen());
    fixture.Execute(61);
    CHECK(ui->GetMode() == 13);
    fixture.Execute(62, {Argument::Bool(true)});
    CHECK(manager->IsPaused());
    fixture.Execute(62, {Argument::Bool(false)});
    CHECK(!manager->IsPaused());
    ui->ResetLevelState();

    fixture.Execute(73, {Argument::Short(20)});
    CHECK(ui->IsDialogActive() && ui->GetDialogKind() == 0 && ui->GetDialogTextId() == 20);
    for (int count = 0; count < 8 && ui->IsDialogActive(); ++count) fixture.Click();
    CHECK(!ui->IsDialogActive());
    fixture.Execute(74, {Argument::Int(0), Argument::Short(30)});
    fixture.Execute(74, {Argument::Int(4), Argument::Short(31)});
    CHECK(ui->GetDialogOption(0) == 30 && ui->GetDialogOption(4) == 31);
    fixture.Execute(75, {Argument::Short(32), Argument::Int(2), Argument::Bool(true)});
    CHECK(ui->GetDialogKind() == 1 && ui->GetDialogOptionCount() == 2 &&
          ui->GetDialogResult() == -1);
    CHECK(fixture.Execute(78, {}, true) == -1);
    fixture.Execute(79);
    CHECK(!ui->IsDialogActive() && ui->GetDialogResult() == -1);
    CHECK(fixture.Execute(80, {}, true) == 1);
    fixture.Execute(76, {Argument::Int(33)});
    CHECK(ui->GetDialogKind() == 3 && ui->GetDialogTextId() == 33);
    fixture.Execute(79);
    fixture.Execute(77, {Argument::Int(34), Argument::Int(2)});
    CHECK(!ui->IsDialogActive() || ui->GetDialogTextId() == 34);
    fixture.Execute(81);
    CHECK(ui->GetMode() == 3 && ui->IsDirectMap());
    fixture.Execute(82);
    fixture.Execute(83);
    ui->ResetLevelState();
    fixture.Execute(96, {Argument::Int(35), Argument::Int(2)});
    CHECK(ui->GetDialogKind() == 4 && ui->GetDialogResult() == -1);
    fixture.Execute(97);
    CHECK(!ui->IsDialogActive());
    fixture.Execute(101, {Argument::Bool(true), Argument::Short(36)});
    CHECK(ui->IsSubtitleActive() && ui->GetSubtitleTextId() == 36);
    fixture.Execute(101, {Argument::Bool(false), Argument::Short(-1)});
    CHECK(!ui->IsSubtitleActive());

    fixture.Execute(102, {Argument::Bool(false), Argument::Bool(true),
                          Argument::Bool(false), Argument::Bool(true)});
    fixture.engine.GetControlMap().SetBinding(5, static_cast<uint32_t>(soft3d::Key::Number3));
    fixture.engine.GetInput().KeyDown(soft3d::Key::Number3);
    fixture.engine.GetInput().KeyUp(soft3d::Key::Number3);
    CHECK(fixture.engine.GetControlMap().ActionClick(fixture.engine.GetInput(), 5, false));
    CHECK(!fixture.engine.GetControlMap().ActionClick(fixture.engine.GetInput(), 6, false));
    CHECK(!fixture.engine.GetControlMap().ActionDown(fixture.engine.GetInput(), 1, false));
    fixture.Execute(104, {Argument::Int(3), Argument::Int(2), Argument::Int(100), Argument::Int(200)});
    CHECK(ui->GetMapMarker(3).x == 100 && ui->GetMapMarker(3).y == 200 &&
          ui->GetMapMarker(3).type == 1);
    fixture.Execute(105, {Argument::Int(3)});
    CHECK(ui->GetMapMarker(3).x == -1 && ui->GetMapMarker(3).y == -1);
    fixture.Execute(106, {Argument::Int(1)});
    CHECK(ui->IsGunHudEnabled() == 1);

    CHECK(fixture.Execute(107, {}, true) == 0);
    CHECK(fixture.Execute(108, {}, true) == 0);
    CHECK(fixture.Execute(109, {}, true) == 0);
    CHECK(fixture.Execute(110, {}, true) == 0);
    player->AddItem(1001, false);
    player->AddItem(2001, false);
    CHECK(fixture.Execute(111, {}, true) == 2);
    fixture.scene->SetEventFlag(51);
    CHECK(fixture.Execute(112, {}, true) == 1);
    CHECK(fixture.engine.GetConfiguration().unlocks.documents[1] == 1);
    CHECK(fixture.engine.GetConfiguration().unlocks.photos[1] == 1);
}

void TestInventoryMapAndUnlocks()
{
    GameFixture fixture;
    fixture.Start();
    auto* player = fixture.scene->GetPlayer();
    auto* ui = fixture.scene->GetGameUi();
    player->SetHealth(50);
    player->AddItem(1, false);
    player->AddItem(1, false);
    ui->OpenMenu();
    fixture.RunFrames(11);
    CHECK(ui->GetMode() == 1);
    fixture.Click();
    CHECK(ui->GetMode() == 2);
    fixture.RunFrames(1);
    CHECK(fixture.engine.GetContent().healthPackCount == 2);
    const soft3d::Texture* digitTexture = ui->GetGameplayTexture(soft3d::UiDigits)->GetTexture();
    CHECK(digitTexture != nullptr);
    const int32_t numberX = ui->GetKeyX(0, 12, 0) + ui->GetKeyWidth(0, 12, 0) * 2 / 3;
    const int32_t numberY = ui->GetKeyY(0, 12, 0) + ui->GetKeyHeight(0, 12, 0) * 2 / 3;
    const auto* frame = reinterpret_cast<const uint32_t*>(
        fixture.engine.GetRenderer().GetCurrentTexture()->GetPixels());
    for (int32_t y = 0; y < 8; ++y) {
        for (int32_t x = 0; x < 9; ++x) {
            const uint8_t source = digitTexture->GetPixels()[y * digitTexture->GetWidth() + 18 + x];
            if (digitTexture->HasTransparentColor() &&
                source == digitTexture->GetTransparentColor()) {
                continue;
            }
            const uint8_t* palette = digitTexture->GetPalette() + source * 2;
            const uint32_t expected = 0x7fff0000U |
                static_cast<uint16_t>(palette[0] | (palette[1] << 8));
            CHECK(frame[(numberY + y) * fixture.engine.GetWidth() + numberX + x] == expected);
        }
    }
    fixture.engine.GetInput().KeyDown(soft3d::Key::Left);
    fixture.engine.GetInput().KeyDown(soft3d::Key::Right);
    fixture.engine.GetInput().KeyUp(soft3d::Key::Left);
    fixture.engine.GetInput().KeyUp(soft3d::Key::Right);
    fixture.RunFrames(1);
    CHECK(ui->GetSelection() == 1);
    fixture.Click(soft3d::Key::Left);
    CHECK(ui->GetSelection() == 0);
    fixture.Click();
    CHECK(ui->GetMode() == 10);
    fixture.Click();
    CHECK(ui->GetMode() == 2 && player->GetHealth() == 100);
    CHECK(player->GetHealthPackCount() == 1 && player->GetItemUseCount() == 1);
    fixture.Click(soft3d::Key::SoftRight);
    fixture.Click(soft3d::Key::SoftRight);
    fixture.RunFrames(11);
    CHECK(!ui->IsMenuOpen());

    player->AddItem(17, false);
    player->AddItem(18, false);
    CHECK(fixture.engine.GetGameplayHooks().combineItems(-1, 0) == 0);
    ui->OpenMenu();
    fixture.RunFrames(11);
    fixture.Click();
    fixture.Click(soft3d::Key::Right);
    fixture.Click();
    fixture.Click(soft3d::Key::Down);
    fixture.Click();
    CHECK(ui->GetMode() == 14);
    auto& hooks = fixture.engine.GetGameplayHooks();
    auto combine = hooks.combineItems;
    int combineCalls = 0;
    hooks.combineItems = [&](int32_t first, int32_t second) {
        ++combineCalls;
        return combine(first, second);
    };
    fixture.Click();
    CHECK(combineCalls == 1);
    CHECK(ui->GetMode() == 14 && ui->GetErrorTimer() == 48);
    fixture.Click(soft3d::Key::Right);
    fixture.Click();
    CHECK(player->HasItem(19) && !player->HasItem(17) && !player->HasItem(18));
    CHECK(ui->GetMode() == 6 && ui->GetErrorTimer() == 0);

    auto* manager = fixture.scene->GetUnitManager();
    auto* pickable = dynamic_cast<game::Pickable*>(manager->FindUnit(2, 9999));
    CHECK(pickable != nullptr && pickable->GetItemId() == 1005);
    pickable->PickUp(player);
    CHECK(player->HasItem(1005));
    CHECK(fixture.engine.GetConfiguration().unlocks.documents[5] == 1);
    fixture.scene->GetUiController()->SynchronizeContent();
    CHECK(fixture.engine.GetContent().noteIds[0] == 1005);
    CHECK(fixture.engine.GetContent().statistics.filesFound == 1);

    fixture.scene->SetEventFlag(998);
    fixture.scene->SetEventFlag(999);
    fixture.scene->GetUiController()->FinishGame();
    fixture.engine.SaveGameState();
    CHECK(fixture.engine.GetConfiguration().unlocks.extraWeapon0 == 1);
    CHECK(fixture.engine.GetConfiguration().unlocks.extraWeapon1 == 1);
    CHECK(fixture.engine.GetConfiguration().unlocks.newGameOptions == 1);
    CHECK(std::filesystem::file_size(fixture.directory / "config.sdt") == 1252);

    manager->SetDoorState(10001, 1);
    CHECK(manager->GetDoorState(10001) == 1);
    const auto& bounds = manager->GetMapHeaderValues();
    CHECK(fixture.scene->GetUiController()->ProjectMapPosition(
        {bounds[3], 0, bounds[5]}, 2008).x == 219);
    CHECK(fixture.scene->GetUiController()->ProjectMapPosition(
        {bounds[3], 0, bounds[5]}, 2008).y == 112);
    CHECK(fixture.scene->GetUiController()->ProjectMapPosition(
        {bounds[0], 0, bounds[2]}, 2008).x == 134);
    CHECK(fixture.scene->GetUiController()->ProjectMapPosition(
        {bounds[0], 0, bounds[2]}, 2008).y == 168);
    const soft3d::Point offDiagonal = fixture.scene->GetUiController()->ProjectMapPosition(
        {bounds[3], 0, bounds[2]}, 2008);
    CHECK(offDiagonal.x == 219 && offDiagonal.y == 168);
    const soft3d::Point special = fixture.scene->GetUiController()->ProjectMapPosition(
        {bounds[3], bounds[4], bounds[5]}, 2023);
    CHECK(special.x == 360 && special.y == 265);
    CHECK(soft3d::FixedArcCosine(0) == 0x800);
    CHECK(soft3d::FixedArcCosine(soft3d::fixedOne) == 0xea);
    CHECK(soft3d::FixedArcCosine(-soft3d::fixedOne) == 0xf17);
}

void TestFilesSelectionRendering()
{
    GameFixture fixture;
    fixture.Start();
    auto* ui = fixture.scene->GetGameUi();
    ui->OpenMenu();
    fixture.RunFrames(11);
    fixture.Click(soft3d::Key::Down);
    fixture.Click(soft3d::Key::Down);
    fixture.Click();
    CHECK(ui->GetMode() == 4);

    auto& content = fixture.engine.GetContent();
    const int32_t linesPerPage = (fixture.engine.GetHeight() - 69) /
        fixture.engine.GetSecondaryFont()->GetTextHeight();
    CHECK(linesPerPage > 0 && linesPerPage < 100);
    for (int32_t index = 0; index <= linesPerPage; ++index) {
        content.noteIds[index] = 1001 + index;
    }
    fixture.RunFrames(1);
    const int32_t baseY = ui->GetKeyY(3, 11, 0);
    CHECK(ui->GetKey(3, 12, 0)->y == baseY - 2);
    fixture.Click(soft3d::Key::Down);
    fixture.RunFrames(1);
    CHECK(ui->GetKey(3, 12, 0)->y == baseY + 13);
    content.noteIds[0] = 0;
    fixture.Click(soft3d::Key::Down);
    fixture.RunFrames(1);
    CHECK(ui->GetKey(3, 12, 0)->y == baseY + 13);
    content.noteIds[0] = 1001;
    for (int32_t index = 1; index < linesPerPage; ++index) {
        fixture.Click(soft3d::Key::Down);
    }
    fixture.RunFrames(1);
    CHECK(ui->GetKey(3, 12, 0)->y == baseY + linesPerPage * 15 - 17);
    content.noteIds[0] = 0;
    fixture.Click();
    fixture.Click(soft3d::Key::SoftRight);
    CHECK(ui->GetMode() == 1);
}

void TestHideMaskTransitions()
{
    GameFixture fixture;
    fixture.Start();
    auto* ui = fixture.scene->GetGameUi();
    fixture.scene->SetHideMask(0, true);
    auto& hooks = fixture.engine.GetGameplayHooks();
    auto render = hooks.renderGameHideMask;
    int renders = 0;
    hooks.renderGameHideMask = [&] {
        ++renders;
        render();
    };
    ui->OpenMenu();
    fixture.RunFrames(1);
    CHECK(ui->GetMode() == 0 && renders == 1);
    fixture.RunFrames(10);
    CHECK(ui->GetMode() == 1);
    ui->CloseMenu();
    fixture.RunFrames(1);
    CHECK(ui->GetMode() == 11);
    CHECK(renders == 12);
}

void TestGameplayMenuInput()
{
    GameFixture fixture;
    fixture.Start();
    auto* ui = fixture.scene->GetGameUi();
    for (int frame = 0; frame < 50 && fixture.scene->GetTransitionStage() != 0; ++frame) {
        fixture.RunFrames(1);
    }
    CHECK(fixture.scene->GetTransitionStage() == 0);
    CHECK(fixture.scene->GetMapProgress() == -1);
    CHECK(!ui->IsMenuOpen());
    fixture.Click(soft3d::Key::SoftRight);
    CHECK(ui->IsMenuOpen() && fixture.scene->GetUnitManager()->IsPaused());
    const uint32_t slidingMenu = fixture.FrameHash();
    CHECK(slidingMenu == 0x0a0b94e5U);
    fixture.engine.GetRenderer().SetFog(0, 0x40000, 0x07e0);
    fixture.engine.GetRenderer().SetFogEnabled(true);
    fixture.RunFrames(11);
    CHECK(ui->GetMode() == 1);
    CHECK(!fixture.engine.IsPrepareEnabled());
    CHECK(!fixture.engine.GetRenderer().GetRaster().IsFogEnabled());
    CHECK(fixture.engine.GetRenderer().GetActiveShader() ==
          &fixture.engine.GetRenderer().GetRaster().GetBasicShader());
    const uint32_t menuBspFrame = fixture.scene->GetBsp()->GetFrameCounter();
    fixture.RunFrames(2);
    CHECK(fixture.scene->GetBsp()->GetFrameCounter() == menuBspFrame);
    const auto checkHealthOverlay = [&](int32_t health, int32_t element) {
        fixture.scene->GetPlayer()->SetHealth(health);
        fixture.RunFrames(1);
        const soft3d::SdtElement& status = ui->GetData().states[0].elements[element];
        CHECK(!ui->GetVisual(status.visualIndex)->hidden);
        CHECK(fixture.engine.GetContent().health == health);
    };
    checkHealthOverlay(100, 10);
    checkHealthOverlay(20, 9);
    checkHealthOverlay(10, 8);
    checkHealthOverlay(21, 10);
    fixture.scene->GetPlayer()->SetHealth(100);
    fixture.Click(soft3d::Key::SoftRight);
    CHECK(fixture.engine.IsPrepareEnabled());
    CHECK(fixture.engine.GetRenderer().GetRaster().IsFogEnabled());
    CHECK(fixture.engine.GetRenderer().GetActiveShader() ==
          &fixture.engine.GetRenderer().GetRaster().GetFogShader());
    fixture.RunFrames(11);
    CHECK(!ui->IsMenuOpen() && !fixture.scene->GetUnitManager()->IsPaused());
    fixture.engine.GetRenderer().SetFogEnabled(false);
    fixture.engine.GetRenderer().SelectShader(fixture.scene->GetGrayShader());
    ui->OpenMenu();
    fixture.RunFrames(11);
    ui->CloseMenu();
    CHECK(fixture.engine.GetRenderer().GetActiveShader() == fixture.scene->GetGrayShader());
    fixture.RunFrames(11);
    fixture.Click(soft3d::Key::Asterisk);
    CHECK(ui->IsMenuOpen() && ui->IsDirectMap() && ui->GetMode() == 3);
    fixture.Click(soft3d::Key::Accept);
    CHECK(ui->IsMenuOpen() && ui->IsDirectMap() && ui->GetMode() == 3);
    fixture.engine.GetRenderer().SelectShader(fixture.scene->GetFadeShader());
    fixture.engine.SetPrepareEnabled(false);
    fixture.Click(soft3d::Key::Asterisk);
    CHECK(!ui->IsMenuOpen() && !fixture.scene->GetUnitManager()->IsPaused());
    CHECK(!ui->IsDirectMap() && ui->GetSelection() == 0);
    CHECK(fixture.engine.IsPrepareEnabled());
    CHECK(fixture.engine.GetRenderer().GetActiveShader() == fixture.scene->GetGrayShader());
    CHECK(fixture.scene->GetUiController()->GetMapTexture() == nullptr);

    auto* scene = fixture.scene;
    scene->ShowQte(1, 1, 0);
    ui->OpenMenu();
    CHECK(!ui->IsMenuOpen());
    scene->AdvanceQteUi();
    ui->OpenMenu();
    CHECK(ui->IsMenuOpen() && ui->GetMode() == 0);
    ui->CloseMenu();
    CHECK(ui->IsMenuOpen() && ui->GetMode() == 0);
    fixture.RunFrames(11);
    CHECK(ui->GetMode() == 1);
    scene->ShowQte(1, 1, 0);
    ui->CloseMenu();
    CHECK(ui->IsMenuOpen() && ui->GetMode() == 1);
    scene->AdvanceQteUi();
    ui->CloseMenu();
    CHECK(ui->GetMode() == 11);
    ui->OpenMenu();
    CHECK(ui->GetMode() == 11);
    fixture.RunFrames(11);
    CHECK(!ui->IsMenuOpen());

    scene->FailQte();
    fixture.Click(soft3d::Key::SoftRight);
    CHECK(!ui->IsMenuOpen());
    scene->ClearQteFailure();

    scene->LoadNextLevel(2009, 2009);
    CHECK(scene->IsNextLevelPending());
    ui->OpenMenu();
    CHECK(!ui->IsMenuOpen());
    fixture.RunFrames(1);
    CHECK(!scene->IsNextLevelPending() && scene->GetMapProgress() >= 0);
    ui->OpenMenu();
    CHECK(!ui->IsMenuOpen());
    for (int frame = 0; frame < 300 &&
         (scene->GetMapProgress() != -1 || scene->GetTransitionStage() != 0); ++frame) {
        fixture.RunFrames(1);
    }
    CHECK(scene->GetMapProgress() == -1 && scene->GetTransitionStage() == 0);

    ui->OpenMenu();
    fixture.RunFrames(11);
    CHECK(ui->IsMenuOpen() && ui->GetMode() == 1);
    CHECK(scene->LoadDay(1) == soft3d::S3D_OK);
    CHECK(scene->IsDayIntroPending() && scene->IsDayTitleVisible());
    ui->CloseMenu();
    CHECK(ui->IsMenuOpen() && ui->GetMode() == 1);
    ui->OpenMenu();
    CHECK(ui->GetMode() == 1);
    for (int frame = 0; frame < 300 &&
         (scene->IsDayIntroPending() || scene->IsDayTitleVisible() ||
          scene->GetMapProgress() != -1 || scene->GetTransitionStage() != 0); ++frame) {
        fixture.RunFrames(1);
    }
    CHECK(!scene->IsDayIntroPending() && !scene->IsDayTitleVisible());
    CHECK(scene->GetMapProgress() == -1 && scene->GetTransitionStage() == 0);
    ui->CloseMenu();
    fixture.RunFrames(11);
    CHECK(!ui->IsMenuOpen());

    scene->GetPlayer()->Damage(1000);
    CHECK(scene->GetPlayer()->IsDead());
    scene->GetPlayer()->AddItem(2, true);
    fixture.RunFrames(1);
    CHECK(!ui->IsMenuOpen());
    fixture.Click(soft3d::Key::SoftRight);
    CHECK(!ui->IsMenuOpen());
}

void TestPickupExamineSuppressesWorldPreparation()
{
    GameFixture fixture;
    fixture.Start();
    for (int frame = 0; frame < 50 && fixture.scene->GetTransitionStage() != 0; ++frame) {
        fixture.RunFrames(1);
    }
    CHECK(fixture.scene->GetTransitionStage() == 0);
    auto* player = fixture.scene->GetPlayer();
    auto* ui = fixture.scene->GetGameUi();
    player->AddItem(2, true);
    fixture.RunFrames(1);
    CHECK(ui->IsMenuOpen());
    CHECK(ui->GetMode() == 6);
    CHECK(!fixture.engine.IsPrepareEnabled());
    CHECK(player->GetSelectedItemSlot() >= 0);
    const uint32_t preparedFrame = fixture.scene->GetBsp()->GetFrameCounter();
    fixture.RunFrames(2);
    CHECK(fixture.scene->GetBsp()->GetFrameCounter() == preparedFrame);
    CHECK(fixture.scene->GetUiController()->GetItemObject(2) != nullptr);
    fixture.Click(soft3d::Key::SoftRight);
    CHECK(!ui->IsMenuOpen() && ui->GetMode() == -1);
    CHECK(player->GetSelectedItemSlot() == -1);
    CHECK(fixture.engine.IsPrepareEnabled());
    CHECK(!fixture.scene->GetUnitManager()->IsPaused());
    fixture.RunFrames(1);
    CHECK(fixture.scene->GetBsp()->GetFrameCounter() > preparedFrame);

    player->AddItem(1, true);
    fixture.RunFrames(1);
    CHECK(ui->GetMode() == 6 && player->GetSelectedItemSlot() == 0);
    fixture.Click(soft3d::Key::SoftRight);
    CHECK(!ui->IsMenuOpen() && player->GetSelectedItemSlot() == -1);
    ui->OpenMenu();
    fixture.RunFrames(11);
    fixture.Click();
    fixture.RunFrames(1);
    CHECK(ui->GetMode() == 2 && fixture.engine.GetContent().inventory[0] == 1);
    CHECK(fixture.engine.GetContent().healthPackCount == 1);
    const soft3d::Texture* digits = ui->GetGameplayTexture(soft3d::UiDigits)->GetTexture();
    CHECK(digits != nullptr);
    const int32_t numberX = ui->GetKeyX(0, 12, 0) + ui->GetKeyWidth(0, 12, 0) * 2 / 3;
    const int32_t numberY = ui->GetKeyY(0, 12, 0) + ui->GetKeyHeight(0, 12, 0) * 2 / 3;
    const auto* frame = reinterpret_cast<const uint32_t*>(
        fixture.engine.GetRenderer().GetCurrentTexture()->GetPixels());
    for (int32_t y = 0; y < 8; ++y) {
        for (int32_t x = 0; x < 9; ++x) {
            const uint8_t source = digits->GetPixels()[y * digits->GetWidth() + 9 + x];
            if (digits->HasTransparentColor() && source == digits->GetTransparentColor()) continue;
            const uint8_t* palette = digits->GetPalette() + source * 2;
            const uint32_t expected = 0x7fff0000U |
                static_cast<uint16_t>(palette[0] | (palette[1] << 8));
            CHECK(frame[(numberY + y) * fixture.engine.GetWidth() + numberX + x] == expected);
        }
    }
}

void TestAboutModelLeftTransition()
{
    GameFixture fixture;
    fixture.Start();
    fixture.engine.GetConfiguration().unlocks.models[1] = 1;
    fixture.engine.ShowMainMenu(2);
    fixture.Click();
    fixture.Click();
    auto* about = fixture.engine.GetAboutDialog();
    CHECK(about->GetPage() == 1 && about->GetModelIndex() == 1);
    fixture.Click(soft3d::Key::Left);
    fixture.RunFrames(7);
    soft3d::Object* object = fixture.scene->GetUiController()->GetItemObject(1);
    CHECK(object != nullptr);
    CHECK(object->GetModelMatrix().values[12] > 0);
    fixture.RunFrames(2);
    CHECK(about->GetModelIndex() == 1);
    CHECK(object->GetModelMatrix().values[12] < 0);
}

void TestAboutLongDocument()
{
    GameFixture fixture;
    fixture.Start();
    fixture.engine.GetConfiguration().unlocks.documents[1] = 1;
    fixture.engine.GetConfiguration().unlocks.photos[1] = 1;
    soft3d::VisString* body = fixture.engine.GetSecondaryFont()->GetString(
        fixture.engine.GetContent().documents[1].bodyString);
    CHECK(body != nullptr);
    const std::u16string suffix(1024, u'A');
    body->Append(suffix.c_str());
    const int32_t linesPerPage = (fixture.engine.GetHeight() - 75) /
        fixture.engine.GetSecondaryFont()->GetTextHeight() + 1;
    const uint32_t lines = fixture.engine.GetSecondaryFont()->CountTextLines(
        body, 0, fixture.engine.GetWidth() - 30);
    CHECK(lines > static_cast<uint32_t>(linesPerPage));

    fixture.engine.ShowMainMenu(2);
    fixture.Click();
    auto* about = fixture.engine.GetAboutDialog();
    CHECK(about->IsActive() && about->GetPage() == 0);
    fixture.Click();
    CHECK(about->GetPage() == 1);
    fixture.Click(soft3d::Key::Number9);
    fixture.Click(soft3d::Key::Right);
    CHECK(about->GetPage() == 2);
    fixture.Click();
    CHECK(about->GetPage() == 3 && !about->IsPhotoMode() && about->GetTextIndex() == 1);
    fixture.engine.GetInput().KeyDown(soft3d::Key::Down);
    fixture.RunFrames(1);
    fixture.engine.GetInput().KeyUp(soft3d::Key::Down);
    CHECK(about->GetTextScroll() == 0);
    fixture.Click(soft3d::Key::Right);
    CHECK(about->IsPhotoMode());
    fixture.Click(soft3d::Key::Left);
    CHECK(!about->IsPhotoMode() && about->GetTextIndex() == 1);
    fixture.engine.GetInput().KeyDown(soft3d::Key::Down);
    fixture.RunFrames(1);
    fixture.engine.GetInput().KeyUp(soft3d::Key::Down);
    CHECK(about->GetTextScroll() == 1);
    fixture.Click(soft3d::Key::Right);
    CHECK(about->IsPhotoMode());
    CHECK(about->GetTextScroll() == 1);
    fixture.Click(soft3d::Key::Left);
    CHECK(!about->IsPhotoMode() && about->GetTextIndex() == 1);
    CHECK(about->GetTextScroll() == 0);
    fixture.engine.GetInput().KeyDown(soft3d::Key::Down);
    fixture.RunFrames(static_cast<int32_t>(lines) + 1);
    fixture.engine.GetInput().KeyUp(soft3d::Key::Down);
    CHECK(about->GetTextScroll() == static_cast<int32_t>(lines) - linesPerPage);
    fixture.engine.GetInput().KeyDown(soft3d::Key::Up);
    fixture.RunFrames(1);
    fixture.engine.GetInput().KeyUp(soft3d::Key::Up);
    CHECK(about->GetTextScroll() == static_cast<int32_t>(lines) - linesPerPage - 1);
}

void TestPhotoLifecycle()
{
    GameFixture fixture;
    fixture.Start();
    auto* ui = fixture.scene->GetGameUi();
    ui->OpenMenu();
    fixture.RunFrames(11);
    const auto next = static_cast<soft3d::Key>(fixture.engine.GetControlMap().GetPrimaryBinding(2));
    fixture.Click(next);
    fixture.Click(next);
    fixture.Click();
    CHECK(ui->GetMode() == 4);
    fixture.engine.GetContent().noteIds[0] = 2001;
    fixture.engine.GetContent().noteIds[1] = 2002;
    fixture.RunFrames(1);
    fixture.Click();
    fixture.RunFrames(1);
    CHECK(ui->GetPhotoTexture() != nullptr);
    fixture.Click(soft3d::Key::Right);
    CHECK(ui->GetPhotoTexture() == nullptr);
    fixture.RunFrames(1);
    CHECK(ui->GetPhotoTexture() != nullptr);
    fixture.Click(soft3d::Key::SoftRight);
    CHECK(ui->GetPhotoTexture() == nullptr);
    fixture.Click();
    fixture.RunFrames(1);
    CHECK(ui->GetPhotoTexture() != nullptr);
    ui->CloseMenu();
    CHECK(ui->GetPhotoTexture() != nullptr);
    fixture.RunFrames(11);
    CHECK(!ui->IsMenuOpen());
    CHECK(ui->GetPhotoTexture() == nullptr);
}

void TestMapDirection()
{
    GameFixture fixture;
    fixture.Start();
    game::Player* player = fixture.scene->GetPlayer();
    auto* ui = fixture.scene->GetGameUi();
    player->SetForward({0, 0, soft3d::fixedOne});
    ui->OpenMap();
    fixture.RunFrames(1);
    CHECK(fixture.scene->GetUiController()->GetMapDirection() == 0);
    ui->CloseMenu();
    fixture.RunFrames(11);

    fixture.scene->GetLicense()->SetCheckPolicy(game::LicenseCheckPolicy::OfflineAuthorized);
    CHECK(fixture.scene->LoadDay(5) == soft3d::S3D_OK);
    fixture.RunFrames(57);
    fixture.engine.GetScriptEngine().Unload();
    fixture.engine.GetScriptEngine().SetState(soft3d::ScriptState::Initialized);
    CHECK(fixture.scene->LoadMap(1061) == 0);
    for (int count = 0; count < 60 && !fixture.scene->IsMapLoaded(); ++count) {
        fixture.RunFrames(1);
    }
    CHECK(fixture.scene->IsMapLoaded());
    for (int count = 0; count < 5 && fixture.scene->GetMapProgress() != -1; ++count) {
        fixture.RunFrames(1);
    }
    player->SetForward({0, 0, soft3d::fixedOne});
    ui->OpenMap();
    fixture.RunFrames(1);
    CHECK(fixture.scene->GetUiController()->GetMapDirection() == 2);
    CHECK(fixture.scene->GetUiController()->GetMapTexture() != nullptr);
    CHECK(ui->IsMenuOpen() && ui->IsDirectMap() && ui->GetMode() == 3);
    for (int count = 0; count < 60 && fixture.scene->GetTransitionStage() != 0; ++count) {
        fixture.RunFrames(1);
    }
    CHECK(fixture.scene->GetTransitionStage() == 0);
    CHECK(fixture.scene->GetMapProgress() == -1);
    fixture.Click(soft3d::Key::Number9);
    CHECK(!ui->IsMenuOpen());
    CHECK(fixture.scene->GetUiController()->GetMapTexture() == nullptr);
}

void TestCompletionFlow()
{
    GameFixture fixture;
    fixture.Start();
    game::Player* player = fixture.scene->GetPlayer();
    player->AddItem(1001, false);
    player->AddItem(1002, false);
    fixture.scene->SetEventFlag(51);
    fixture.scene->SetEventFlag(998);
    fixture.scene->SetEventFlag(999);

    fixture.Execute(60);
    CHECK(fixture.scene->GetGameUi()->GetMode() == 12);
    fixture.RunFrames(1);
    CHECK(fixture.engine.GetConfiguration().unlocks.extraWeapon0 == 1);
    CHECK(fixture.engine.GetConfiguration().unlocks.extraWeapon1 == 1);
    CHECK(fixture.engine.GetConfiguration().unlocks.newGameOptions == 1);
    CHECK(std::filesystem::is_regular_file(fixture.directory / "config.sdt"));
    CHECK(fixture.engine.GetContent().statistics.filesFound == 2);
    CHECK(fixture.engine.GetContent().statistics.secretsFound == 1);
    CHECK(fixture.scene->GetGameUi()->GetMode() == -1);
    CHECK(!fixture.scene->GetGameUi()->IsMenuOpen());
    CHECK(!fixture.engine.GetMainMenu()->IsActive());
    auto* help = dynamic_cast<soft3d::HelpDlg*>(
        fixture.engine.GetUiManager()->GetDialogRuntime(3));
    CHECK(help != nullptr && help->IsActive());

    soft3d::FadeShader* fade = fixture.scene->GetFadeShader();
    help->SetTime(953);
    fixture.RunFrames(1);
    CHECK(!fade->IsActive());
    help->SetTime(954);
    fixture.RunFrames(1);
    CHECK(fade->IsActive());
    CHECK(fixture.engine.GetRenderer().GetActiveShader() == fade);
    help->SetTime(955);

    for (int count = 0; count < 17 && !fade->IsCompleted(); ++count) fixture.RunFrames(1);
    CHECK(fade->IsCompleted() && fade->IsActive());
    CHECK(fixture.engine.GetMainMenu() != nullptr && !fixture.engine.GetMainMenu()->IsActive());
    fixture.Click(soft3d::Key::SoftRight);
    const soft3d::SdtElement& rank = help->GetData().states[2].elements[3];
    const soft3d::SdtVisual* visual = help->GetVisual(rank.visualIndex);
    CHECK(visual != nullptr && !visual->hidden);
    CHECK(fixture.engine.GetRenderer().GetActiveShader() != fade);
    fixture.Click(soft3d::Key::SoftRight);
    CHECK(fixture.engine.GetMainMenu()->GetMode() == soft3d::MainUIDlg::MainMenu);
    CHECK(fixture.engine.GetMainMenu()->GetSelection() == 6);
    CHECK(fixture.engine.GetMainMenu()->IsActive() && !help->IsActive());
}

void TestHudNativeGates()
{
    {
        GameFixture fixture;
        fixture.engine.StartNewGame();
        CHECK(fixture.scene->LoadDay(2) == soft3d::S3D_OK);
        CHECK(fixture.scene->IsDayTitleVisible());
        CHECK(fixture.scene->GetTransitionStage() == 0);
        fixture.scene->GetGameUi()->SetSubtitle(true, 24);
        fixture.engine.GetRenderer().Clear(0);
        const uint32_t before = reinterpret_cast<const uint32_t*>(
            fixture.engine.GetRenderer().GetCurrentTexture()->GetPixels())[0];
        fixture.scene->GetUiController()->RenderHud();
        const uint32_t after = reinterpret_cast<const uint32_t*>(
            fixture.engine.GetRenderer().GetCurrentTexture()->GetPixels())[0];
        CHECK(after == before);
    }
    {
        GameFixture fixture;
        fixture.Start();
        game::SceneTestAccess::SetTransition(*fixture.scene, 0, 0);
        auto* player = fixture.scene->GetPlayer();
        player->AddItem(2, true);
        CHECK(player->GetSelectedItemSlot() >= 0);
        player->RemoveItem(2);
        CHECK(player->GetSelectedItemSlot() >= 0);
        CHECK(player->GetInventoryItem(static_cast<std::size_t>(player->GetSelectedItemSlot())) == 0);
        fixture.scene->GetUiController()->RenderHud();
        CHECK(fixture.scene->GetGameUi()->GetMode() == 6);
        CHECK(fixture.scene->GetGameUi()->IsMenuOpen());
    }
}

void TestGunHudNativeMapAndTransitionGates()
{
    GameFixture fixture;
    PrepareGunFixture(fixture);
    auto* scene = fixture.scene;
    auto* ui = scene->GetGameUi();
    auto* player = scene->GetPlayer();

    for (int32_t progress : {-2, -1, 0, 50, 100, 101, 102, 103}) {
        game::SceneTestAccess::SetMapProgress(*scene, progress);
        game::SceneTestAccess::SetTransition(*scene, 0, 0);
        const PixelDifference diff = RenderGunTwin(fixture);
        CHECK((diff.total > 0) == (progress == -1));
        CHECK(diff.outsideGun == 0);
    }

    game::SceneTestAccess::SetMapProgress(*scene, -1);
    for (int32_t timer : {0, 1, 8, 24, 36}) {
        game::SceneTestAccess::SetTransition(*scene, 0, timer);
        const PixelDifference diff = RenderGunTwin(fixture);
        CHECK((diff.total > 0) == (timer == 0));
        CHECK(diff.outsideGun == 0);
    }

    game::SceneTestAccess::SetTransition(*scene, 3, 0);
    CHECK(RenderGunTwin(fixture).total > 0);
    game::SceneTestAccess::SetTransition(*scene, 0, 1);
    CHECK(RenderGunTwin(fixture).total == 0);

    game::SceneTestAccess::SetTransition(*scene, 0, 0);
    game::SceneTestAccess::SetSpecialDoorIndex(*scene, 3);
    CHECK(RenderGunTwin(fixture).total > 0);
    game::SceneTestAccess::SetSpecialDoorIndex(*scene, -1);
    ui->SetSubtitle(true, 24);
    CHECK(RenderGunTwin(fixture).total == 0);
    ui->SetSubtitle(false, -1);

    player->SetWeapon(0);
    CHECK(RenderGunTwin(fixture).total == 0);
    player->SetWeapon(3);
    game::SceneTestAccess::SetDay(*scene, 7);
    CHECK(RenderGunTwin(fixture).total == 0);
    game::SceneTestAccess::SetDay(*scene, 5);
    CHECK(RenderGunTwin(fixture, -1).total > 0);
}

void TestGunHudLevelsAndNativeArithmetic()
{
    GameFixture fixture;
    PrepareGunFixture(fixture);
    auto* scene = fixture.scene;
    auto* player = scene->GetPlayer();
    auto* ui = scene->GetGameUi();

    CHECK(GunTexture(fixture, soft3d::UiGunFill)->GetWidth() == 80);
    CHECK(GunTexture(fixture, soft3d::UiGunFill)->GetHeight() == 19);
    CHECK(GunTexture(fixture, soft3d::UiGunBackground0)->GetWidth() == 80);
    CHECK(GunTexture(fixture, soft3d::UiGunBackground0)->GetHeight() == 19);
    CHECK(GunTexture(fixture, soft3d::UiGunBackground1)->GetWidth() == 80);
    CHECK(GunTexture(fixture, soft3d::UiGunBackground1)->GetHeight() == 19);
    CHECK(GunTexture(fixture, soft3d::UiGunLevel)->GetWidth() == 42);
    CHECK(GunTexture(fixture, soft3d::UiGunLevel)->GetHeight() == 14);

    for (const auto& test : {std::pair<int32_t, int32_t>{0, 25}, {1, 75}, {2, 100}}) {
        player->Reset(scene->GetUnitManager()->GetData());
        player->PrepareWeapon(scene->GetUnitManager()->GetData(), 3);
        player->SetWeapon(3);
        player->AddGunExperience(test.second);
        CHECK(player->GetGunLevel() == test.first);
        ui->ResetLevelState();
        scene->SetGameOverStage(0);
        ui->SetGunHudEnabled(1);
        fixture.engine.GetRenderer().Clear(0);
        ui->Render(0);
        const PixelBuffer actual = CurrentPixels(fixture);
        const PixelBuffer expected = ExpectedGunFrame(fixture, test.first, test.second);
        CHECK(Difference(actual, expected).total == 0);
    }

    player->Reset(scene->GetUnitManager()->GetData());
    player->PrepareWeapon(scene->GetUnitManager()->GetData(), 3);
    player->SetWeapon(3);
    const std::size_t gunLevelOffset = VerifyGunLevelOffset(player);
    for (int32_t level : {-1, 3}) {
        LoadPatchedGunLevel(player, gunLevelOffset, level);
        ui->ResetLevelState();
        scene->SetGameOverStage(0);
        ui->SetGunHudEnabled(1);
        fixture.engine.GetRenderer().Clear(0);
        ui->Render(0);
        const PixelBuffer actual = CurrentPixels(fixture);
        const PixelBuffer expected = ExpectedGunFrame(fixture, level, 100);
        CHECK(Difference(actual, expected).total == 0);
    }

    // Shipped H=19 and W=42 do not dynamically distinguish the bg0-height and (i*W)/3 formulas.
}

void TestHudNonMenuDispatchNativeFlow()
{
    GameFixture fixture;
    PrepareGunFixture(fixture);
    auto* scene = fixture.scene;
    auto* ui = scene->GetGameUi();
    auto* player = scene->GetPlayer();

    for (int32_t death : {0, 1, 2}) {
        ResetHudCase(fixture);
        player->SetHealth(10);
        ui->SetInteractionPrompt(3);
        ui->SetElementCurrentTime(7, 0, 0);
        scene->ShowQte(1, 5, 0);
        game::SceneTestAccess::SetQteFailure(*scene, 1);
        ui->ShowTimedMessage(23, 7);
        player->AddItem(1001, true);
        player->AddItem(2, true);
        fixture.engine.GetAudioManager().StopAllSounds();
        fixture.engine.GetAudioManager().ClearSoundInstances();
        ui->SetSubtitle(true, 24);
        scene->SetGameOverStage(death);
        game::SceneTestAccess::SetTransition(*scene, 1, 1);
        game::SceneTestAccess::SetMapProgress(*scene, 0);
        fixture.engine.GetInput().KeyDown(soft3d::Key::SoftRight);
        fixture.engine.GetInput().KeyUp(soft3d::Key::SoftRight);

        fixture.engine.GetRenderer().Clear(0);
        fixture.engine.GetGameplayHooks().renderGameSubtitle();
        const PixelBuffer expected = CurrentPixels(fixture);
        fixture.engine.GetRenderer().Clear(0);
        ui->Render(0);
        CHECK(Difference(CurrentPixels(fixture), expected).total == 0);
        CHECK(ui->GetInteractionPromptFrame() == 0);
        CHECK(ui->GetElementCurrentTime(7, 0) == 0);
        CHECK(scene->GetQteUiTime() == 5 && scene->GetQteUiFailure() == 1);
        CHECK(ui->GetDialogTimer() == 7);
        CHECK(ui->GetMode() == -1 && !ui->IsMenuOpen());
        CHECK(!UiSoundActive(fixture));
    }

    {
        ResetHudCase(fixture);
        ui->SetInteractionPrompt(3);
        game::SceneTestAccess::SetTransition(*scene, 1, 1);
        fixture.engine.GetRenderer().Clear(0x1234);
        const PixelBuffer before = CurrentPixels(fixture);
        ui->Render(0);
        CHECK(Difference(CurrentPixels(fixture), before).total == 0);
        CHECK(ui->GetInteractionPromptFrame() == 0);
    }

    {
        ResetHudCase(fixture);
        ui->SetInteractionPrompt(3);
        ui->SetSubtitle(true, 24);
        game::SceneTestAccess::SetTransition(*scene, 1, 1);
        game::SceneTestAccess::SetMapProgress(*scene, 0);
        fixture.RunFrames(1);
        CHECK(ui->GetInteractionPromptFrame() == 0);
        const PixelBuffer frame = CurrentPixels(fixture);
        CHECK((frame[0] & 0xffffU) == 0);
        CHECK((frame[(fixture.engine.GetHeight() - 1) * 320] & 0xffffU) == 0);
    }

    for (int32_t death : {1, 3, -1}) {
        ResetHudCase(fixture);
        ui->SetInteractionPrompt(3);
        ui->SetSubtitle(true, 24);
        player->AddItem(2, true);
        fixture.engine.GetAudioManager().StopAllSounds();
        fixture.engine.GetAudioManager().ClearSoundInstances();
        scene->SetGameOverStage(death);
        fixture.engine.GetInput().KeyDown(soft3d::Key::SoftRight);
        fixture.engine.GetInput().KeyUp(soft3d::Key::SoftRight);
        fixture.engine.GetRenderer().Clear(0x1234);
        const PixelBuffer before = CurrentPixels(fixture);
        ui->Render(0);
        CHECK(Difference(CurrentPixels(fixture), before).total == 0);
        CHECK(ui->GetInteractionPromptFrame() == 0);
        CHECK(ui->GetMode() == -1 && !ui->IsMenuOpen());
        CHECK(!UiSoundActive(fixture));
    }

    {
        ResetHudCase(fixture);
        ui->SetInteractionPrompt(3);
        ui->SetSubtitle(true, 24);
        player->AddItem(2, true);
        fixture.engine.GetAudioManager().StopAllSounds();
        fixture.engine.GetAudioManager().ClearSoundInstances();
        scene->SetGameOverStage(2);
        fixture.engine.GetInput().KeyDown(soft3d::Key::SoftRight);
        fixture.engine.GetInput().KeyUp(soft3d::Key::SoftRight);
        fixture.engine.GetRenderer().Clear(0);
        ui->RenderElementAtTime(7, 1, 0);
        ui->RenderElementAtTime(7, 2, 0);
        const PixelBuffer expected = CurrentPixels(fixture);
        fixture.engine.GetRenderer().Clear(0);
        ui->Render(0);
        CHECK(Difference(CurrentPixels(fixture), expected).total == 0);
        CHECK(ui->GetInteractionPromptFrame() == 0);
        CHECK(ui->GetMode() == -1 && !ui->IsMenuOpen());
        CHECK(!UiSoundActive(fixture));
    }

    {
        ResetHudCase(fixture);
        game::SceneTestAccess::SetQteTime(*scene, -1);
        fixture.engine.GetInput().KeyDown(soft3d::Key::SoftRight);
        fixture.engine.GetInput().KeyUp(soft3d::Key::SoftRight);
        ui->Render(0);
        CHECK(!ui->IsMenuOpen() && !UiSoundActive(fixture));
        fixture.engine.GetInput().ClearKey();
        ui->OpenMenu();
        CHECK(ui->IsMenuOpen() && ui->GetMode() == 0);
    }

    for (soft3d::Key key : {soft3d::Key::SoftRight, soft3d::Key::Asterisk}) {
        ResetHudCase(fixture);
        game::SceneTestAccess::SetMapProgress(*scene, 0);
        fixture.engine.GetInput().KeyDown(key);
        fixture.engine.GetInput().KeyUp(key);
        ui->Render(0);
        CHECK(!ui->IsMenuOpen());
        CHECK(UiSoundActive(fixture));
        if (key == soft3d::Key::Asterisk) {
            CHECK(ui->GetMode() == 3 && ui->IsDirectMap());
        } else {
            CHECK(ui->GetMode() == -1);
        }
    }

    for (int32_t blocked : {0, 1}) {
        for (soft3d::Key key : {soft3d::Key::SoftRight, soft3d::Key::Asterisk}) {
            ResetHudCase(fixture);
            game::SceneTestAccess::SetMapProgress(*scene, 0);
            if (blocked == 0) game::SceneTestAccess::SetTransition(*scene, 1, 1);
            else scene->SetGameOverStage(1);
            fixture.engine.GetInput().KeyDown(key);
            fixture.engine.GetInput().KeyUp(key);
            ui->Render(0);
            CHECK(!ui->IsMenuOpen() && !UiSoundActive(fixture));
            CHECK(ui->GetMode() == -1 && !ui->IsDirectMap());
        }
    }

    {
        ResetHudCase(fixture);
        player->AddItem(1001, true);
        player->AddItem(2, true);
        CHECK(player->GetSelectedNoteSlot() >= 0 && player->GetSelectedItemSlot() >= 0);
        ui->Render(0);
        CHECK(ui->GetMode() == 6 && ui->IsMenuOpen());
    }

    for (int32_t note : {0, 1}) {
        ResetHudCase(fixture);
        ui->SetSubtitle(true, 24);
        if (note != 0) player->AddItem(1001, true);
        else player->AddItem(2, true);
        fixture.engine.GetRenderer().Clear(0x1234);
        const PixelBuffer before = CurrentPixels(fixture);
        ui->Render(0);
        CHECK(Difference(CurrentPixels(fixture), before).total == 0);
        CHECK(ui->IsMenuOpen());
        CHECK(ui->GetMode() == (note != 0 ? 4 : 6));
    }

    {
        ResetHudCase(fixture);
        game::SceneTestAccess::SetMapProgress(*scene, 0);
        ui->SetSubtitle(true, 24);
        player->AddItem(1001, true);
        fixture.engine.GetRenderer().Clear(0);
        fixture.engine.GetGameplayHooks().renderGameSubtitle();
        const PixelBuffer expected = CurrentPixels(fixture);
        fixture.engine.GetRenderer().Clear(0);
        ui->Render(0);
        CHECK(Difference(CurrentPixels(fixture), expected).total == 0);
        CHECK(ui->GetMode() == 4 && !ui->IsMenuOpen());
    }
}

void TestInteractionPromptPreincrement()
{
    GameFixture fixture;
    PrepareGunFixture(fixture);
    auto* scene = fixture.scene;
    auto* ui = scene->GetGameUi();

    ResetHudCase(fixture);
    ui->SetInteractionPrompt(3);
    for (int32_t expected = 1; expected <= 3; ++expected) {
        fixture.engine.GetRenderer().Clear(0);
        ui->Render(0);
        CHECK(ui->GetInteractionPromptFrame() == expected);
    }

    fixture.engine.GetRenderer().Clear(0);
    ui->Render(0);
    CHECK(ui->GetInteractionPromptFrame() == 4);
    const PixelBuffer actual = CurrentPixels(fixture);
    auto* resource = ui->GetGameplayTexture(3);
    CHECK(resource != nullptr && resource->GetTexture() != nullptr);
    const soft3d::Texture* texture = resource->GetTexture();
    const int32_t width = static_cast<int32_t>(texture->GetWidth()) / 4;
    fixture.engine.GetRenderer().Clear(0);
    fixture.engine.GetScreenBlitter().BlitUnscaled(texture,
        fixture.engine.GetWidth() - width - 1, 1,
        {width, 0, width * 2, static_cast<int32_t>(texture->GetHeight())});
    CHECK(Difference(actual, CurrentPixels(fixture)).total == 0);

    game::SceneTestAccess::SetTransition(*scene, 1, 1);
    fixture.engine.GetRenderer().Clear(0x1234);
    PixelBuffer before = CurrentPixels(fixture);
    ui->Render(0);
    CHECK(Difference(CurrentPixels(fixture), before).total == 0);
    CHECK(ui->GetInteractionPromptFrame() == 4);

    scene->SetGameOverStage(1);
    game::SceneTestAccess::SetTransition(*scene, 0, 0);
    ui->Render(0);
    CHECK(ui->GetInteractionPromptFrame() == 4);

    scene->SetGameOverStage(0);
    ui->OpenMenu();
    CHECK(ui->IsMenuOpen());
    ui->Render(0);
    CHECK(ui->GetInteractionPromptFrame() == 4);

    ResetHudCase(fixture);
    CHECK(ui->GetInteractionPrompt() == -1 && ui->GetInteractionPromptFrame() == 0);
    ui->Render(0);
    CHECK(ui->GetInteractionPromptFrame() == 0);
}

void TestMenuCloseSubtitleTail()
{
    GameFixture fixture;
    PrepareGunFixture(fixture);
    auto* scene = fixture.scene;
    auto* ui = scene->GetGameUi();
    auto& hooks = fixture.engine.GetGameplayHooks();

    ResetHudCase(fixture);
    ui->OpenMenu();
    CHECK(ui->IsMenuOpen() && ui->GetMode() == 0);
    for (int count = 0; count < 11 && ui->GetMode() == 0; ++count) ui->Render(0);
    CHECK(ui->GetMode() == 1);
    ui->CloseMenu();
    CHECK(ui->GetMode() == 11 && ui->IsMenuOpen());
    ui->SetSubtitle(true, 24);

    const auto originalHud = hooks.renderGameHud;
    const auto originalSubtitle = hooks.renderGameSubtitle;
    int hudCalls = 0;
    int subtitleCalls = 0;
    int subtitlePixels = 0;
    hooks.renderGameHud = [&] {
        ++hudCalls;
        originalHud();
    };
    hooks.renderGameSubtitle = [&] {
        ++subtitleCalls;
        const PixelBuffer before = CurrentPixels(fixture);
        originalSubtitle();
        const PixelBuffer after = CurrentPixels(fixture);
        subtitlePixels = Difference(before, after).total;
        CHECK(subtitlePixels > 0);
        for (std::size_t index = 0; index < before.size(); ++index) {
            if (before[index] == after[index]) continue;
            const int y = static_cast<int>(index / 320);
            CHECK(y < 32 || y >= fixture.engine.GetHeight() - 32);
        }
    };
    bool completed = false;
    for (int count = 0; count < 20 && !completed; ++count) {
        fixture.engine.GetRenderer().Clear(0x1234);
        ui->Render(0);
        completed = !ui->IsMenuOpen();
        if (!completed) CHECK(subtitleCalls == 0);
    }
    CHECK(completed && ui->GetMode() == -1);
    CHECK(hudCalls == 0 && subtitleCalls == 1 && subtitlePixels > 0);

    ResetHudCase(fixture);
    ui->OpenMap();
    CHECK(ui->IsMenuOpen() && ui->GetMode() == 3 && ui->IsDirectMap());
    ui->SetSubtitle(true, 24);
    hudCalls = 0;
    subtitleCalls = 0;
    subtitlePixels = 0;
    fixture.engine.GetInput().KeyDown(soft3d::Key::SoftRight);
    fixture.engine.GetInput().KeyUp(soft3d::Key::SoftRight);
    ui->Render(0);
    CHECK(!ui->IsMenuOpen() && ui->GetMode() == -1 && !ui->IsDirectMap());
    CHECK(hudCalls == 0 && subtitleCalls == 1 && subtitlePixels > 0);
    hooks.renderGameHud = originalHud;
    hooks.renderGameSubtitle = originalSubtitle;
}

int32_t NativeWaitBlend(int32_t timer, int32_t delay)
{
    if (timer < 1 || delay - 1 < timer) return 3;
    if (timer < 2 || delay - 2 < timer) return 4;
    if (timer < 3 || delay - 3 < timer) return 5;
    return 0;
}

void TestQteFailureNativeSequence()
{
    GameFixture fixture;
    PrepareGunFixture(fixture);
    auto* scene = fixture.scene;
    auto* ui = scene->GetGameUi();

    ResetHudCase(fixture);
    const auto renderExpected = [&](int32_t index) {
        fixture.engine.GetRenderer().Clear(0);
        ui->Render(0);
        const PixelBuffer actual = CurrentPixels(fixture);
        fixture.engine.GetRenderer().Clear(0);
        if (index >= 0) {
            const soft3d::Texture* texture = GunTexture(fixture, soft3d::UiQteOver1 + index);
            BlitFull(fixture, texture,
                (fixture.engine.GetWidth() - static_cast<int32_t>(texture->GetWidth())) / 2,
                (fixture.engine.GetHeight() - static_cast<int32_t>(texture->GetHeight())) / 2 + 40);
        }
        CHECK(Difference(actual, CurrentPixels(fixture)).total == 0);
    };

    scene->FailQte();
    CHECK(scene->GetQteUiTime() == 0 && scene->GetQteUiMode() == 0);
    CHECK(scene->GetQteUiFailure() == 1 && scene->GetQteUiWaitMode() == 0);
    const std::array<int32_t, 7> indices = {0, 1, 1, 2, 2, 3, 3};
    for (int32_t render = 1; render <= 8; ++render) {
        renderExpected(render <= 7 ? indices[render - 1] : -1);
        CHECK(scene->GetQteUiMode() == render);
        CHECK(scene->GetQteUiFailure() == (render < 8 ? 1 : 0));
    }
    renderExpected(-1);
    renderExpected(-1);
    CHECK(scene->GetQteUiMode() == 8 && scene->GetQteUiFailure() == 0);

    scene->FailQte();
    renderExpected(0);
    CHECK(scene->GetQteUiMode() == 1 && scene->GetQteUiFailure() == 1);

    ResetHudCase(fixture);
    scene->FailQte();
    renderExpected(0);
    renderExpected(1);
    renderExpected(1);
    CHECK(scene->GetQteUiMode() == 3);
    scene->FailQte();
    renderExpected(0);
    CHECK(scene->GetQteUiMode() == 1 && scene->GetQteUiFailure() == 1);

    scene->ShowQte(2, 10, 2);
    CHECK(scene->GetQteUiFailure() == 0 && scene->GetQteUiMode() == 2);
    CHECK(scene->GetQteUiTime() == 10 && scene->GetQteUiKey() == 1);

    ResetHudCase(fixture);
    scene->FailQte();
    fixture.RunFrames(1);
    CHECK(scene->GetQteUiMode() == 1 && scene->GetQteUiFailure() == 1);

    ResetHudCase(fixture);
    scene->FailQte();
    game::SceneTestAccess::SetTransition(*scene, 1, 1);
    fixture.engine.GetRenderer().Clear(0x1234);
    const PixelBuffer before = CurrentPixels(fixture);
    ui->Render(0);
    CHECK(Difference(CurrentPixels(fixture), before).total == 0);
    CHECK(scene->GetQteUiMode() == 0 && scene->GetQteUiFailure() == 1);
    game::SceneTestAccess::SetTransition(*scene, 0, 0);
    ui->OpenMenu();
    CHECK(ui->IsMenuOpen());
    ui->Render(0);
    CHECK(scene->GetQteUiMode() == 0 && scene->GetQteUiFailure() == 1);
}

void TestQteWaitHintNativeBlendFields()
{
    GameFixture fixture;
    PrepareGunFixture(fixture);
    auto* scene = fixture.scene;
    auto* ui = scene->GetGameUi();
    auto* player = scene->GetPlayer();
    const std::vector<int32_t> expected = {3, 4, 5, 0, 0, 0, 0, 0, 0, 0, 5, 4};
    std::array<bool, 6> observed{};
    bool oldFieldsDiffer = false;

    ResetHudCase(fixture);
    scene->GetLicense()->SetCheckPolicy(game::LicenseCheckPolicy::OfflineAuthorized);
    player->BeginQTE(12, 28, 5);
    scene->SetQteMode(2);
    for (int32_t timer = 12; timer >= 1; --timer) {
        if (timer != 12) fixture.RunFrames(1);
        CHECK(player->GetStateTimer() == timer);
        CHECK(player->GetQteDelay() == 12);
        CHECK(scene->GetQteUiWaitMode() == 2);
        const int32_t blend = NativeWaitBlend(timer, 12);
        CHECK(blend == expected[12 - timer]);
        observed[static_cast<std::size_t>(blend)] = true;

        fixture.engine.GetRenderer().Clear(0);
        ui->Render(0);
        const PixelBuffer actual = CurrentPixels(fixture);
        fixture.engine.GetRenderer().Clear(0);
        const soft3d::Texture* texture = GunTexture(fixture, soft3d::UiQteHint1 + 1);
        BlitFull(fixture, texture,
            (fixture.engine.GetWidth() - static_cast<int32_t>(texture->GetWidth())) / 2,
            (fixture.engine.GetHeight() - static_cast<int32_t>(texture->GetHeight())) / 2 + 40,
            static_cast<uint32_t>(blend));
        CHECK(Difference(actual, CurrentPixels(fixture)).total == 0);
        CHECK(player->GetStateTimer() == timer);

        const int32_t oldBlend = NativeWaitBlend(player->GetStateCounter(), player->GetQteDuration());
        if (oldBlend != blend) oldFieldsDiffer = true;
    }
    CHECK(observed[0] && observed[3] && observed[4] && observed[5]);
    CHECK(oldFieldsDiffer);
}

void TestDialogDefaultKindTimer()
{
    GameFixture fixture;
    PrepareGunFixture(fixture);
    auto* ui = fixture.scene->GetGameUi();
    ResetHudCase(fixture);
    ui->ShowTimedResultMessage(23, 2);
    ui->SetDialogString(4, 33);
    CHECK(ui->GetDialogKind() == 4 && ui->IsDialogActive());
    CHECK(ui->GetDialogResult() == -1 && ui->GetDialogSecondaryTextId() == 33);

    ui->Render(0);
    CHECK(ui->GetDialogTimer() == 1 && ui->IsDialogActive());
    CHECK(ui->GetDialogResult() == -1 && ui->GetDialogSecondaryTextId() == 33);
    ui->Render(0);
    CHECK(ui->GetDialogTimer() == 0 && !ui->IsDialogActive());
    CHECK(ui->GetDialogResult() == 0 && ui->GetDialogSecondaryTextId() == 33);
}

void TestPendingSaveMenuGuard()
{
    GameFixture fixture;
    PrepareGunFixture(fixture);
    auto* scene = fixture.scene;
    auto* ui = scene->GetGameUi();
    ResetHudCase(fixture);
    game::SceneTestAccess::SetSaveSlotPending(*scene, 1);

    ui->OpenMenu();
    CHECK(!ui->IsMenuOpen());
    fixture.engine.GetInput().KeyDown(soft3d::Key::SoftRight);
    fixture.engine.GetInput().KeyUp(soft3d::Key::SoftRight);
    ui->Render(0);
    CHECK(!ui->IsMenuOpen());
    CHECK(UiSoundActive(fixture));

    game::SceneTestAccess::SetSaveSlotPending(*scene, 0);
    fixture.engine.GetInput().ClearKey();
    ui->OpenMenu();
    CHECK(ui->IsMenuOpen() && ui->GetMode() == 0);
}

void TestMapAvailabilityAndProjectionLoad()
{
    {
        GameFixture fixture;
        fixture.Start();
        fixture.RunFrames(1);
        const uint32_t before = reinterpret_cast<const uint32_t*>(
            fixture.engine.GetRenderer().GetCurrentTexture()->GetPixels())[0];
        fixture.scene->GetUiController()->RenderMap(101);
        const uint32_t after = reinterpret_cast<const uint32_t*>(
            fixture.engine.GetRenderer().GetCurrentTexture()->GetPixels())[0];
        const uint32_t expected = 0x6fff0000U |
            (static_cast<uint16_t>(before & 0xf7deU) >> 1);
        CHECK(after == expected);
    }
    {
        GameFixture fixture;
        fixture.engine.StartNewGame();
        CHECK(fixture.scene->LoadDay(6) == soft3d::S3D_OK);
        fixture.scene->GetUiController()->RenderMap(2008);
        CHECK(fixture.scene->GetUiController()->GetMapTexture() == nullptr);
    }
    {
        GameFixture fixture;
        fixture.Start();
        auto* ui = fixture.scene->GetGameUi();
        ui->SetMapView(1, 0, 0);
        CHECK(fixture.scene->GetUiController()->GetMapTexture() == nullptr);
        const auto& bounds = fixture.scene->GetUnitManager()->GetMapHeaderValues();
        fixture.scene->GetUiController()->ProjectMapPosition({bounds[3], 0, bounds[5]}, 2008);
        CHECK(fixture.scene->GetUiController()->GetMapTexture() != nullptr);
    }
}

void TestMapNavigationAndMarkerDays()
{
    {
        GameFixture fixture;
        fixture.Start();
        auto* ui = fixture.scene->GetGameUi();
        auto* controller = fixture.scene->GetUiController();
        ui->SetMapView(2, 0, 0);
        controller->RenderMap(2008);
        CHECK(controller->GetMapTexture() != nullptr);
        fixture.engine.GetInput().KeyDown(soft3d::Key::Accept);
        fixture.engine.GetInput().KeyUp(soft3d::Key::Accept);
        controller->RenderMap(2008);
        CHECK(ui->GetMapFloor() == 3);
        CHECK(controller->GetMapTexture() == nullptr);
        fixture.engine.GetInput().ClearKey();
        controller->RenderMap(2008);
        CHECK(controller->GetMapTexture() != nullptr);
    }
    for (int mapId : {1030, 1052}) {
        GameFixture fixture;
        fixture.Start();
        auto* ui = fixture.scene->GetGameUi();
        auto* controller = fixture.scene->GetUiController();
        auto* player = fixture.scene->GetPlayer();
        soft3d::Vec3 position = player->GetPosition();
        position.y = -0xa0000 + 1;
        player->SetPosition(position);
        ui->SetMapView(1, 0, 0);
        const int projectedMap = mapId == 1030 ? 2030 : 2048;
        const soft3d::Point point = controller->ProjectMapPosition(position, projectedMap);
        fixture.engine.GetInput().KeyDown(soft3d::Key::Accept);
        fixture.engine.GetInput().KeyUp(soft3d::Key::Accept);
        controller->RenderMap(mapId);
        CHECK(ui->GetMapFloor() == 2);
        CHECK(ui->GetMapOffsetX() == point.x - fixture.engine.GetWidth() / 2);
        CHECK(ui->GetMapOffsetY() == point.y - fixture.engine.GetHeight() / 2);
    }
    {
        GameFixture fixture;
        fixture.engine.StartNewGame();
        CHECK(fixture.scene->LoadDay(5) == soft3d::S3D_OK);
        auto* ui = fixture.scene->GetGameUi();
        auto* controller = fixture.scene->GetUiController();
        auto* manager = fixture.scene->GetUnitManager();
        ui->SetMapView(1, 0, 0);
        const soft3d::Texture* marker = ui->GetGameplayTexture(soft3d::UiDoorMarker1)->GetTexture();
        CHECK(marker != nullptr);
        const int width = static_cast<int>(marker->GetWidth()) / 3;
        const int height = static_cast<int>(marker->GetHeight());
        auto capture = [&] {
            controller->RenderMap(1001);
            std::vector<uint32_t> pixels;
            const uint32_t* frame = reinterpret_cast<const uint32_t*>(
                fixture.engine.GetRenderer().GetCurrentTexture()->GetPixels());
            for (int y = 188; y < 188 + height; ++y) {
                for (int x = 13; x < 13 + width; ++x) {
                    pixels.push_back(frame[y * fixture.engine.GetWidth() + x]);
                }
            }
            return pixels;
        };
        manager->SetDoorState(10001, 0);
        const std::vector<uint32_t> baseline = capture();
        manager->SetDoorState(10001, 1);
        CHECK(capture() == baseline);
    }
    {
        GameFixture fixture;
        fixture.engine.StartNewGame();
        CHECK(fixture.scene->LoadDay(6) == soft3d::S3D_OK);
        auto* ui = fixture.scene->GetGameUi();
        auto* controller = fixture.scene->GetUiController();
        auto* manager = fixture.scene->GetUnitManager();
        ui->SetMapView(1, 0, 0);
        const soft3d::Texture* marker = ui->GetGameplayTexture(soft3d::UiDoorMarker1)->GetTexture();
        CHECK(marker != nullptr);
        const int width = static_cast<int>(marker->GetWidth()) / 3;
        const int height = static_cast<int>(marker->GetHeight());
        auto capture = [&] {
            controller->RenderMap(6001);
            std::vector<uint32_t> pixels;
            const uint32_t* frame = reinterpret_cast<const uint32_t*>(
                fixture.engine.GetRenderer().GetCurrentTexture()->GetPixels());
            for (int y = 188; y < 188 + height; ++y) {
                for (int x = 13; x < 13 + width; ++x) {
                    pixels.push_back(frame[y * fixture.engine.GetWidth() + x]);
                }
            }
            return pixels;
        };
        manager->SetDoorState(10001, 0);
        const std::vector<uint32_t> baseline = capture();
        manager->SetDoorState(10001, 1);
        CHECK(capture() != baseline);
    }
}

std::pair<int32_t, size_t> CheckTextGlyphs(const soft3d::StringManager& font,
                                            const soft3d::VisString* text, uint16_t color,
                                            int32_t originX, int32_t originY,
                                            const uint32_t* frame, int32_t stride)
{
    CHECK(text != nullptr);
    uint16_t savedColor = color;
    size_t checkedBits = 0;
    int32_t x = originX;
    for (uint32_t index = 0; index < text->GetLength(); ++index) {
        const uint32_t code = text->GetBuffer()[index];
        if (code == 1 && index + 1 < text->GetLength()) {
            savedColor = color;
            const uint32_t packed = text->GetBuffer()[++index];
            color = soft3d::PackRgb565(packed >> 16, packed >> 8, packed);
            continue;
        }
        if (code == 2) {
            color = savedColor;
            continue;
        }
        if (code > 3) {
            const uint32_t width = font.GetFont()->GetCharWidth(code);
            const uint32_t height = font.GetFont()->GetCharHeight(code);
            const uint8_t* bitmap = font.GetFont()->GetFontRes(code);
            CHECK(bitmap != nullptr);
            for (uint32_t glyphY = 0; glyphY < height; ++glyphY) {
                for (uint32_t glyphX = 0; glyphX < width; ++glyphX) {
                    const uint32_t bit = glyphY * width + glyphX;
                    if (((bitmap[bit >> 3] >> (bit & 7)) & 1) == 0) continue;
                    const int32_t frameX = x + static_cast<int32_t>(glyphX);
                    const int32_t frameY = originY + static_cast<int32_t>(glyphY);
                    CHECK(frameX >= 0 && frameX < stride && frameY >= 0 && frameY < 240);
                    CHECK(frame[frameY * stride + frameX] == (0x7fff0000U | color));
                    ++checkedBits;
                }
            }
        }
        x += static_cast<int32_t>(font.GetFont()->GetCharWidth(code));
    }
    return {x, checkedBits};
}

size_t CountMatchingTextGlyphs(const soft3d::StringManager& font, const soft3d::VisString* text,
                               uint16_t color, int32_t originX, int32_t originY,
                               const uint32_t* frame, int32_t stride, int32_t xOffset)
{
    CHECK(text != nullptr);
    size_t matches = 0;
    int32_t x = originX;
    for (uint32_t index = 0; index < text->GetLength(); ++index) {
        const uint32_t code = text->GetBuffer()[index];
        CHECK(code >= 3);
        if (code > 3) {
            const uint32_t width = font.GetFont()->GetCharWidth(code);
            const uint32_t height = font.GetFont()->GetCharHeight(code);
            const uint8_t* bitmap = font.GetFont()->GetFontRes(code);
            CHECK(bitmap != nullptr);
            for (uint32_t glyphY = 0; glyphY < height; ++glyphY) {
                for (uint32_t glyphX = 0; glyphX < width; ++glyphX) {
                    const uint32_t bit = glyphY * width + glyphX;
                    if (((bitmap[bit >> 3] >> (bit & 7)) & 1) == 0) continue;
                    const int32_t frameX = x + static_cast<int32_t>(glyphX) + xOffset;
                    const int32_t frameY = originY + static_cast<int32_t>(glyphY);
                    if (frameX < 0 || frameX >= stride || frameY < 0 || frameY >= 240) continue;
                    matches += frame[frameY * stride + frameX] == (0x7fff0000U | color);
                }
            }
        }
        x += static_cast<int32_t>(font.GetFont()->GetCharWidth(code));
    }
    return matches;
}

void TestStoryEventDialogTextRect()
{
    GameFixture fixture;
    fixture.Start();
    game::SceneTestAccess::SetTransition(*fixture.scene, 0, 0);
    auto* ui = fixture.scene->GetGameUi();
    soft3d::StringManager* baseFont = fixture.engine.GetBaseFont();
    constexpr int32_t eventTextId = 22;
    const soft3d::VisString* text = baseFont->GetString(eventTextId);
    CHECK(text != nullptr);
    for (uint32_t index = 0; index < text->GetLength(); ++index) CHECK(text->GetBuffer()[index] >= 3);
    const int32_t textWidth = static_cast<int32_t>(baseFont->CountTextWidth(text));
    CHECK(textWidth > 0 && textWidth < ui->GetPortraitTextWidth());
    ui->ShowEventMessage(eventTextId);
    CHECK(ui->GetDialogKind() == 0 && ui->IsDialogActive());
    fixture.engine.GetRenderer().Clear(0);
    fixture.scene->GetUiController()->RenderHud();

    const soft3d::TextureRes* portrait = ui->GetGameplayTexture(soft3d::UiPortrait);
    const soft3d::TextureRes* background = ui->GetGameplayTexture(soft3d::UiStoryEvent);
    CHECK(portrait != nullptr && portrait->GetTexture() != nullptr);
    CHECK(background != nullptr && background->GetTexture() != nullptr);
    const int32_t portraitWidth = static_cast<int32_t>(portrait->GetTexture()->GetWidth());
    const int32_t backgroundHeight = static_cast<int32_t>(background->GetTexture()->GetHeight());
    CHECK(portraitWidth == 35 && backgroundHeight == 42);
    CHECK(ui->GetPortraitTextWidth() == fixture.engine.GetWidth() - portraitWidth - 16);
    const int32_t nativeLeft = portraitWidth + 8;
    const int32_t nativeTop = fixture.engine.GetHeight() - backgroundHeight + 8;
    const int32_t nativeRight = nativeLeft + ui->GetPortraitTextWidth();
    CHECK(nativeLeft == 43 && nativeTop == 206 && nativeRight == fixture.engine.GetWidth() - 8);
    const auto* frame = reinterpret_cast<const uint32_t*>(
        fixture.engine.GetRenderer().GetCurrentTexture()->GetPixels());
    const auto native = CheckTextGlyphs(*baseFont, text, 0xffff, nativeLeft, nativeTop, frame, 320);
    CHECK(native.first == nativeLeft + textWidth && native.second > 0);
    const size_t oldPositionMatches = CountMatchingTextGlyphs(
        *baseFont, text, 0xffff, nativeLeft, nativeTop, frame, 320, 8);
    CHECK(oldPositionMatches < native.second);
}

void TestDualStoryTextPlacement()
{
    GameFixture fixture;
    fixture.Start();
    game::SceneTestAccess::SetTransition(*fixture.scene, 0, 0);
    auto* ui = fixture.scene->GetGameUi();
    soft3d::StringManager* baseFont = fixture.engine.GetBaseFont();
    soft3d::StringManager* secondaryFont = fixture.engine.GetSecondaryFont();
    CHECK(secondaryFont->GetCount() == 581);
    constexpr int32_t secId = 22;
    constexpr int32_t titleId = 1;
    const soft3d::VisString* secondary = secondaryFont->GetString(secId);
    const soft3d::VisString* title = baseFont->GetString(titleId);
    const soft3d::VisString* wrongBaseSecondary = baseFont->GetString(secId);
    CHECK(secondary != nullptr && title != nullptr);
    CHECK(wrongBaseSecondary == nullptr || wrongBaseSecondary->GetLength() != secondary->GetLength() ||
          !std::equal(secondary->GetBuffer(), secondary->GetBuffer() + secondary->GetLength(),
                      wrongBaseSecondary->GetBuffer()));
    for (uint32_t index = 0; index < secondary->GetLength(); ++index) CHECK(secondary->GetBuffer()[index] >= 3);
    for (uint32_t index = 0; index < title->GetLength(); ++index) CHECK(title->GetBuffer()[index] >= 3);

    ui->SetDialogString(0, 3);
    ui->SetDialogString(1, 4);
    ui->ShowChoiceDialog(titleId, 2, false);
    ui->SetDialogString(4, secId);
    CHECK(ui->GetDialogKind() == 1 && ui->IsDialogActive());
    CHECK(ui->GetDialogTextId() == titleId && ui->GetDialogSecondaryTextId() == secId);
    fixture.engine.GetRenderer().Clear(0);
    fixture.scene->GetUiController()->RenderHud();

    const int32_t secondaryWidth = static_cast<int32_t>(secondaryFont->CountTextWidth(secondary));
    const int32_t titleWidth = static_cast<int32_t>(baseFont->CountTextWidth(title));
    CHECK(secondaryWidth == 232 && titleWidth == 44);
    const soft3d::TextureRes* storyEvent = ui->GetGameplayTexture(soft3d::UiStoryEvent);
    const soft3d::TextureRes* storyChoice = ui->GetGameplayTexture(soft3d::UiStoryChoice);
    CHECK(storyEvent != nullptr && storyEvent->GetTexture() != nullptr);
    CHECK(storyChoice != nullptr && storyChoice->GetTexture() != nullptr);
    const int32_t eventHeight = static_cast<int32_t>(storyEvent->GetTexture()->GetHeight());
    const int32_t choiceHeight = static_cast<int32_t>(storyChoice->GetTexture()->GetHeight());
    CHECK(eventHeight == 42 && choiceHeight == 56);
    const int32_t pointY = fixture.engine.GetHeight() - eventHeight + 5;
    const int32_t oldChoiceTitleY = fixture.engine.GetHeight() - choiceHeight + 5;
    CHECK(pointY == 203 && oldChoiceTitleY == 189 && pointY != oldChoiceTitleY);
    const int32_t centeringSum = fixture.engine.GetWidth() - secondaryWidth - titleWidth - 8;
    const int32_t initialX = centeringSum / 2 -
        (centeringSum < 0 && centeringSum % 2 != 0 ? 1 : 0);
    CHECK(initialX == 18 && initialX >= 0);
    const int32_t titleOriginX = initialX + secondaryWidth + 8;
    CHECK(titleOriginX != initialX + 8);
    const auto* frame = reinterpret_cast<const uint32_t*>(
        fixture.engine.GetRenderer().GetCurrentTexture()->GetPixels());
    const auto secondaryEnd = CheckTextGlyphs(*secondaryFont, secondary, soft3d::PackRgb565(0, 255, 0),
                                               initialX, pointY, frame, 320);
    CHECK(secondaryEnd.first == initialX + secondaryWidth && secondaryEnd.second > 0);
    const auto titleEnd = CheckTextGlyphs(*baseFont, title, 0xffff, titleOriginX, pointY, frame, 320);
    CHECK(titleEnd.first == titleOriginX + titleWidth && titleEnd.second > 0);
}

void TestLevelResetNativeState()
{
    GameFixture fixture;
    fixture.Start();
    game::SceneTestAccess::SetTransition(*fixture.scene, 0, 0);
    auto* ui = fixture.scene->GetGameUi();
    auto* scene = fixture.scene;
    ui->SetDialogString(0, 30);
    ui->SetDialogString(1, 31);
    ui->ShowChoiceDialog(32, 2, false);
    ui->SetDialogString(4, 33);
    fixture.engine.GetInput().KeyDown(soft3d::Key::Right);
    fixture.engine.GetInput().KeyUp(soft3d::Key::Right);
    ui->Render(0);
    fixture.engine.GetInput().ClearKey();
    CHECK(ui->GetDialogSelection() == 1);
    fixture.engine.GetInput().KeyDown(soft3d::Key::Accept);
    fixture.engine.GetInput().KeyUp(soft3d::Key::Accept);
    ui->Render(0);
    fixture.engine.GetInput().ClearKey();
    CHECK(ui->GetDialogResult() == 1);
    CHECK(ui->GetDialogSelection() == 1);
    ui->OpenMap();
    ui->SetMapView(3, 17, 23);
    ui->SetGunHudEnabled(1);
    scene->ShowQte(2, 9, 2);
    scene->SetQteMode(2);
    scene->SetHideMask(2, true);
    ui->SetSubtitle(true, 24);

    ui->ResetLevelState();

    CHECK(ui->GetMode() == -1 && !ui->IsMenuOpen() && !ui->IsDirectMap());
    CHECK(ui->GetDialogResult() == 1);
    CHECK(ui->GetDialogSecondaryTextId() == 33);
    CHECK(ui->GetDialogOptionCount() == 2);
    CHECK(ui->GetDialogSelection() == 0);
    CHECK(ui->GetDialogKind() == 0 && ui->GetDialogTextId() == 0 && !ui->IsDialogActive());
    CHECK(ui->IsGunHudEnabled() == 1);
    CHECK(ui->GetMapFloor() == 0);
    CHECK(ui->GetMapOffsetX() == 17 && ui->GetMapOffsetY() == 23);
    CHECK(!ui->ConsumeMapCentering());
    CHECK(!ui->IsSubtitleActive() && ui->GetSubtitleTextId() == 0);
    CHECK(scene->GetQteUiTime() == 0 && scene->GetQteUiKey() == 0);
    CHECK(scene->GetQteUiMode() == 0 && scene->GetQteUiFailure() == 0);
    CHECK(scene->GetQteUiWaitMode() == 2);
    CHECK(scene->GetHideMask() == 0 && !scene->IsHideMaskActive());
    CHECK(ui->GetHideMask() == 0 && !ui->IsHideMaskActive());
}

void TestExactRendering()
{
    GameFixture fixture;
    fixture.Start();
    for (int count = 0; count < 50 && fixture.scene->GetTransitionStage() != 0; ++count) {
        fixture.RunFrames(1);
    }
    CHECK(fixture.scene->GetTransitionStage() == 0);
    auto* ui = fixture.scene->GetGameUi();
    auto* player = fixture.scene->GetPlayer();
    fixture.RunFrames(1);
    CHECK(ui->GetElementCurrentTime(7, 0) == 0);
    player->SetHealth(10);
    fixture.RunFrames(1);
    CHECK(ui->GetElementCurrentTime(7, 0) == 1);
    player->SetHealth(100);
    ui->SetElementCurrentTime(7, 0, 0);
    ui->ResetLevelState();
    fixture.scene->GetUnitManager()->SetPaused(false);
    std::array<std::pair<const char*, uint32_t>, 13> hashes{};
    std::size_t index = 0;
    hashes[index++] = {"hud", fixture.FrameHash()};
    ui->ShowEventMessage(20);
    hashes[index++] = {"event", fixture.FrameHash()};
    ui->CloseDialog();
    ui->ShowSimpleMessage(21);
    hashes[index++] = {"simple", fixture.FrameHash()};
    ui->CloseDialog();
    ui->SetDialogString(0, 3);
    ui->SetDialogString(1, 4);
    ui->ShowChoiceDialog(22, 2, true);
    hashes[index++] = {"choice", fixture.FrameHash()};
    ui->CloseDialog();
    ui->ShowTimedMessage(23, 5);
    hashes[index++] = {"timed", fixture.FrameHash()};
    ui->CloseDialog();
    fixture.scene->ShowQte(1, 10, 0);
    hashes[index++] = {"qte", fixture.FrameHash()};
    fixture.scene->FailQte();
    hashes[index++] = {"qte_failure", fixture.FrameHash()};
    ui->SetSubtitle(true, 24);
    hashes[index++] = {"subtitle", fixture.FrameHash()};
    ui->SetSubtitle(false, -1);
    fixture.scene->SetHideMask(0, true);
    hashes[index++] = {"hide", fixture.FrameHash()};
    fixture.scene->SetHideMask(0, false);

    fixture.scene->GetPlayer()->AddItem(2, false);
    ui->OpenMenu();
    fixture.RunFrames(11);
    hashes[index++] = {"menu", fixture.FrameHash()};
    fixture.Click();
    hashes[index++] = {"inventory", fixture.FrameHash()};
    CHECK(fixture.engine.GetRenderQueues().GetCount(3) == 1);
    CHECK(fixture.scene->GetUiController()->GetItemObject(2) != nullptr);
    fixture.Click();
    hashes[index++] = {"item_actions", fixture.FrameHash()};
    fixture.Click(soft3d::Key::Down);
    fixture.Click(soft3d::Key::Down);
    fixture.Click();
    hashes[index++] = {"item_examine", fixture.FrameHash()};
    CHECK(ui->GetMode() == 6 && ui->IsMenuOpen());
    fixture.engine.GetInput().KeyDown(soft3d::Key::SoftRight);
    fixture.engine.GetInput().KeyUp(soft3d::Key::SoftRight);
    ui->Render(0);
    CHECK(ui->GetMode() == 2 && player->GetSelectedItemSlot() == -1);
    fixture.engine.GetInput().ClearKey();
    ui->CloseMenu();
    fixture.RunFrames(11);
    fixture.scene->GetUnitManager()->SetDoorState(10001, 1);
    ui->OpenMap();
    const uint32_t map = fixture.FrameHash();
    fixture.engine.SetControlOrientation(2);
    const uint32_t mapOtherOrientation = fixture.FrameHash();

    fixture.engine.ReturnToMainMenu();
    fixture.engine.GetConfiguration().unlocks.models[2] = 1;
    fixture.engine.ShowMainMenu(2);
    fixture.Click();
    fixture.Click();
    const uint32_t about = fixture.FrameHash();
    CHECK(index == hashes.size());
    // The outer HUD gate requires transitionTimer==0 (ARM 0x59808-0x59818), so these frames
    // start after the transition finishes; their world/fade backgrounds advance accordingly.
    // Event text uses native kind-0 left = portraitWidth + 8 at 0x5e5e4 and 0x5e6ac-0x5e6d0.
    // Failure pre-increments its counter (ARM 0x5a8d8-0x5a8e8), so the subtitle frame after
    // the first index-0 failure uses index 1 in the native 0,1,1,2,2,3,3 sequence.
    constexpr std::array<uint32_t, 13> expected = {
        0x792f4515U, 0xe7836f65U, 0xdf7f1715U, 0xddd76815U,
        0xe862a7f5U, 0x797fdd1dU, 0x85e143cdU, 0x9e2694edU,
        0xc9b6175dU, 0x727b19fdU, 0xe6374345U, 0xb4291cb5U, 0x0bed9d55U,
    };
    bool hashesMatch = true;
    for (std::size_t index = 0; index < hashes.size(); ++index) {
        if (hashes[index].second != expected[index]) {
            std::cerr << hashes[index].first << " hash " << std::hex << hashes[index].second
                      << " != " << expected[index] << std::dec << '\n';
            hashesMatch = false;
        }
    }
    CHECK(hashesMatch);
    CHECK(map == 0x52acd2f5U);
    CHECK(mapOtherOrientation == 0xa8606f15U);
    CHECK(about == 0x73d4e91dU);
}

} // namespace

int main()
{
    try {
        TestCommandsAndStatistics();
        TestInventoryMapAndUnlocks();
        TestAboutModelLeftTransition();
        TestAboutLongDocument();
        TestMapDirection();
        TestFilesSelectionRendering();
        TestPhotoLifecycle();
        TestHideMaskTransitions();
        TestGameplayMenuInput();
        TestPickupExamineSuppressesWorldPreparation();
        TestCompletionFlow();
        TestHudNativeGates();
        TestGunHudNativeMapAndTransitionGates();
        TestGunHudLevelsAndNativeArithmetic();
        TestHudNonMenuDispatchNativeFlow();
        TestInteractionPromptPreincrement();
        TestMenuCloseSubtitleTail();
        TestQteFailureNativeSequence();
        TestQteWaitHintNativeBlendFields();
        TestDialogDefaultKindTimer();
        TestPendingSaveMenuGuard();
        TestMapAvailabilityAndProjectionLoad();
        TestMapNavigationAndMarkerDays();
        TestStoryEventDialogTextRect();
        TestDualStoryTextPlacement();
        TestLevelResetNativeState();
        TestExactRendering();
        std::cout << "game UI tests passed\n";
        return 0;
    } catch (const std::exception& error) {
        std::cerr << error.what() << '\n';
        return 1;
    }
}
