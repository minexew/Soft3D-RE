#include "game/GameSI.hpp"
#include "game/Player.hpp"
#include "game/Scene.hpp"
#include "platform/dummy/DummyVideoBackend.hpp"
#include "platform/sdl/SdlInput.hpp"

#include <SDL3/SDL.h>

#include <iostream>
#include <memory>
#include <stdexcept>
#include <string>

namespace {

void Check(bool condition, int line)
{
    if (!condition) {
        throw std::runtime_error("check failed at line " + std::to_string(line));
    }
}

#define CHECK(condition) Check((condition), __LINE__)

class TestClock final : public soft3d::EngineClock {
public:
    uint32_t NowMicroseconds() override { return 0; }
    void SleepMicroseconds(uint32_t) override {}
};

struct GameFixture {
    GameFixture() : engine(MakeConfig())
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
        hooks.returnToMenu = [this] { scene->ReturnToMainMenu(); };
        engine.SetGameplayHooks(std::move(hooks));
        engine.Start();
    }

    ~GameFixture() { engine.SetScriptInterface(nullptr); }

    static soft3d::EngineConfig MakeConfig()
    {
        soft3d::EngineConfig config;
        config.clock = std::make_unique<TestClock>();
        config.videoBackend = std::make_unique<soft3d::platform::DummyVideoBackend>();
        return config;
    }

    void RunFrames(int count)
    {
        for (int index = 0; index < count; ++index) CHECK(engine.RunFrame());
    }

    void LoadRealMap()
    {
        engine.StartNewGame();
        RunFrames(57);
        engine.GetScriptEngine().Unload();
        engine.GetScriptEngine().SetState(soft3d::ScriptState::Initialized);
        CHECK(scene->LoadMap(2008) == 0);
        for (int frame = 0; frame < 80 &&
             (scene->GetMapProgress() != -1 || scene->GetTransitionStage() != 0); ++frame) {
            RunFrames(1);
        }
        CHECK(scene->GetMapProgress() == -1);
        CHECK(scene->GetTransitionStage() == 0);
        scene->GetPlayer()->ChangeState(game::PlayerStand);
        scene->GetCameraController()->Reset();
        scene->GetCameraController()->SetInstant(true);
        for (int action = 1; action <= 7; ++action) {
            engine.GetControlMap().SetActionEnabled(action, true);
        }
        engine.GetControlMap().SetEnabled(true);
        engine.SetPreUpdateEnabled(true);
        engine.SetInGame(true);
    }

    soft3d::GameEngine engine;
    game::Scene* scene = nullptr;
    std::unique_ptr<game::GameSI> gameInterface;
};

void PushKey(SDL_EventType type, SDL_Keycode key, bool repeat = false)
{
    SDL_Event event{};
    event.type = type;
    event.key.type = type;
    event.key.timestamp = 0;
    event.key.key = key;
    event.key.scancode = SDL_GetScancodeFromKey(key, nullptr);
    event.key.down = type == SDL_EVENT_KEY_DOWN;
    event.key.repeat = repeat;
    CHECK(SDL_PushEvent(&event));
}

void DrainToInput(GameFixture& fixture, soft3d::platform::SdlInput& sdlInput,
                  int controlOrientation = 0)
{
    SDL_Event event{};
    while (SDL_PollEvent(&event)) {
        sdlInput.ProcessEvent(fixture.engine.GetInput(), event, controlOrientation);
    }
}

void StepFrame(GameFixture& fixture, soft3d::platform::SdlInput& sdlInput)
{
    DrainToInput(fixture, sdlInput);
    sdlInput.UpdateHeld(fixture.engine.GetInput());
    CHECK(fixture.engine.RunFrame());
}

void ResetToWeapon3Stand(GameFixture& fixture, soft3d::platform::SdlInput& sdlInput)
{
    DrainToInput(fixture, sdlInput);
    sdlInput.Clear();
    fixture.engine.GetInput().ClearKey();
    auto* player = fixture.scene->GetPlayer();
    player->PrepareWeapon(fixture.scene->GetUnitManager()->GetData(), 3);
    player->SetWeapon(3);
    player->ChangeState(game::PlayerStand);
    fixture.engine.GetControlMap().SetBinding(
        5, static_cast<uint32_t>(soft3d::Key::Number6));
    CHECK(fixture.engine.GetControlMap().GetPrimaryBinding(5) ==
          static_cast<uint32_t>(soft3d::Key::Accept));
    StepFrame(fixture, sdlInput);
    CHECK(player->GetCurrentStateId() == game::PlayerStand);
}

void TestMusketHoldChargeAndShot()
{
    GameFixture fixture;
    fixture.LoadRealMap();
    soft3d::platform::SdlInput sdlInput;
    ResetToWeapon3Stand(fixture, sdlInput);
    auto* player = fixture.scene->GetPlayer();
    auto& input = fixture.engine.GetInput();

    PushKey(SDL_EVENT_KEY_DOWN, SDLK_SPACE);
    StepFrame(fixture, sdlInput);
    CHECK(player->GetCurrentStateId() == game::PlayerStand);
    CHECK(input.IsKeyDown(soft3d::Key::Accept));
    CHECK(!input.IsKeyPress(soft3d::Key::Accept));
    CHECK(input.GetRepeatCount(soft3d::Key::Accept) == 0);

    for (int frame = 1; frame <= 5; ++frame) {
        StepFrame(fixture, sdlInput);
        CHECK(player->GetCurrentStateId() == game::PlayerStand);
        CHECK(!input.IsKeyPress(soft3d::Key::Accept));
        CHECK(input.GetRepeatCount(soft3d::Key::Accept) == frame);
    }

    StepFrame(fixture, sdlInput);
    CHECK(player->GetCurrentStateId() == game::PlayerAttackC1);
    CHECK(input.IsKeyPress(soft3d::Key::Accept));
    CHECK(input.IsKeyDown(soft3d::Key::Accept));

    int guard = 0;
    while (player->GetCurrentStateId() == game::PlayerAttackC1 && guard < 240) {
        StepFrame(fixture, sdlInput);
        ++guard;
        CHECK(player->GetCurrentStateId() == game::PlayerAttackC1 ||
              player->GetCurrentStateId() == game::PlayerAttackC2);
    }
    CHECK(player->GetCurrentStateId() == game::PlayerAttackC2);

    PushKey(SDL_EVENT_KEY_UP, SDLK_SPACE);
    guard = 0;
    bool reenteredC1 = false;
    while (player->GetCurrentStateId() != game::PlayerStand && guard < 600) {
        StepFrame(fixture, sdlInput);
        ++guard;
        if (player->GetCurrentStateId() == game::PlayerAttackC1) reenteredC1 = true;
    }
    CHECK(player->GetCurrentStateId() == game::PlayerStand);
    CHECK(!reenteredC1);
    for (int frame = 0; frame < 10; ++frame) {
        StepFrame(fixture, sdlInput);
        CHECK(player->GetCurrentStateId() == game::PlayerStand);
    }
}

void TestMusketTapUsesClick()
{
    GameFixture fixture;
    fixture.LoadRealMap();
    soft3d::platform::SdlInput sdlInput;
    auto* player = fixture.scene->GetPlayer();

    ResetToWeapon3Stand(fixture, sdlInput);
    PushKey(SDL_EVENT_KEY_DOWN, SDLK_6);
    for (int frame = 0; frame < 3; ++frame) {
        StepFrame(fixture, sdlInput);
        CHECK(player->GetCurrentStateId() == game::PlayerStand);
    }
    PushKey(SDL_EVENT_KEY_UP, SDLK_6);
    StepFrame(fixture, sdlInput);
    CHECK(player->GetCurrentStateId() == game::PlayerAttackA1);
    CHECK(fixture.engine.GetInput().IsKeyUp(soft3d::Key::Number6));

    ResetToWeapon3Stand(fixture, sdlInput);
    PushKey(SDL_EVENT_KEY_DOWN, SDLK_SPACE);
    PushKey(SDL_EVENT_KEY_UP, SDLK_SPACE);
    StepFrame(fixture, sdlInput);
    CHECK(player->GetCurrentStateId() == game::PlayerAttackA1);
    CHECK(fixture.engine.GetInput().IsKeyUp(soft3d::Key::Accept));

    ResetToWeapon3Stand(fixture, sdlInput);
    PushKey(SDL_EVENT_KEY_DOWN, SDLK_SPACE);
    for (int frame = 0; frame < 3; ++frame) StepFrame(fixture, sdlInput);
    CHECK(player->GetCurrentStateId() == game::PlayerStand);
    PushKey(SDL_EVENT_KEY_UP, SDLK_SPACE);
    StepFrame(fixture, sdlInput);
    CHECK(player->GetCurrentStateId() == game::PlayerAttackA1);
}

void TestChargeWhileMovingWithOsRepeatSteering()
{
    GameFixture fixture;
    fixture.LoadRealMap();
    soft3d::platform::SdlInput sdlInput;
    ResetToWeapon3Stand(fixture, sdlInput);
    auto* player = fixture.scene->GetPlayer();
    auto& input = fixture.engine.GetInput();

    PushKey(SDL_EVENT_KEY_DOWN, SDLK_W);
    for (int frame = 0; frame < 10; ++frame) {
        if (frame > 0) PushKey(SDL_EVENT_KEY_DOWN, SDLK_W, true);
        StepFrame(fixture, sdlInput);
    }
    CHECK(player->GetCurrentStateId() == game::PlayerRun);
    CHECK(input.IsKeyDown(soft3d::Key::Up));

    PushKey(SDL_EVENT_KEY_DOWN, SDLK_SPACE);
    for (int repeat = 0; repeat < 3; ++repeat) PushKey(SDL_EVENT_KEY_DOWN, SDLK_W, true);
    StepFrame(fixture, sdlInput);
    CHECK(player->GetCurrentStateId() == game::PlayerRun);
    CHECK(input.GetRepeatCount(soft3d::Key::Accept) == 0);

    for (int frame = 1; frame <= 5; ++frame) {
        PushKey(SDL_EVENT_KEY_DOWN, SDLK_W, true);
        PushKey(SDL_EVENT_KEY_DOWN, SDLK_W, true);
        StepFrame(fixture, sdlInput);
        CHECK(player->GetCurrentStateId() == game::PlayerRun);
        CHECK(!input.IsKeyPress(soft3d::Key::Accept));
        CHECK(input.GetRepeatCount(soft3d::Key::Accept) == frame);
    }

    for (int repeat = 0; repeat < 10; ++repeat) {
        PushKey(SDL_EVENT_KEY_DOWN, SDLK_SPACE, true);
    }
    StepFrame(fixture, sdlInput);
    CHECK(player->GetCurrentStateId() == game::PlayerAttackC1);
    CHECK(input.IsKeyPress(soft3d::Key::Accept));
    CHECK(input.GetRepeatCount(soft3d::Key::Accept) == 0);

    PushKey(SDL_EVENT_KEY_UP, SDLK_W);
    StepFrame(fixture, sdlInput);
    CHECK(input.IsKeyUp(soft3d::Key::Up));
    CHECK(input.IsKeyPress(soft3d::Key::Accept));
    CHECK(player->GetCurrentStateId() == game::PlayerAttackC1);

    int guard = 0;
    while (player->GetCurrentStateId() == game::PlayerAttackC1 && guard < 240) {
        StepFrame(fixture, sdlInput);
        ++guard;
        CHECK(player->GetCurrentStateId() == game::PlayerAttackC1 ||
              player->GetCurrentStateId() == game::PlayerAttackC2);
    }
    CHECK(player->GetCurrentStateId() == game::PlayerAttackC2);

    PushKey(SDL_EVENT_KEY_UP, SDLK_SPACE);
    StepFrame(fixture, sdlInput);
    CHECK(!input.IsKeyDown(soft3d::Key::Accept));
}

} // namespace

int main()
{
    SDL_SetHint(SDL_HINT_VIDEO_DRIVER, "dummy");
    SDL_SetHint(SDL_HINT_AUDIO_DRIVER, "dummy");
    if (!SDL_Init(SDL_INIT_VIDEO | SDL_INIT_EVENTS)) {
        std::cerr << "SDL init failed: " << SDL_GetError() << '\n';
        return 1;
    }
    int result = 0;
    try {
        TestMusketHoldChargeAndShot();
        TestMusketTapUsesClick();
        TestChargeWhileMovingWithOsRepeatSteering();
        std::cout << "SDL input game integration tests passed\n";
    } catch (const std::exception& error) {
        std::cerr << error.what() << '\n';
        result = 1;
    }
    SDL_Quit();
    return result;
}
