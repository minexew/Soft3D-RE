#include <algorithm>
#include <array>
#include <atomic>
#include <condition_variable>
#include <cstddef>
#include <cstdint>
#include <memory>
#include <mutex>
#include <thread>
#include <vector>

#define private public
#include "soft3d/Renderable.hpp"
#include "soft3d/Units.hpp"
#undef private

#include "game/GameSI.hpp"
#include "game/Player.hpp"
#include "game/Scene.hpp"
#include "platform/dummy/DummyVideoBackend.hpp"

#include <cstring>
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

class TestClock final : public soft3d::EngineClock {
public:
    uint32_t NowMicroseconds() override { return 0; }
    void SleepMicroseconds(uint32_t) override {}
};

struct Argument {
    soft3d::ScriptValueType type = soft3d::ScriptValueType::Int;
    int32_t value = 0;
    std::string text;

    static Argument Int(int32_t value) { return {soft3d::ScriptValueType::Int, value, {}}; }
    static Argument Short(int16_t value) { return {soft3d::ScriptValueType::Short, value, {}}; }
    static Argument Fixed(int32_t value) { return {soft3d::ScriptValueType::Fixed, value, {}}; }
    static Argument Bool(bool value) { return {soft3d::ScriptValueType::Bool, value, {}}; }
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
        if (argument.type == soft3d::ScriptValueType::String) {
            Append16(bytes, static_cast<uint16_t>((argument.text.size() + 2) & ~std::size_t(1)));
            for (char value : argument.text) bytes.push_back(static_cast<uint8_t>(value));
            bytes.push_back(0);
            while ((bytes.size() & 1) != 0) bytes.push_back(0);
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

    uint32_t FrameHash()
    {
        CHECK(engine.RunFrame());
        uint32_t hash = 2166136261U;
        const auto* backend = dynamic_cast<const soft3d::platform::DummyVideoBackend*>(
            engine.GetVideo().GetBackend());
        CHECK(backend != nullptr);
        for (uint32_t pixel : backend->GetPresentedPixels()) {
            hash = (hash ^ pixel) * 16777619U;
        }
        return hash;
    }

    soft3d::GameEngine engine;
    game::Scene* scene = nullptr;
    std::unique_ptr<game::GameSI> gameInterface;
};

class TestEnemy final : public soft3d::Creature, public game::CombatTarget {
public:
    TestEnemy()
    {
        SetCollisionBounds({{-0x100000, -0x100000, -0x100000},
                            {0x100000, 0x100000, 0x100000}});
    }

    bool IsAttackable() const override { return attackable; }
    bool IsRemoved() const override { return removed; }
    bool IsAttacking() const override { return attacking; }
    int32_t GetAttackPower() const override { return attack; }
    soft3d::Fixed GetPlayerDistance() const override { return distance; }

    bool attackable = true;
    bool removed = false;
    bool attacking = false;
    int32_t attack = 7;
    soft3d::Fixed distance = soft3d::fixedOne;
};

class TestPushable final : public soft3d::VisUnit, public game::PushableTarget {
public:
    TestPushable(soft3d::s3dResManager* resources, soft3d::Renderer* renderer)
        : VisUnit(resources, 2, renderer)
    {
        SetUnitType(0x1d);
    }

    bool CanBePushed() const override { return true; }
    soft3d::AudioData* GetPushSound() const override { return nullptr; }
    void SetPusher(game::Player* value) override { pusher = value; }

    game::Player* pusher = nullptr;
};

void FinishAnimation(game::Player* player)
{
    soft3d::Object* object = player->GetObject(0);
    CHECK(object != nullptr && object->GetAnimation() != nullptr);
    object->SetAnimationTime(object->GetAnimation()->GetEndTime() - object->GetAnimationSpeed());
    player->PostUpdate();
    CHECK(player->IsAnimationFinished());
}

void TestEveryStateAndRegistration()
{
    GameFixture fixture;
    fixture.engine.StartNewGame();
    game::Player* player = fixture.scene->GetPlayer();
    CHECK(player->GetCurrentStateId() == game::PlayerStand);
    for (int id = 0; id < 20; ++id) {
        CHECK(player->GetState(id) != nullptr);
        CHECK(player->GetState(id)->IsEnabled());
        player->ChangeState(id);
        CHECK(player->GetCurrentStateId() == id);
        player->Update();
        player->PostUpdate();
        player->ChangeState(game::PlayerStand);
    }
    CHECK(player->GetCurrentStateId() == game::PlayerStand);
}

void TestAttackChainsAndDamage()
{
    GameFixture fixture;
    fixture.engine.StartNewGame();
    game::Player* player = fixture.scene->GetPlayer();
    player->PrepareWeapon(fixture.scene->GetUnitManager()->GetData(), 1);
    player->SetWeapon(1);

    player->StartLightAttack();
    CHECK(player->GetCurrentStateId() == game::PlayerAttackA1);
    FinishAnimation(player);
    player->Update();
    CHECK(player->GetCurrentStateId() == game::PlayerAttackA2);
    CHECK(player->GetSword()->IsHitActive());
    FinishAnimation(player);
    player->Update();
    player->Update();
    player->Update();
    CHECK(player->GetCurrentStateId() == game::PlayerAttackA3);
    FinishAnimation(player);
    player->Update();
    CHECK(player->GetCurrentStateId() == game::PlayerStand);

    player->ChangeState(game::PlayerAttackB1);
    FinishAnimation(player);
    player->Update();
    CHECK(player->GetCurrentStateId() == game::PlayerAttackB2);
    FinishAnimation(player);
    player->Update();
    player->Update();
    player->Update();
    CHECK(player->GetCurrentStateId() == game::PlayerAttackB3);
    FinishAnimation(player);
    player->Update();
    CHECK(player->GetCurrentStateId() == game::PlayerStand);

    player->StartHeavyAttack();
    CHECK(player->GetCurrentStateId() == game::PlayerAttackC1);
    FinishAnimation(player);
    player->Update();
    CHECK(player->GetCurrentStateId() == game::PlayerAttackC2);
    CHECK(player->GetGunFire().GetFramesRemaining() == 1);
    FinishAnimation(player);
    player->Update();
    player->Update();
    player->Update();
    CHECK(player->GetCurrentStateId() == game::PlayerAttackC3);
    FinishAnimation(player);
    player->Update();
    CHECK(player->GetCurrentStateId() == game::PlayerStand);

    TestEnemy enemy;
    player->ChangeState(game::PlayerAttackA2);
    player->Update();
    CHECK(player->GetAttackDamage(&enemy) == 10);
    const auto hitBounds = player->GetSword()->GetHitBounds();
    CHECK(hitBounds.minimum.x < hitBounds.maximum.x ||
          hitBounds.minimum.y < hitBounds.maximum.y ||
          hitBounds.minimum.z < hitBounds.maximum.z);
    enemy.SetCollisionBounds({hitBounds.maximum, hitBounds.maximum});
    CHECK(player->GetAttackDamage(&enemy) == 10);
    player->ChangeState(game::PlayerStand);
    player->DamageFrom(&enemy);
    CHECK(player->GetHealth() == 93);
    player->Update();
    CHECK(player->GetCurrentStateId() == game::PlayerHurt);

    player->PrepareWeapon(fixture.scene->GetUnitManager()->GetData(), 3);
    player->SetWeapon(3);
    fixture.scene->GetUnitManager()->AddUnit(&enemy, 0);
    fixture.engine.GetControlMap().SetBinding(5, static_cast<uint32_t>(soft3d::Key::Accept));
    fixture.engine.GetInput().KeyDown(soft3d::Key::Accept);
    player->ChangeState(game::PlayerAttackC1);
    FinishAnimation(player);
    player->Update();
    CHECK(player->GetCurrentStateId() == game::PlayerAttackC2);
    CHECK(player->GetLocalBounds().minimum.x < 0);
    CHECK(player->GetAttackDamage(&enemy) == 0);
    fixture.engine.GetInput().KeyUp(soft3d::Key::Accept);
    fixture.scene->GetUnitManager()->RemoveUnit(&enemy, 0, false);
    player->ChangeState(game::PlayerStand);

    player->AddGunExperience(49);
    CHECK(player->GetGunLevel() == 0);
    player->AddGunExperience(1);
    CHECK(player->GetGunLevel() == 1);
    CHECK(fixture.scene->GetTutorialId() == 41);
    player->AddGunExperience(50);
    CHECK(player->GetGunLevel() == 2);
    CHECK(fixture.scene->GetTutorialId() == 42);
}

void TestHurtDeathQteHideAndPush()
{
    GameFixture fixture;
    fixture.engine.StartNewGame();
    game::Player* player = fixture.scene->GetPlayer();

    player->Damage(10);
    player->Update();
    CHECK(player->GetCurrentStateId() == game::PlayerHurt);
    FinishAnimation(player);
    player->Update();
    CHECK(player->GetCurrentStateId() == game::PlayerStand);

    player->DamageHurt2();
    player->Update();
    CHECK(player->GetCurrentStateId() == game::PlayerHurt2);
    CHECK(player->GetHealth() == 60);
    FinishAnimation(player);
    player->Update();
    CHECK(player->GetCurrentStateId() == game::PlayerStand);

    TestEnemy enemy;
    player->LoadSpecialAnimations(fixture.scene->GetUnitManager()->GetData(), false);
    player->DamageHurt3(&enemy, 0x8000);
    player->Update();
    CHECK(player->GetCurrentStateId() == game::PlayerHurt3);
    FinishAnimation(player);
    player->Update();
    CHECK(player->GetCurrentStateId() == game::PlayerStand);

    player->RequestHurt4();
    player->Update();
    CHECK(player->GetCurrentStateId() == game::PlayerHurt4);
    for (int frame = 0; frame < 24; ++frame) player->Update();
    CHECK(player->GetCurrentStateId() == game::PlayerStand);

    player->BeginQTE(1, 2, 1);
    player->Update();
    CHECK(player->GetCurrentStateId() == game::PlayerQTE);
    CHECK(player->GetQteResult() == -1);
    CHECK(player->GetQteKey() >= 1 && player->GetQteKey() <= 4);
    CHECK(fixture.scene->GetQteUiKey() == player->GetQteKey() - 1);
    const soft3d::Key key = static_cast<soft3d::Key>(
        fixture.engine.GetControlMap().GetPrimaryBinding(player->GetQteKey()));
    fixture.engine.GetInput().KeyDown(key);
    fixture.engine.GetInput().KeyUp(key);
    player->Update();
    CHECK(player->GetQteResult() == 1);

    player->BeginQTE(1, 2, 1);
    player->Update();
    const soft3d::Key correct = static_cast<soft3d::Key>(
        fixture.engine.GetControlMap().GetPrimaryBinding(player->GetQteKey()));
    const soft3d::Key wrong = correct == soft3d::Key::Left ? soft3d::Key::Right : soft3d::Key::Left;
    fixture.engine.GetInput().KeyDown(wrong);
    fixture.engine.GetInput().KeyUp(wrong);
    player->Update();
    CHECK(player->GetQteResult() == 0);
    CHECK(fixture.scene->GetQteUiFailure() == 1);

    player->BeginQTE(0, 1, 3);
    player->Update();
    CHECK(player->GetQteResult() == 0);

    player->ChangeState(game::PlayerStand);
    player->BeginHide({0x10000, 0x20000, 0x30000}, {0, 0, soft3d::fixedOne}, 3,
                      0x9999, 0xcccc);
    CHECK(player->IsHiddenOrFPS());
    CHECK(fixture.scene->IsHideMaskActive());
    CHECK(player->GetPosition().x == 0x10000);
    player->ExitHide();
    CHECK(!player->IsHiddenOrFPS());
    CHECK(!fixture.scene->IsHideMaskActive());
    CHECK(player->GetPosition().x == 0);

    player->EnterFPS();
    CHECK(player->GetCurrentStateId() == game::PlayerFPS);
    player->BeginHide({0x40000, 0, 0}, {0, 0, soft3d::fixedOne}, 4, 0x9999, 0xcccc);
    player->ExitHide();
    CHECK(player->GetCurrentStateId() == game::PlayerFPS);
    player->ChangeState(game::PlayerStand);

    TestPushable pushable(fixture.scene->GetResources(), &fixture.engine.GetRenderer());
    CHECK(pushable.LoadObjects(u"r_ken_a", nullptr, 1) == soft3d::S3D_OK);
    player->StartPush(&pushable);
    CHECK(player->GetCurrentStateId() == game::PlayerPush);
    CHECK(pushable.pusher == player);
    CHECK(!pushable.IsCollisionEnabled());
    CHECK(player->IsPushingUnit(pushable.GetUnitId()));
    player->ChangeState(game::PlayerStand);
    CHECK(pushable.pusher == nullptr);
    CHECK(pushable.IsCollisionEnabled());

    player->SetHealth(0);
    player->Update();
    CHECK(player->GetCurrentStateId() == game::PlayerDie);
    player->Update();
    CHECK(player->IsDeathComplete());
    fixture.RunFrames(56);
    CHECK(fixture.scene->GetGameOverStage() == 2);
}

void TestFirstPersonVentMovement()
{
    GameFixture fixture;
    fixture.scene->GetLicense()->SetCheckPolicy(game::LicenseCheckPolicy::OfflineAuthorized);
    fixture.engine.SetInGame(true);
    CHECK(fixture.scene->LoadDay(3) == soft3d::S3D_OK);
    fixture.RunFrames(56);
    fixture.scene->SetLoadMapParams(0, {0x3f8000, -0x1f0000, 0x438000},
                                    {-soft3d::fixedOne, 0, 0}, 0);
    fixture.scene->LoadNextLevel(5001, 5001);
    fixture.RunFrames(180);

    CHECK(fixture.scene->GetMapId() == 5001);
    CHECK(fixture.scene->GetMapProgress() == -1);
    game::Player* player = fixture.scene->GetPlayer();
    CHECK(player->GetCurrentStateId() == game::PlayerFPS);
    CHECK(player->IsFpsActive() && !player->IsNavigationEnabled());
    CHECK(fixture.scene->GetCameraController()->GetTargetDistance() != 0);
    for (int action = 1; action <= 7; ++action) {
        fixture.engine.GetControlMap().SetActionEnabled(action, true);
    }
    fixture.engine.GetControlMap().SetEnabled(true);
    const soft3d::Vec3 initialPosition = player->GetPosition();
    const auto* camera = fixture.scene->GetCameraController();
    const soft3d::Vec3 initialForward = soft3d::Normalize(soft3d::Subtract(
        camera->GetTarget(), camera->GetPosition()));
    fixture.engine.GetControlMap().ActionKeyDown(fixture.engine.GetInput(), 1);
    fixture.RunFrames(1);
    CHECK(player->GetVelocity().x != 0 || player->GetVelocity().z != 0);
    const soft3d::Vec3 movedForward = soft3d::Normalize(soft3d::Subtract(
        camera->GetTarget(), camera->GetPosition()));
    CHECK(movedForward.x == initialForward.x && movedForward.y == initialForward.y &&
          movedForward.z == initialForward.z);
    fixture.RunFrames(5);
    fixture.engine.GetControlMap().ActionKeyUp(fixture.engine.GetInput(), 1);
    CHECK(player->GetPosition().x != initialPosition.x ||
          player->GetPosition().z != initialPosition.z);
}

void TestInventoryAndPersistence()
{
    GameFixture fixture;
    fixture.engine.StartNewGame();
    game::Player* player = fixture.scene->GetPlayer();
    player->AddItem(1, false);
    player->AddItem(1, false);
    player->AddItem(2, false);
    CHECK(player->GetHealthPackCount() == 2);
    CHECK(player->GetInventoryItem(0) == 1);
    CHECK(player->GetInventoryItem(1) == 2);
    CHECK(player->UseItem(0) == 0);
    player->Damage(50);
    CHECK(player->UseItem(0) == 1);
    CHECK(player->GetHealth() == 100);
    player->SetHealth(25);
    CHECK(player->UseItem(0) == 1);
    CHECK(player->GetHealth() == 75);
    CHECK(!player->HasItem(1));

    player->AddItem(1001, false);
    player->AddItem(2001, false);
    CHECK(player->HasItem(1001));
    CHECK(player->HasItem(2001));
    CHECK(fixture.engine.GetConfiguration().unlocks.documents[1] == 1);
    CHECK(fixture.engine.GetConfiguration().unlocks.photos[1] == 1);
    player->SnapshotDayState();
    player->RemoveItem(1001);
    player->RemoveItem(2001);
    player->RestoreDayState();
    CHECK(player->HasItem(1001) && player->HasItem(2001));

    player->RemoveItem(2);
    player->AddItem(17, false);
    player->AddItem(18, false);
    CHECK(player->CombineItems(0, 1));
    CHECK(player->HasItem(19));
    player->RemoveItem(19);
    game::ItemTrigger itemTrigger;
    itemTrigger.AddItem(5);
    player->RegisterItemTrigger(&itemTrigger);
    player->AddItem(5, false);
    CHECK(player->UseItem(0) == 2);
    CHECK(player->GetUsedItem() == 5);
    player->ClearUsedItem();
    CHECK(player->GetUsedItem() == 0);

    player->SetHealth(100);
    soft3d::OutputDataStream output;
    player->SaveState(output);
    const std::vector<uint8_t> saved(output.GetData(), output.GetData() + output.GetSize() + 1);
    player->SetHealth(20);
    player->RemoveItem(5);
    soft3d::InputDataStream input(saved.data(), static_cast<int32_t>(saved.size()));
    player->LoadState(input);
    CHECK(player->GetHealth() == 100);
    CHECK(player->HasItem(5));
    soft3d::OutputDataStream second;
    player->SaveState(second);
    CHECK(second.GetSize() == output.GetSize());
    CHECK(std::memcmp(second.GetData(), saved.data(), saved.size()) == 0);
}

void TestPlayerCommands()
{
    GameFixture fixture;
    fixture.engine.StartNewGame();
    game::Player* player = fixture.scene->GetPlayer();
    fixture.Execute(114, {Argument::Bool(false)});
    CHECK(!player->IsPresentationVisible());
    fixture.Execute(114, {Argument::Bool(true)});
    CHECK(player->IsPresentationVisible());
    fixture.Execute(116, {Argument::Bool(true)});
    CHECK(player->IsNavigationEnabled());
    fixture.Execute(116, {Argument::Bool(false)});
    CHECK(!player->IsNavigationEnabled());
    fixture.Execute(117, {Argument::Fixed(soft3d::fixedOne), Argument::Fixed(0), Argument::Fixed(0)});
    CHECK(player->GetForward().x == soft3d::fixedOne);
    fixture.Execute(118, {Argument::Bool(true)});
    CHECK(player->GetObject(0)->GetRenderMode() == soft3d::ObjectRenderMode::Normal);
    fixture.Execute(118, {Argument::Bool(false)});
    CHECK(player->GetObject(0)->GetRenderMode() == soft3d::ObjectRenderMode::SecondaryStreams);
    soft3d::RenderQueues secondaryQueues;
    player->SubmitRenderables(secondaryQueues);
    CHECK(secondaryQueues.GetCount(3) + secondaryQueues.GetCount(4) > 0);
    fixture.Execute(118, {Argument::Bool(true)});
    fixture.Execute(119, {Argument::String("r_ken_stand_a"), Argument::Bool(true)});
    CHECK(fixture.Execute(120, {}, true) == 0);
    fixture.Execute(121, {Argument::Fixed(0), Argument::Fixed(0), Argument::Fixed(0)});
    CHECK(fixture.Execute(122, {Argument::Fixed(0), Argument::Fixed(0), Argument::Fixed(0)}, true) == 1);
    CHECK(fixture.Execute(123, {Argument::Fixed(1), Argument::Fixed(0), Argument::Fixed(0),
                                Argument::Fixed(soft3d::fixedOne)}, true) == 1);
    const auto bounds = player->GetCollisionBounds();
    const std::vector<Argument> point = {Argument::Fixed(bounds.minimum.x),
        Argument::Fixed(bounds.minimum.y), Argument::Fixed(bounds.minimum.z),
        Argument::Fixed(bounds.maximum.x), Argument::Fixed(bounds.maximum.y),
        Argument::Fixed(bounds.maximum.z)};
    const int inside = fixture.Execute(124, point, true);
    CHECK(inside == 1);
    CHECK(fixture.Execute(125, point, true) == 0);
    const std::vector<Argument> outside = {
        Argument::Fixed(bounds.minimum.x + 0x1000000), Argument::Fixed(bounds.minimum.y + 0x1000000),
        Argument::Fixed(bounds.minimum.z + 0x1000000), Argument::Fixed(bounds.maximum.x + 0x1000000),
        Argument::Fixed(bounds.maximum.y + 0x1000000), Argument::Fixed(bounds.maximum.z + 0x1000000)};
    CHECK(fixture.Execute(124, outside, true) == 0);
    CHECK(fixture.Execute(125, outside, true) == 1);
    CHECK(fixture.Execute(126, {Argument::Short(1), Argument::Fixed(1)}, true) == 0);
    CHECK(fixture.Execute(127, {Argument::Short(1), Argument::Fixed(1)}, true) == 0);
    fixture.Execute(128, {Argument::Int(0)});
    CHECK(fixture.Execute(136, {}, true) == 1);
    CHECK(fixture.Execute(129, {}, true) == 0);
    CHECK(fixture.Execute(130, {}, true) == 100);
    fixture.Execute(131, {Argument::Short(50)});
    CHECK(player->GetHealth() == 50);
    fixture.Execute(132, {Argument::Short(10)});
    CHECK(player->GetHealth() == 60);
    fixture.Execute(133, {Argument::Short(5)});
    CHECK(player->GetHealth() == 55);
    player->Reset(fixture.scene->GetUnitManager()->GetData());
    fixture.Execute(134, {Argument::Int(0)});
    CHECK(fixture.Execute(135, {}, true) == 0);
    CHECK(fixture.Execute(137, {}, true) == 0);
    fixture.Execute(138, {Argument::Short(1), Argument::Short(2), Argument::Short(1)});
    CHECK(fixture.Execute(139, {}, true) == -1);
    player->SetUsedItem(9);
    CHECK(fixture.Execute(140, {}, true) == 9);
    fixture.Execute(141);
    CHECK(player->GetUsedItem() == 0);
    fixture.Execute(142);
    CHECK(fixture.Execute(137, {}, true) == 1);
    CHECK(fixture.Execute(143, {}, true) == 0);
    fixture.Execute(144, {Argument::Fixed(0x12345)});
    CHECK(player->GetNavigationSpeed() == 0x12345);
    CHECK(fixture.Execute(145, {Argument::Short(1)}, true) == 0);
    fixture.Execute(146, {Argument::Bool(true)});
    CHECK(fixture.Execute(147, {}, true) == 1);
    fixture.Execute(146, {Argument::Bool(false)});
    CHECK(fixture.Execute(147, {}, true) == 0);
    fixture.Execute(148);
    fixture.Execute(255, {Argument::Short(2)});
    CHECK(fixture.Execute(256, {Argument::Short(2)}, true) == 1);
    fixture.Execute(257, {Argument::Short(2)});
    CHECK(fixture.Execute(256, {Argument::Short(2)}, true) == 0);
}

void TestPushDetection()
{
    GameFixture fixture;
    auto* player = fixture.scene->GetPlayer();
    auto* manager = fixture.scene->GetUnitManager();
    TestPushable target(fixture.scene->GetResources(), &fixture.engine.GetRenderer());
    target.SetUnitId(77);
    manager->AddUnit(&target, 2);
    player->SetPosition({});
    player->SetCollisionBounds({{-0x1000, -0x1000, -0x1000}, {0x1000, 0x1000, 0x1000}});
    auto* camera = fixture.scene->GetCameraController();
    camera->SetInstant(true);
    camera->SetMode(game::CameraController::FixedMode, {}, {0, 0, -soft3d::fixedOne},
                    0, nullptr, 0, true, 0);
    fixture.engine.GetControlMap().SetBinding(1, static_cast<uint32_t>(soft3d::Key::Up));
    fixture.engine.GetInput().KeyDown(soft3d::Key::Up);
    target.SetPosition({0, 0, -0x10000});
    target.SetCollisionBounds(soft3d::Translate({{-0x1000, -0x1000, -0x1000},
        {0x1000, 0x1000, 0x1000}}, target.GetPosition()));
    player->SetVelocity({0, 0, -soft3d::fixedOne});
    CHECK(player->GetState(game::PlayerRun)->Update(player) == player->GetState(game::PlayerPush));

    camera->SetMode(game::CameraController::FixedMode, {}, {soft3d::fixedOne, 0, 0},
                    0, nullptr, 0, true, 0);
    target.SetPosition({0x10000, 0, 0});
    target.SetCollisionBounds(soft3d::Translate({{-0x1000, -0x1000, -0x1000},
        {0x1000, 0x1000, 0x1000}}, target.GetPosition()));
    player->SetVelocity({soft3d::fixedOne, 0, 0});
    CHECK(player->GetState(game::PlayerRun)->Update(player) == player->GetState(game::PlayerPush));

    manager->SetPushTarget(nullptr);
    camera->SetMode(game::CameraController::FixedMode, {}, {-soft3d::fixedOne, 0, 0},
                    0, nullptr, 0, true, 0);
    player->SetVelocity({-soft3d::fixedOne, 0, 0});
    CHECK(player->GetState(game::PlayerRun)->Update(player) == nullptr);
    CHECK(manager->GetPushTarget() == &target);
    manager->RemoveUnit(&target, 2, false);
}

void TestRecoveredPlayerApis()
{
    GameFixture fixture;
    fixture.engine.StartNewGame();
    game::Player* player = fixture.scene->GetPlayer();
    player->SetPosition({0x10000, 0x20000, 0x30000});
    player->SetForward({0, 0, soft3d::fixedOne});
    CHECK(player->IsFacingPoint({0x10000, 0x20000, 0x50000}));
    CHECK(!player->IsFacingPoint({0x10000, 0x20000, 0x10000}));
    CHECK(player->IsFacingPoint({0x30000, 0x20000, 0x30000}));
    CHECK(player->IsFacingPoint({0x10000, 0x90000, 0x30000}));

    player->PostUpdate();
    const soft3d::Object* object = player->GetObject(0);
    CHECK(object != nullptr);
    const soft3d::ObjectBounds bounds = player->GetObjectBounds();
    CHECK(bounds.minimum.x == object->GetWorldBounds().minimum.x - player->GetPosition().x);
    CHECK(bounds.minimum.z == object->GetWorldBounds().minimum.z - player->GetPosition().z);
    CHECK(bounds.maximum.x == object->GetWorldBounds().maximum.x - player->GetPosition().x);
    CHECK(bounds.maximum.z == object->GetWorldBounds().maximum.z - player->GetPosition().z);
    CHECK(bounds.minimum.y == player->GetLocalBounds().minimum.y);
    CHECK(bounds.maximum.y == player->GetLocalBounds().maximum.y);

    const soft3d::Vec3 center{0x10000, 0x20000, 0x30000};
    const soft3d::Vec3 target{-0x20000, 0x40000, 0x60000};
    player->ConfigureOrbitCamera(16, &center, &target, false, true);
    CHECK(player->GetScene()->GetCameraController()->GetTarget().x == target.x);
    CHECK(player->GetScene()->GetCameraController()->GetTarget().y == target.y);
    CHECK(player->GetScene()->GetCameraController()->GetTarget().z == target.z);
    const soft3d::Vec3 expectedPosition = soft3d::Subtract(target, center);
    CHECK(player->GetScene()->GetCameraController()->GetPosition().x == expectedPosition.x);
    CHECK(player->GetScene()->GetCameraController()->GetPosition().y == expectedPosition.y);
    CHECK(player->GetScene()->GetCameraController()->GetPosition().z == expectedPosition.z);
    player->SetOrbitRotationEnabled(false);

    auto* mutableObject = player->GetObject(0);
    mutableObject->SetAxisX({0x20000, 0, 0});
    mutableObject->SetAxisY({0, soft3d::fixedOne, 0});
    mutableObject->SetAxisZ({0, 0, 0x30000});
    player->SetRight({});
    player->SetUp({});
    player->SetForward({});
    CHECK(mutableObject->GetAxisLengthX() == 0x20000);
    CHECK(mutableObject->GetAxisLengthY() == soft3d::fixedOne);
    CHECK(mutableObject->GetAxisLengthZ() == 0x30000);
    player->SetDirection({0, 0, soft3d::fixedOne});
    CHECK(mutableObject->GetAxisX().x == 0x20000 &&
          mutableObject->GetAxisX().y == 0 && mutableObject->GetAxisX().z == 0);
    CHECK(mutableObject->GetAxisY().x == 0 &&
          mutableObject->GetAxisY().y == soft3d::fixedOne && mutableObject->GetAxisY().z == 0);
    CHECK(mutableObject->GetAxisZ().x == 0 &&
          mutableObject->GetAxisZ().y == 0 && mutableObject->GetAxisZ().z == 0x30000);
    CHECK(mutableObject->GetAxisLengthX() == 0x20000);
    CHECK(mutableObject->GetAxisLengthY() == soft3d::fixedOne);
    CHECK(mutableObject->GetAxisLengthZ() == 0x30000);

    player->PrepareWeapon(fixture.scene->GetUnitManager()->GetData(), 1);
    player->SetWeapon(1);
    auto* sword = player->GetSword();
    auto* primary = sword->GetObject();
    CHECK(primary != nullptr);
    soft3d::RenderQueues swordQueues;
    sword->SubmitRenderables(swordQueues);
    CHECK(swordQueues.GetCount(2) == 1);
    auto* shadow = static_cast<soft3d::Object*>(swordQueues.queues[2].entries[0]);
    CHECK(shadow != nullptr);

    primary->SetAxisX({0x20000, 0, 0});
    primary->SetAxisY({0, 0x18000, 0});
    primary->SetAxisZ({0, 0, 0x30000});
    shadow->SetAxisX({0x28000, 0, 0});
    shadow->SetAxisY({0, 0x14000, 0});
    shadow->SetAxisZ({0, 0, 0x38000});
    const std::array<soft3d::Fixed, 3> primaryLengths{primary->GetAxisLengthX(),
        primary->GetAxisLengthY(), primary->GetAxisLengthZ()};
    const std::array<soft3d::Fixed, 3> shadowLengths{shadow->GetAxisLengthX(),
        shadow->GetAxisLengthY(), shadow->GetAxisLengthZ()};
    const soft3d::Vec3 primaryInitialY = primary->GetAxisY();
    const soft3d::Vec3 primaryInitialZ = primary->GetAxisZ();
    const soft3d::Vec3 shadowInitialY = shadow->GetAxisY();
    const soft3d::Vec3 shadowInitialZ = shadow->GetAxisZ();
    const soft3d::Vec3 right{0x40000, 0, 0};
    const soft3d::Vec3 up{0, 0x50000, 0};
    const soft3d::Vec3 forward{0, 0, 0x60000};

    const auto vecEq = [](const soft3d::Vec3& a, const soft3d::Vec3& b) {
        return a.x == b.x && a.y == b.y && a.z == b.z;
    };
    sword->SetRight(right);
    CHECK(vecEq(primary->GetAxisX(), right) && vecEq(shadow->GetAxisX(), right));
    CHECK(vecEq(primary->GetAxisY(), primaryInitialY) && vecEq(primary->GetAxisZ(), primaryInitialZ));
    CHECK(vecEq(shadow->GetAxisY(), shadowInitialY) && vecEq(shadow->GetAxisZ(), shadowInitialZ));
    sword->SetUp(up);
    CHECK(vecEq(primary->GetAxisY(), up) && vecEq(shadow->GetAxisY(), up));
    CHECK(vecEq(primary->GetAxisX(), right) && vecEq(primary->GetAxisZ(), primaryInitialZ));
    CHECK(vecEq(shadow->GetAxisX(), right) && vecEq(shadow->GetAxisZ(), shadowInitialZ));
    sword->SetForward(forward);
    CHECK(vecEq(primary->GetAxisZ(), forward) && vecEq(shadow->GetAxisZ(), forward));
    CHECK(vecEq(primary->GetAxisX(), right) && vecEq(primary->GetAxisY(), up));
    CHECK(vecEq(shadow->GetAxisX(), right) && vecEq(shadow->GetAxisY(), up));
    CHECK(primary->GetAxisLengthX() == primaryLengths[0] &&
          primary->GetAxisLengthY() == primaryLengths[1] &&
          primary->GetAxisLengthZ() == primaryLengths[2]);
    CHECK(shadow->GetAxisLengthX() == shadowLengths[0] &&
          shadow->GetAxisLengthY() == shadowLengths[1] &&
          shadow->GetAxisLengthZ() == shadowLengths[2]);
    fixture.RunFrames(1);
}

const soft3d::Animation* AnimationAt(GameFixture& fixture, int name)
{
    const auto& data = fixture.scene->GetUnitManager()->GetData();
    return dynamic_cast<const soft3d::Animation*>(fixture.scene->GetResources()->GetResource(
        soft3d::ResourceAnimation, 3, data.GetAnimationName(name)));
}

void CheckPlayerHurt3Animation(game::Player* player, int type,
                               const soft3d::Animation* expected)
{
    player->SetWeapon(type);
    player->ChangeState(game::PlayerHurt3);
    CHECK(player->GetObject(0)->GetAnimation() == expected);
}

void TestSpecialAnimationPaths()
{
    {
        GameFixture fixture;
        fixture.engine.StartNewGame();
        auto* player = fixture.scene->GetPlayer();
        player->PrepareWeapon(fixture.scene->GetUnitManager()->GetData(), 3);
        player->LoadSpecialAnimations(fixture.scene->GetUnitManager()->GetData(), false);
        CheckPlayerHurt3Animation(player, 0, AnimationAt(fixture, 34));
        CheckPlayerHurt3Animation(player, 3, AnimationAt(fixture, 34));
        player->GetSword()->SetAnimation(0, 1, false);
        CHECK(player->GetSword()->GetObject()->GetAnimation() == AnimationAt(fixture, 68));
        player->GetSword()->SetAnimation(12, 1, false);
        CHECK(player->GetSword()->GetObject()->GetAnimation() == AnimationAt(fixture, 77));
    }
    {
        GameFixture fixture;
        fixture.engine.StartNewGame();
        auto* player = fixture.scene->GetPlayer();
        player->PrepareWeapon(fixture.scene->GetUnitManager()->GetData(), 4);
        player->LoadSpecialAnimations(fixture.scene->GetUnitManager()->GetData(), true);
        CheckPlayerHurt3Animation(player, 0, AnimationAt(fixture, 34));
        CheckPlayerHurt3Animation(player, 4, AnimationAt(fixture, 40));
        player->GetSword()->SetAnimation(0, 1, false);
        CHECK(player->GetSword()->GetObject()->GetAnimation() == AnimationAt(fixture, 79));
        player->GetSword()->SetAnimation(12, 1, false);
        CHECK(player->GetSword()->GetObject()->GetAnimation() == AnimationAt(fixture, 85));
    }
    {
        GameFixture fixture;
        fixture.engine.StartNewGame();
        auto* player = fixture.scene->GetPlayer();
        player->PrepareWeapon(fixture.scene->GetUnitManager()->GetData(), 3);
        player->SelectSpecialAnimation(fixture.scene->GetUnitManager()->GetData(), false);
        CheckPlayerHurt3Animation(player, 0, nullptr);
        CheckPlayerHurt3Animation(player, 3, AnimationAt(fixture, 36));
        player->GetSword()->SetAnimation(12, 1, false);
        CHECK(player->GetSword()->GetObject()->GetAnimation() == AnimationAt(fixture, 68));
    }
    {
        GameFixture fixture;
        fixture.engine.StartNewGame();
        auto* player = fixture.scene->GetPlayer();
        player->PrepareWeapon(fixture.scene->GetUnitManager()->GetData(), 4);
        player->SelectSpecialAnimation(fixture.scene->GetUnitManager()->GetData(), true);
        CheckPlayerHurt3Animation(player, 0, nullptr);
        CheckPlayerHurt3Animation(player, 4, AnimationAt(fixture, 36));
        player->GetSword()->SetAnimation(12, 1, false);
        CHECK(player->GetSword()->GetObject()->GetAnimation() == AnimationAt(fixture, 79));
    }
}

void TestSwordConstructionAndCulling()
{
    GameFixture fixture;
    auto& data = fixture.scene->GetUnitManager()->GetData();
    game::Sword sword(fixture.scene->GetResources(), &fixture.engine.GetRenderer());
    CHECK(sword.GetHitHistoryIndex() == -1);
    CHECK(sword.LoadModel(1, u"ow_dao_a") == soft3d::S3D_OK);
    sword.LoadAnimations(data, 1);
    sword.SetType(1);
    fixture.engine.GetCamera().SetLookAt({}, {0, 0, -soft3d::fixedOne},
                                         {0, soft3d::fixedOne, 0});
    sword.SetPosition({0, 0, -0x20000});
    sword.Update();
    sword.GetObject()->SetRenderMode(soft3d::ObjectRenderMode::SecondaryStreams);
    sword.GetObject()->SetFrustumCulled(true);
    soft3d::RenderQueues queues;
    sword.SubmitRenderables(queues);
    CHECK(!sword.GetObject()->IsFrustumCulled());
    CHECK(queues.GetCount(3) == 1 && queues.GetCount(2) == 1);
    const soft3d::Fixed swordDepth = sword.GetObject()->GetCameraDepth();
    CHECK(sword.GetObject()->sortKey == -swordDepth);

    // Sword always uses queue 3; only material-0 blend controls the sign of its sort key.
    sword.GetObject()->SetMaterialBlendMode(0, 1);
    queues.Clear();
    sword.SubmitRenderables(queues);
    CHECK(sword.GetObject()->sortKey == swordDepth);
    CHECK(queues.GetCount(3) == 1 && queues.GetCount(4) == 0 && queues.GetCount(2) == 1);
    sword.GetObject()->SetMaterialBlendMode(0, 0);
    queues.Clear();
    sword.GetObject()->SetRenderMode(soft3d::ObjectRenderMode::Normal);
    sword.SetPosition({0, 0, 0x40000000});
    sword.Update();
    sword.SubmitRenderables(queues);
    CHECK(queues.GetCount(3) == 0 && queues.GetCount(2) == 0);

    sword.SetPosition({0x100000, 0, 0});
    sword.SetAnimation(3, 1, false);
    const auto& morphs = sword.GetObject()->GetAnimation()->GetMorphs();
    CHECK(morphs.size() >= 2);
    sword.BeginHitWindow();
    for (int index = 0; index < 6; ++index) {
        const std::size_t morph = static_cast<std::size_t>(index) % morphs.size();
        sword.GetObject()->SetAnimationTime(morphs[morph].time);
        sword.Update();
        CHECK(sword.GetHitHistoryIndex() == std::min(index, 3));
    }
    sword.SetHitActive(false);
    for (int expected = 2; expected >= -2; --expected) {
        sword.Update();
        CHECK(sword.GetHitHistoryIndex() == std::max(expected, -1));
        CHECK(sword.GetHitBounds().minimum.x > sword.GetHitBounds().maximum.x);
    }
    sword.Reset();
    CHECK(sword.GetHitHistoryIndex() == 0);

    game::Sword missing(fixture.scene->GetResources(), &fixture.engine.GetRenderer());
    CHECK(missing.LoadModel(1, u"p11_missing_weapon") == soft3d::S3D_FILE);
    missing.SetType(1);
    CHECK(missing.GetObject() != nullptr && missing.GetObject()->GetModel() == nullptr);
}

void TestDamageAndResetBoundaries()
{
    {
        GameFixture fixture;
        fixture.engine.StartNewGame();
        auto* player = fixture.scene->GetPlayer();
        CHECK(player->GetSelectedItemSlot() == -1 && player->GetSelectedNoteSlot() == -1);
        player->AddItem(2, true);
        player->AddItem(1001, false);
        CHECK(player->GetSelectedItemSlot() == 0 && player->GetSelectedNoteSlot() == 0);
        player->ResetAll(fixture.scene->GetUnitManager()->GetData());
        CHECK(player->GetSelectedItemSlot() == 0 && player->GetSelectedNoteSlot() == 0);

        player->Damage(0);
        CHECK(player->GetHealth() == 100 && player->GetCurrentStateId() == game::PlayerStand);
        player->DamageFrom(nullptr);
        CHECK(player->GetHealth() == 100 && player->GetCurrentStateId() == game::PlayerStand);
        player->AddItem(1, false);
        player->AddItem(2, false);
        player->AddItem(1001, false);
        player->Reset(fixture.scene->GetUnitManager()->GetData());
        CHECK(player->HasItem(1) && !player->HasItem(2) && player->HasItem(1001));
        TestEnemy enemy;
        player->SetYoung(true);
        player->DamageFrom(&enemy);
        CHECK(player->GetHealth() == 93);
        player->SetYoung(false);

        player->SetPosition({0x300, 0x400, 0x500});
        CHECK(!player->NavigateTo({0x20000, 0, 0}, soft3d::fixedOne));
        CHECK(player->NavigateTo({0x100, 0x600, 0x500}, 1));
        CHECK(player->GetPosition().x == 0x300 && player->GetPosition().y == 0x600 &&
              player->GetPosition().z == 0x500);
        player->Reset(fixture.scene->GetUnitManager()->GetData());
        player->reachedCurrentPathNode = true;
        player->ResetForMap();
        // ARM Player_ResetForMap clears only +0x6bc/+0x6b8 at 0x39710/0x39718.
        CHECK(player->reachedCurrentPathNode);
        auto* camera = fixture.scene->GetCameraController();
        camera->SetMode(game::CameraController::FixedMode, {}, {0, 0, -soft3d::fixedOne},
                        0, nullptr, 0, true, 0);
        CHECK(!player->NavigateTo({player->GetPosition().x + 0x20000,
                                   player->GetPosition().y, player->GetPosition().z},
                                  soft3d::fixedOne));
        // Native Creature_SetNavigationEnabled clears Player's navigation word at 0x76ad4.
        player->SetNavigationEnabled(true);
        player->SetNavigationEnabled(false);
        player->SetVelocity({});
        fixture.engine.GetControlMap().SetBinding(1, static_cast<uint32_t>(soft3d::Key::Up));
        fixture.engine.GetInput().KeyDown(soft3d::Key::Up);
        player->GetState(game::PlayerStand)->Update(player);
        CHECK(player->GetVelocity().x != 0 || player->GetVelocity().z != 0);
    }
    {
        GameFixture fixture;
        auto* player = fixture.scene->GetPlayer();
        TestPushable pushable(fixture.scene->GetResources(), &fixture.engine.GetRenderer());
        CHECK(pushable.LoadObjects(u"r_ken_a", nullptr, 1) == soft3d::S3D_OK);
        player->StartPush(&pushable);
        player->DamageHurt2();
        player->SetNavigationEnabled(true);
        player->Update();
        CHECK(player->IsPushing());
    }
}

void TestAttackRangeAndTargetFiltering()
{
    GameFixture fixture;
    fixture.engine.StartNewGame();
    auto* player = fixture.scene->GetPlayer();
    auto* manager = fixture.scene->GetUnitManager();
    player->PrepareWeapon(manager->GetData(), 3);
    player->SetWeapon(3);
    TestEnemy enemy;
    enemy.SetPosition({0x10000, 0, 0x10000});
    enemy.distance = 0x1000000;
    manager->AddUnit(&enemy, 0);
    player->SetForward({0, 0, soft3d::fixedOne});
    fixture.engine.GetControlMap().SetBinding(5, static_cast<uint32_t>(soft3d::Key::Accept));
    fixture.engine.GetInput().KeyDown(soft3d::Key::Accept);
    player->StartHeavyAttack();
    player->Update();
    CHECK(player->GetAttackPhase() == 0);
    CHECK(player->GetForward().x != 0);

    player->ChangeState(game::PlayerStand);
    player->SetForward({0, 0, soft3d::fixedOne});
    player->AddGunExperience(50);
    player->StartLightAttack();
    CHECK(player->GetForward().x == 0);

    player->ChangeState(game::PlayerStand);
    player->PrepareWeapon(manager->GetData(), 2);
    player->SetWeapon(2);
    player->ChangeState(game::PlayerAttackB2);
    CHECK(player->GetAttackPhase() == 2);
    player->Update();
    CHECK(player->GetAttackDamage(&enemy) == 40);

    player->ChangeState(game::PlayerStand);
    player->PrepareWeapon(manager->GetData(), 4);
    player->SetWeapon(4);
    player->SetPosition({});
    player->SetForward({0, 0, soft3d::fixedOne});
    player->ChangeState(game::PlayerAttackC2);
    enemy.SetPosition({0, 0, 0x40000});
    enemy.SetCollisionBounds({{-0x10000, -0x10000, 0x10000},
                              {0x10000, 0x40000, 0x30000}});
    enemy.distance = soft3d::fixedOne;
    CHECK(player->GetAttackDamage(&enemy) == 125);

    player->ChangeState(game::PlayerStand);
    player->PrepareWeapon(manager->GetData(), 3);
    player->SetWeapon(3);
    enemy.attackable = false;
    enemy.removed = false;
    enemy.SetPosition(player->GetPosition());
    enemy.distance = 1;
    player->StartHeavyAttack();
    FinishAnimation(player);
    player->Update();
    CHECK(player->GetCurrentStateId() == game::PlayerAttackC2);
    CHECK(player->GetLocalBounds().minimum.x < 0);
    player->UpdateGunTargets();
    CHECK(player->GetAttackDamage(&enemy) == 0);

    player->SetPosition({});
    player->SetForward({0, 0, soft3d::fixedOne});
    player->ChangeState(game::PlayerStand);
    player->ChangeState(game::PlayerAttackC2);
    CHECK(player->GetAttackPhase() == 2);
    enemy.SetPosition({0, 0, 10 * 0x10000});
    enemy.SetCollisionBounds({{-0x10000, -0x10000, 9 * 0x10000},
                              {0x10000, 0x10000, 11 * 0x10000}});
    enemy.distance = 10 * 0x10000;
    const int gunLevel = player->GetGunLevel();
    const int closeDamage = gunLevel == 0 ? 27 : gunLevel == 1 ? 40 : 60;
    const int farDamage = gunLevel == 0 ? 15 : gunLevel == 1 ? 20 : 30;
    player->UpdateGunTargets();
    CHECK(player->GetAttackDamage(&enemy) == closeDamage);

    enemy.SetCollisionBounds({{5 * 0x10000, -0x10000, 9 * 0x10000},
                              {7 * 0x10000, 0x10000, 11 * 0x10000}});
    player->UpdateGunTargets();
    CHECK(player->GetAttackDamage(&enemy) == 0);

    enemy.SetCollisionBounds({{-0x10000, -0x10000, 49 * 0x10000},
                              {0x10000, 0x10000, 51 * 0x10000}});
    enemy.distance = 50 * 0x10000;
    player->UpdateGunTargets();
    CHECK(player->GetAttackDamage(&enemy) == farDamage);
    manager->RemoveUnit(&enemy, 0, false);
}

void TestNativeMeleeTableAndHealthThirds()
{
    GameFixture fixture;
    auto* player = fixture.scene->GetPlayer();
    TestEnemy enemy;
    CHECK(player->GetDangerHealthThreshold() == 33);

    const soft3d::Vec3 wideMin{-0x3fffffff, -0x3fffffff, -0x3fffffff};
    const soft3d::Vec3 wideMax{0x3fffffff, 0x3fffffff, 0x3fffffff};

    player->ChangeState(game::PlayerAttackC2);
    player->Update();
    CHECK(player->GetAttackPhase() == 0);
    player->SetHealth(50);
    CHECK(player->GetDangerHealthThreshold() == 33);
    enemy.SetCollisionBounds({wideMin, wideMax});
    const int32_t phase0[5] = {50, 33, 20, 40, 50};
    for (int w = 0; w < 5; ++w) {
        player->SetWeapon(w);
        CHECK(player->GetAttackDamage(&enemy) == phase0[w]);
    }

    player->ChangeState(game::PlayerAttackA2);
    player->Update();
    CHECK(player->GetAttackPhase() == 1);
    const int32_t phase1[5] = {100, 10, 20, 20, 27};
    for (int w = 0; w < 5; ++w) {
        player->SetWeapon(w);
        CHECK(player->GetAttackDamage(&enemy) == phase1[w]);
    }

    player->ChangeState(game::PlayerAttackB2);
    CHECK(player->GetAttackPhase() == 2);
    const int32_t phase2Melee[3] = {33, 20, 40};
    for (int w = 0; w < 3; ++w) {
        player->SetWeapon(w);
        CHECK(player->GetAttackDamage(&enemy) == phase2Melee[w]);
    }

    enemy.SetCollisionBounds({{-0x10000000, -0x10000000, -0x10000000},
                              {-0x1000000, -0x1000000, -0x1000000}});
    player->SetWeapon(1);
    CHECK(player->GetAttackDamage(&enemy) == 0);
}

void TestNativeQteKeySelection()
{
    GameFixture fixture;
    fixture.engine.StartNewGame();
    auto* player = fixture.scene->GetPlayer();
    auto* manager = fixture.scene->GetUnitManager();
    manager->SetRandomSeed(0);
    player->BeginQTE(1, 10, 1);
    player->Update();
    CHECK(player->GetQteKey() == 1);
    player->ChangeState(game::PlayerStand);
    manager->SetRandomSeed(0x12345678);
    player->BeginQTE(1, 10, 1);
    player->Update();
    CHECK(player->GetQteKey() == 4);
}

void TestEngineInputAndFrames()
{
    GameFixture fixture;
    fixture.LoadRealMap();
    game::Player* player = fixture.scene->GetPlayer();
    CHECK(fixture.engine.IsInGame());
    CHECK(fixture.engine.IsPreUpdateEnabled());
    const soft3d::Vec3 initial = player->GetPosition();
    const uint32_t stand = fixture.FrameHash();
    const soft3d::Key runKey = static_cast<soft3d::Key>(
        fixture.engine.GetControlMap().GetPrimaryBinding(1));
    fixture.engine.GetInput().KeyDown(runKey);
    CHECK(fixture.engine.GetControlMap().ActionDown(fixture.engine.GetInput(), 1, false));
    const uint32_t run = fixture.FrameHash();
    CHECK(player->GetCurrentStateId() == game::PlayerRun);
    CHECK(player->GetPosition().x != initial.x || player->GetPosition().z != initial.z);
    fixture.engine.GetInput().KeyUp(runKey);
    fixture.RunFrames(2);
    CHECK(player->GetCurrentStateId() == game::PlayerStand);

    player->PrepareWeapon(fixture.scene->GetUnitManager()->GetData(), 1);
    player->SetWeapon(1);
    fixture.engine.GetControlMap().SetBinding(5, static_cast<uint32_t>(soft3d::Key::Accept));
    fixture.engine.GetInput().KeyDown(soft3d::Key::Accept);
    fixture.engine.GetInput().KeyUp(soft3d::Key::Accept);
    CHECK(fixture.engine.GetControlMap().ActionClick(fixture.engine.GetInput(), 5, false));
    const uint32_t attack = fixture.FrameHash();
    CHECK(player->GetCurrentStateId() == game::PlayerAttackA1);
    player->ChangeState(game::PlayerStand);
    player->Damage(1);
    const uint32_t hurt = fixture.FrameHash();
    CHECK(player->GetCurrentStateId() == game::PlayerHurt);
    player->ChangeState(game::PlayerStand);
    player->BeginQTE(1, 10, 1);
    const uint32_t qte = fixture.FrameHash();
    CHECK(player->GetCurrentStateId() == game::PlayerQTE);
    CHECK(stand == 0xcfbb654dU);
    CHECK(run == 0x12b687adU);
    CHECK(attack == 0x5628ef7dU);
    CHECK(hurt == 0x77d055e5U);
    CHECK(qte == 0xb22c0fadU);

    auto& controls = fixture.engine.GetControlMap();
    auto& input = fixture.engine.GetInput();
    const int qteAction = player->GetQteKey();
    input.ClearKey();
    CHECK(!controls.ActionUp(input, qteAction, true));
    CHECK(controls.ActionUp(input, qteAction, false));
    const soft3d::Key qteSecondary = static_cast<soft3d::Key>(controls.GetBinding(qteAction));
    input.KeyDown(qteSecondary);
    CHECK(!controls.ActionUp(input, qteAction, false));
    CHECK(!controls.ActionUp(input, qteAction, true));
    input.KeyUp(qteSecondary);
    CHECK(controls.ActionUp(input, qteAction, false));

    player->ChangeState(game::PlayerStand);
    player->PrepareWeapon(fixture.scene->GetUnitManager()->GetData(), 3);
    player->SetWeapon(3);
    controls.SetBinding(5, static_cast<uint32_t>(soft3d::Key::Number6));
    input.ClearKey();
    input.KeyDown(soft3d::Key::Accept);
    input.KeyDown(soft3d::Key::Number6);
    player->StartHeavyAttack();
    fixture.RunFrames(1);
    CHECK(player->GetCurrentStateId() == game::PlayerAttackC1);
    input.KeyUp(soft3d::Key::Accept);
    fixture.RunFrames(1);
    CHECK(player->GetCurrentStateId() == game::PlayerAttackC1);
    input.KeyUp(soft3d::Key::Number6);
    fixture.RunFrames(1);
    CHECK(player->GetCurrentStateId() == game::PlayerStand);
}

void TestHealthPackSnapshotPersistence()
{
    GameFixture fixture;
    fixture.engine.StartNewGame();
    auto* player = fixture.scene->GetPlayer();
    auto* manager = fixture.scene->GetUnitManager();
    player->AddItem(1, false);
    player->SnapshotDayState();
    player->Damage(50);
    CHECK(player->UseItem(0) == 1);
    CHECK(player->GetHealthPackCount() == 0);
    soft3d::OutputDataStream output;
    player->SaveState(output);
    const std::vector<uint8_t> saved(output.GetData(), output.GetData() + output.GetSize() + 1);

    player->AddItem(1, false);
    player->AddItem(1, false);
    CHECK(player->GetHealthPackCount() == 2);
    player->ResetAll(manager->GetData());
    CHECK(player->GetHealthPackCount() == 2);
    soft3d::InputDataStream input(saved.data(), static_cast<int32_t>(saved.size()));
    player->LoadState(input);
    CHECK(!input.HasError());
    CHECK(player->GetHealthPackCount() == 2);
    player->RestoreDayState();
    CHECK(player->GetHealthPackCount() == 1);
    fixture.engine.StartNewGame();
    CHECK(player->GetHealthPackCount() == 0);
}

void TestNativeWrappingArithmetic()
{
    GameFixture fixture;
    fixture.engine.StartNewGame();
    auto* player = fixture.scene->GetPlayer();
    player->AddItem(1, false);

    soft3d::OutputDataStream visual;
    player->VisUnit::SaveState(visual);
    soft3d::OutputDataStream output;
    player->SaveState(output);
    std::vector<uint8_t> saved(output.GetData(), output.GetData() + output.GetSize() + 1);
    const std::size_t healthOffset = static_cast<std::size_t>(visual.GetSize() + 4);
    CHECK(healthOffset + 4 <= saved.size());
    auto loadHealth = [&](int32_t health) {
        const uint32_t bits = static_cast<uint32_t>(health);
        for (std::size_t index = 0; index < 4; ++index) {
            saved[healthOffset + index] = static_cast<uint8_t>(bits >> ((3 - index) * 8));
        }
        soft3d::InputDataStream input(saved.data(), static_cast<int32_t>(saved.size()));
        player->LoadState(input);
        CHECK(!input.HasError());
        CHECK(player->GetHealth() == health);
    };

    loadHealth(INT32_MAX);
    fixture.Execute(132, {Argument::Short(1)});
    CHECK(player->GetHealth() == 0 && player->IsDead());

    loadHealth(INT32_MIN);
    player->DamageHurt2();
    CHECK(player->GetHealth() == INT32_MAX - 29 && !player->IsDead());
    player->Update();
    CHECK(player->GetCurrentStateId() == game::PlayerHurt2);

    TestEnemy enemy;
    loadHealth(INT32_MIN);
    player->DamageHurt3(&enemy, 0x8000);
    CHECK(player->GetHealth() == INT32_MAX - 6 && !player->IsDead());

    loadHealth(INT32_MAX - 10);
    player->RestoreHeaderStatistics(INT32_MAX, 0, 0, 0);
    CHECK(player->UseItem(0) == 1);
    CHECK(player->GetHealth() == INT32_MIN + 39);
    CHECK(player->GetItemUseCount() == INT32_MIN);
    CHECK(player->GetHealthPackCount() == 0 && !player->HasItem(1));

    player->AddGunExperience(INT32_MAX);
    CHECK(player->GetGunExperience() == INT32_MAX && player->GetGunLevel() == 2);
    player->AddGunExperience(1);
    CHECK(player->GetGunExperience() == INT32_MIN && player->GetGunLevel() == 2);

    player->RestoreHeaderStatistics(0, INT32_MAX, INT32_MAX, INT32_MAX);
    player->NotifyEnemyKilled();
    CHECK(player->GetKillCount() == INT32_MIN);
    loadHealth(1);
    player->Damage(1000);
    CHECK(player->GetDeathCount() == INT32_MIN);
    for (int frame = 0; frame < 16; ++frame) player->Update();
    CHECK(player->GetPlayTime() == INT32_MIN);
}

void TestNativeInterruptionPriority()
{
    static constexpr int deathInterrupts[] = {
        game::PlayerStand, game::PlayerRun,
        game::PlayerAttackA1, game::PlayerAttackA2, game::PlayerAttackA3,
        game::PlayerAttackB1, game::PlayerAttackB2, game::PlayerAttackB3,
        game::PlayerAttackC1, game::PlayerAttackC2, game::PlayerAttackC3,
        game::PlayerHurt, game::PlayerHurt4, game::PlayerQTE,
    };
    static constexpr int noDeathInterrupt[] = {
        game::PlayerHurt2, game::PlayerHurt3, game::PlayerPush, game::PlayerHide, game::PlayerFPS,
    };
    GameFixture fixture;
    TestPushable pushable(fixture.scene->GetResources(), &fixture.engine.GetRenderer());
    CHECK(pushable.LoadObjects(u"r_ken_a", nullptr, 1) == soft3d::S3D_OK);
    auto runDeathCase = [&](int state, bool interrupted) {
        fixture.engine.StartNewGame();
        auto* player = fixture.scene->GetPlayer();
        if (state == game::PlayerHurt3) {
            player->LoadSpecialAnimations(fixture.scene->GetUnitManager()->GetData(), false);
        }
        if (state == game::PlayerPush) {
            player->StartPush(&pushable);
        } else {
            player->ChangeState(state);
        }
        player->Damage(1000);
        auto* next = player->GetState(state)->Update(player);
        CHECK(next == (interrupted ? player->GetState(game::PlayerDie) : nullptr));
    };
    for (int state : deathInterrupts) runDeathCase(state, true);
    for (int state : noDeathInterrupt) runDeathCase(state, false);

    fixture.engine.StartNewGame();
    auto* player = fixture.scene->GetPlayer();
    player->LoadSpecialAnimations(fixture.scene->GetUnitManager()->GetData(), false);
    TestEnemy enemy;
    player->DamageFrom(&enemy);
    player->DamageHurt2();
    player->DamageHurt3(&enemy, 0x8000);
    player->RequestHurt4();
    CHECK(player->CommonTransition() == player->GetState(game::PlayerHurt));
    player->ChangeState(game::PlayerHurt);
    player->ChangeState(game::PlayerStand);
    CHECK(player->CommonTransition() == player->GetState(game::PlayerHurt2));
    player->ChangeState(game::PlayerHurt2);
    player->ChangeState(game::PlayerStand);
    CHECK(player->CommonTransition() == player->GetState(game::PlayerHurt3));
    player->ChangeState(game::PlayerHurt3);
    player->ChangeState(game::PlayerStand);
    CHECK(player->CommonTransition() == player->GetState(game::PlayerHurt4));
    player->ChangeState(game::PlayerHurt4);
    player->ChangeState(game::PlayerStand);
    CHECK(player->CommonTransition() == nullptr);
    player->Damage(1000);
    player->DamageFrom(&enemy);
    CHECK(player->CommonTransition() == player->GetState(game::PlayerDie));
}

void TestMaterialAndAnimationOverrides()
{
    {
        GameFixture fixture;
        fixture.engine.StartNewGame();
        auto* player = fixture.scene->GetPlayer();
        auto* resources = fixture.scene->GetResources();
        auto expected = [resources](const char16_t* name) {
            return dynamic_cast<soft3d::TextureRes*>(resources->GetResource(
                soft3d::ResourceTexture, 2, name))->GetTexture();
        };
        auto check = [player](const soft3d::Texture* texture) {
            for (std::size_t index = 0; index < player->GetObjectCount(); ++index) {
                CHECK(player->GetObject(index)->GetMaterialTexture(0) == texture);
            }
        };
        soft3d::VisUnit* visual = player;
        fixture.scene->SetEventFlag(1000);
        CHECK(visual->LoadMaterials() == soft3d::S3D_OK);
        check(expected(u"dj_ken_ab"));
        fixture.scene->SetEventFlag(1001);
        CHECK(visual->LoadMaterials() == soft3d::S3D_OK);
        check(expected(u"dj_ken_ab"));
        fixture.scene->ClearEventFlags();
        fixture.scene->SetEventFlag(1001);
        CHECK(visual->LoadMaterials() == soft3d::S3D_OK);
        check(expected(u"dj_ken_ac"));
        player->SetYoung(true);
        const soft3d::Texture* before = player->GetObject(0)->GetMaterialTexture(0);
        CHECK(visual->LoadMaterials() == soft3d::S3D_OK);
        CHECK(player->GetObject(0)->GetMaterialTexture(0) == before);
    }
    {
        GameFixture fixture;
        fixture.engine.StartNewGame();
        auto* player = fixture.scene->GetPlayer();
        player->PrepareWeapon(fixture.scene->GetUnitManager()->GetData(), 3);
        player->SetWeapon(3);
        player->AddGunExperience(100);
        player->EnableShadow(false);
        player->GetShadowObject()->SetAnimationSpeed(300);
        player->StartHeavyAttack();
        CHECK(player->GetObject(0)->GetAnimationSpeed() == 0x1c2);
        CHECK(player->GetShadowObject()->GetAnimationSpeed() == 300);
        player->EnableShadow(true);
        player->ChangeState(game::PlayerAttackC3);
        CHECK(player->GetShadowObject()->GetAnimationSpeed() == 0x1c2);
    }
}

} // namespace

int main()
{
    try {
        TestEveryStateAndRegistration();
        TestAttackChainsAndDamage();
        TestHurtDeathQteHideAndPush();
        TestFirstPersonVentMovement();
        TestInventoryAndPersistence();
        TestHealthPackSnapshotPersistence();
        TestNativeWrappingArithmetic();
        TestPlayerCommands();
        TestPushDetection();
        TestRecoveredPlayerApis();
        TestSpecialAnimationPaths();
        TestSwordConstructionAndCulling();
        TestDamageAndResetBoundaries();
        TestAttackRangeAndTargetFiltering();
        TestNativeMeleeTableAndHealthThirds();
        TestNativeQteKeySelection();
        TestNativeInterruptionPriority();
        TestMaterialAndAnimationOverrides();
        TestEngineInputAndFrames();
        std::cout << "game player tests passed\n";
        return 0;
    } catch (const std::exception& error) {
        std::cerr << error.what() << '\n';
        return 1;
    }
}
