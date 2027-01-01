#include "game/DebugConsole.hpp"
#include "game/GameSI.hpp"
#include "game/Scene.hpp"
#include "platform/dummy/DummyVideoBackend.hpp"
#include "soft3d/GameUIDlg.hpp"
#include "soft3d/MenuBackdrop.hpp"
#include "soft3d/TextureRes.hpp"

#include <algorithm>
#include <array>
#include <cstdint>
#include <iostream>
#include <memory>
#include <stdexcept>
#include <string>
#include <vector>

namespace {

#define CHECK(condition) Check((condition), __LINE__)

void Check(bool condition, int line)
{
    if (!condition) {
        throw std::runtime_error("check failed at line " + std::to_string(line));
    }
}

void CheckVec(const soft3d::Vec3& actual, const soft3d::Vec3& expected, int line)
{
    Check(actual.x == expected.x && actual.y == expected.y && actual.z == expected.z, line);
}

#define CHECK_VEC(actual, ...) CheckVec((actual), soft3d::Vec3 __VA_ARGS__, __LINE__)

class TestClock final : public soft3d::EngineClock {
public:
    uint32_t NowMicroseconds() override { return now; }
    void SleepMicroseconds(uint32_t) override {}

private:
    uint32_t now = 0;
};

struct Argument {
    soft3d::ScriptValueType type = soft3d::ScriptValueType::Int;
    int32_t value = 0;
    std::string text;

    static Argument Int(int32_t value) { return {soft3d::ScriptValueType::Int, value, {}}; }
    static Argument Short(int16_t value) { return {soft3d::ScriptValueType::Short, value, {}}; }
    static Argument Fixed(int32_t value) { return {soft3d::ScriptValueType::Fixed, value, {}}; }
    static Argument Bool(bool value) { return {soft3d::ScriptValueType::Bool, value ? 1 : 0, {}}; }
    static Argument String(const char* value)
    {
        return {soft3d::ScriptValueType::String, 0, value};
    }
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
    if (output) {
        Append16(bytes, static_cast<uint16_t>(soft3d::ScriptValueType::Int));
    }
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
        if (argument.type == soft3d::ScriptValueType::String) {
            Append16(bytes, static_cast<uint16_t>((argument.text.size() + 2) & ~std::size_t(1)));
            for (const char value : argument.text) {
                bytes.push_back(static_cast<uint8_t>(value));
            }
            bytes.push_back(0);
            while ((bytes.size() & 1) != 0) {
                bytes.push_back(0);
            }
        } else {
            Append16(bytes, 4);
            Append32(bytes, static_cast<uint32_t>(argument.value));
        }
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
        if (id == 259) {
            CHECK(script.GetSharedVariable(255) == 1);
        }
        return output ? script.GetGlobalVariable(0)->GetInt() : 0;
    }

    void RunFrames(int count)
    {
        for (int index = 0; index < count; ++index) {
            CHECK(engine.RunFrame());
        }
    }

    soft3d::GameEngine engine;
    game::Scene* scene = nullptr;
    std::unique_ptr<game::GameSI> gameInterface;
};

void TestCallbackTableAndCommands()
{
    GameFixture fixture;
    CHECK(fixture.scene->GetDay() == 1);
    fixture.engine.SetLanguage(0);
    game::GameSI& interface = *fixture.gameInterface;
    for (int id = game::gameSIFirstCommand; id <= game::gameSILastCommand; ++id) {
        const auto& callback = interface.GetCallback(id);
        CHECK(callback.armAddress == game::GameSI::GetArmHandlerAddress(id));
        CHECK(callback.armAddress != 0);
        CHECK(callback.thisAdjustment == 0);
        CHECK(callback.handler != nullptr);
    }
    CHECK(interface.GetArmHandlerAddress(43) == 0x000653c0);
    CHECK(interface.GetArmHandlerAddress(54) == 0x000659ac);
    CHECK(interface.GetArmHandlerAddress(55) == 0x00065b18);
    CHECK(interface.GetArmHandlerAddress(56) == 0x00065b78);
    CHECK(interface.GetArmHandlerAddress(57) == 0x00065bc0);
    CHECK(interface.GetArmHandlerAddress(58) == 0x00065c10);
    CHECK(interface.GetArmHandlerAddress(59) == 0x00065c64);
    CHECK(interface.GetArmHandlerAddress(149) == 0x00068b78);
    CHECK(interface.GetArmHandlerAddress(255) == 0x0006d988);
    CHECK(interface.GetArmHandlerAddress(258) == 0x00064fd0);
    CHECK(interface.GetArmHandlerAddress(259) == 0x00064ff8);
    CHECK(interface.GetArmHandlerAddress(260) == 0x00065034);

    const game::GameSIContext& context = interface.GetContext();
    CHECK(context.scene == fixture.scene);
    CHECK(context.unitManager == fixture.scene->GetUnitManager());
    CHECK(context.cameraController == fixture.scene->GetCameraController());
    CHECK(context.player == fixture.scene->GetPlayer());
    CHECK(context.gameUi == fixture.scene->GetGameUi());
    CHECK(context.audio == fixture.scene->GetAudio());
    CHECK(context.resources == fixture.scene->GetResources());
    CHECK(context.bsp == fixture.scene->GetBsp());
    CHECK(context.controlMap == fixture.scene->GetControlMap());

    bool rejected = false;
    try {
        game::GameSI empty;
        empty.Bind({});
    } catch (const std::invalid_argument&) {
        rejected = true;
    }
    CHECK(rejected);
    rejected = false;
    try {
        interface.GetCallback(42);
    } catch (const std::out_of_range&) {
        rejected = true;
    }
    CHECK(rejected);
    rejected = false;
    try {
        interface.GetCallback(261);
    } catch (const std::out_of_range&) {
        rejected = true;
    }
    CHECK(rejected);

    fixture.Execute(53);
    CHECK(fixture.scene->GetDay() == 2);
    CHECK(fixture.scene->IsDayIntroPending());
    CHECK(fixture.engine.GetBaseFont()->GetCount() != 0);
    CHECK(fixture.scene->GetUnitManager()->GetData().GetGameItemGroups().size() == 13);

    fixture.Execute(54, {
        Argument::Int(3), Argument::Fixed(1), Argument::Fixed(2), Argument::Fixed(3),
        Argument::Fixed(4), Argument::Fixed(5), Argument::Fixed(6),
        Argument::Short(255), Argument::Short(128), Argument::Short(64),
    });
    CHECK(fixture.scene->GetDoorResourceIndex() == 3);
    CHECK(fixture.scene->GetSpawnPosition().x == 1);
    CHECK(fixture.scene->GetSpawnPosition().z == 3);
    CHECK(fixture.scene->GetSpawnDirection().y == 5);
    CHECK(fixture.scene->GetTransitionColor() == 0xfc08);

    fixture.Execute(55, {Argument::Short(2008), Argument::Short(1010)});
    CHECK(fixture.scene->IsNextLevelPending());
    CHECK(fixture.scene->GetNextMapId() == 2008);
    CHECK(fixture.scene->GetNextEpisodeId() == 1010);
    CHECK(fixture.Execute(57, {}, true) == 0);
    fixture.Execute(58, {Argument::Short(123)});
    CHECK(fixture.scene->GetEventFlag(123));
    CHECK(fixture.Execute(59, {Argument::Short(123)}, true) == 1);
    CHECK(fixture.Execute(59, {Argument::Short(124)}, true) == 0);
    fixture.Execute(69);
    fixture.Execute(258);
    fixture.Execute(260);
    fixture.Execute(259);

    fixture.Execute(121, {Argument::Fixed(0x10000), Argument::Fixed(0x20000),
                          Argument::Fixed(0x30000)});
    CHECK_VEC(fixture.scene->GetPlayer()->GetPosition(), {0x10000, 0x20000, 0x30000});
    bool malformed = false;
    try {
        fixture.Execute(56);
    } catch (const game::GameSIError& error) {
        malformed = error.GetCommandId() == 56;
    }
    CHECK(malformed);
    malformed = false;
    try {
        fixture.scene->SetEventFlag(-1);
    } catch (const std::out_of_range&) {
        malformed = true;
    }
    CHECK(malformed);
    CHECK(!fixture.scene->LoadSaveSlot(1));
}

void TestStage15Commands()
{
    GameFixture fixture;
    auto& input = fixture.engine.GetInput();
    fixture.engine.GetControlMap().SetBinding(5, static_cast<uint32_t>(soft3d::Key::Number3));
    CHECK(fixture.Execute(46, {Argument::Int(5)}, true) == 1);
    input.KeyDown(soft3d::Key::Number3);
    CHECK(fixture.Execute(43, {Argument::Int(5)}, true) == 1);
    CHECK(fixture.Execute(43, {Argument::Int(0x105)}, true) == 1);
    CHECK(fixture.Execute(44, {Argument::Int(5)}, true) == 1);
    CHECK(fixture.Execute(45, {Argument::Int(5)}, true) == 0);
    CHECK(fixture.Execute(46, {Argument::Int(5)}, true) == 0);
    CHECK(fixture.Execute(47, {Argument::Int(5)}, true) == 0);
    CHECK(fixture.Execute(48, {}, true) == 1);
    CHECK(fixture.Execute(49, {}, true) == 0);
    input.KeyPress(soft3d::Key::Number3);
    CHECK(fixture.Execute(45, {Argument::Int(5)}, true) == 1);
    input.KeyUp(soft3d::Key::Number3);
    CHECK(fixture.Execute(43, {Argument::Int(5)}, true) == 0);
    CHECK(fixture.Execute(44, {Argument::Int(5)}, true) == 0);
    CHECK(fixture.Execute(46, {Argument::Int(5)}, true) == 1);
    CHECK(fixture.Execute(47, {Argument::Int(5)}, true) == 1);
    CHECK(fixture.Execute(48, {}, true) == 0);
    CHECK(fixture.Execute(49, {}, true) == 1);
    fixture.Execute(50, {Argument::String("stage15")});

    fixture.Execute(102, {Argument::Bool(true), Argument::Bool(false),
                          Argument::Bool(false), Argument::Bool(true)});
    CHECK(fixture.Execute(47, {Argument::Int(5)}, true) == 0);
    CHECK(fixture.Execute(47, {Argument::Int(1)}, true) == 0);
    fixture.Execute(102, {Argument::Bool(false), Argument::Bool(false),
                          Argument::Bool(false), Argument::Bool(false)});
    CHECK(fixture.Execute(47, {Argument::Int(5)}, true) == 1);
    fixture.Execute(115, {Argument::Bool(true)});
    CHECK(!fixture.engine.GetControlMap().IsEnabled());
    CHECK(fixture.Execute(47, {Argument::Int(5)}, true) == 0);
    CHECK(fixture.Execute(49, {}, true) == 0);
    fixture.Execute(115, {Argument::Bool(false)});
    CHECK(fixture.engine.GetControlMap().IsEnabled());
    CHECK(fixture.Execute(46, {Argument::Int(5)}, true) == 1);

    fixture.Execute(92, {Argument::Int(1)});
    CHECK(fixture.scene->UsesCameraListener());
    fixture.Execute(92, {Argument::Int(0)});
    CHECK(!fixture.scene->UsesCameraListener());
    fixture.Execute(93, {Argument::Int(3)});
    CHECK(fixture.Execute(94, {Argument::Int(3)}, true) == 0);
    fixture.scene->GetUnitManager()->Update();
    CHECK(fixture.Execute(94, {Argument::Int(3)}, true) == 1);
    fixture.scene->GetUnitManager()->Update();
    CHECK(fixture.Execute(94, {Argument::Int(3)}, true) == 2);
    fixture.Execute(62, {Argument::Bool(true)});
    fixture.scene->GetUnitManager()->Update();
    CHECK(fixture.Execute(94, {Argument::Int(3)}, true) == 2);
    fixture.Execute(62, {Argument::Bool(false)});
    fixture.scene->GetUnitManager()->Update();
    CHECK(fixture.Execute(94, {Argument::Int(3)}, true) == 3);
    fixture.Execute(95, {Argument::Int(3)});
    CHECK(fixture.Execute(94, {Argument::Int(3)}, true) == 0);
    fixture.scene->GetUnitManager()->Update();
    CHECK(fixture.Execute(94, {Argument::Int(3)}, true) == 0);
    fixture.Execute(93, {Argument::Int(0)});
    CHECK(fixture.Execute(94, {Argument::Int(0x100)}, true) == 0);
    fixture.Execute(95, {Argument::Int(0x100)});
    fixture.Execute(134, {Argument::Int(0x101)});
    CHECK(fixture.scene->GetPlayer()->GetWeapon() == 1);

    fixture.Execute(113, {Argument::Fixed(1), Argument::Fixed(2), Argument::Fixed(3),
                          Argument::Fixed(4), Argument::Fixed(5), Argument::Fixed(6)});
    CHECK_VEC(fixture.scene->GetBsp()->GetScriptVector(0), {1, 2, 3});
    CHECK_VEC(fixture.scene->GetBsp()->GetScriptVector(1), {4, 5, 6});
    fixture.Execute(114, {Argument::Bool(false)});
    CHECK(!fixture.scene->GetPlayer()->IsPresentationVisible());
    CHECK(fixture.scene->GetPlayer()->IsVisible());
    fixture.Execute(114, {Argument::Bool(true)});
    CHECK(fixture.scene->GetPlayer()->IsPresentationVisible());
    fixture.Execute(116, {Argument::Bool(false)});
    CHECK(!fixture.scene->GetPlayer()->IsNavigationEnabled());
    CHECK(fixture.scene->GetPlayer()->IsPresentationVisible());
    CHECK(fixture.scene->GetPlayer()->IsVisible());
    fixture.Execute(116, {Argument::Bool(true)});
    CHECK(fixture.scene->GetPlayer()->IsNavigationEnabled());
    CHECK(fixture.scene->GetPlayer()->IsPresentationVisible());
    CHECK(fixture.scene->GetPlayer()->IsVisible());
}

void TestRealNewGameHandshake()
{
    GameFixture fixture;
    fixture.engine.StartNewGame({2, 1});
    CHECK(fixture.scene->GetDay() == 1);
    CHECK(fixture.scene->IsDayIntroPending());
    CHECK(fixture.scene->IsDayTitleVisible());
    CHECK(fixture.scene->GetMapProgress() == -1);
    CHECK(fixture.engine.GetLanguage() == 0);
    CHECK(fixture.engine.GetBaseFont()->GetCount() > 0);
    CHECK(fixture.engine.GetBaseFont()->GetString(1) != nullptr);
    const auto* calendar = static_cast<const soft3d::TextureRes*>(
        fixture.engine.GetResourceManager().GetResource(soft3d::ResourceTexture, 3,
                                                        u"riqi_1", u".\\ui\\"));
    const auto* dayNumber = static_cast<const soft3d::TextureRes*>(
        fixture.engine.GetResourceManager().GetResource(soft3d::ResourceTexture, 3,
                                                        u"1nd", u".\\ui\\"));
    CHECK(calendar != nullptr && calendar->GetTexture() != nullptr);
    CHECK(dayNumber != nullptr && dayNumber->GetTexture() != nullptr);
    fixture.RunFrames(55);
    CHECK(fixture.scene->IsDayIntroPending());
    CHECK(!fixture.scene->IsNextLevelPending());
    fixture.RunFrames(1);
    CHECK(!fixture.scene->IsDayIntroPending());
    CHECK(fixture.scene->IsNextLevelPending());
    fixture.RunFrames(1);
    CHECK(fixture.scene->GetScriptName() == u".\\day1\\ep0");
    CHECK(!fixture.scene->IsNextLevelPending());

    int previous = -1;
    int loadSteps = 0;
    for (int frame = 0; frame < 40 && !fixture.scene->IsMapLoaded(); ++frame) {
        CHECK(fixture.engine.RunFrame());
        const int progress = fixture.scene->GetMapProgress();
        if (progress >= 0 && progress != previous) {
            ++loadSteps;
        }
        previous = progress;
    }
    CHECK(fixture.scene->IsMapLoaded());
    CHECK(loadSteps == 26);
    CHECK(fixture.scene->GetMapId() == 2008);
    CHECK(fixture.scene->GetBsp()->IsLoaded());
    CHECK(!fixture.scene->IsUsingDay1Fallback());
    CHECK(fixture.engine.GetContent().mapId == 2008);
    CHECK(fixture.engine.GetScriptEngine().GetState() == soft3d::ScriptState::Initializing);

    std::size_t nullEntities = 0;
    for (const auto& entity : fixture.scene->GetBsp()->GetEntities()) {
        nullEntities += entity == nullptr;
    }
    CHECK(!fixture.scene->GetBsp()->GetEntities().empty());
    CHECK(nullEntities != 0);
    CHECK(fixture.scene->GetUnitManager()->GetBucketCount(6) == 9);
    CHECK(fixture.scene->GetUnitManager()->GetBucketCount(7) == 2);
    const auto& mapWords = fixture.scene->GetUnitManager()->GetMapHeaderValues();
    CHECK(mapWords[0] == -88 * 0x10000);
    CHECK(mapWords[1] == (6 << 16));
    CHECK(mapWords[2] == (144 << 16));
    CHECK(mapWords[3] == -16 * 0x10000);
    CHECK(mapWords[4] == (7 << 16));
    CHECK(mapWords[5] == (199 << 16));

    fixture.RunFrames(40);
    const uint32_t* startupFrame = reinterpret_cast<const uint32_t*>(
        fixture.engine.GetRenderer().GetCurrentTexture()->GetPixels());
    int startupTop = 0;
    int startupLeft = 0;
    for (int x = 0; x < 320; ++x) startupTop += (startupFrame[x] >> 16) != 0;
    for (int y = 0; y < 240; ++y) startupLeft += (startupFrame[y * 320] >> 16) != 0;
    CHECK(startupTop == 320);
    CHECK(startupLeft > 0);
    CHECK(fixture.scene->GetMapProgress() == -1);
    CHECK(fixture.engine.GetScriptEngine().GetState() == soft3d::ScriptState::Running);
    CHECK(fixture.scene->GetCameraWarmupCounter() == 2);
    fixture.Execute(63, {Argument::Bool(false)});
    CHECK(fixture.scene->GetCameraWarmupCounter() == 0);
    fixture.engine.ReturnToMainMenu();
    CHECK(fixture.scene->GetDay() == 0);
    CHECK(!fixture.scene->GetBsp()->IsLoaded());
    CHECK(fixture.engine.GetScriptEngine().GetState() == soft3d::ScriptState::Unloaded);
    CHECK(fixture.engine.GetMenuBackdrop()->IsLoaded());
}

void TestMapFinishAndRepeatedStartup()
{
    GameFixture fixture;
    auto checkFrameLifecycle = [&fixture] {
        CHECK(fixture.engine.GetControlMap().IsEnabled());
        CHECK(fixture.engine.IsPreUpdateEnabled());
        CHECK(fixture.engine.IsPrepareEnabled());
        CHECK(fixture.engine.GetFrameIntervalMicroseconds() == 58823);
        soft3d::Input probe;
        const auto actionKey = static_cast<soft3d::Key>(
            fixture.engine.GetControlMap().GetPrimaryBinding(4));
        probe.KeyDown(actionKey);
        CHECK(fixture.engine.GetControlMap().ActionFirstDown(probe, 4, true, true));
    };
    auto suppressFrameLifecycle = [&fixture] {
        fixture.engine.GetControlMap().SetEnabled(false);
        fixture.engine.GetControlMap().SetActionEnabled(4, false);
        fixture.engine.SetPreUpdateEnabled(false);
        fixture.engine.SetPrepareEnabled(false);
        fixture.engine.StartGameEngineTimer(30);
    };

    fixture.engine.StartNewGame();
    fixture.RunFrames(57);
    CHECK(fixture.scene->GetScriptName() == u".\\day1\\ep0");
    fixture.engine.GetScriptEngine().Unload();
    fixture.engine.GetScriptEngine().SetState(soft3d::ScriptState::Initialized);
    CHECK(fixture.scene->LoadMap(2008) == 0);
    CHECK(fixture.scene->GetMapProgress() == 0);
    CHECK(fixture.scene->GetTransitionStage() == 1);

    for (int frame = 0; frame < 40 && !fixture.scene->IsMapLoaded(); ++frame) {
        CHECK(fixture.engine.RunFrame());
    }
    CHECK(fixture.scene->IsMapLoaded());
    CHECK(fixture.engine.RunFrame());
    CHECK(fixture.scene->GetMapProgress() == 103);
    CHECK(fixture.engine.RunFrame());
    CHECK(fixture.scene->GetMapProgress() == -1);
    CHECK(fixture.scene->GetUnitManager()->IsMapReady());
    CHECK(fixture.scene->GetPlayer()->IsVisible());
    CHECK(fixture.scene->GetPlayer()->IsPresentationVisible());
    CHECK(!fixture.scene->GetPlayer()->IsFpsActive());
    CHECK(fixture.scene->GetCameraController()->GetMode() != game::CameraController::FirstPerson);
    CHECK(fixture.engine.GetScriptEngine().GetState() == soft3d::ScriptState::Running);

    fixture.RunFrames(40);
    CHECK(fixture.scene->GetTransitionStage() == 0);
    suppressFrameLifecycle();
    fixture.engine.ReturnToMainMenu();
    CHECK(!fixture.scene->GetBsp()->IsLoaded());
    CHECK(!fixture.scene->GetUnitManager()->IsMapReady());
    CHECK(fixture.engine.GetMenuBackdrop()->IsLoaded());
    CHECK(fixture.engine.GetMenuBackdrop()->GetCameraController().GetTime() == 0);
    checkFrameLifecycle();
    fixture.RunFrames(3);
    CHECK(fixture.engine.GetMenuBackdrop()->GetCameraController().GetTime() == 408);
    fixture.engine.ReturnToMainMenu();
    CHECK(fixture.engine.GetMenuBackdrop()->GetCameraController().GetTime() == 0);
    fixture.RunFrames(1);
    CHECK(fixture.engine.GetMenuBackdrop()->GetCameraController().GetTime() == 136);

    suppressFrameLifecycle();
    fixture.engine.StartNewGame();
    CHECK(fixture.scene->GetDay() == 1);
    CHECK(fixture.scene->IsDayIntroPending());
    CHECK(fixture.scene->GetUnitManager()->GetData().GetGameItemGroups().size() == 9);
    checkFrameLifecycle();
    fixture.engine.ReturnToMainMenu();
    CHECK(fixture.scene->GetDay() == 0);
    CHECK(fixture.engine.GetMenuBackdrop()->IsLoaded());
    checkFrameLifecycle();
}

void TestNextScriptAndDay1Fallback()
{
    {
        GameFixture fixture;
        fixture.engine.StartNewGame();
        fixture.RunFrames(57);
        fixture.scene->LoadNextLevel(0, 1010);
        CHECK(fixture.engine.RunFrame());
        CHECK(fixture.scene->GetScriptName() == u".\\day1\\ep1010");
        CHECK(!fixture.scene->IsNextLevelPending());
        CHECK(fixture.scene->GetMapId() == 2008);
        CHECK(fixture.scene->GetMapProgress() == 0);
    }
    {
        GameFixture fixture;
        fixture.engine.StartNewGame();
        fixture.engine.GetScriptEngine().Unload();
        fixture.scene->GetLicense()->SetCheckPolicy(game::LicenseCheckPolicy::OfflineAuthorized);
        CHECK(fixture.scene->LoadDay(2) == soft3d::S3D_OK);
        fixture.RunFrames(57);
        CHECK(fixture.scene->GetScriptName() == u".\\day2\\ep0");
        for (int frame = 0; frame < 40 && !fixture.scene->IsMapLoaded(); ++frame) {
            CHECK(fixture.engine.RunFrame());
        }
        CHECK(fixture.scene->IsMapLoaded());
        CHECK(fixture.scene->GetMapId() == 1001);
        CHECK(fixture.scene->IsUsingDay1Fallback());
        CHECK(fixture.scene->GetBsp()->IsLoaded());
        CHECK(fixture.scene->GetBsp()->GetDirectory() == u".\\day1\\");
    }
    {
        GameFixture fixture;
        fixture.engine.StartNewGame();
        fixture.engine.GetScriptEngine().Unload();
        fixture.scene->GetLicense()->SetCheckPolicy(game::LicenseCheckPolicy::OfflineAuthorized);
        CHECK(fixture.scene->LoadDay(4) == soft3d::S3D_OK);
        fixture.RunFrames(57);
        fixture.scene->LoadNextLevel(101, 101);
        for (int frame = 0; frame < 120 && !fixture.scene->IsMapLoaded(); ++frame) {
            CHECK(fixture.engine.RunFrame());
        }
        CHECK(fixture.scene->IsMapLoaded());
        CHECK(fixture.scene->GetMapId() == 101);
        CHECK(fixture.scene->GetScriptName() == u".\\day4\\ep0101");
        CHECK(fixture.scene->IsUsingDay1Fallback());
        CHECK(fixture.scene->GetBsp()->IsLoaded());
        CHECK(fixture.scene->GetBsp()->GetDirectory() == u".\\day1\\");
    }
    {
        GameFixture fixture;
        fixture.engine.StartNewGame();
        fixture.RunFrames(57);
        fixture.scene->LoadNextLevel(2009, 2009);
        for (int frame = 0; frame < 50 &&
             fixture.scene->GetUnitManager()->FindUnit(4, 10056) == nullptr; ++frame) {
            CHECK(fixture.engine.RunFrame());
        }
        CHECK(fixture.scene->GetScriptName() == u".\\day1\\ep2009");
        CHECK(fixture.scene->GetUnitManager()->FindUnit(4, 10056) != nullptr);
        CHECK(fixture.scene->GetUnitManager()->FindUnit(4, 10057) != nullptr);
    }
}

uint32_t HashFrame(const uint32_t* pixels)
{
    uint32_t hash = 2166136261U;
    for (std::size_t index = 0; index < 320 * 240; ++index) {
        hash ^= pixels[index];
        hash *= 16777619U;
    }
    return hash;
}

void TestStage3Commands()
{
    GameFixture fixture;
    auto& controller = *fixture.scene->GetCameraController();
    fixture.Execute(64, {Argument::Fixed(1), Argument::Fixed(2), Argument::Fixed(3),
                         Argument::Fixed(4), Argument::Fixed(5), Argument::Fixed(6)});
    CHECK(fixture.engine.GetCamera().GetPosition().x == 1);
    CHECK(fixture.engine.GetCamera().GetTarget().z == 6);
    CHECK(fixture.Execute(65, {Argument::Fixed(0x10000), Argument::Fixed(0x20000),
        Argument::Fixed(0x30000), Argument::Fixed(0x10000), Argument::Fixed(0x40000),
        Argument::Fixed(0x30000), Argument::Fixed(0x1000000)}, true) == 1);

    const std::vector<Argument> fixedMode = {
        Argument::Int(1), Argument::Fixed(0), Argument::Fixed(0), Argument::Fixed(0),
        Argument::Fixed(0), Argument::Fixed(0), Argument::Fixed(0x10000),
        Argument::Fixed(0), Argument::String("1000.spl"), Argument::Fixed(0),
        Argument::Bool(false), Argument::Short(0),
    };
    fixture.Execute(66, fixedMode);
    CHECK(controller.GetMode() == game::CameraController::FixedMode);
    CHECK_VEC(controller.GetPosition(), {0, 0, 0});
    CHECK_VEC(controller.GetTarget(), {0, 0, 0x10000});
    std::vector<Argument> pathMode = fixedMode;
    pathMode[0] = Argument::Int(5);
    pathMode[9] = Argument::Fixed(0x1e0000);
    fixture.Execute(66, pathMode);
    CHECK(controller.GetMode() == game::CameraController::Path);
    controller.Update();
    CHECK(controller.GetPathTime() == 136);
    CHECK(fixture.Execute(67, {}, true) == 0);
    for (int index = 1; index < 482; ++index) {
        controller.Update();
    }
    CHECK(fixture.Execute(67, {}, true) == 1);
    fixture.Execute(70);
    CHECK(controller.IsBound());
    fixture.Execute(68);
    CHECK(controller.IsBound());
    fixture.Execute(71, {Argument::Int(2), Argument::Fixed(0x10000)});
    CHECK(controller.GetShakeFrames() == 2);
    fixture.Execute(72, {Argument::Bool(true), Argument::Fixed(0x8000)});
    CHECK(controller.IsDirectFollow());

    CHECK(fixture.Execute(51, {Argument::Int(0), Argument::Int(0), Argument::Int(0),
                               Argument::Int(2)}, true) == 0);
    CHECK(fixture.engine.GetRenderer().GetActiveShader() == fixture.scene->GetFadeShader());
    fixture.RunFrames(3);
    CHECK(fixture.Execute(51, {Argument::Int(0), Argument::Int(0), Argument::Int(0),
                               Argument::Int(2)}, true) == 1);
    fixture.Execute(52, {Argument::Int(255), Argument::Int(255), Argument::Int(255),
                         Argument::Int(2)});
    fixture.RunFrames(3);
    CHECK(fixture.Execute(52, {Argument::Int(255), Argument::Int(255), Argument::Int(255),
                               Argument::Int(2)}, true) == 1);

    fixture.Execute(84, {Argument::String("7DaysPiano03"), Argument::Bool(true)});
    CHECK(!fixture.scene->GetAudio()->IsVoiceFinished(0));
    fixture.Execute(85);
    CHECK(fixture.scene->GetAudio()->IsVoiceFinished(0));
    fixture.scene->GetUnitManager()->SetRandomSeed(0);
    fixture.Execute(86, {Argument::Int(0), Argument::String("e_wind01"),
                         Argument::Int(2), Argument::Int(0)});
    fixture.scene->Update();
    CHECK(fixture.scene->GetEnvironmentChannel(0).nextDelay == 2);
    fixture.scene->Update();
    CHECK(fixture.scene->GetEnvironmentChannel(0).voice == 0);
    fixture.scene->Update();
    CHECK(fixture.scene->GetEnvironmentChannel(0).voice > 0);
    CHECK(fixture.scene->GetEnvironmentChannel(0).nextDelay == -1);
    fixture.scene->GetAudio()->StopAllSounds();
    fixture.scene->GetAudio()->SetGlobalVolume(0);
    for (int frame = 0; frame < 6 && fixture.scene->GetEnvironmentChannel(0).voice != -1;
         ++frame) {
        fixture.scene->Update();
    }
    CHECK(fixture.scene->GetEnvironmentChannel(0).voice == -1);
    fixture.scene->Update();
    fixture.scene->Update();
    CHECK(fixture.scene->GetEnvironmentChannel(0).voice == -1);
    fixture.scene->GetAudio()->SetGlobalVolume(255);
    fixture.Execute(87, {Argument::Int(0)});
    CHECK(fixture.scene->GetEnvironmentChannel(0).resourceCount == 0);
    fixture.Execute(88, {Argument::String("e_wind01")});
    fixture.Execute(89);
    for (int voice = 0; voice < 16; ++voice) {
        CHECK(fixture.scene->GetAudio()->IsVoiceFinished(voice));
    }
    fixture.Execute(90, {Argument::String("e_wind01"), Argument::Fixed(1),
                         Argument::Fixed(2), Argument::Fixed(3)});
    fixture.Execute(91);
    controller.SetMode(game::CameraController::FixedMode, {0x50000, 0x60000, 0x70000},
                       {0, 0, soft3d::fixedOne}, 0, nullptr, 0, false, 0);
    fixture.scene->SetUseCameraListener(true);
    fixture.scene->Update();
    CHECK_VEC(fixture.scene->GetAudio()->GetListenerPosition(), {0x50000, 0x60000, 0x70000});
    fixture.scene->SetUseCameraListener(false);
    fixture.scene->Update();
    CheckVec(fixture.scene->GetAudio()->GetListenerPosition(),
             fixture.scene->GetPlayer()->GetPosition(), __LINE__);

    fixture.Execute(98, {Argument::Short(3), Argument::Bool(true)});
    CHECK(fixture.Execute(99, {Argument::Short(3)}, true) == 1);
    fixture.Execute(100, {Argument::Short(255), Argument::Short(128), Argument::Short(64),
                          Argument::Fixed(0x10000), Argument::Fixed(0x20000)});
    CHECK(fixture.engine.GetRenderer().GetActiveShader() ==
          &fixture.engine.GetRenderer().GetRaster().GetFogShader());
    CHECK(fixture.scene->GetBsp()->GetFogColorPacked() == 0xfc08);
    fixture.Execute(100, {Argument::Short(0), Argument::Short(0), Argument::Short(0),
                          Argument::Fixed(0), Argument::Fixed(0)});
    CHECK(fixture.engine.GetRenderer().GetActiveShader() ==
          &fixture.engine.GetRenderer().GetRaster().GetBasicShader());
    CHECK(fixture.scene->GetBsp()->GetFogColorPacked() == 0xfc08);
    fixture.Execute(103, {Argument::Int(1)});
    CHECK(fixture.engine.GetRenderer().GetActiveShader() == fixture.scene->GetGrayShader());
    fixture.Execute(103, {Argument::Int(2)});
    CHECK(fixture.engine.GetRenderer().GetActiveShader() == fixture.scene->GetMotionBlurShader());
    fixture.Execute(103, {Argument::Int(7)});
    CHECK(fixture.engine.GetRenderer().GetActiveShader() == fixture.scene->GetBlindShader());
    fixture.Execute(103, {Argument::Int(8)});
    CHECK(fixture.engine.GetRenderer().GetActiveShader() == fixture.scene->GetTwistShader());
    fixture.Execute(103, {Argument::Int(0)});
    CHECK(fixture.engine.GetRenderer().GetActiveShader() ==
          &fixture.engine.GetRenderer().GetRaster().GetBasicShader());

    fixture.Execute(117, {Argument::Fixed(0), Argument::Fixed(0), Argument::Fixed(0x10000)});
    CHECK(fixture.scene->GetPlayer()->GetObject(0)->GetAxisZ().z == 0x10000);
    fixture.Execute(121, {Argument::Fixed(0x10000), Argument::Fixed(0x20000),
                          Argument::Fixed(0x30000)});
    CHECK_VEC(fixture.scene->GetPlayer()->GetPosition(), {0x10000, 0x20000, 0x30000});
}

void TestMapResetAndDoorZero()
{
    GameFixture fixture;
    fixture.engine.StartNewGame();
    fixture.RunFrames(57);
    fixture.engine.GetScriptEngine().Unload();
    fixture.engine.GetScriptEngine().SetState(soft3d::ScriptState::Initialized);
    game::Player* player = fixture.scene->GetPlayer();
    player->SetPosition({0x10000, 0x20000, 0x30000});
    player->SetHealth(37);
    player->SetUsedItem(42);
    player->SetAttacksDisabled(true);
    player->BeginQTE(0, 1, 1);
    player->Update();
    CHECK(player->GetQteResult() == 0);
    player->EnterFPS();
    CHECK(player->IsFpsActive());
    player->SetVisible(false);
    const soft3d::Fixed halfHeight =
        (player->GetLocalBounds().maximum.y - player->GetLocalBounds().minimum.y) >> 1;
    fixture.scene->SetLoadMapParams(0, {0x40000, 0x50000, 0x60000},
                                    {0, 0, soft3d::fixedOne}, 0);
    fixture.scene->BeginMapLoad();
    CHECK(player->IsNavigationEnabled());
    CHECK(fixture.scene->LoadMap(2008) == 0);
    CHECK_VEC(fixture.scene->GetCameraController()->GetDesiredTarget(), {0x10000, 0x20000, 0x30000});
    CHECK_VEC(fixture.scene->GetCameraController()->GetTarget(),
              {0x10000, 0x20000 + halfHeight, 0x30000 - 0x80000});
    CHECK_VEC(fixture.scene->GetCameraController()->GetPosition(), {0x10000, 0x20000, 0x20000});
    CHECK(player->IsNavigationEnabled());
    CHECK(!player->IsVisible());
    CHECK(!player->IsPresentationVisible());
    for (int frame = 0; frame < 50 && fixture.scene->GetMapProgress() != -1; ++frame) {
        CHECK(fixture.engine.RunFrame());
    }
    CHECK(fixture.scene->GetMapProgress() == -1);
    CHECK(player->GetHealth() == 37);
    CHECK(!player->IsFpsActive());
    CHECK(player->GetCurrentStateId() == game::PlayerStand);
    CHECK(!player->IsVisible());
    CHECK(player->IsPresentationVisible());
    CHECK(player->GetUsedItem() == 0);
    CHECK(player->GetQteResult() == -1);
    CHECK(!player->AreAttacksDisabled());
    CHECK(!player->IsUsedItemHealing());
    player->ToggleUsedItemHealing();
    player->ResetForMap();
    CHECK(player->IsUsedItemHealing());
}

void TestNextLevelClearsFpsReturn()
{
    GameFixture fixture;
    fixture.engine.StartNewGame();
    fixture.RunFrames(57);
    game::Player* player = fixture.scene->GetPlayer();
    player->EnterFPS();
    player->BeginHide({0x10000, 0x20000, 0x30000}, {0, 0, soft3d::fixedOne},
                      -1, 0x9999, 0xcccc);
    CHECK(player->GetCurrentStateId() == game::PlayerHide);
    fixture.scene->LoadNextLevel(0, 1010);
    CHECK(!player->IsFpsActive());
    player->ExitHide();
    CHECK(player->GetCurrentStateId() == game::PlayerStand);
    CHECK(!player->IsFpsActive());
}

void TestTransitionFogGate()
{
    const auto run = [](bool enableFog) {
        GameFixture fixture;
        fixture.engine.StartNewGame();
        fixture.RunFrames(57);
        fixture.engine.GetScriptEngine().Unload();
        fixture.engine.GetScriptEngine().SetState(soft3d::ScriptState::Initialized);
        fixture.scene->SetLoadMapParams(1, {0x10000, 0x20000, 0x30000},
                                        {0, 0, soft3d::fixedOne}, 0);
        CHECK(fixture.scene->LoadMap(2008) == 0);
        fixture.RunFrames(28);
        CHECK(fixture.scene->GetTransitionStage() == 3);
        CHECK(fixture.scene->GetTransitionTimer() == 28);
        CHECK(!fixture.scene->GetPlayer()->IsNavigationEnabled());
        CHECK(fixture.scene->GetPlayer()->IsVisible());
        if (enableFog) {
            fixture.Execute(100, {Argument::Short(255), Argument::Short(128), Argument::Short(64),
                                  Argument::Fixed(0x10000), Argument::Fixed(0x20000)});
            CHECK(fixture.engine.GetRenderer().GetActiveShader() ==
                  &fixture.engine.GetRenderer().GetRaster().GetFogShader());
        }
        fixture.RunFrames(3);
        CHECK(fixture.scene->GetTransitionStage() == 4);
        CHECK(fixture.scene->GetTransitionTimer() == 31);
        if (enableFog) {
            CHECK(!fixture.scene->GetFadeShader()->IsActive());
            CHECK(fixture.engine.GetRenderer().GetActiveShader() ==
                  &fixture.engine.GetRenderer().GetRaster().GetFogShader());
        } else {
            CHECK(fixture.scene->GetFadeShader()->IsActive());
            CHECK(!fixture.scene->GetFadeShader()->IsCompleted());
            CHECK(fixture.engine.GetRenderer().GetActiveShader() == fixture.scene->GetFadeShader());
        }
        fixture.RunFrames(5);
        CHECK(fixture.scene->GetTransitionStage() == 0);
        CHECK(fixture.scene->GetTransitionTimer() == 0);
    };
    run(false);
    run(true);
}

void TestNonstandardAndModelLessDoorTransitions()
{
    for (int door : {-1, 9, 10, 0x10003}) {
        GameFixture fixture;
        fixture.engine.StartNewGame();
        fixture.RunFrames(57);
        fixture.engine.GetScriptEngine().Unload();
        fixture.engine.GetScriptEngine().SetState(soft3d::ScriptState::Initialized);
        fixture.scene->SetLoadMapParams(door, {0x10000, 0x20000, 0x30000},
                                        {0, 0, soft3d::fixedOne}, 0);
        CHECK(fixture.scene->LoadMap(2008) == 0);
        if (door == 0x10003) {
            CHECK(fixture.scene->GetSpecialDoorIndex() == 3);
            CHECK(fixture.scene->GetGameUi()->GetSubtitleTextId() == 0);
        } else {
            CHECK(fixture.scene->GetSpecialDoorIndex() == -1);
        }
        CHECK(!fixture.scene->GetGameUi()->IsSubtitleActive());
        fixture.RunFrames(8);
        CHECK(fixture.scene->GetTransitionStage() == 2);
        CHECK(fixture.scene->GetDoorModel()->GetObjectCount() == 0);
        fixture.RunFrames(16);
        CHECK(fixture.scene->GetTransitionStage() == 3);
        CHECK(fixture.scene->GetSpecialDoorIndex() == -1);
        CHECK(!fixture.scene->GetGameUi()->IsSubtitleActive());
        fixture.RunFrames(12);
        CHECK(fixture.scene->GetTransitionStage() == 0);
        CHECK(fixture.scene->GetTransitionTimer() == 0);
    }
}

void TestAllDayResourceSelection()
{
    GameFixture fixture;
    fixture.scene->GetLicense()->SetCheckPolicy(game::LicenseCheckPolicy::OfflineAuthorized);
    static constexpr std::size_t groupCounts[] = {9, 13, 13, 18, 14, 4, 3};
    for (int day = 1; day <= 7; ++day) {
        fixture.scene->GetUnitManager()->SetPaused(true);
        fixture.scene->GetGameUi()->SetInteractionPrompt(17);
        CHECK(fixture.scene->LoadDay(day) == soft3d::S3D_OK);
        CHECK(fixture.scene->GetDay() == day);
        CHECK(fixture.scene->GetUnitManager()->GetData().GetGameItemGroups().size() ==
              groupCounts[day - 1]);
        CHECK(fixture.engine.GetBaseFont()->GetCount() != 0);
        CHECK(fixture.scene->GetGameUi()->GetInteractionPrompt() == -1);
        CHECK(!fixture.scene->GetUnitManager()->IsPaused());
        CHECK(*fixture.scene->GetUnitManager()->GetRandomState() == 0);
    }
}

void TestDoorTransitionFrames()
{
    GameFixture fixture;
    fixture.engine.StartNewGame();
    fixture.RunFrames(57);
    fixture.engine.GetScriptEngine().Unload();
    fixture.engine.GetScriptEngine().SetState(soft3d::ScriptState::Initialized);
    fixture.scene->SetLoadMapParams(1, {0x10000, 0x20000, 0x30000},
                                    {0, 0, soft3d::fixedOne}, 0);
    CHECK(fixture.scene->LoadMap(2008) == 0);
    fixture.RunFrames(7);
    CHECK(fixture.scene->GetTransitionStage() == 1);
    CHECK(fixture.scene->GetDoorModel()->GetObjectCount() == 0);
    fixture.RunFrames(1);
    CHECK(fixture.scene->GetTransitionStage() == 2);
    CHECK(fixture.scene->GetTransitionTimer() == 8);
    CHECK(fixture.scene->GetDoorModel()->GetObjectCount() == 1);
    CHECK(fixture.scene->GetDoorModel()->GetAnimation() != nullptr);
    CHECK(fixture.scene->GetDoorModel()->GetObject(0)->GetMaterialTexture(0) != nullptr);
    CHECK(!fixture.scene->GetDoorModel()->GetObject(0)->IsLightingEnabled());
    fixture.RunFrames(16);
    CHECK(fixture.scene->GetTransitionStage() == 3);
    CHECK(fixture.scene->GetTransitionTimer() == 24);
    CHECK_VEC(fixture.scene->GetPlayer()->GetPosition(), {0x10000, 0x20000, 0x30000});
    fixture.RunFrames(4);
    CHECK(fixture.scene->GetTransitionStage() == 3);
    CHECK(fixture.scene->GetTransitionTimer() == 28);
    fixture.RunFrames(3);
    CHECK(fixture.scene->GetTransitionStage() == 4);
    CHECK(fixture.scene->GetTransitionTimer() == 31);
    fixture.RunFrames(5);
    CHECK(fixture.scene->GetTransitionStage() == 0);
    CHECK(fixture.scene->GetTransitionTimer() == 0);
}

void ReachGameOverInputStage(GameFixture& fixture)
{
    fixture.engine.StartNewGame();
    fixture.RunFrames(56);
    fixture.scene->SetGameOverStage(2);
    fixture.RunFrames(1);
    CHECK(fixture.scene->GetGameOverStage() == 2);
    CHECK(fixture.scene->GetInkShader()->IsActive());
    for (int frame = 0; frame < 24 && fixture.scene->GetGameOverStage() != 3; ++frame) {
        fixture.RunFrames(1);
    }
    CHECK(fixture.scene->GetGameOverStage() == 3);
    auto* player = fixture.scene->GetPlayer();
    CHECK(player->IsDead() && !player->IsDeathComplete());

    auto* ui = fixture.scene->GetGameUi();
    const soft3d::SdtElement& gameOver = ui->GetData().states[7].elements[3];
    const soft3d::SdtVisual* visual = ui->GetVisual(gameOver.visualIndex);
    CHECK(visual != nullptr && !visual->hidden);

    ui->SetSubtitle(true, 24);
    fixture.engine.GetRenderer().Clear(0x1234);
    const auto* pixels = reinterpret_cast<const uint32_t*>(
        fixture.engine.GetRenderer().GetCurrentTexture()->GetPixels());
    const std::vector<uint32_t> before(pixels, pixels + 320 * 240);
    ui->Render(0);
    CHECK(std::equal(before.begin(), before.end(), pixels));
}

void TestGameOverDeathStateThree()
{
    {
        GameFixture fixture;
        ReachGameOverInputStage(fixture);
        fixture.engine.GetInput().KeyDown(soft3d::Key::Number7);
        fixture.engine.GetInput().KeyUp(soft3d::Key::Number7);
        fixture.RunFrames(1);
        CHECK(fixture.scene->GetGameOverStage() == 3);
        CHECK(!fixture.scene->IsDayIntroPending());

        fixture.engine.GetInput().KeyDown(soft3d::Key::Number6);
        fixture.engine.GetInput().KeyUp(soft3d::Key::Number6);
        fixture.RunFrames(1);
        CHECK(fixture.scene->GetGameOverStage() == 0);
        CHECK(!fixture.scene->GetPlayer()->IsDead());
        CHECK(fixture.scene->IsDayIntroPending());
        CHECK(fixture.scene->GetDay() == 1);
    }
    for (soft3d::Key key : {soft3d::Key::SoftRight, soft3d::Key::Number9}) {
        GameFixture fixture;
        ReachGameOverInputStage(fixture);
        fixture.engine.GetInput().KeyDown(key);
        fixture.engine.GetInput().KeyUp(key);
        fixture.RunFrames(1);
        CHECK(fixture.scene->GetGameOverStage() == 0);
        CHECK(!fixture.scene->GetPlayer()->IsDead());
        CHECK(!fixture.engine.IsInGame());
    }
}

void TestDayTitlesAndGameOver()
{
    {
        GameFixture fixture;
        fixture.engine.SetLanguage(0);
        fixture.engine.SetInGame(true);
        fixture.engine.ActivateMenuDialog(6);
        auto* alternateResource = static_cast<soft3d::TextureRes*>(
            fixture.engine.GetResourceManager().GetResource(soft3d::ResourceTexture, 3,
                                                             u"7nd_a", u".\\ui\\"));
        auto* normalResource = static_cast<soft3d::TextureRes*>(
            fixture.engine.GetResourceManager().GetResource(soft3d::ResourceTexture, 3,
                                                             u"7nd", u".\\ui\\"));
        CHECK(alternateResource != nullptr && normalResource != nullptr);
        CHECK(alternateResource->GetTexture() != nullptr && normalResource->GetTexture() != nullptr);
        fixture.scene->GetLicense()->SetCheckPolicy(game::LicenseCheckPolicy::OfflineAuthorized);
        CHECK(fixture.scene->LoadDay(7) == soft3d::S3D_OK);
        fixture.RunFrames(1);
        const uint32_t alternate = HashFrame(fixture.engine.GetVideo().GetBackBufferPtr());
        CHECK(alternate == 0x84f3b875);
        fixture.scene->SetEventFlag(699);
        CHECK(fixture.scene->LoadDay(7) == soft3d::S3D_OK);
        fixture.RunFrames(1);
        const uint32_t normal = HashFrame(fixture.engine.GetVideo().GetBackBufferPtr());
        CHECK(normal == 0x506a0bad);
        CHECK(alternate != normal);
    }
    {
        GameFixture fixture;
        fixture.engine.StartNewGame();
        fixture.RunFrames(56);
        fixture.scene->SetGameOverStage(2);
        fixture.RunFrames(1);
        CHECK(fixture.scene->GetGameOverStage() == 2);
        CHECK(fixture.scene->GetInkShader()->IsActive());
        CHECK(fixture.engine.GetRenderer().GetActiveShader() == fixture.scene->GetInkShader());
        for (int frame = 0; frame < 24 && fixture.scene->GetGameOverStage() != 3; ++frame) {
            fixture.RunFrames(1);
        }
        CHECK(fixture.scene->GetGameOverStage() == 3);
        fixture.engine.GetInput().KeyDown(soft3d::Key::Accept);
        fixture.engine.GetInput().KeyUp(soft3d::Key::Accept);
        fixture.RunFrames(1);
        CHECK(fixture.scene->GetGameOverStage() == 0);
        CHECK(fixture.scene->IsDayIntroPending());
        CHECK(fixture.scene->GetDay() == 1);
        CHECK(fixture.scene->GetUnitManager()->GetMapId() == -1);
        CHECK(fixture.scene->GetPlayer()->GetHealth() == 100);
        CHECK(!fixture.scene->GetUnitManager()->IsPaused());
    }
}

void Click(GameFixture& fixture, soft3d::Key key)
{
    fixture.engine.GetInput().KeyDown(key);
    fixture.engine.GetInput().KeyUp(key);
    fixture.RunFrames(1);
}

void EnterDebugText(GameFixture& fixture, const std::string& text)
{
    game::DebugConsole* console = fixture.scene->GetDebugConsole();
    if (!console->IsActive()) Click(fixture, soft3d::Key::Hash);
    for (const char value : text) {
        CHECK(value == ' ' || (value >= '0' && value <= '9'));
        const int selection = value == ' ' ? 0 : value - '0' + 1;
        for (int index = 0; index < selection; ++index) Click(fixture, soft3d::Key::Down);
        CHECK(console->GetSelection() == selection);
        Click(fixture, soft3d::Key::Right);
    }
    Click(fixture, soft3d::Key::Accept);
}

void TestDebugConsole()
{
    {
        GameFixture fixture;
        fixture.engine.StartNewGame();
        fixture.RunFrames(83);
        fixture.scene->SetDebugConsoleEnabled(true);
        game::DebugConsole* console = fixture.scene->GetDebugConsole();
        CHECK(!console->IsActive());
        Click(fixture, soft3d::Key::Hash);
        CHECK(console->IsActive());
        CHECK(console->GetSelection() == 0);
        Click(fixture, soft3d::Key::Up);
        CHECK(console->GetSelection() == 10);
        Click(fixture, soft3d::Key::Down);
        CHECK(console->GetSelection() == 0);
        Click(fixture, soft3d::Key::Down);
        CHECK(console->GetSelection() == 1);
        Click(fixture, soft3d::Key::Hash);
        CHECK(!console->IsActive());
        Click(fixture, soft3d::Key::Hash);
        CHECK(console->IsActive());
        CHECK(console->GetSelection() == 0);
        for (int index = 0; index < 8; ++index) {
            Click(fixture, soft3d::Key::Down);
            Click(fixture, soft3d::Key::Right);
        }
        CHECK(console->GetEnteredCount() == 7);
        fixture.engine.GetRenderer().SelectShader(&fixture.engine.GetRenderer().GetRaster().GetBasicShader());
        fixture.RunFrames(1);
        const uint32_t first = HashFrame(fixture.engine.GetVideo().GetBackBufferPtr());
        fixture.RunFrames(1);
        CHECK(console->GetFrameCounter() > 0);
        Click(fixture, soft3d::Key::Left);
        CHECK(console->GetEnteredCount() == 6);
        EnterDebugText(fixture, " ");
        CHECK(!console->IsActive());
        const uint32_t closed = HashFrame(fixture.engine.GetVideo().GetBackBufferPtr());
        CHECK(first != closed);
    }
    {
        GameFixture fixture;
        fixture.engine.StartNewGame();
        fixture.RunFrames(83);
        fixture.scene->SetDebugConsoleEnabled(true);
        fixture.scene->GetPlayer()->SetHealth(1);
        EnterDebugText(fixture, " ");
        CHECK(fixture.scene->GetPlayer()->GetHealth() == fixture.scene->GetPlayer()->GetMaxHealth());
    }
    {
        GameFixture fixture;
        fixture.engine.StartNewGame();
        fixture.RunFrames(83);
        fixture.scene->SetDebugConsoleEnabled(true);
        EnterDebugText(fixture, "  ");
        CHECK(fixture.scene->GetPlayer()->GetHealth() == 1);
    }
    {
        GameFixture fixture;
        fixture.engine.StartNewGame();
        fixture.RunFrames(83);
        fixture.scene->SetDebugConsoleEnabled(true);
        EnterDebugText(fixture, "03");
        CHECK(fixture.scene->GetPlayer()->GetWeapon() == 3);
    }
    {
        GameFixture fixture;
        fixture.engine.StartNewGame();
        fixture.RunFrames(83);
        fixture.scene->SetDebugConsoleEnabled(true);
        const bool old = fixture.scene->GetPlayer()->IsUsedItemHealing();
        EnterDebugText(fixture, "   ");
        CHECK(fixture.scene->GetPlayer()->IsUsedItemHealing() != old);
    }
    {
        GameFixture fixture;
        fixture.engine.StartNewGame();
        fixture.RunFrames(83);
        fixture.scene->SetDebugConsoleEnabled(true);
        EnterDebugText(fixture, " 5");
        CHECK(fixture.scene->GetPlayer()->HasItem(5));
    }
    {
        GameFixture fixture;
        fixture.engine.StartNewGame();
        fixture.RunFrames(83);
        fixture.scene->SetDebugConsoleEnabled(true);
        game::DebugConsole* console = fixture.scene->GetDebugConsole();
        EnterDebugText(fixture, "2008");
        CHECK(console->GetSpawnPosition().x == fixture.scene->GetSpawnPosition().x);
        CHECK(console->GetSpawnPosition().y == fixture.scene->GetSpawnPosition().y);
        CHECK(console->GetSpawnPosition().z == fixture.scene->GetSpawnPosition().z);
        CHECK(console->GetSpawnDirection().x == fixture.scene->GetSpawnDirection().x);
        CHECK(console->GetSpawnDirection().y == fixture.scene->GetSpawnDirection().y);
        CHECK(console->GetSpawnDirection().z == fixture.scene->GetSpawnDirection().z);
        CHECK(fixture.scene->GetNextMapId() == 2008);
        CHECK(fixture.scene->GetNextEpisodeId() == 2008);
        CHECK(!fixture.scene->IsNextLevelPending());
    }
    {
        GameFixture fixture;
        fixture.engine.StartNewGame();
        fixture.RunFrames(83);
        fixture.scene->SetDebugConsoleEnabled(true);
        game::DebugConsole* console = fixture.scene->GetDebugConsole();
        CHECK(!console->LoadMapSpawn(6999));
        EnterDebugText(fixture, "0100");
        CHECK(fixture.scene->GetNextMapId() == 0);
        EnterDebugText(fixture, "7000");
        CHECK(fixture.scene->GetNextMapId() == 0);
        CHECK(!fixture.scene->IsNextLevelPending());
    }
    {
        GameFixture fixture;
        fixture.engine.StartNewGame();
        fixture.RunFrames(83);
        fixture.scene->SetDebugConsoleEnabled(true);
        fixture.scene->SetEventFlag(42);
        fixture.scene->SetEventFlag(1000);
        fixture.scene->SetEventFlag(1001);
        fixture.scene->SetEventFlag(1002);
        EnterDebugText(fixture, "  1");
        CHECK(fixture.scene->GetDay() == 1);
        CHECK(!fixture.scene->GetEventFlag(42));
        CHECK(fixture.scene->GetEventFlag(1000));
        CHECK(fixture.scene->GetEventFlag(1001));
        CHECK(fixture.scene->GetEventFlag(1002));
    }
    {
        GameFixture fixture;
        fixture.engine.StartNewGame();
        fixture.RunFrames(83);
        fixture.scene->SetDebugConsoleEnabled(true);
        EnterDebugText(fixture, "  2");
        CHECK(fixture.scene->GetDay() == 2);
        CHECK(fixture.scene->IsDayIntroPending());
    }
    {
        GameFixture fixture;
        fixture.engine.StartNewGame();
        fixture.RunFrames(83);
        game::DebugConsole* console = fixture.scene->GetDebugConsole();
        Click(fixture, soft3d::Key::Hash);
        CHECK(!console->IsActive());
        CHECK(fixture.scene->GetPlayer()->GetHealth() > 1);
    }
}

} // namespace

int main()
{
    try {
        TestCallbackTableAndCommands();
        TestStage15Commands();
        TestRealNewGameHandshake();
        TestMapFinishAndRepeatedStartup();
        TestNextScriptAndDay1Fallback();
        TestStage3Commands();
        TestMapResetAndDoorZero();
        TestNextLevelClearsFpsReturn();
        TestTransitionFogGate();
        TestNonstandardAndModelLessDoorTransitions();
        TestAllDayResourceSelection();
        TestDoorTransitionFrames();
        TestDayTitlesAndGameOver();
        TestGameOverDeathStateThree();
        TestDebugConsole();
        std::cout << "game scene tests passed\n";
        return 0;
    } catch (const std::exception& error) {
        std::cerr << error.what() << '\n';
        return 1;
    }
}
