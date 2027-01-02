#include <algorithm>
#include <array>
#include <atomic>
#include <condition_variable>
#include <cstdint>
#include <iostream>
#include <memory>
#include <mutex>
#include <stdexcept>
#include <string>
#include <thread>
#include <vector>

#define private public
#include "soft3d/Units.hpp"
#undef private

#include "game/Enemy.hpp"
#include "game/Boss.hpp"
#include "game/GameSI.hpp"
#include "game/GameUiController.hpp"
#include "game/Lord.hpp"
#include "game/MaidBully.hpp"
#include "game/NamedEnemies.hpp"
#include "game/Scene.hpp"
#include "game/SpecialEnemies.hpp"
#include "platform/dummy/DummyVideoBackend.hpp"
#include "soft3d/Animation.hpp"
#include "soft3d/AudioData.hpp"
#include "soft3d/GameUIDlg.hpp"

namespace {

#define CHECK(condition) Check((condition), __LINE__)

void Check(bool condition, int line)
{
    if (!condition) throw std::runtime_error("check failed at line " + std::to_string(line));
}

void CheckVec(const soft3d::Vec3& actual, const soft3d::Vec3& expected, int line)
{
    Check(actual.x == expected.x && actual.y == expected.y && actual.z == expected.z, line);
}

uint32_t FrameHash(soft3d::GameEngine& engine)
{
    const auto* video = dynamic_cast<const soft3d::platform::DummyVideoBackend*>(
        engine.GetVideo().GetBackend());
    CHECK(video != nullptr);
    uint32_t hash = 2166136261U;
    for (uint32_t pixel : video->GetPresentedPixels()) {
        hash = (hash ^ pixel) * 16777619U;
    }
    return hash;
}

#define CHECK_VEC(actual, ...) CheckVec((actual), soft3d::Vec3 __VA_ARGS__, __LINE__)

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
    static Argument Bool(bool value) { return {soft3d::ScriptValueType::Bool, value ? 1 : 0, {}}; }
    static Argument String(const char* value) { return {soft3d::ScriptValueType::String, 0, value}; }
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

std::vector<uint8_t> MakeHostScript(uint16_t id, const std::vector<Argument>& arguments, bool output)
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
        hooks.loadGame = [this](int slot) { return scene->LoadSaveSlot(slot); };
        hooks.returnToMenu = [this] { scene->ReturnToMainMenu(); };
        engine.SetGameplayHooks(std::move(hooks));
        scene->GetUiController()->InstallHooks();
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

    void Add(int32_t id, int32_t type = 0, int32_t health = 50,
             soft3d::Fixed x = 0, soft3d::Fixed z = 0)
    {
        Execute(180, {Argument::Short(static_cast<int16_t>(id)), Argument::Int(type),
            Argument::Short(static_cast<int16_t>(health)), Argument::Fixed(x), Argument::Fixed(0),
            Argument::Fixed(z), Argument::Fixed(0), Argument::Fixed(0), Argument::Fixed(0x10000)});
    }

    soft3d::GameEngine engine;
    game::Scene* scene = nullptr;
    std::unique_ptr<game::GameSI> gameInterface;
};

class ProbeEnemy final : public game::Enemy {
public:
    explicit ProbeEnemy(const soft3d::UnitManagerContext& context)
        : Enemy(context.resources, context.renderer, context.audio, context.bsp) {}
    ~ProbeEnemy() { StopSound(); }

    using Enemy::AdvanceWaypoint;
    using Enemy::BeginChase;
    using Enemy::StopMotion;
    using Enemy::UpdateWaitTimer;

    void StopSound() override
    {
        ++stopSoundCalls;
        Enemy::StopSound();
    }

    int stopSoundCalls = 0;

    void ForceState(int32_t value) { state = value; }
    void ForceDistance(soft3d::Fixed value) { playerDistance = value; }
    void ForceFinished(bool value) { SetAnimationFinished(value); }
    void ForceStateTime(int16_t value) { stateTime = value; }
    void ForceWaitTimer(int16_t value) { waitTimer = value; }
    void ForceAlertRecoveryDelay(int16_t value) { alertRecoveryDelay = value; }
    void ForceIdleAlertDelay(int16_t value) { idleAlertDelay = value; }
    void ForceVisible(bool value) { playerVisible = value ? 1 : 0; }
    void ForceCurrentWaypoint(int32_t value) { currentWaypoint = value; }
    void ForceWaypointDirection(int16_t value) { waypointDirection = value; }
    void ForceAttackWindow(int16_t start, int16_t end)
    {
        attackStart = start;
        attackEnd = end;
    }
    void ForceTraceState(bool movement, bool ground)
    {
        movementTrace->startSolid = movement;
        groundTrace->startSolid = ground;
    }
    bool MovementTraceCollision() const { return movementTrace->startSolid; }
    bool GroundTraceCollision() const { return groundTrace->startSolid; }
    void SnapshotResources()
    {
        std::copy_n(animations.begin(), defaultAnimations.size(), defaultAnimations.begin());
        std::copy_n(sounds.begin(), defaultSounds.size(), defaultSounds.begin());
    }
};

template <typename T>
class VariantProbe : public T {
public:
    VariantProbe(const soft3d::UnitManagerContext& context, const game::GameData& data)
        : T(context, data) {}
    ~VariantProbe() { this->StopSound(); }

    void ForceState(int32_t value) { this->state = value; }
    void ForceDistance(soft3d::Fixed value) { this->playerDistance = value; }
    void ForceFinished(bool value) { this->SetAnimationFinished(value); }
    void ForceStateTime(int16_t value) { this->stateTime = value; }
    void ForceWaitTimer(int16_t value) { this->waitTimer = value; }
    void ForceVisible(bool value) { this->playerVisible = value ? 1 : 0; }
    void ForceReachedCurrentPathNode(bool value) { this->reachedCurrentPathNode = value; }
    bool HasReachedCurrentPathNode() const { return this->reachedCurrentPathNode; }
    void ForceHitCooldown(int16_t value) { this->hitCooldown = value; }
    void ForceGroundCollision(bool value) { this->groundTrace->startSolid = value; }
    void ForceAttackCooldown(int16_t value) { this->attackCooldown = value; }
    void ForceKnockbackChance(int32_t value) { this->knockbackChance = value; }
    void ForceAttackWindow(int16_t start, int16_t end)
    {
        this->attackStart = start;
        this->attackEnd = end;
    }
    void ForceTraceState(bool movement, bool ground)
    {
        this->movementTrace->startSolid = movement;
        this->groundTrace->startSolid = ground;
    }
    bool MovementTraceCollision() const { return this->movementTrace->startSolid; }
    bool GroundTraceCollision() const { return this->groundTrace->startSolid; }
};

class FatMaidProbe final : public VariantProbe<game::FatMaid> {
public:
    using VariantProbe<game::FatMaid>::VariantProbe;
    using game::FatMaid::CanThrowProjectile;
    using game::FatMaid::UpdateProjectile;
    using game::FatMaid::UpdateThrow;
    void ForceThrowCooldown(int32_t value) { throwCooldown = value; }
    void ForceStayBoxAttached(int16_t value) { stayBoxAttached = value; }
    void ForceProjectileState(int32_t value) { projectileState = value; }
    const soft3d::Vec3& GetProjectileStart() const { return projectileStart; }
};

class BullyDay3Probe final : public VariantProbe<game::BullyDay3> {
public:
    using VariantProbe<game::BullyDay3>::VariantProbe;
    using game::BullyDay3::BeginQte;
    using game::BullyDay3::UpdateCharge;
    using game::BullyDay3::UpdateQte;
    void ForceAttackKind(int32_t value) { attackKind = value; }
    void ForceEncounterMode(int32_t value) { encounterMode = value; }
};

class BullyDay5Probe final : public VariantProbe<game::BullyDay5> {
public:
    using VariantProbe<game::BullyDay5>::VariantProbe;
    using game::BullyDay5::BeginSlamAttack;
    using game::BullyDay5::BeginThrowAttack;
    using game::BullyDay5::UpdateChargeAttack;
    using game::BullyDay5::UpdatePickup;
    using game::BullyDay5::UpdateSlam;
    using game::BullyDay5::UpdateThrow;
    using game::BullyDay5::UpdateThrownSaw;
    void ForceThrowPhase(int32_t value) { throwPhase = value; }
    void ForceSawState(int32_t value) { sawState = value; }
};

class WormProbe final : public VariantProbe<game::Worm> {
public:
    using VariantProbe<game::Worm>::VariantProbe;
    void ForcePlayerCollision()
    {
        unitQueryResult.count = 1;
        unitQueryResult.units[0] = player;
    }
    void ForceVerticalVelocity(soft3d::Fixed value) { velocity.y = value; }
};

class VictorProbe final : public VariantProbe<game::Victor> {
public:
    using VariantProbe<game::Victor>::VariantProbe;
    using game::Victor::BeginLeapAtPlayer;
    using game::Victor::UpdateLeap;
    bool UpdatePerception() override
    {
        if (!forcePerception) return game::Enemy::UpdatePerception();
        playerVisible = 1;
        return true;
    }
    void ForceLeapPhase(int32_t value) { leapPhase = value; }
    void ForceUnitCollision() { unitCollision = true; }
    soft3d::AudioData* GetPlayedSound() const
    {
        return soundInstance != nullptr ? soundInstance->GetData() : nullptr;
    }
    bool forcePerception = false;
};

class SamProbe final : public VariantProbe<game::Sam> {
public:
    using VariantProbe<game::Sam>::VariantProbe;
    void ForceDeathCountdown(int16_t value) { deathCountdown = value; }
};

class DarkKenProbe final : public VariantProbe<game::DarkKen> {
public:
    using VariantProbe<game::DarkKen>::VariantProbe;
    using game::DarkKen::ChooseNextRegion;
    using game::DarkKen::InitializeRegions;
    void ForceAttackCooldown(int16_t value) { attackCooldown = value; }
    void ForceTauntCooldown(int32_t value) { tauntCooldown = value; }
    void ForceRegionState(int32_t current, const std::array<int32_t, 3>& recent,
                          const soft3d::Vec3& target)
    {
        currentRegion = current;
        recentRegions = recent;
        regionTarget = target;
    }
    void ForceRegionNeighbors(std::size_t region, const std::array<uint8_t, 15>& values)
    {
        regionNeighbors[region] = values;
    }
    std::array<int32_t, 3> GetRecentRegions() const { return recentRegions; }
    int32_t GetCacheLevel() const { return cacheLevel; }
};

class LordProbe final : public VariantProbe<game::Lord> {
public:
    using VariantProbe<game::Lord>::VariantProbe;
    using game::Lord::RestorePlayerAndCamera;
    using game::Lord::SetEquipmentStage;
    using game::Lord::TryBeginLeap;
    using game::Lord::UpdateEncounter;
    using game::Lord::UpdateLeap;
    void ForceEncounter(int32_t phase, int32_t timer)
    {
        encounterPhase = phase;
        encounterTimer = timer;
    }
    void ForceEquipment(int32_t value) { equipmentStage = value; }
    void ForceLeapPhase(int32_t value) { leapPhase = value; }
    void ForceVerticalVelocity(soft3d::Fixed value) { velocity.y = value; }
    void ForceGroundCollision(bool value) { groundTrace->startSolid = value; }
    void ForceHaste(int32_t value) { haste = value; }
    int32_t GetAlternateAttackStart() const { return alternateAttackStart; }
    soft3d::Fixed GetPrimaryImpulse() const { return primaryHitImpulse; }
    soft3d::Fixed GetAlternateImpulse() const { return alternateHitImpulse; }
};

class BossProbe final : public game::Boss {
public:
    explicit BossProbe(const soft3d::UnitManagerContext& context) : Boss(context) {}
    void ForceFinished(bool value) { SetAnimationFinished(value); }
};

template <typename T>
void PrepareVariant(GameFixture& fixture, T& enemy, const char16_t* model = nullptr)
{
    enemy.SetManager(fixture.scene->GetUnitManager());
    enemy.SetPlayer(fixture.scene->GetPlayer());
    if (model != nullptr) {
        enemy.LoadResources(model, nullptr, nullptr);
    }
    enemy.Spawn({});
    CHECK(enemy.GetObject(0) != nullptr);
}

void PrepareProbe(GameFixture& fixture, ProbeEnemy& enemy)
{
    enemy.ConfigureCommonDefaults(game::GetEnemyCommonConfig(0));
    enemy.SetManager(fixture.scene->GetUnitManager());
    enemy.SetPlayer(fixture.scene->GetPlayer());
    enemy.LoadResources(u"r_nvyong_a", nullptr, nullptr);
    for (int index = 0; index < 6; ++index) {
        enemy.SetAnimationResource(index,
            fixture.scene->GetUnitManager()->GetData().GetAnimationName(87 + index));
        enemy.SetSoundResource(index,
            fixture.scene->GetUnitManager()->GetData().GetSoundName(33 + index));
    }
    enemy.SnapshotResources();
    CHECK(enemy.GetObject(0) != nullptr);
}

void TestConstructorDefaults()
{
    static constexpr std::array<game::EnemyCommonConfig, 17> expected{{
        {10, 50, 15, 0x90000, 0x88000, 24, 3, 6, 64, 24, 0x2666, 0x9999, 250, 0xb333, 0xa0000, 0, true},
        {11, 999999999, 30, 0x80000, 0x78000, 24, 11, 14, 64, 32, 0x8000, 0x8000, 800, 0x8000, 0x27100000, 0, false},
        {12, 200, 15, 0x80000, 0x80000, 8, 11, 14, 64, 32, 0x8000, 0x8000, 800, 0x8000, 0x27100000, 0, false},
        {13, 9999, 25, 0x88000, 0x80000, 48, 8, 10, 0, 0, 0x6666, 0x6666, 1000, 0, 0x27100000, 0, true},
        {14, 1, 15, 0x78000, 0x80000, 32, 8, 10, 0, 0, 0, 0, 0, 0, 0x80000, 0, false},
        {15, 80, 15, 0xb0000, 0xb0000, 24, 7, 11, 36, 96, 0x3333, 0x3333, 500, 0x8000, 0xa0000, 0, true},
        {16, 9999, 25, 0x90000, 0x88000, 24, 8, 10, 32, 96, 0x4000, 0x4000, 999, 0, 0xb0000, 0, true},
        {17, 50, 15, 0x78000, 0x70000, 16, 3, 6, 16, 80, 0x3333, 0x9999, 100, 0xb333, 0xa0000, 0, true},
        {18, 240, 0, 0xb0000, 0xa0000, 8, 14, 16, 0, 0, 0x4ccc, 0x4ccc, 1000, 0, 0x27100000, 0, false},
        {19, 60, 20, 0x70000, 0x68000, 24, 7, 9, 32, 90, 0x1999, 0x1999, 500, 0x9999, 0x90000, 2, true},
        {20, 1, 5, 0, 0x80000, 32, 0, 255, 8, 24, 0x3333, 0x3333, 0, 0, 0x80000, 1, false},
        {21, 60, 0, 0, 0, 255, 0, 0, 64, 16, 0x3333, 0x3333, 0, 0xb333, 0, 1, true},
        {22, 150, 30, 0x80000, 0x78000, 32, 7, 9, 64, 32, 0x8000, 0xb333, 800, 0x6666, 0x140000, 8, true},
        {23, 260, 25, 0x98000, 0x98000, 40, 6, 7, 64, 32, 0x5999, 0x5999, 1000, 0x6666, 0x27100000, 30, false},
        {24, 40, 35, 0, 0x1e0000, 40, 0, 0, 0, 0, 0x13333, 0x13333, 1000, 0, 0x3e80000, 0, false},
        {25, 1, 0, 0, 0, 255, 0, 0, 9999, 1, 0x4ccc, 0x4ccc, 0, 0, 0, 10, true},
        {26, 9999, 0, 0, 0x40000, 255, 0, 0, 0, 0, 0x8ccc, 0x8ccc, 0, 0, 0x27100000, 0, true},
    }};
    GameFixture fixture;
    auto* manager = fixture.scene->GetUnitManager();
    for (int32_t type = 0; type < 17; ++type) {
        const auto& config = expected[static_cast<std::size_t>(type)];
        const game::Enemy* enemy = manager->GetPooledEnemy(type, 0);
        CHECK(enemy != nullptr && enemy->GetEnemyType() == type);
        CHECK(enemy->GetUnitType() == config.unitType);
        CHECK(enemy->GetMaxHealth() == config.maxHealth);
        CHECK(enemy->GetAttackPower() == config.attackPower);
        CHECK(enemy->GetHitDistance() == config.hitDistance);
        CHECK(enemy->GetAttackRange() == config.attackRange);
        CHECK(enemy->GetAttackInterval() == config.attackInterval);
        CHECK(enemy->GetAttackStart() == config.attackStart);
        CHECK(enemy->GetAttackEnd() == config.attackEnd);
        CHECK(enemy->GetAlertRecoveryDelay() == config.alertRecoveryDelay);
        CHECK(enemy->GetIdleAlertDelay() == config.idleAlertDelay);
        CHECK(enemy->GetAlertSpeed() == config.alertSpeed);
        CHECK(enemy->GetChaseSpeed() == config.chaseSpeed);
        CHECK(enemy->GetKnockbackChance() == config.knockbackChance);
        CHECK(enemy->GetKnockbackSpeed() == config.knockbackSpeed);
        CHECK(enemy->GetPerceptionRange() == config.perceptionRange);
        CHECK(enemy->GetGunExperienceReward() == config.gunExperienceReward);
        CHECK(enemy->IsPositionalAudio() == config.positionalAudio);
    }
}

void TestCommonAiAndPersistence()
{
    GameFixture fixture;
    auto* manager = fixture.scene->GetUnitManager();
    auto* player = fixture.scene->GetPlayer();
    ProbeEnemy enemy(manager->GetContext());
    PrepareProbe(fixture, enemy);
    enemy.SetUnitId(100);
    enemy.ForceTraceState(true, true);
    enemy.Spawn({});
    CHECK(!enemy.MovementTraceCollision());
    CHECK(enemy.GroundTraceCollision());
    enemy.ForceTraceState(false, false);
    CHECK(enemy.stopSoundCalls == 0);
    enemy.StopSound();
    CHECK(enemy.stopSoundCalls == 1);
    enemy.stopSoundCalls = 0;
    enemy.SetPosition({});
    CHECK(enemy.GetState() == game::EnemyIdle && enemy.GetHealth() == 50);
    CHECK(enemy.GetObject(0)->GetAnimation() != nullptr);
    player->SetPosition({0, 0, 0x90000});
    enemy.SetDirection(soft3d::Subtract(player->GetPosition(), enemy.GetPosition()));
    enemy.Update();
    CHECK(enemy.GetState() == game::EnemyChase && enemy.IsPlayerVisible());
    CHECK(enemy.GetPlayerDistance() == 0x90000);
    CHECK(enemy.SelectAttack() == 0);
    enemy.ForceDistance(0x20000);
    CHECK(enemy.SelectAttack() == 1);
    CHECK(enemy.RequestAttack() && enemy.GetState() == game::EnemyAttack);
    enemy.ForceStateTime(enemy.GetAttackStart());
    player->SetCollisionBounds({
        soft3d::Subtract(player->GetPosition(), {0x10000, 0x10000, 0x10000}),
        soft3d::Add(player->GetPosition(), {0x10000, 0x10000, 0x10000})});
    const int32_t playerHealth = player->GetHealth();
    CHECK(enemy.TestAttackHit());
    CHECK(player->GetHealth() == playerHealth - enemy.GetAttackPower());
    CHECK(!enemy.TestAttackHit());
    enemy.BeginAttack();
    enemy.ForceAttackWindow(0, INT16_MIN);
    CHECK(enemy.TestAttackHit());
    enemy.ForceAttackWindow(3, 6);
    enemy.ForceFinished(true);
    enemy.UpdateAttack();
    CHECK(enemy.GetState() == game::EnemyIdle);
    CHECK(enemy.GetAttackCooldown() == enemy.GetAttackInterval());

    enemy.Damage(10);
    CHECK(enemy.GetHealth() == 40 && enemy.GetState() == game::EnemyKnockback);
    CHECK(enemy.GetHitCooldown() == 8 && enemy.GetBloodLife() == 9);
    enemy.Reset();
    enemy.Spawn({});
    CHECK(enemy.IsKnockbackPending());
    enemy.Damage(10);
    enemy.ForceFinished(true);
    enemy.UpdateKnockback();
    CHECK(enemy.GetState() == game::EnemyIdle);
    enemy.Damage(1000);
    CHECK(enemy.GetState() == game::EnemyDying && enemy.GetDeathCountdown() == 12);
    CHECK(player->GetKillCount() == 1 && player->GetGunExperience() == 0);
    for (int index = 0; index < 12; ++index) {
        enemy.ForceFinished(true);
        enemy.UpdateDeath();
    }
    CHECK(enemy.GetState() == game::EnemyDead && enemy.IsRemoved());
    CHECK(!enemy.IsCollisionEnabled() && enemy.QueryPoint(enemy.GetPosition()) == nullptr);
    enemy.Reset();
    CHECK(enemy.GetState() == game::EnemyRemoved && enemy.GetWaypointCount() == 0);

    enemy.Spawn({});
    enemy.AddWaypoint({}, 10, {0, 0, 0x10000});
    enemy.AddWaypoint({}, 20, {0, 0, 0x10000});
    enemy.AddWaypoint({}, 30, {0, 0, 0x10000});
    CHECK(enemy.GetWaypointCount() == 3 && enemy.GetCurrentWaypointIndex() == 0);
    CHECK(enemy.AdvanceWaypoint() && enemy.GetCurrentWaypointIndex() == 1);
    CHECK(enemy.GetWaitTimer() == 20);
    CHECK(enemy.AdvanceWaypoint() && enemy.GetCurrentWaypointIndex() == 2);
    CHECK(enemy.GetWaitTimer() == 30);
    CHECK(enemy.AdvanceWaypoint() && enemy.GetCurrentWaypointIndex() == 1);
    CHECK(enemy.GetWaypointDirection() == 0);
    enemy.ForceCurrentWaypoint(2);
    enemy.ForceWaypointDirection(1);
    enemy.ForceVisible(true);
    enemy.SetWaypointLoop(true);
    CHECK(enemy.AdvanceWaypoint() && enemy.GetCurrentWaypointIndex() == 0);
    CHECK(enemy.GetWaypointDirection() == 1);
    enemy.ClearWaypoints();
    CHECK(!enemy.HasCurrentWaypoint());

    enemy.ForceState(game::EnemyIdle);
    enemy.ForceWaitTimer(0);
    CHECK(enemy.UpdateWaitTimer() && enemy.GetWaitTimer() == -1);
    enemy.AddWaypoint({}, 1, {});
    enemy.ForceWaitTimer(-1);
    enemy.UpdateAlertDelay();
    CHECK(enemy.GetWaitTimer() >= 24);
    enemy.ForceWaitTimer(0);
    enemy.UpdateAlertDelay();
    CHECK(enemy.GetState() == game::EnemyAlert);

    enemy.ForceAlertRecoveryDelay(static_cast<int16_t>(0x8001));
    enemy.ForceWaitTimer(-1);
    manager->ResetRandomSeed(0x12345678);
    CHECK(!enemy.UpdateWaitTimer());
    CHECK(enemy.GetStateTime() == 13289);
    CHECK(enemy.GetWaitTimer() == static_cast<int16_t>(0x8001 + 13289));
    enemy.ForceIdleAlertDelay(static_cast<int16_t>(0x8001));
    enemy.ForceWaitTimer(-1);
    manager->ResetRandomSeed(0x12345678);
    enemy.UpdateAlertDelay();
    CHECK(enemy.GetStateTime() == 13289);
    CHECK(enemy.GetWaitTimer() == static_cast<int16_t>(0x8001 + 13289));
    enemy.SetNavigationEnabled(true);
    enemy.Update();
    CHECK(enemy.IsNavigationEnabled());
    enemy.SetNavigationEnabled(false);
    CHECK(!enemy.IsNavigationEnabled());

    enemy.SetStopped(true);
    CHECK(enemy.IsStopped() && enemy.GetMoveMode() == game::EnemyNoMovement &&
          !enemy.IsPlayerVisible());
    CHECK(enemy.MoveTo({0x100000, 0, 0}));
    CHECK(enemy.GetPosition().x == 0);
    enemy.SetStopped(false);
    CHECK(!enemy.MoveTo({0x100000, 0, 0}));
    CHECK(enemy.GetMoveMode() == game::EnemyMoveToTarget);
    CHECK(enemy.MoveTo({0, 0x40000, 0}) == 1);
    CHECK(enemy.GetMoveMode() == game::EnemyNoMovement && enemy.GetPosition().y == 0x40000);
    CHECK(!enemy.MoveTo({0x100000, 0, 0}));
    enemy.SetVelocity({1,2,3});
    enemy.SetNavigationEnabled(true);
    CHECK(enemy.GetMoveMode() == game::EnemyNoMovement);
    CheckVec(enemy.GetVelocity(), soft3d::Vec3{}, __LINE__);
    CHECK(!enemy.MoveTo({0, 0x40000, 0}));
    enemy.SetNavigationEnabled(false);
    enemy.StopMotion();
    enemy.ForceState(game::EnemyIdle);
    enemy.ForceDistance(0x20000);
    enemy.FollowPlayer();
    CHECK(enemy.GetMoveMode() == game::EnemyFollowPlayer);
    CHECK(enemy.SelectAttack() == 0);
    enemy.SetNavigationEnabled(true);
    CHECK(enemy.GetMoveMode() == game::EnemyNoMovement);
    enemy.SetNavigationEnabled(false);

    // Native arrival stores the shared target and clears the shared mode (0x76cb0, 0x76d50).
    const soft3d::Vec3 arrivalTarget{0x1100,0x2200,0x300};
    enemy.SetPosition({0x100,0x200,0x300});
    enemy.ForceState(game::EnemyIdle);
    enemy.ForceDistance(0x7f000000);
    enemy.ForceVisible(false);
    enemy.FollowPlayer();
    CHECK(enemy.NavigateTo(arrivalTarget, 0x2000));
    CHECK(enemy.GetMoveMode() == game::EnemyNoMovement);
    CheckVec(enemy.GetMoveTarget(), arrivalTarget, __LINE__);
    CheckVec(enemy.GetNavigationTarget(), arrivalTarget, __LINE__);
    CheckVec(enemy.GetVelocity(), soft3d::Vec3{}, __LINE__);
    soft3d::Vec3 separatedPlayer = player->GetPosition();
    separatedPlayer.y = soft3d::AddFixed(separatedPlayer.y, 0x60000);
    player->SetPosition(separatedPlayer);
    enemy.UpdateIdle();
    CHECK(enemy.GetState() == game::EnemyIdle && enemy.GetMoveMode() == game::EnemyNoMovement);

    soft3d::OutputDataStream saved;
    enemy.SaveState(saved);
    ProbeEnemy restored(manager->GetContext());
    PrepareProbe(fixture, restored);
    soft3d::InputDataStream input;
    input.SetData(saved.GetData(), saved.GetSize());
    int32_t serializedType = 0;
    CHECK(input.ReadInt32(serializedType) == soft3d::S3D_OK);
    restored.LoadState(input);
    CHECK(input.IsEnd());
    soft3d::OutputDataStream second;
    restored.SaveState(second);
    CHECK(second.GetSize() == saved.GetSize());
    CHECK(std::equal(saved.GetData(), saved.GetData() + saved.GetSize(), second.GetData()));
    CHECK(restored.GetEnemyType() == enemy.GetEnemyType() && restored.GetHealth() == enemy.GetHealth());
    CHECK(restored.GetState() == enemy.GetState());
    CHECK(saved.GetSize() >= 16);
    const uint8_t* tail = saved.GetData() + saved.GetSize() - 16;
    CHECK(tail[0] == 0 && tail[1] == 0 && tail[2] == 0 && tail[3] == 0);

    restored.Damage(INT32_MIN);
    CHECK(restored.GetHealth() == INT32_MIN + 50);
    CHECK(restored.GetState() == game::EnemyDying);
    CHECK(enemy.stopSoundCalls == 0 && restored.stopSoundCalls == 0);
}

void TestBloodVibrationGate()
{
    GameFixture fixture;
    auto* manager = fixture.scene->GetUnitManager();
    ProbeEnemy enemy(manager->GetContext());
    PrepareProbe(fixture, enemy);
    enemy.Spawn({});
    manager->ResetRandomSeed(0x12345678);

    fixture.engine.SetVibrationEnabled(false);
    enemy.Damage(10);
    const uint32_t disabledHitState = *manager->GetRandomState();
    for (int index = 0; index < 8; ++index) {
        enemy.ForceState(game::EnemyHurt);
        enemy.Update();
    }
    CHECK(enemy.GetBloodLife() == 1);
    CHECK(*manager->GetRandomState() == disabledHitState);

    fixture.engine.SetVibrationEnabled(true);
    enemy.Damage(10);
    uint32_t expected = *manager->GetRandomState();
    for (int index = 0; index < 8; ++index) {
        enemy.ForceState(game::EnemyHurt);
        enemy.Update();
    }
    for (int draw = 0; draw < 3; ++draw) {
        expected = expected * 0x343fdU + 0x269ec3U;
    }
    CHECK(enemy.GetBloodLife() == 1);
    CHECK(*manager->GetRandomState() == expected);
}

void TestPoolsAndCommands()
{
    GameFixture fixture;
    auto* manager = fixture.scene->GetUnitManager();
    manager->PrepareDayEnemies(2);
    CHECK(manager->GetPooledEnemy(-1, 0) == nullptr);
    CHECK(manager->GetPooledEnemy(17, 0) == nullptr);
    CHECK(game::IsSingletonEnemyType(1) && !game::IsSingletonEnemyType(0));
    CHECK(manager->GetPooledEnemy(0, 0)->GetMaxHealth() == 50);
    CHECK(manager->GetPooledEnemy(1, 0)->GetMaxHealth() == 999999999);
    CHECK(manager->GetPooledEnemy(0, 0)->GetObject(0) != nullptr);
    CHECK(manager->GetPooledEnemy(0, 0)->GetAnimationResource(0) != nullptr);
    CHECK(manager->GetPooledEnemy(0, 0)->GetSoundResource(1) != nullptr);

    for (int index = 0; index < 8; ++index) fixture.Add(100 + index, 0, 50, index * 0x10000);
    CHECK(manager->GetBucketCount(0) == 8);
    fixture.Add(200);
    CHECK(manager->GetBucketCount(0) == 8);
    fixture.Add(201, -1);
    CHECK(manager->GetBucketCount(0) == 8);
    fixture.Add(202, 0, 0);
    CHECK(manager->GetBucketCount(0) == 8);
    fixture.Add(203, 1, -1, 0x100000);
    fixture.Add(204, 1, -1, 0x200000);
    CHECK(manager->GetBucketCount(0) == 9);

    fixture.Execute(197, {Argument::Short(100)});
    CHECK(manager->FindEnemy(100) == nullptr);
    fixture.Add(205, 0, -1, 0x1000000);
    CHECK(manager->FindEnemy(205) == manager->GetPooledEnemy(0, 0));
    CHECK(manager->FindEnemy(205)->GetHealth() == 50);
    CHECK(fixture.Execute(185, {Argument::Short(100)}, true) == 1);
    CHECK(fixture.Execute(185, {Argument::Short(205)}, true) == 0);

    auto* enemy = manager->FindEnemy(101);
    CHECK(enemy != nullptr);
    fixture.Execute(181, {Argument::Short(101)});
    CHECK(enemy->GetSpawnRecord() != nullptr);
    CHECK(enemy->GetSpawnRecord()->enemyType == 0 && enemy->GetSpawnRecord()->unitId == 101);
    fixture.Execute(182, {Argument::Short(101), Argument::Bool(false)});
    CHECK(enemy->GetObject(0)->GetRenderMode() == soft3d::ObjectRenderMode::SecondaryStreams);
    fixture.Execute(182, {Argument::Short(101), Argument::Bool(true)});
    CHECK(enemy->GetObject(0)->GetRenderMode() == soft3d::ObjectRenderMode::Normal);
    fixture.Execute(183, {Argument::Short(101), Argument::String("r_nvyong_walk_a"), Argument::Bool(false)});
    CHECK(enemy->GetAnimation() != nullptr && !enemy->GetObject(0)->IsAnimationLooping());
    enemy->GetObject(0)->SetAnimationTime(enemy->GetAnimation()->GetEndTime());
    enemy->PostUpdate();
    CHECK(fixture.Execute(184, {Argument::Short(101)}, true) == 1);
    CHECK(fixture.Execute(184, {Argument::Short(9999)}, true) == 0);
    CHECK(fixture.Execute(186, {Argument::Short(101)}, true) == 50);
    fixture.Execute(187, {Argument::Short(101), Argument::Short(25)});
    CHECK(fixture.Execute(186, {Argument::Short(101)}, true) == 25);
    fixture.Execute(187, {Argument::Short(101), Argument::Short(-1)});
    CHECK(enemy->GetHealth() == 50);
    CHECK(fixture.Execute(188, {Argument::Short(101)}, true) == 15);
    fixture.Execute(189, {Argument::Short(101), Argument::Int(30)});
    CHECK(enemy->GetAttackPower() == 30);
    CHECK(fixture.Execute(188, {Argument::Short(9999)}, true) == 0);

    fixture.Execute(190, {Argument::Short(101), Argument::Fixed(0x10000), Argument::Fixed(0),
                          Argument::Fixed(0)});
    CHECK(enemy->GetObject(0)->GetAxisZ().x == 0x10000);
    fixture.Execute(191, {Argument::Short(101), Argument::Fixed(0x10000), Argument::Fixed(0x20000),
                          Argument::Fixed(0x30000)});
    CHECK_VEC(enemy->GetPosition(), {0x10000, 0x20000, 0x30000});
    CHECK(fixture.Execute(192, {Argument::Short(101), Argument::Fixed(0x10000),
        Argument::Fixed(0x40000), Argument::Fixed(0x30000)}, true) == 1);
    CHECK(enemy->GetPosition().y == 0x40000);
    CHECK(fixture.Execute(192, {Argument::Short(101), Argument::Fixed(0x1000000),
        Argument::Fixed(0), Argument::Fixed(0)}, true) == 0);
    CHECK(fixture.Execute(193, {Argument::Short(101), Argument::Fixed(enemy->GetPosition().x),
        Argument::Fixed(enemy->GetPosition().y), Argument::Fixed(enemy->GetPosition().z)}, true) == 1);
    CHECK(fixture.Execute(193, {Argument::Short(101), Argument::Fixed(enemy->GetPosition().x),
        Argument::Fixed(enemy->GetPosition().y), Argument::Fixed(enemy->GetPosition().z)}, true) == 0);
    enemy->Update();
    const soft3d::ObjectBounds& bounds = enemy->GetCollisionBounds();
    CHECK(fixture.Execute(194, {Argument::Short(101), Argument::Fixed(bounds.minimum.x),
        Argument::Fixed(bounds.minimum.y), Argument::Fixed(bounds.minimum.z),
        Argument::Fixed(bounds.maximum.x), Argument::Fixed(bounds.maximum.y),
        Argument::Fixed(bounds.maximum.z)}, true) == 1);
    CHECK(fixture.Execute(194, {Argument::Short(9999), Argument::Fixed(0), Argument::Fixed(0),
        Argument::Fixed(0), Argument::Fixed(0), Argument::Fixed(0), Argument::Fixed(0)}, true) == 0);

    fixture.Execute(195, {Argument::Short(101)});
    CHECK(enemy->GetMoveMode() == game::EnemyFollowPlayer);
    fixture.Execute(196, {Argument::Short(101)});
    CHECK(enemy->GetState() != game::EnemyAttack);
    fixture.Execute(203, {Argument::Short(101), Argument::Bool(true)});
    fixture.Execute(203, {Argument::Short(101), Argument::Bool(false)});
    CHECK(enemy->UpdatePerception());
    fixture.Execute(196, {Argument::Short(101)});
    CHECK(enemy->GetState() == game::EnemyAttack);
    fixture.Execute(200, {Argument::Short(101), Argument::Bool(true)});
    CHECK(enemy->IsNavigationEnabled());
    fixture.Execute(200, {Argument::Short(101), Argument::Bool(false)});
    CHECK(!enemy->IsNavigationEnabled());
    fixture.Execute(201, {Argument::Short(0), Argument::Bool(true)});
    CHECK(enemy->IsNavigationEnabled());
    fixture.Execute(202, {Argument::Bool(false)});
    CHECK(!enemy->IsNavigationEnabled());
    fixture.Execute(203, {Argument::Short(101), Argument::Bool(true)});
    CHECK(enemy->IsStopped() && enemy->GetMoveMode() == game::EnemyNoMovement);
    fixture.Execute(203, {Argument::Short(101), Argument::Bool(false)});

    const soft3d::ObjectBounds stayBounds{{-0x10000, -0x10000, -0x10000},
                                          {0x10000, 0x10000, 0x10000}};
    fixture.Execute(204, {Argument::Short(70), Argument::Fixed(stayBounds.minimum.x),
        Argument::Fixed(stayBounds.minimum.y), Argument::Fixed(stayBounds.minimum.z),
        Argument::Fixed(stayBounds.maximum.x), Argument::Fixed(stayBounds.maximum.y),
        Argument::Fixed(stayBounds.maximum.z)});
    game::StayBox* box = manager->FindStayBox(70);
    CHECK(box != nullptr);
    fixture.Execute(207, {Argument::Short(101), Argument::Short(70)});
    CHECK(enemy->GetStayBox() == box && box->GetSpawnRecords().size() == 1);
    fixture.Execute(208, {Argument::Short(101), Argument::Fixed(7), Argument::Fixed(8), Argument::Fixed(9)});
    CHECK_VEC(enemy->GetStayBoxReturnPosition(), {7, 8, 9});
    fixture.Execute(209, {Argument::Short(101), Argument::Fixed(1), Argument::Fixed(2),
        Argument::Fixed(3), Argument::Short(4), Argument::Fixed(5), Argument::Fixed(6),
        Argument::Fixed(7)});
    CHECK(enemy->GetWaypointCount() == 1 && enemy->GetCurrentWaypointIndex() == 0);
    fixture.Execute(210, {Argument::Short(101), Argument::Bool(true)});
    CHECK(enemy->GetWaypointLoop() == 1);
    fixture.Execute(211, {Argument::Short(101)});
    CHECK(enemy->GetWaypointCount() == 0);
    fixture.Execute(212, {Argument::Short(101), Argument::Fixed(0x123456)});
    CHECK(enemy->GetPerceptionRange() == 0x123456);
    CHECK(fixture.Execute(213, {Argument::Short(101)}, true) == 0);
    CHECK(fixture.Execute(213, {Argument::Short(9999)}, true) == 0);
    fixture.Execute(214, {Argument::Short(101), Argument::Short(1),
                          Argument::String("r_nvyong_run_a")});
    const soft3d::Animation* retainedAnimation = enemy->GetAnimationResource(1);
    CHECK(retainedAnimation != nullptr);
    enemy->SetAnimationResource(1, nullptr);
    CHECK(enemy->GetAnimationResource(1) == retainedAnimation);
    fixture.Execute(215, {Argument::Short(101), Argument::Short(1), Argument::String("c_biddy_run")});
    soft3d::AudioData* retainedSound = enemy->GetSoundResource(1);
    CHECK(retainedSound != nullptr);
    enemy->SetSoundResource(1, nullptr);
    CHECK(enemy->GetSoundResource(1) == retainedSound);
    fixture.Execute(216, {Argument::Short(101), Argument::Fixed(0x5555)});
    CHECK(enemy->GetAlertSpeed() == 0x5555);

    fixture.Execute(217, {Argument::Short(88), Argument::Fixed(0), Argument::Fixed(0),
        Argument::Fixed(0), Argument::Fixed(1), Argument::Fixed(1), Argument::Fixed(1)});
    CHECK(manager->FindUnit(1, 88) != nullptr);
    fixture.Execute(218, {Argument::Short(88)});
    CHECK(manager->FindUnit(1, 88) == nullptr);

    fixture.Execute(198, {Argument::Short(1)});
    CHECK(manager->FindEnemy(203) == nullptr);
    fixture.Execute(199);
    CHECK(manager->GetBucketCount(0) == 0);
    CHECK(manager->GetPooledEnemy(0, 0)->GetState() == game::EnemyRemoved);

    fixture.Add(300, 0, 50, 0, 0x20000);
    enemy = manager->FindEnemy(300);
    CHECK(enemy != nullptr);
    enemy->SetHealth(0);
    CHECK(enemy->GetState() == game::EnemyDying);
    CHECK(fixture.scene->GetPlayer()->GetKillCount() == 1);
    fixture.Execute(181, {Argument::Short(9999)});
    fixture.Execute(190, {Argument::Short(9999), Argument::Fixed(0), Argument::Fixed(0), Argument::Fixed(0)});
    fixture.Execute(195, {Argument::Short(9999)});
    fixture.Execute(196, {Argument::Short(9999)});
    fixture.Execute(197, {Argument::Short(9999)});
    fixture.Execute(200, {Argument::Short(9999), Argument::Bool(true)});
    fixture.Execute(203, {Argument::Short(9999), Argument::Bool(true)});
    fixture.Execute(211, {Argument::Short(9999)});
}

void TestRealEnemyDataAndStayBox()
{
    GameFixture fixture;
    auto* manager = fixture.scene->GetUnitManager();
    manager->PrepareDayEnemies(2);
    CHECK(manager->LoadDayContent(2, fixture.engine) == soft3d::S3D_OK);
    const auto& groups = manager->GetData().GetEnemyInfoGroups();
    CHECK(groups.size() == 4);
    std::size_t total = 0;
    for (const game::EnemyInfoGroup& group : groups) {
        manager->SetMapId(group.mapId);
        manager->Reset();
        manager->SpawnMapEnemies();
        std::size_t expected = 0;
        for (const auto& record : group.records) if (record.active != 0) ++expected;
        CHECK(manager->GetBucketCount(0) == expected);
        total += expected;
        int32_t allocatedId = 9999;
        for (const auto& record : group.records) {
            if (record.active == 0) continue;
            if (record.unitId != -1) allocatedId = record.unitId;
            game::Enemy* enemy = manager->FindEnemy(allocatedId);
            CHECK(enemy != nullptr && enemy->GetSpawnRecord() == &record);
            CHECK(enemy->GetWaypointCount() == record.waypoints.size());
            --allocatedId;
        }
    }
    CHECK(total == 4);

    manager->SetMapId(groups[0].mapId);
    manager->Reset();
    manager->SpawnMapEnemies();
    const int32_t firstId = groups[0].records[0].unitId == -1 ? 9999 : groups[0].records[0].unitId;
    game::Enemy* enemy = manager->FindEnemy(firstId);
    CHECK(enemy != nullptr);
    enemy->SetHealth(23);
    manager->UpdateEnemySpawnRecords();
    CHECK(groups[0].records[0].active == 23);
    CHECK(groups[0].records[0].unitId == enemy->GetUnitId());

    game::StayBox* box = manager->AddStayBox(99, {{-1, -1, -1}, {1, 1, 1}});
    CHECK(box != nullptr);
    manager->AttachStayBoxEnemy(*enemy, *box);
    box->AddSpawnRecord(*enemy);
    enemy->SetStayBoxReturnPosition({11, 12, 13});
    box->AddSpawnRecord({{11, 12, 13}, static_cast<uint8_t>(enemy->GetUnitId()), 0, 23, 2});
    manager->RemoveEnemy(enemy);
    CHECK(manager->FindEnemy(enemy->GetUnitId()) == nullptr);
    CHECK(box->GetSpawnRecords().size() == 2);
}

void TestPoolFailureReuse()
{
    GameFixture fixture;
    auto* manager = fixture.scene->GetUnitManager();
    manager->PrepareDayEnemies(2);

    game::EnemyInfoGroup group;
    group.mapId = 100;
    group.records.resize(2);
    game::EnemySpawnRecord& reused = group.records[0];
    reused.active = 1;
    reused.enemyType = 0;
    reused.unitId = 100;
    reused.direction = {soft3d::fixedOne, 0, 0};
    reused.waypoints.push_back({{1, 2, 3}, 4, {5, 6, 7}});
    group.records[1].active = 1;
    group.records[1].enemyType = 0;
    group.records[1].unitId = -1;
    manager->GetData().RestoreEnemyInfoGroups({group});
    manager->SetMapId(group.mapId);
    for (int32_t slot = 0; slot < 8; ++slot) {
        soft3d::Vec3 position{(slot + 1) * 0x1000000, 0, 0};
        CHECK(manager->AddEnemy(100 + slot, 0, 50, position, {}, true));
    }
    game::Enemy* existing = manager->FindEnemy(100);
    CHECK(existing != nullptr && existing->GetSpawnRecord() == nullptr);

    auto& storedGroup = manager->GetData().GetEnemyInfoGroups()[0];
    manager->SpawnMapEnemies();
    CHECK(existing->GetSpawnRecord() == &storedGroup.records[0]);
    CHECK(existing->GetWaypointCount() == 1);
    CHECK(manager->GetBucketCount(0) == 8);
    for (soft3d::GameUnit* unit = manager->GetFirstUnit(0); unit != nullptr;
         unit = unit->GetNextUnit()) {
        if (auto* activeEnemy = dynamic_cast<game::Enemy*>(unit)) {
            activeEnemy->EnsureSpawnRecord();
            CHECK(activeEnemy->GetSpawnRecord() != nullptr);
        }
    }
    CHECK(existing->GetSpawnRecord() == &storedGroup.records[0]);
}

void TestDayContentRecordLifetime()
{
    GameFixture fixture;
    auto* manager = fixture.scene->GetUnitManager();
    manager->PrepareDayEnemies(2);
    CHECK(manager->LoadDayContent(2, fixture.engine) == soft3d::S3D_OK);
    const auto& groups = manager->GetData().GetEnemyInfoGroups();
    CHECK(!groups.empty() && !groups[0].records.empty());
    const int32_t mapId = groups[0].mapId;
    const int32_t unitId = groups[0].records[0].unitId == -1 ? 9999 : groups[0].records[0].unitId;
    manager->SetMapId(mapId);
    manager->Reset();
    manager->SpawnMapEnemies();
    game::Enemy* enemy = manager->FindEnemy(unitId);
    CHECK(enemy != nullptr && enemy->GetSpawnRecord() != nullptr);
    CHECK(manager->LoadDayContent(3, fixture.engine) == soft3d::S3D_OK);
    CHECK(enemy->GetSpawnRecord() == nullptr);
    manager->SetMapId(1000);
    manager->Reset();
}

void LoadRealMap(GameFixture& fixture, int mapId = 2008, int day = 1)
{
    if (day == 1) {
        fixture.engine.StartNewGame();
    } else {
        fixture.engine.SetPreUpdateEnabled(true);
        fixture.engine.SetInGame(true);
        fixture.scene->GetLicense()->SetCheckPolicy(game::LicenseCheckPolicy::OfflineAuthorized);
        CHECK(fixture.scene->LoadDay(day) == soft3d::S3D_OK);
    }
    fixture.RunFrames(57);
    fixture.engine.GetScriptEngine().Unload();
    fixture.engine.GetScriptEngine().SetState(soft3d::ScriptState::Initialized);
    CHECK(fixture.scene->LoadMap(mapId) == 0);
    for (int frame = 0; frame < 500 &&
         (fixture.scene->GetMapProgress() != -1 || fixture.scene->GetTransitionStage() != 0);
         ++frame) {
        fixture.RunFrames(1);
    }
    CHECK(fixture.scene->GetMapProgress() == -1 && fixture.scene->GetTransitionStage() == 0);
    fixture.engine.SetPreUpdateEnabled(true);
    fixture.engine.SetInGame(true);
}

void TestEngineFrameCombat()
{
    GameFixture fixture;
    LoadRealMap(fixture);
    auto* manager = fixture.scene->GetUnitManager();
    manager->PrepareDayEnemies(2);
    auto* player = fixture.scene->GetPlayer();
    soft3d::Vec3 position = soft3d::Add(player->GetPosition(), {0, 0, 0x20000});
    soft3d::Vec3 spawnPosition{0x1000000, 0, 0};
    CHECK(manager->AddEnemy(500, 0, 50, spawnPosition, {0, 0, 0x10000}, false));
    auto* enemy = manager->FindEnemy(500);
    CHECK(enemy != nullptr);
    enemy->SetPosition(position);
    enemy->SetDirection(soft3d::Subtract(player->GetPosition(), position));
    enemy->BeginAttack();
    const int32_t health = player->GetHealth();
    fixture.RunFrames(4);
    CHECK(player->GetHealth() < health);
    CHECK(enemy->GetStateTime() >= 3);
    enemy->Damage(10);
    CHECK(enemy->GetBloodLife() > 0);
    fixture.RunFrames(8);
    CHECK(enemy->GetBloodLife() > 0);
    const auto* video = dynamic_cast<const soft3d::platform::DummyVideoBackend*>(
        fixture.engine.GetVideo().GetBackend());
    CHECK(video != nullptr && !video->GetPresentedPixels().empty());
    fixture.RunFrames(2);
    CHECK(fixture.scene->IsInitialized());
}

void ExecuteEnemySpawnCommands(GameFixture& fixture, int32_t enemyType);

soft3d::ScriptCommand* FindScriptCommand(soft3d::ScriptCommand* command, uint16_t id)
{
    if (command->GetId() == id) return command;
    for (soft3d::ScriptCommand* child : command->GetBody()) {
        if (soft3d::ScriptCommand* found = FindScriptCommand(child, id)) return found;
    }
    for (soft3d::ScriptCommand* child : command->GetConditions()) {
        if (soft3d::ScriptCommand* found = FindScriptCommand(child, id)) return found;
    }
    return nullptr;
}

void RunMap1004Encounter(bool completeHiddenRoute, bool idleHide = false)
{
#ifndef SOFT3D_SPK_ENGLISH_LAYOUT
    GameFixture fixture;
    fixture.engine.SetPreUpdateEnabled(true);
    fixture.engine.SetInGame(true);
    fixture.engine.ActivateMenuDialog(6);
    fixture.scene->GetLicense()->SetCheckPolicy(game::LicenseCheckPolicy::OfflineAuthorized);
    CHECK(fixture.scene->LoadDay(2) == soft3d::S3D_OK);
    fixture.RunFrames(57);
    auto* manager = fixture.scene->GetUnitManager();
    auto* player = fixture.scene->GetPlayer();
    auto& script = fixture.engine.GetScriptEngine();
    script.Unload();
    CHECK(script.LoadFromPak(u".\\day2\\ep1004",
                             fixture.engine.GetResourceManager().GetFilePak()) == soft3d::S3D_OK);
    script.Start();
    CHECK(fixture.scene->LoadMap(1004) == 0);
    for (int frame = 0; frame < 500 &&
         (fixture.scene->GetMapProgress() != -1 || fixture.scene->GetTransitionStage() != 0);
         ++frame) {
        fixture.RunFrames(1);
    }
    CHECK(fixture.scene->GetMapProgress() == -1 && fixture.scene->GetTransitionStage() == 0);
    const soft3d::ObjectBounds cameraBounds{{-0x10000, -0x10000, -0x10000},
                                            {0x10000, 0x10000, 0x10000}};
    const soft3d::Vec3 cameraTarget{-6441854, -1764504, 9350729};
    const soft3d::Vec3 cameraPosition{-6441854, -1764504, 9350732};
    const auto cameraForward = fixture.scene->GetBsp()->Trace(cameraTarget, cameraPosition, cameraBounds);
    CHECK(!cameraForward.startSolid);
    CheckVec(cameraForward.endPosition, cameraPosition, __LINE__);
    CheckVec(cameraForward.planeNormal, {}, __LINE__);
    CHECK(cameraForward.planeDistance == 0 && cameraForward.fraction == soft3d::fixedOne);
    const auto cameraBackward = fixture.scene->GetBsp()->Trace(cameraPosition, cameraTarget, cameraBounds);
    CHECK(!cameraBackward.startSolid);
    CheckVec(cameraBackward.endPosition, cameraTarget, __LINE__);
    CheckVec(cameraBackward.planeNormal, {}, __LINE__);
    CHECK(cameraBackward.planeDistance == 0 && cameraBackward.fraction == soft3d::fixedOne);
    const soft3d::Vec3 stablePosition{-6441854, -1772638, 9350985};
    const auto stableForward = fixture.scene->GetBsp()->Trace(cameraTarget, stablePosition, cameraBounds);
    CHECK(!stableForward.startSolid);
    CheckVec(stableForward.endPosition, stablePosition, __LINE__);
    CheckVec(stableForward.planeNormal, {}, __LINE__);
    CHECK(stableForward.planeDistance == 0 && stableForward.fraction == soft3d::fixedOne);
    const auto stableBackward = fixture.scene->GetBsp()->Trace(stablePosition, cameraTarget, cameraBounds);
    CHECK(!stableBackward.startSolid);
    CheckVec(stableBackward.endPosition, cameraTarget, __LINE__);
    CheckVec(stableBackward.planeNormal, {}, __LINE__);
    CHECK(stableBackward.planeDistance == 0 && stableBackward.fraction == soft3d::fixedOne);
    CHECK(script.GetState() == soft3d::ScriptState::Running);
    for (int frame = 0; frame < 500 &&
         (!fixture.scene->GetEventFlag(2) || !fixture.engine.GetControlMap().IsEnabled());
         ++frame) {
        fixture.RunFrames(1);
    }
    CHECK(fixture.scene->GetEventFlag(2) && fixture.engine.GetControlMap().IsEnabled());

    auto* trigger = dynamic_cast<game::HideTrigger*>(manager->FindUnit(4, 2));
    CHECK(trigger != nullptr);
    manager->RemoveAllEnemies();
    CHECK(!player->HasAttackingEnemy());
    const soft3d::Vec3 approach = soft3d::Scale(soft3d::Add(
        trigger->GetCollisionBounds().minimum, trigger->GetCollisionBounds().maximum), 0x8000);
    player->SetPosition(approach);
    player->SetCollisionBounds(soft3d::Translate(player->GetLocalBounds(), approach));
    manager->Update();
    CHECK(trigger->IsPromptActive());
    auto& input = fixture.engine.GetInput();
    input.ClearKey();
    input.KeyDown(soft3d::Key::Accept);
    input.KeyUp(soft3d::Key::Accept);
    manager->Update();
    CHECK(trigger->IsDialogActive());
    CHECK(fixture.scene->GetGameUi()->IsDialogActive());
    CHECK(manager->IsPaused() && player->IsNavigationEnabled());
    fixture.RunFrames(1);
    CHECK(fixture.scene->GetGameUi()->IsDialogActive());
    input.ClearKey();
    input.KeyDown(soft3d::Key::Accept);
    input.KeyUp(soft3d::Key::Accept);
    fixture.RunFrames(1);
    CHECK(!fixture.scene->GetGameUi()->IsDialogActive());
    CHECK(fixture.scene->GetGameUi()->GetDialogResult() == 0);
    CHECK(!manager->IsPaused() && !player->IsNavigationEnabled());
    CHECK(trigger->IsDialogActive());
    manager->Update();
    CHECK(player->IsHiddenOrFPS() && player->GetCurrentStateId() == game::PlayerHide);
    CHECK(!trigger->IsDialogActive() && trigger->IsPromptActive());
    CHECK(!player->IsNavigationEnabled() && fixture.engine.GetControlMap().IsEnabled());

    auto* camera = fixture.scene->GetCameraController();
    CHECK(camera->GetMode() == game::CameraController::FirstPerson);
    if (idleHide) {
        input.ClearKey();
        for (int action = 1; action <= 4; ++action) {
            CHECK(!fixture.engine.GetControlMap().ActionDown(input, action, false));
        }
        fixture.RunFrames(6);
        CHECK(camera->GetTargetDistance() != 0);
        CHECK(camera->GetPosition().x != camera->GetTarget().x ||
              camera->GetPosition().y != camera->GetTarget().y ||
              camera->GetPosition().z != camera->GetTarget().z);
        const uint32_t hiddenFrame = FrameHash(fixture.engine);
        input.ClearKey();
        input.KeyDown(soft3d::Key::SoftRight);
        input.KeyUp(soft3d::Key::SoftRight);
        fixture.RunFrames(1);
        CHECK(!player->IsHiddenOrFPS() && player->GetCurrentStateId() == game::PlayerStand);
        CHECK(player->IsPresentationVisible() && player->IsVisible());
        CHECK(player->GetObject(0) != nullptr && !player->GetObject(0)->IsFrustumCulled());
        CHECK(FrameHash(fixture.engine) != hiddenFrame);
        fixture.RunFrames(2);
        CHECK(!player->IsHiddenOrFPS() && player->GetCurrentStateId() == game::PlayerStand);
        const soft3d::Object* object = player->GetObject(0);
        CHECK(object->GetAxisX().x != 0 || object->GetAxisX().z != 0);
        CHECK(object->GetAxisZ().x != 0 || object->GetAxisZ().z != 0);
        CHECK(object->GetWorldBounds().minimum.x != object->GetWorldBounds().maximum.x ||
              object->GetWorldBounds().minimum.z != object->GetWorldBounds().maximum.z);
        CHECK(object->GetAxisLengthX() == soft3d::fixedOne &&
              object->GetAxisLengthZ() == soft3d::fixedOne);
        return;
    }
    const soft3d::Vec3 originalView = camera->GetTarget();
    const uint32_t originalFrame = FrameHash(fixture.engine);
    input.ClearKey();
    input.KeyDown(soft3d::Key::Up);
    fixture.RunFrames(256);
    CHECK(camera->GetTarget().y != originalView.y || camera->GetTarget().z != originalView.z);
    CHECK(FrameHash(fixture.engine) != originalFrame);
    input.KeyUp(soft3d::Key::Up);
    fixture.RunFrames(1);

    soft3d::ScriptCommand* spawnCommand = nullptr;
    for (soft3d::ScriptCommand* command : script.GetFunction(5).GetCommands()) {
        if ((spawnCommand = FindScriptCommand(command, 180)) != nullptr) break;
    }
    CHECK(spawnCommand != nullptr);
    std::cerr << "map1004 spawn words=" << spawnCommand->GetArgument(3).GetFixed() << ','
              << spawnCommand->GetArgument(4).GetFixed() << ','
              << spawnCommand->GetArgument(5).GetFixed() << '\n';
    ExecuteEnemySpawnCommands(fixture, 1);
    game::Enemy* enemy = manager->FindEnemy(1);
    CHECK(enemy != nullptr && enemy->GetEnemyType() == 1);
    std::cerr << "map1004 spawned position=" << enemy->GetPosition().x << ','
              << enemy->GetPosition().y << ',' << enemy->GetPosition().z << '\n';
    soft3d::ScriptCommand* move = nullptr;
    for (soft3d::ScriptCommand* command : script.GetFunction(7).GetCommands()) {
        if ((move = FindScriptCommand(command, 192)) != nullptr) break;
    }
    CHECK(move != nullptr);
    const soft3d::Vec3 expectedTarget{move->GetArgument(1).GetFixed(),
        move->GetArgument(2).GetFixed(), move->GetArgument(3).GetFixed()};
    std::cerr << "map1004 first target=" << expectedTarget.x << ',' << expectedTarget.y << ','
              << expectedTarget.z << '\n';
    script.EnableTask(7);
    script.EnableTask(9);
    fixture.RunFrames(2);
    CHECK(player->IsHiddenOrFPS());
    CHECK(script.GetTaskState(7) == soft3d::ScriptTaskState::Running);
    CHECK(script.GetTaskState(9) == soft3d::ScriptTaskState::Enabled);
    CHECK(enemy->GetMoveMode() == game::EnemyMoveToTarget);
    CheckVec(enemy->GetMoveTarget(), expectedTarget, __LINE__);

    if (completeHiddenRoute) {
        const soft3d::Vec3 secondTarget{-6620315, -1899390, 10291878};
        bool pathQueryChecked = false;
        bool pathStepChecked = false;
        bool secondTargetReached = false;
        int frame = 0;
        for (; frame < 500 && manager->FindEnemy(1) != nullptr; ++frame) {
            if (!pathQueryChecked && enemy->GetMoveTarget().x == secondTarget.x &&
                enemy->GetMoveTarget().z == secondTarget.z) {
                auto pathBounds = enemy->GetLocalBounds();
                pathBounds.minimum.y = soft3d::AddFixed(pathBounds.minimum.y, 0xe666);
                pathBounds.maximum.y = soft3d::SubtractFixed(pathBounds.maximum.y, 0xe666);
                auto nodeBounds = pathBounds;
                nodeBounds.minimum.x = -0x11999;
                nodeBounds.maximum.x = 0x11999;
                nodeBounds.minimum.z = -0x11999;
                nodeBounds.maximum.z = 0x11999;
                const auto* map = fixture.scene->GetBsp();
                const auto* startNode = map->FindNearestPathNode(enemy->GetPosition(), pathBounds);
                const auto* targetNode = map->FindNearestPathNode(secondTarget, nodeBounds);
                CHECK(startNode != nullptr && startNode->index == 1);
                CHECK(targetNode != nullptr && targetNode->index == 0);
                pathQueryChecked = true;
            }
            fixture.RunFrames(1);
            if (!pathStepChecked && enemy->GetMoveTarget().x == secondTarget.x &&
                enemy->GetMoveTarget().z == secondTarget.z &&
                (enemy->GetVelocity().x != 0 || enemy->GetVelocity().z != 0)) {
                CheckVec(enemy->GetPosition(), {-8162050, -1912342, 10456074}, __LINE__);
                CheckVec(enemy->GetVelocity(), {32696, 0, 2017}, __LINE__);
                pathStepChecked = true;
            }
            if (!secondTargetReached && enemy->GetPosition().x == -6628951 &&
                enemy->GetPosition().z == 10307212) {
                CheckVec(enemy->GetPosition(), {-6628951, -1912342, 10307212}, __LINE__);
                secondTargetReached = true;
            }
        }
        CHECK(frame < 500);
        CHECK(manager->FindEnemy(1) == nullptr);
        CHECK(pathQueryChecked && pathStepChecked && secondTargetReached);
    }

    const uint32_t hiddenFrame = FrameHash(fixture.engine);
    input.ClearKey();
    input.KeyDown(soft3d::Key::SoftRight);
    input.KeyUp(soft3d::Key::SoftRight);
    CHECK(fixture.engine.GetControlMap().ActionClick(input, 7, false));
    fixture.RunFrames(1);
    CHECK(!player->IsHiddenOrFPS() && player->GetCurrentStateId() == game::PlayerStand);
    CHECK(player->IsPresentationVisible() && player->IsVisible());
    CHECK(player->GetObject(0) != nullptr && !player->GetObject(0)->IsFrustumCulled());
    CHECK(FrameHash(fixture.engine) != hiddenFrame);
    fixture.RunFrames(2);
    CHECK(!player->IsHiddenOrFPS() && player->GetCurrentStateId() == game::PlayerStand);
    CHECK(script.GetTaskState(7) == (completeHiddenRoute
        ? soft3d::ScriptTaskState::Disabled : soft3d::ScriptTaskState::Suspended));

    for (int reentry = 0; reentry < 2; ++reentry) {
        for (int frame = 0; frame < 128 && fixture.scene->GetGameUi()->IsDialogActive(); ++frame) {
            fixture.RunFrames(1);
        }
        CHECK(!fixture.scene->GetGameUi()->IsDialogActive());
        CHECK(trigger->IsPromptActive());
        input.ClearKey();
        input.KeyDown(soft3d::Key::Accept);
        input.KeyUp(soft3d::Key::Accept);
        fixture.RunFrames(1);
        CHECK(trigger->IsDialogActive() && fixture.scene->GetGameUi()->IsDialogActive());
        input.ClearKey();
        input.KeyDown(soft3d::Key::Accept);
        input.KeyUp(soft3d::Key::Accept);
        fixture.RunFrames(2);
        CHECK(player->IsHiddenOrFPS() && player->GetCurrentStateId() == game::PlayerHide);
        input.ClearKey();
        input.KeyDown(soft3d::Key::SoftRight);
        input.KeyUp(soft3d::Key::SoftRight);
        fixture.RunFrames(2);
        CHECK(!player->IsHiddenOrFPS() && player->GetCurrentStateId() == game::PlayerStand);
        CHECK(player->IsPresentationVisible() && player->IsVisible());
    }
#endif
}

void TestMap1004HiddenRoute()
{
    RunMap1004Encounter(true);
}

void TestMap1004InterruptedRoute()
{
    RunMap1004Encounter(false);
}

void TestMap1004IdleHide()
{
    RunMap1004Encounter(false, true);
}

void TestStage10TypesAndResources()
{
    GameFixture fixture;
    auto* manager = fixture.scene->GetUnitManager();
    const auto& data = manager->GetData();
    auto checkCommonResources = [&](const game::Enemy& enemy,
                                    const std::array<int32_t, 6>& animationIds,
                                    const std::array<int32_t, 6>& soundIds, int level) {
        for (std::size_t index = 0; index < animationIds.size(); ++index) {
            const auto* expected = dynamic_cast<const soft3d::Animation*>(
                fixture.scene->GetResources()->GetResource(soft3d::ResourceAnimation, level,
                    data.GetAnimationName(animationIds[index])));
            CHECK(enemy.GetAnimationResource(index) == expected);
            auto* expectedSound = dynamic_cast<soft3d::AudioData*>(
                fixture.scene->GetResources()->GetResource(soft3d::ResourceAudio, level,
                    data.GetSoundName(soundIds[index]), u".\\audio\\"));
            CHECK(enemy.GetSoundResource(index) == expectedSound);
        }
    };
    manager->PrepareDayEnemies(2);
    for (std::size_t slot = 0; slot < 8; ++slot) {
        CHECK(dynamic_cast<game::Maid*>(manager->GetPooledEnemy(0, slot)) != nullptr);
    }
    CHECK(dynamic_cast<game::Bully*>(manager->GetPooledEnemy(1, 0)) != nullptr);
    CHECK(manager->GetPooledEnemy(1, 1) == nullptr);
    checkCommonResources(*manager->GetPooledEnemy(0, 0), {87, 88, 89, 90, 91, 92},
                         {0, 33, 34, 35, 36, 37}, 2);
    checkCommonResources(*manager->GetPooledEnemy(1, 0), {93, 94, 95, 96, 98, 99},
                         {0, 39, 40, 41, 42, 43}, 2);

    manager->PrepareDayEnemies(4);
    for (std::size_t slot = 0; slot < 8; ++slot) {
        auto* fat = dynamic_cast<game::FatMaid*>(manager->GetPooledEnemy(6, slot));
        auto* maid2 = dynamic_cast<game::Maid2*>(manager->GetPooledEnemy(7, slot));
        CHECK(fat != nullptr && maid2 != nullptr);
        CHECK(fat->GetObject(0) != nullptr && fat->GetProjectileObject() != nullptr);
        CHECK(fat->GetThrowAnimation() != nullptr && fat->GetProjectileAnimation() != nullptr);
        CHECK(fat->GetProjectileSound() != nullptr);
        CHECK(fat->GetAnimationResource(4) == nullptr && fat->GetAnimationResource(5) == nullptr);
        CHECK(maid2->GetObject(0) != nullptr && maid2->GetAnimationResource(5) != nullptr);
        CHECK(maid2->GetSoundResource(5) != nullptr);
    }
    checkCommonResources(*manager->GetPooledEnemy(6, 0), {122, 123, 124, 125, 128, 129},
                         {0, 64, 65, 66, 67, 68}, 2);
    const auto* fat = dynamic_cast<const game::FatMaid*>(manager->GetPooledEnemy(6, 0));
    CHECK(fat != nullptr);
    CHECK(fat->GetThrowAnimation() == fixture.scene->GetResources()->GetResource(
        soft3d::ResourceAnimation, 2, data.GetAnimationName(126)));
    CHECK(fat->GetProjectileAnimation() == fixture.scene->GetResources()->GetResource(
        soft3d::ResourceAnimation, 2, data.GetAnimationName(127)));
    CHECK(fat->GetProjectileSound() == dynamic_cast<soft3d::AudioData*>(
        fixture.scene->GetResources()->GetResource(
            soft3d::ResourceAudio, 2, data.GetSoundName(69), u".\\audio\\")));
    checkCommonResources(*manager->GetPooledEnemy(7, 0), {130, 131, 132, 133, 134, 135},
                         {0, 71, 72, 73, 74, 75}, 2);

    manager->PrepareDayEnemies(5);
    for (std::size_t slot = 0; slot < 8; ++slot) {
        auto* maid3 = dynamic_cast<game::Maid3*>(manager->GetPooledEnemy(9, slot));
        CHECK(maid3 != nullptr && maid3->GetObject(0) != nullptr);
        CHECK(maid3->GetAnimationResource(5) != nullptr && maid3->GetSoundResource(5) != nullptr);
        CHECK(maid3->GetGunExperienceReward() == 2);
    }
    checkCommonResources(*manager->GetPooledEnemy(9, 0), {184, 185, 186, 187, 188, 189},
                         {0, 77, 78, 79, 80, 81}, 2);

    fixture.Add(800, 2, -1, 0x1000000);
    auto* day3 = dynamic_cast<game::BullyDay3*>(manager->FindEnemy(800));
    CHECK(day3 != nullptr && day3->GetQteObject() != nullptr);
    checkCommonResources(*day3, {93, 94, 95, 96, 98, 99}, {0, 39, 40, 41, 42, 43}, 3);
    const std::array<int32_t, 11> day3Animations{97, 100, 101, 102, 103, 104,
                                                 105, 106, 107, 108, 109};
    for (std::size_t index = 0; index < day3Animations.size(); ++index) {
        const auto* expected = dynamic_cast<const soft3d::Animation*>(
            fixture.scene->GetResources()->GetResource(soft3d::ResourceAnimation, 3,
                data.GetAnimationName(day3Animations[index])));
        CHECK(day3->GetExtraAnimation(index) == expected);
    }
    for (std::size_t index = 0; index < 9; ++index) {
        auto* expected = dynamic_cast<soft3d::AudioData*>(fixture.scene->GetResources()->GetResource(
            soft3d::ResourceAudio, 3, data.GetSoundName(119 + index), u".\\audio\\"));
        CHECK(day3->GetExtraSound(index) == expected);
    }

    fixture.Add(801, 13, -1, 0x2000000);
    auto* day5 = dynamic_cast<game::BullyDay5*>(manager->FindEnemy(801));
    CHECK(day5 != nullptr && day5->GetSaw() != nullptr);
    CHECK(day5->GetSaw()->GetObject(0) != nullptr &&
          day5->GetSaw()->GetShadowObject() != nullptr);
    checkCommonResources(*day5, {213, 214, 214, 216, 217, 218},
                         {128, 129, 130, 131, 132, 133}, 3);
    const std::array<int32_t, 4> day5Animations{219, 220, 222, 221};
    const std::array<int32_t, 9> day5Sounds{134, 135, 121, 122, 136, 137, 138, 139, 140};
    for (std::size_t index = 0; index < day5Animations.size(); ++index) {
        const auto* expected = dynamic_cast<const soft3d::Animation*>(
            fixture.scene->GetResources()->GetResource(soft3d::ResourceAnimation, 3,
                data.GetAnimationName(day5Animations[index])));
        CHECK(day5->GetExtraAnimation(index) == expected);
    }
    for (std::size_t index = 0; index < day5Sounds.size(); ++index) {
        auto* expected = dynamic_cast<soft3d::AudioData*>(fixture.scene->GetResources()->GetResource(
            soft3d::ResourceAudio, 3, data.GetSoundName(day5Sounds[index]), u".\\audio\\"));
        CHECK(day5->GetExtraSound(index) == expected);
    }
    const std::array<int32_t, 11> sawAnimations{223, 224, 224, 225, 226, 227,
                                                228, 229, 230, 231, 232};
    for (std::size_t index = 0; index < sawAnimations.size(); ++index) {
        const auto* expected = dynamic_cast<const soft3d::Animation*>(
            fixture.scene->GetResources()->GetResource(soft3d::ResourceAnimation, 3,
                data.GetAnimationName(sawAnimations[index])));
        CHECK(day5->GetSaw()->GetAnimationResource(index) == expected);
    }
    CHECK(day5->GetGunExperienceReward() == 30);
}

void TestMaid3AndBullyAttacks()
{
    GameFixture fixture;
    auto* manager = fixture.scene->GetUnitManager();
    auto* player = fixture.scene->GetPlayer();
    VariantProbe<game::Maid3> maid(manager->GetContext(), manager->GetData());
    PrepareVariant(fixture, maid, u"r_bingnvyong_a");
    CHECK(maid.GetChaseSpeed() >= 0x1999 && maid.GetChaseSpeed() < 0x3333);
    maid.SetHealth(0);
    CHECK(maid.GetState() == game::EnemyDying && player->GetGunExperience() == 2);
    for (int index = 0; index < 12; ++index) {
        maid.GetObject(0)->SetAnimationTime(maid.GetAnimation()->GetEndTime());
        maid.PostUpdate();
        maid.UpdateDeath();
    }
    CHECK(maid.GetState() == game::EnemyRemoved);

    VariantProbe<game::Bully> bully(manager->GetContext(), manager->GetData());
    PrepareVariant(fixture, bully, u"r_bully_a");
    bully.SetDirection({0, 0, soft3d::fixedOne});
    player->SetPosition({0, 0, 0x40000});
    player->SetCollisionBounds({{-0x100000, -0x100000, -0x100000},
                                {0x100000, 0x100000, 0x100000}});
    bully.BeginAttack();
    const int32_t health = player->GetHealth();
    bully.ForceStateTime(10);
    CHECK(!bully.TestAttackHit());
    bully.ForceStateTime(11);
    CHECK(bully.TestAttackHit() && player->GetHealth() == health - 30);
    bully.ForceStateTime(22);
    CHECK(!bully.TestAttackHit());
    bully.ForceStateTime(23);
    CHECK(bully.TestAttackHit() && player->GetHealth() == health - 60);
    CHECK(bully.GetSecondAttackStart() == 23 && bully.GetSecondAttackEnd() == 25);
    bully.SetHealth(0);
    CHECK(bully.GetState() == game::EnemyDying);
    CHECK(bully.GetAnimation() == bully.GetAnimationResource(5));
}

void TestFatMaidProjectile()
{
    GameFixture fixture;
    auto* manager = fixture.scene->GetUnitManager();
    auto* player = fixture.scene->GetPlayer();
    FatMaidProbe enemy(manager->GetContext(), manager->GetData());
    PrepareVariant(fixture, enemy, u"r_pangnvyong_a");
    player->SetPosition({0, 0, 0x100000});
    enemy.SetDirection(soft3d::Subtract(player->GetPosition(), enemy.GetPosition()));
    enemy.ForceState(game::EnemyChase);
    enemy.ForceDistance(0x100000);
    enemy.SetBsp(nullptr);
    CHECK(enemy.CanThrowProjectile());
    for (uint32_t seed = 0; seed < 1000 && enemy.GetState() != 6; ++seed) {
        enemy.ForceState(game::EnemyChase);
        enemy.ForceThrowCooldown(0);
        manager->SetRandomSeed(seed);
        enemy.UpdateChase();
    }
    CHECK(enemy.GetState() == 6);
    CHECK(enemy.GetThrowAnimation() == enemy.GetAnimation());
    for (int index = 0; index < 22; ++index) enemy.UpdateThrow();
    CHECK(enemy.GetProjectileState() == 1);
    CHECK(enemy.GetProjectileObject()->GetAnimation() == enemy.GetProjectileAnimation());
    CHECK(enemy.GetProjectileVelocity().z > 0);

    const int32_t health = enemy.GetHealth();
    enemy.Damage(1000);
    CHECK(enemy.GetHealth() == health && !enemy.ReceivePlayerAttack());
    const soft3d::Vec3 oldPosition = enemy.GetProjectileObject()->GetPosition();
    enemy.UpdateProjectile();
    CHECK(enemy.GetProjectileObject()->GetPosition().z != oldPosition.z);
    CHECK(enemy.GetProjectileVelocity().y == -0x1999);

    enemy.GetProjectileObject()->SetPosition(
        soft3d::Subtract(player->GetPosition(), enemy.GetProjectileVelocity()));
    player->SetCollisionBounds({soft3d::Subtract(player->GetPosition(), {0x10000, 0x10000, 0x10000}),
                                soft3d::Add(player->GetPosition(), {0x10000, 0x10000, 0x10000})});
    enemy.ForceThrowCooldown(0);
    const int32_t playerHealth = player->GetHealth();
    enemy.UpdateProjectile();
    CHECK(enemy.GetProjectileState() == 2 && player->GetHealth() == playerHealth - 15);
    CHECK(enemy.GetAttackPower() == 25);
    enemy.GetProjectileObject()->SetAnimationTime(
        enemy.GetProjectileObject()->GetAnimation()->GetEndTime());
    enemy.PostUpdate();
    enemy.UpdateProjectile();
    CHECK(enemy.GetProjectileState() == 0);

    enemy.ForceState(game::EnemyChase);
    enemy.ForceThrowCooldown(1);
    enemy.ForceStayBoxAttached(1);
    enemy.UpdateChase();
    CHECK(enemy.GetState() == game::EnemyChase && enemy.GetThrowCooldown() == 0);
    enemy.ForceStayBoxAttached(0);

    player->SetPosition({0x4000000, 0, 0});
    player->SetCollisionBounds(soft3d::Translate(player->GetLocalBounds(), player->GetPosition()));
    enemy.SetCollisionBounds({{INT32_MIN, INT32_MIN, INT32_MIN}, {INT32_MAX, INT32_MAX, INT32_MAX}});
    enemy.ForceProjectileState(1);
    manager->AddUnit(&enemy, 0);
    enemy.UpdateProjectile();
    CHECK(enemy.GetProjectileState() == 1);
    manager->RemoveUnit(&enemy, 0, false);
    manager->AddUnit(&enemy, 2);
    enemy.UpdateProjectile();
    CHECK(enemy.GetProjectileState() == 2);
    manager->RemoveUnit(&enemy, 2, false);
}

void TestFatMaidNativeThrowGeometry()
{
    GameFixture fixture;
    auto* manager = fixture.scene->GetUnitManager();
    auto* player = fixture.scene->GetPlayer();
    FatMaidProbe enemy(manager->GetContext(), manager->GetData());
    PrepareVariant(fixture, enemy, u"r_pangnvyong_a");
    enemy.SetBsp(nullptr);

    // ARM FatMaid_CanThrowProjectile uses attackRange at 0x92dac, not hitDistance.
    CHECK(enemy.GetAttackRange() == 0x88000 && enemy.GetHitDistance() == 0x90000);
    enemy.ForceDistance(0xc0000);
    CHECK(!enemy.CanThrowProjectile());
    enemy.ForceDistance(0xcbfff);
    CHECK(!enemy.CanThrowProjectile());
    enemy.ForceDistance(0xcc000);
    CHECK(enemy.CanThrowProjectile());
    enemy.ForceDistance(0xd0000);
    CHECK(enemy.CanThrowProjectile());
    enemy.ForceDistance(0x140001);
    CHECK(!enemy.CanThrowProjectile());

    enemy.SetPosition({0x100000, -0x20000, 0x30000});
    player->SetPosition({0x200000, 0x40000, 0x50000});
    enemy.ForceDistance(0x100000);
    auto* projectile = enemy.GetProjectileObject();
    projectile->SetAxisX({0x20000, 0x10000, 0});
    projectile->SetAxisY({0, 0x18000, 0x8000});
    projectile->SetAxisZ({0x4000, 0, 0x30000});

    // Native axes at 0x929c4/0x92a10/0x92a58 are X/Y/Z, respectively.
    enemy.ForceThrowCooldown(16);
    enemy.UpdateThrow();
    const soft3d::Vec3 expectedStart{0xbd99a, -0x18001, 0x6e666};
    CHECK_VEC(enemy.GetProjectileStart(), {expectedStart});
    enemy.ForceThrowCooldown(21);
    enemy.UpdateThrow();
    CHECK(enemy.GetProjectileState() == 1);
    CHECK_VEC(projectile->GetPosition(), {expectedStart});
}

void CompleteVariantQte(GameFixture& fixture, bool success)
{
    auto* player = fixture.scene->GetPlayer();
    for (int frame = 0; frame < 128 && player->GetQteResult() == -1; ++frame) {
        const int32_t action = player->GetQteKey();
        if (success && action >= 1 && action <= 4) {
            const auto key = static_cast<soft3d::Key>(
                fixture.engine.GetControlMap().GetPrimaryBinding(action));
            fixture.engine.GetInput().KeyDown(key);
            fixture.engine.GetInput().KeyUp(key);
        }
        player->Update();
    }
    CHECK(player->GetQteResult() == (success ? 1 : 0));
}

void TestBullyDay3Encounter()
{
    GameFixture fixture;
    auto* manager = fixture.scene->GetUnitManager();
    auto* player = fixture.scene->GetPlayer();
    BullyDay3Probe enemy(manager->GetContext(), manager->GetData());
    PrepareVariant(fixture, enemy);
    player->SetCollisionBounds({{-0x100000, -0x100000, -0x100000},
                                {0x100000, 0x100000, 0x100000}});

    for (int desired = 0; desired < 2; ++desired) {
        manager->SetRandomSeed(0);
        for (int attempt = 0; attempt < 1000; ++attempt) {
            enemy.BeginAttack();
            if (enemy.GetAttackKind() == desired) break;
        }
        CHECK(enemy.GetAttackKind() == desired);
        CHECK(enemy.GetAttackPower() == (desired == 0 ? 20 : 25));
        CHECK(enemy.GetAnimation() == (desired == 0 ? enemy.GetAnimationResource(3)
                                                   : enemy.GetExtraAnimation(0)));
        enemy.ForceStateTime(desired == 0 ? 11 : 10);
        CHECK(enemy.TestAttackHit());
        if (desired == 0) {
            enemy.ForceStateTime(23);
            CHECK(enemy.TestAttackHit());
        }
    }

    player->SetPosition({0, 0, 0x1000000});
    player->SetCollisionBounds({soft3d::Subtract(player->GetPosition(), {0x10000, 0x10000, 0x10000}),
                                soft3d::Add(player->GetPosition(), {0x10000, 0x10000, 0x10000})});
    enemy.ForceState(6);
    enemy.ForceStateTime(12);
    enemy.ForceFinished(true);
    enemy.UpdateCharge();
    CHECK(enemy.GetChargePhase() == 1);
    CHECK(enemy.GetAnimation() == enemy.GetExtraAnimation(2));
    enemy.ForceFinished(false);
    enemy.ForceTraceState(false, true);
    enemy.UpdateCharge();
    CHECK(enemy.GetChargePhase() == 1);
    const soft3d::Vec3 chargeStart = enemy.GetPosition();
    enemy.SetBsp(nullptr);
    enemy.Update();
    CHECK(enemy.GetChargePhase() == 1 &&
          (enemy.GetPosition().x != chargeStart.x || enemy.GetPosition().y != chargeStart.y ||
           enemy.GetPosition().z != chargeStart.z));
    enemy.ForceTraceState(true, true);
    enemy.UpdateCharge();
    CHECK(enemy.GetChargePhase() == 2);
    enemy.ForceFinished(true);
    enemy.UpdateCharge();
    CHECK(enemy.GetChargePhase() == 3 && enemy.GetStateTime() == 40);
    enemy.ForceStateTime(1);
    enemy.ForceFinished(false);
    enemy.UpdateCharge();
    CHECK(enemy.GetState() == game::EnemyIdle && enemy.GetStateTime() == 12);

    enemy.Spawn({});
    player->PrepareWeapon(manager->GetData(), 1);
    player->SetWeapon(1);
    player->ChangeState(game::PlayerAttackA2);
    player->Update();
    enemy.SetPosition(player->GetPosition());
    enemy.SetCollisionBounds({{INT32_MIN, INT32_MIN, INT32_MIN}, {INT32_MAX, INT32_MAX, INT32_MAX}});
    CHECK(enemy.ReceivePlayerAttack());
    while (enemy.GetHealth() > 100) {
        enemy.ForceHitCooldown(0);
        CHECK(enemy.ReceivePlayerAttack());
    }
    CHECK(enemy.GetHealth() == 100 && enemy.GetState() == 7 && enemy.GetQtePhase() == 0);
    CHECK(enemy.GetAnimation() == enemy.GetExtraAnimation(5));
    CHECK(player->AreAttacksDisabled());
    enemy.ForceFinished(true);
    enemy.UpdateQte();
    CHECK(enemy.GetQtePhase() == 1 && fixture.engine.GetControlMap().IsEnabled());
    enemy.SetCollisionBounds({soft3d::Subtract(player->GetPosition(), {0x10000, 0x10000, 0x10000}),
                              soft3d::Add(player->GetPosition(), {0x10000, 0x10000, 0x10000})});
    fixture.engine.GetControlMap().SetBinding(5, static_cast<uint32_t>(soft3d::Key::Accept));
    fixture.engine.GetInput().KeyDown(soft3d::Key::Accept);
    fixture.engine.GetInput().KeyUp(soft3d::Key::Accept);
    enemy.UpdateQte();
    CHECK(enemy.GetQtePhase() == 2);
    for (int index = 0; index < 8; ++index) enemy.UpdateQte();
    CHECK(enemy.GetQtePhase() == 3);
    enemy.ForceFinished(true);
    enemy.UpdateQte();
    CHECK(enemy.GetQtePhase() == 4 && player->GetCurrentStateId() == game::PlayerQTE);
    CompleteVariantQte(fixture, true);
    enemy.UpdateQte();
    CHECK(enemy.GetQteSuccessCount() == 1 && enemy.GetQtePhase() == 4);
    CompleteVariantQte(fixture, true);
    enemy.UpdateQte();
    CHECK(enemy.GetQteSuccessCount() == 2 && enemy.GetQtePhase() == 6);
    enemy.ForceFinished(true);
    enemy.UpdateQte();
    for (int index = 0; index < 8; ++index) enemy.UpdateQte();
    CHECK(enemy.GetEncounterMode() == 1 && enemy.GetState() == game::EnemyIdle);

    enemy.Spawn({});
    fixture.scene->SetEventFlag(1002);
    player->ChangeState(game::PlayerAttackA2);
    player->Update();
    enemy.SetPosition(player->GetPosition());
    enemy.SetCollisionBounds({{INT32_MIN, INT32_MIN, INT32_MIN}, {INT32_MAX, INT32_MAX, INT32_MAX}});
    enemy.SetHealth(10);
    enemy.ForceHitCooldown(0);
    CHECK(enemy.ReceivePlayerAttack());
    CHECK(enemy.GetQtePhase() == 6 && enemy.GetEncounterMode() == 1);
    enemy.ForceFinished(true);
    enemy.UpdateQte();
    for (int index = 0; index < 8; ++index) enemy.UpdateQte();
    CHECK(enemy.GetState() == game::EnemyDead && player->GetKillCount() == 1);
    CHECK(!enemy.IsCollisionEnabled() && enemy.GetAnimation() == enemy.GetExtraAnimation(5));
    enemy.Die();
    CHECK(player->GetKillCount() == 2 && enemy.GetAnimation() == enemy.GetExtraAnimation(5));

    GameFixture failureFixture;
    auto* failureManager = failureFixture.scene->GetUnitManager();
    BullyDay3Probe failure(failureManager->GetContext(), failureManager->GetData());
    PrepareVariant(failureFixture, failure);
    failure.BeginQte(false);
    CHECK(failure.GetAnimation() == failure.GetExtraAnimation(5));
    failure.ForceFinished(true);
    failure.UpdateQte();
    failure.SetCollisionBounds({{-0x10000, -0x10000, -0x10000}, {0x10000, 0x10000, 0x10000}});
    failureFixture.engine.GetControlMap().SetBinding(5, static_cast<uint32_t>(soft3d::Key::Accept));
    failureFixture.engine.GetInput().KeyDown(soft3d::Key::Accept);
    failureFixture.engine.GetInput().KeyUp(soft3d::Key::Accept);
    failure.UpdateQte();
    for (int index = 0; index < 8; ++index) failure.UpdateQte();
    failure.ForceFinished(true);
    failure.UpdateQte();
    CompleteVariantQte(failureFixture, false);
    failure.UpdateQte();
    CHECK(failure.GetQtePhase() == 5);
    failure.ForceFinished(true);
    failure.UpdateQte();
    for (int index = 0; index < 8; ++index) failure.UpdateQte();
    CHECK(failure.GetState() == game::EnemyIdle && failure.GetHealth() == 150);
    CHECK(failure.GetQteOutcome() == 0);

    auto* failurePlayer = failureFixture.scene->GetPlayer();
    failurePlayer->PrepareWeapon(failureManager->GetData(), 1);
    failurePlayer->SetWeapon(1);
    failurePlayer->ChangeState(game::PlayerAttackA2);
    failurePlayer->Update();
    failure.SetPosition(failurePlayer->GetPosition());
    failure.SetCollisionBounds({{INT32_MIN, INT32_MIN, INT32_MIN}, {INT32_MAX, INT32_MAX, INT32_MAX}});
    failure.ForceKnockbackChance(700);
    const int seeds[] = {404, 1470, 370};
    const int states[] = {game::EnemyKnockback, game::EnemyKnockback, game::EnemyHurt};
    for (int index = 0; index < 3; ++index) {
        failure.SetHealth(200);
        failure.ForceHitCooldown(0);
        failure.ForceState(game::EnemyIdle);
        failureManager->SetRandomSeed(seeds[index]);
        CHECK(failure.ReceivePlayerAttack());
        CHECK(failure.GetState() == states[index]);
    }

    failure.ForceEncounterMode(1);
    failure.ForceState(game::EnemyIdle);
    failure.ForceStateTime(0);
    failure.ForceVisible(true);
    failure.ForceDistance(0x20000);
    failure.ForceAttackCooldown(0);
    failure.ForceHitCooldown(1);
    failure.SetBsp(nullptr);
    failureManager->SetRandomSeed(908);
    failure.UpdateIdle();
    CHECK(failure.GetState() == game::EnemyAttack);
}

void TestBullyDay5Encounter()
{
    GameFixture fixture;
    auto* manager = fixture.scene->GetUnitManager();
    auto* player = fixture.scene->GetPlayer();
    BullyDay5Probe enemy(manager->GetContext(), manager->GetData());
    PrepareVariant(fixture, enemy);
    enemy.SetBsp(nullptr);
    CHECK(enemy.GetSawState() == 2 && enemy.GetSlamCooldown() == 220);
    enemy.SetAnimationByIndex(4, 1, false);
    CHECK(enemy.GetAnimation() == enemy.GetAnimationResource(4));
    CHECK(enemy.GetSaw()->GetAnimation() == enemy.GetSaw()->GetAnimationResource(4));
    const soft3d::Animation* retainedSawAnimation = enemy.GetSaw()->GetAnimation();
    enemy.ForceSawState(0);
    enemy.SetAnimationByIndex(0, 1, true);
    CHECK(enemy.GetAnimation() == enemy.GetAnimationResource(0));
    CHECK(enemy.GetSaw()->GetAnimation() == retainedSawAnimation);
    enemy.ForceSawState(2);
    player->SetPosition({0, 0, 0x40000});
    enemy.BeginThrowAttack();
    enemy.UpdateThrow();
    CHECK(enemy.GetState() == 6 && enemy.GetThrowPhase() == 1 && enemy.GetSawState() == 0);
    soft3d::Object* sawObject = enemy.GetSaw()->GetObject(0);
    sawObject->SetAnimationTime(sawObject->GetAnimation()->GetEndTime() -
                                sawObject->GetAnimationSpeed());
    enemy.GetSaw()->PostUpdate();
    enemy.UpdateThrow();
    CHECK(enemy.GetState() == 7 && enemy.GetThrowPhase() == 2 && enemy.GetThrowTimer() == 9);
    CHECK(enemy.GetThrowVelocity().z != 0);
    for (int index = 0; index < 8; ++index) enemy.UpdateThrownSaw();
    enemy.ForceTraceState(true, true);
    enemy.UpdateThrownSaw();
    CHECK(enemy.GetChargePhase() == 1);
    CHECK(!enemy.MovementTraceCollision() && enemy.GroundTraceCollision());
    enemy.GetSaw()->SetPosition({0, 0, 0x100000});
    player->SetPosition({0, 0, 0x4000000});
    player->SetCollisionBounds({soft3d::Subtract(player->GetPosition(), {0x10000, 0x10000, 0x10000}),
                                soft3d::Add(player->GetPosition(), {0x10000, 0x10000, 0x10000})});
    enemy.UpdateChargeAttack();
    CHECK(enemy.GetChargePhase() == 2);
    enemy.ForceTraceState(false, true);
    enemy.UpdateChargeAttack();
    CHECK(enemy.GetState() == 7 && enemy.GetChargePhase() == 2);
    enemy.ForceTraceState(true, true);
    enemy.UpdateChargeAttack();
    CHECK(enemy.GetState() == 8 && enemy.GetChargePhase() == 0);
    enemy.UpdatePickup();
    CHECK(enemy.GetSawState() == 1 && enemy.GetAnimation() == enemy.GetExtraAnimation(3));
    enemy.ForceFinished(true);
    enemy.UpdatePickup();
    CHECK(enemy.GetSawState() == 2 && enemy.GetState() == game::EnemyIdle);

    enemy.BeginSlamAttack();
    enemy.UpdateSlam();
    CHECK(enemy.GetSlamPhase() == 1 && enemy.GetAnimation() == enemy.GetExtraAnimation(0));
    enemy.GetObject(0)->SetAnimationTime(0xf3c);
    enemy.UpdateSlam();
    CHECK(player->IsHurt4Requested());
    enemy.ForceFinished(true);
    enemy.UpdateSlam();
    CHECK(enemy.GetState() == game::EnemyIdle && enemy.GetSlamPhase() == 0);

    enemy.Spawn({});
    enemy.ForceState(8);
    enemy.ForceSawState(0);
    player->PrepareWeapon(manager->GetData(), 1);
    player->SetWeapon(1);
    player->ChangeState(game::PlayerAttackA2);
    player->Update();
    enemy.SetPosition(player->GetPosition());
    enemy.SetCollisionBounds({{INT32_MIN, INT32_MIN, INT32_MIN}, {INT32_MAX, INT32_MAX, INT32_MAX}});
    enemy.UpdatePickup();
    CHECK(enemy.GetHealth() == 250 && enemy.GetState() == game::EnemyHurt);
    CHECK(enemy.GetSawState() == 0 && enemy.IsKnockbackPending());
    enemy.SetHealth(10);
    enemy.ForceHitCooldown(0);
    CHECK(enemy.ReceivePlayerAttack());
    CHECK(enemy.GetState() == game::EnemyDying && enemy.GetThrowPhase() == 3);
    CHECK(enemy.GetSaw()->GetAnimation() == enemy.GetSaw()->GetAnimationResource(9));
    CHECK(player->GetGunExperience() == 30 && player->GetKillCount() == 1);

    GameFixture segmentFixture;
    auto* segmentManager = segmentFixture.scene->GetUnitManager();
    auto* segmentPlayer = segmentFixture.scene->GetPlayer();
    BullyDay5Probe segment(segmentManager->GetContext(), segmentManager->GetData());
    PrepareVariant(segmentFixture, segment);
    segment.SetBsp(nullptr);
    segment.ForceThrowPhase(2);
    segment.GetSaw()->SetCollisionBounds({{-1, -1, -1}, {1, 1, 1}});
    segmentPlayer->PrepareWeapon(segmentManager->GetData(), 3);
    segmentPlayer->SetWeapon(3);
    segmentPlayer->ChangeState(game::PlayerAttackC2);
    CHECK(segmentPlayer->GetAttackPhase() == 2);
    segment.IsSegmentInside({}, {1, 0, 0});
    CHECK(segment.GetImpactSoundPending() == 1);
    segment.UpdateThrownSaw();
    CHECK(segment.GetImpactSoundPending() == 0 && segment.GetThrowPhase() == 3);

    VariantProbe<game::Maid> other(segmentManager->GetContext(), segmentManager->GetData());
    PrepareVariant(segmentFixture, other, u"r_nvyong_a");
    other.SetCollisionBounds({{INT32_MIN, INT32_MIN, INT32_MIN}, {INT32_MAX, INT32_MAX, INT32_MAX}});
    segmentManager->AddUnit(&other, 0);
    segment.ForceThrowPhase(2);
    segment.UpdateThrownSaw();
    CHECK(segment.GetUnitQueryResult().count > 0);
    CHECK(segment.GetUnitQueryResult().units[0] == &other);
    segmentManager->RemoveUnit(&other, 0, false);
}

void TestStage10EngineFrames()
{
    GameFixture fixture;
    LoadRealMap(fixture);
    auto* manager = fixture.scene->GetUnitManager();
    manager->PrepareDayEnemies(2);
    manager->PrepareDayEnemies(4);
    manager->PrepareDayEnemies(5);
    const soft3d::Vec3 origin = fixture.scene->GetPlayer()->GetPosition();
    const int types[] = {0, 1, 2, 6, 7, 9, 13};
    for (int index = 0; index < 7; ++index) {
        fixture.Add(900 + index, types[index], -1,
                    origin.x + (index + 1) * 0x40000, origin.z + 0x40000);
        CHECK(manager->FindEnemy(900 + index) != nullptr);
    }
    CHECK(manager->GetBucketCount(0) == 7);
    fixture.RunFrames(30);
    for (int index = 0; index < 7; ++index) {
        CHECK(manager->FindEnemy(900 + index) != nullptr);
        fixture.Execute(196, {Argument::Short(900 + index)});
    }
    fixture.RunFrames(10);
    const auto* video = dynamic_cast<const soft3d::platform::DummyVideoBackend*>(
        fixture.engine.GetVideo().GetBackend());
    CHECK(video != nullptr && !video->GetPresentedPixels().empty());
    CHECK(fixture.scene->IsInitialized());
}

void TestStage11TypesAndResources()
{
    GameFixture fixture;
    auto* manager = fixture.scene->GetUnitManager();
    manager->PrepareDayEnemies(3);
    auto* ghost = dynamic_cast<game::Ghost*>(manager->GetPooledEnemy(3, 0));
    CHECK(ghost != nullptr && manager->GetPooledEnemy(3, 1) == nullptr);
    CHECK(ghost->GetObject(0) == nullptr && ghost->GetProximitySound() != nullptr);
    CHECK(ghost->GetProximitySound() != ghost->GetSoundResource(5));
    for (std::size_t slot = 0; slot < 8; ++slot) {
        auto* lamper = dynamic_cast<game::Lamper*>(manager->GetPooledEnemy(4, slot));
        auto* weed = dynamic_cast<game::Weed*>(manager->GetPooledEnemy(5, slot));
        CHECK(lamper != nullptr && weed != nullptr);
        CHECK(lamper->GetObject(0) != nullptr && !lamper->IsShadowEnabled());
        CHECK(lamper->GetAnimationResource(5) != nullptr && lamper->GetSoundResource(5) != nullptr);
        CHECK(weed->GetObject(0) != nullptr && weed->GetAnimationResource(5) != nullptr);
        CHECK(weed->GetSoundResource(1) != nullptr && weed->GetSoundResource(4) != nullptr &&
              weed->GetSoundResource(5) != nullptr);
    }

    manager->PrepareDayEnemies(5);
    for (std::size_t slot = 0; slot < 8; ++slot) {
        auto* worm = dynamic_cast<game::Worm*>(manager->GetPooledEnemy(10, slot));
        CHECK(worm != nullptr && worm->GetObject(0) != nullptr);
        CHECK(worm->GetAnimationResource(0) != nullptr && worm->GetAnimationResource(3) != nullptr &&
              worm->GetAnimationResource(5) != nullptr);
        CHECK(worm->GetAnimationResource(4) == nullptr && worm->GetGunExperienceReward() == 1);
    }
}

void TestWormColorsAndAttack()
{
    GameFixture fixture;
    auto* manager = fixture.scene->GetUnitManager();
    struct ColorCase {
        uint32_t seed;
        uint32_t speedRandom;
        uint32_t scaleRandom;
        int32_t variant;
        uint32_t finalState;
    };
    static constexpr ColorCase cases[] = {
        {1646, 5413, 4876, 0, 0x800095bb}, {10409, 1262, 17929, 0, 0x2af71d82},
        {10088, 213, 8331, 1, 0xaaf8135d}, {31689, 5217, 23377, 1, 0xca37d922},
        {31368, 4169, 13779, 2, 0x4a38cefd}, {5795, 18962, 2766, 2, 0x752ffc24},
        {4002, 13107, 31225, 1, 0xb6348d3f}, {14036, 13106, 8479, 2, 0xd5fd02f9},
        {34205, 13433, 0, 0, 0x9d873fc6}, {32638, 8316, 32767, 0, 0x7942910b},
    };
    WormProbe enemy(manager->GetContext(), manager->GetData());
    PrepareVariant(fixture, enemy, u"r_bug_a");
    for (const ColorCase& value : cases) {
        manager->SetRandomSeed(value.seed);
        enemy.Spawn({});
        CHECK(*manager->GetRandomState() == value.finalState);
        CHECK(enemy.GetColorVariant() == value.variant);
        CHECK(enemy.GetChaseSpeed() == 0x3333 + static_cast<int32_t>(value.speedRandom % 0x3333));
        const soft3d::Fixed scale = 0x10000 + static_cast<int32_t>(value.scaleRandom % 80000);
        CHECK(enemy.GetObject(0)->GetAxisX().x == scale);
        CHECK(enemy.GetObject(0)->GetAxisY().y == soft3d::fixedOne);
        CHECK(enemy.GetObject(0)->GetAxisZ().z == scale);
    }

    auto* player = fixture.scene->GetPlayer();
    enemy.SetBsp(nullptr);
    player->SetPosition({0, 0, 0x20000});
    enemy.ForceVisible(true);
    enemy.Update();
    CHECK(enemy.IsAttackPathClear());
    enemy.ForceDistance(0x20000);
    CHECK(enemy.SelectAttack() == 1);
    player->SetPosition({0, enemy.GetPosition().y + 0x50001, 0x20000});
    enemy.Update();
    CHECK(!enemy.IsAttackPathClear());
    CHECK(enemy.SelectAttack() == 0);
    player->SetPosition({0, 0, 0x20000});
    enemy.Update();
    CHECK(enemy.IsAttackPathClear());
    enemy.ForceDistance(0x20000);
    enemy.BeginAttack();
    CHECK((enemy.GetPhysicsFlags() & soft3d::PhysicKeepDirection) != 0);
    CHECK((enemy.GetPhysicsFlags() & soft3d::PhysicUseMoveSlide) == 0);
    enemy.ForceStateTime(13);
    enemy.UpdateAttack();
    CHECK(enemy.GetStateTime() == 14 && enemy.GetVelocity().y == 0xcccc);
    CHECK((enemy.GetPhysicsFlags() & soft3d::PhysicSeparateAxisCollision) != 0);
    enemy.ForceVerticalVelocity(-1);
    enemy.ForceGroundCollision(true);
    enemy.ForcePlayerCollision();
    const int32_t playerHealth = player->GetHealth();
    enemy.UpdateAttack();
    CHECK(enemy.GetLandingCount() == 1 && enemy.IsAttackHitDone());
    CHECK(player->GetHealth() == playerHealth - 5);
    CHECK(enemy.GetObject(0)->GetAnimationTime() == 0x13ec);
    CHECK((enemy.GetPhysicsFlags() & soft3d::PhysicSeparateAxisCollision) == 0);

    enemy.SetHealth(0);
    CHECK(enemy.GetState() == game::EnemyDying && player->GetGunExperience() == 1);
    for (int index = 0; index < 12; ++index) {
        enemy.ForceFinished(true);
        enemy.UpdateDeath();
    }
    CHECK(enemy.GetState() == game::EnemyRemoved);
}

void TestWormNativeAlertFields()
{
    GameFixture fixture;
    auto* manager = fixture.scene->GetUnitManager();
    auto* player = fixture.scene->GetPlayer();
    WormProbe enemy(manager->GetContext(), manager->GetData());
    PrepareVariant(fixture, enemy, u"r_bug_a");
    enemy.SetBsp(nullptr);
    player->SetPosition({0, 0, 0x40000});
    enemy.ForceState(game::EnemyAlert);
    enemy.ForceDistance(0x40000);
    enemy.Update();
    CHECK(enemy.IsAttackPathClear());

    // ARM 0x10608/0x10614 select attackRange; 0x10644 clears waitTimer, not attackCooldown.
    enemy.ForceState(game::EnemyAlert);
    enemy.ForceDistance(0x40000);
    enemy.ForceWaitTimer(12);
    enemy.ForceStateTime(9);
    enemy.ForceAttackCooldown(37);
    enemy.UpdateAlert();
    CHECK(enemy.GetWaitTimer() == -1 && enemy.GetStateTime() == 0);
    CHECK(enemy.GetAttackCooldown() == 37 && enemy.GetState() == game::EnemyIdle);

    enemy.ForceState(game::EnemyAlert);
    enemy.ForceDistance(0x80001);
    enemy.ForceWaitTimer(12);
    enemy.ForceStateTime(9);
    enemy.ForceAttackCooldown(37);
    enemy.UpdateAlert();
    CHECK(enemy.GetWaitTimer() == 12 && enemy.GetAttackCooldown() == 37);

    // ARM Enemy_Spawn writes only the two path pointers at 0x73148/0x73150.
    enemy.ForceReachedCurrentPathNode(true);
    enemy.Spawn({});
    CHECK(enemy.HasReachedCurrentPathNode());
}

void TestGhostEncounter()
{
    GameFixture fixture;
    auto* manager = fixture.scene->GetUnitManager();
    auto* player = fixture.scene->GetPlayer();
    VariantProbe<game::Ghost> enemy(manager->GetContext(), manager->GetData());
    enemy.SetManager(manager);
    enemy.SetPlayer(player);
    enemy.LoadResources(u"", nullptr, nullptr);
    enemy.Spawn({});
    CHECK(enemy.GetObject(0) == nullptr && !enemy.ReceivePlayerAttack());

    player->SetPosition({0, 0, 0x140000});
    enemy.Update();
    CHECK(fixture.engine.GetRenderer().GetActiveShader() == fixture.scene->GetTwistShader());
    CHECK(fixture.scene->GetTwistShader()->GetAmplitude() == 1);
    CHECK(enemy.GetProximityVoice() != -1);
    const int32_t voice = enemy.GetProximityVoice();
    player->SetPosition({0, 0, 0xa0000});
    enemy.Update();
    CHECK(fixture.scene->GetTwistShader()->GetAmplitude() == 2);
    CHECK(enemy.GetProximityVoice() == voice);
    enemy.SetNavigationEnabled(true);
    CHECK(enemy.GetProximityVoice() == -1);
    enemy.SetNavigationEnabled(false);
    player->SetPosition({0, 0, 0x140000});
    enemy.Update();
    CHECK(enemy.GetProximityVoice() != -1);
    enemy.SetStopped(true);
    enemy.SetPosition({});
    player->SetPosition({0, 0, 0x150000});
    enemy.Update();
    CHECK(fixture.engine.GetRenderer().GetActiveShader() !=
          fixture.scene->GetTwistShader());
    CHECK(enemy.GetProximityVoice() == -1);

    player->SetPosition({});
    player->SetCollisionBounds({{-0x100000, -0x100000, -0x100000},
                                {0x100000, 0x100000, 0x100000}});
    enemy.SetPosition({});
    enemy.BeginAttack();
    enemy.ForceStateTime(7);
    const int32_t health = player->GetHealth();
    enemy.UpdateAttack();
    CHECK(player->GetHealth() == health - 25 && enemy.GetStateTime() == 8);
    enemy.ForceStateTime(19);
    enemy.UpdateAttack();
    CHECK(enemy.GetState() == game::EnemyIdle && enemy.GetStateTime() == 0);
    CHECK(enemy.GetAttackCooldown() == 48);
    soft3d::RenderQueues queues;
    enemy.SubmitRenderables(queues);
    enemy.StopSound();
}

void TestLamperEncounter()
{
    GameFixture fixture;
    auto* manager = fixture.scene->GetUnitManager();
    auto* player = fixture.scene->GetPlayer();
    VariantProbe<game::Lamper> enemy(manager->GetContext(), manager->GetData());
    PrepareVariant(fixture, enemy, u"r_lamper_a");
    enemy.ForceTraceState(true, true);
    enemy.Spawn({});
    CHECK(!enemy.MovementTraceCollision() && enemy.GroundTraceCollision());
    enemy.ForceTraceState(false, false);
    CHECK(!enemy.IsCollisionEnabled());
    enemy.ForceDistance(0x70000);
    CHECK(enemy.UpdatePerception() && enemy.IsPlayerVisible());
    enemy.ForceDistance(0x80000);
    CHECK(!enemy.UpdatePerception() && !enemy.IsPlayerVisible());

    enemy.SetPosition({});
    player->SetPosition({});
    player->SetCollisionBounds({{-0x100000, -0x100000, -0x100000},
                                {0x100000, 0x100000, 0x100000}});
    enemy.BeginAttack();
    enemy.ForceStateTime(7);
    CHECK(!enemy.TestAttackHit());
    enemy.ForceStateTime(8);
    const int32_t health = player->GetHealth();
    CHECK(enemy.TestAttackHit() && player->GetHealth() == health - 15);
    CHECK(!enemy.TestAttackHit());
    enemy.BeginAttack();
    enemy.ForceAttackWindow(0, INT16_MIN);
    CHECK(enemy.TestAttackHit());
    enemy.ForceAttackWindow(8, 10);

    enemy.Spawn({-12593522, -360448, 11239424});
    player->SetCollisionBounds({{-116107, -292847, -116107},
                                {116107, 292847, 116107}});
    player->SetPosition({-12702102, -557811, 11154222});
    enemy.BeginAttack();
    enemy.ForceStateTime(8);
    CHECK(enemy.GetHitDistance() == 0x78000);
    CHECK(!player->IsPointInside({-12593522, -213382, 11239424}));
    const int32_t closeHealth = player->GetHealth();
    CHECK(enemy.TestAttackHit() && player->GetHealth() == closeHealth - 15);
    CHECK(!enemy.TestAttackHit());

    enemy.Spawn({});
    enemy.SetHealth(50);
    player->PrepareWeapon(manager->GetData(), 1);
    player->SetWeapon(1);
    player->ChangeState(game::PlayerAttackA2);
    player->Update();
    enemy.SetCollisionBounds({{INT32_MIN, INT32_MIN, INT32_MIN}, {INT32_MAX, INT32_MAX, INT32_MAX}});
    CHECK(enemy.ReceivePlayerAttack());
    CHECK(enemy.GetHealth() == 40 && enemy.GetState() == game::EnemyDying);
    CHECK(!enemy.IsCollisionEnabled() && enemy.GetBloodLife() == 0);
    enemy.Damage(1);
    CHECK(enemy.GetBloodLife() == 0);
}

void TestLamperNativeHitCenter()
{
    GameFixture fixture;
    auto* manager = fixture.scene->GetUnitManager();
    auto* player = fixture.scene->GetPlayer();
    VariantProbe<game::Lamper> enemy(manager->GetContext(), manager->GetData());
    PrepareVariant(fixture, enemy, u"r_lamper_a");
    enemy.SetPosition({0, 0x100000, 0});
    enemy.SetLocalBounds({{0, -0x40000, 0}, {0, 0x40000, 0}});

    // Native 0x90c4c subtracts the half height: center Y is 0xc0000 and radius is 0x78000.
    player->SetPosition({0, 0x80000, 0});
    enemy.BeginAttack();
    enemy.ForceStateTime(8);
    const int32_t health = player->GetHealth();
    CHECK(enemy.TestAttackHit() && player->GetHealth() == health - 15);

    // The old added-half-height center would hit this player; native misses by 0xc0000 > 0x78000.
    player->SetPosition({0, 0x180000, 0});
    enemy.BeginAttack();
    enemy.ForceStateTime(8);
    CHECK(!enemy.TestAttackHit() && player->GetHealth() == health - 15);
    CHECK(!enemy.IsAttackHitDone());
}

void TestWeedEncounter()
{
    GameFixture fixture;
    auto* manager = fixture.scene->GetUnitManager();
    auto* player = fixture.scene->GetPlayer();
    VariantProbe<game::Weed> enemy(manager->GetContext(), manager->GetData());
    PrepareVariant(fixture, enemy, u"r_weed_a");
    enemy.ForceDistance(0xa0000);
    CHECK(!enemy.UpdatePerception());
    enemy.ForceDistance(0x90000);
    CHECK(enemy.UpdatePerception());
    enemy.ForceDistance(0x100000);
    CHECK(enemy.UpdatePerception() && enemy.IsPlayerVisible());

    player->PrepareWeapon(manager->GetData(), 1);
    player->SetWeapon(1);
    player->ChangeState(game::PlayerAttackA2);
    player->Update();
    enemy.SetPosition(player->GetPosition());
    enemy.SetCollisionBounds({{INT32_MIN, INT32_MIN, INT32_MIN}, {INT32_MAX, INT32_MAX, INT32_MAX}});
    manager->SetRandomSeed(754);
    CHECK(enemy.ReceivePlayerAttack());
    CHECK(*manager->GetRandomState() == 0x09c4dded);
    CHECK(enemy.GetHealth() == 70 && enemy.GetState() == game::EnemyKnockback);
    CHECK(enemy.GetHitCooldown() == 8 && enemy.GetBloodLife() == 0);

    enemy.SetHealth(80);
    enemy.ForceHitCooldown(0);
    manager->SetRandomSeed(448);
    CHECK(enemy.ReceivePlayerAttack());
    CHECK(*manager->GetRandomState() == 0x05dd9983);
    CHECK(enemy.GetHealth() == 70 && enemy.GetState() == game::EnemyHurt);
    enemy.Damage(1);
    CHECK(enemy.GetBloodLife() == 0);

    enemy.SetHealth(10);
    enemy.ForceHitCooldown(0);
    manager->SetRandomSeed(0x12345678);
    CHECK(enemy.ReceivePlayerAttack());
    CHECK(enemy.GetState() == game::EnemyDying);
    CHECK(*manager->GetRandomState() == 0x12345678);
}

void ExecuteEnemySpawnCommandTree(GameFixture& fixture, soft3d::ScriptCommand* command,
                                  int32_t enemyType)
{
    if (command->GetId() == 180 && command->GetArgumentCount() >= 2 &&
        command->GetArgument(1).GetInt() == enemyType) {
        fixture.gameInterface->Execute(*command);
    }
    for (soft3d::ScriptCommand* child : command->GetBody()) {
        ExecuteEnemySpawnCommandTree(fixture, child, enemyType);
    }
    for (soft3d::ScriptCommand* child : command->GetConditions()) {
        ExecuteEnemySpawnCommandTree(fixture, child, enemyType);
    }
}

void ExecuteEnemySpawnCommands(GameFixture& fixture, int32_t enemyType)
{
    auto& script = fixture.engine.GetScriptEngine();
    for (std::size_t task = 0; task < script.GetFunctionCount(); ++task) {
        const auto& function = script.GetFunction(static_cast<uint32_t>(task));
        for (soft3d::ScriptCommand* command : function.GetEntryCommands()) {
            ExecuteEnemySpawnCommandTree(fixture, command, enemyType);
        }
        for (soft3d::ScriptCommand* command : function.GetCommands()) {
            ExecuteEnemySpawnCommandTree(fixture, command, enemyType);
        }
    }
}

void TestStage11RealContent()
{
#ifndef SOFT3D_SPK_ENGLISH_LAYOUT
    {
        GameFixture fixture;
        LoadRealMap(fixture);
        auto* manager = fixture.scene->GetUnitManager();
        CHECK(manager->LoadDayContent(3, fixture.engine) == soft3d::S3D_OK);
        manager->PrepareDayEnemies(3);
        fixture.engine.SetPreUpdateEnabled(true);
        fixture.engine.SetInGame(true);
        bool sawLamper = false;
        bool sawWeed = false;
        for (const auto& group : manager->GetData().GetEnemyInfoGroups()) {
            manager->SetMapId(group.mapId);
            manager->SpawnMapEnemies();
            for (soft3d::GameUnit* unit = manager->GetFirstUnit(0); unit != nullptr;
                 unit = unit->GetNextUnit()) {
                auto* enemy = dynamic_cast<game::Enemy*>(unit);
                if (enemy == nullptr) continue;
                sawLamper = sawLamper || dynamic_cast<game::Lamper*>(enemy) != nullptr;
                sawWeed = sawWeed || dynamic_cast<game::Weed*>(enemy) != nullptr;
            }
            fixture.RunFrames(3);
            manager->RemoveAllEnemies();
        }
        CHECK(sawLamper && sawWeed);
    }
    struct NativeMapEncounter { int map; int type; int count; };
    static constexpr NativeMapEncounter nativeMapEncounters[] = {{1008, 4, 2}, {2001, 5, 1}};
    for (const NativeMapEncounter& encounter : nativeMapEncounters) {
        GameFixture fixture;
        LoadRealMap(fixture, encounter.map, 3);
        auto* manager = fixture.scene->GetUnitManager();
        auto countType = [&]() {
            int count = 0;
            for (soft3d::GameUnit* unit = manager->GetFirstUnit(0); unit != nullptr;
                 unit = unit->GetNextUnit()) {
                auto* enemy = dynamic_cast<game::Enemy*>(unit);
                if (enemy != nullptr && enemy->GetEnemyType() == encounter.type) ++count;
            }
            return count;
        };
        CHECK(countType() == encounter.count);
        fixture.RunFrames(12);
        CHECK(countType() == encounter.count);
    }
    {
        GameFixture fixture;
        LoadRealMap(fixture, 1053, 5);
        auto* manager = fixture.scene->GetUnitManager();
        manager->PrepareDayEnemies(5);
        auto& script = fixture.engine.GetScriptEngine();
        CHECK(script.LoadFromPak(u".\\day5\\ep1053",
                                 fixture.engine.GetResourceManager().GetFilePak()) == soft3d::S3D_OK);
        ExecuteEnemySpawnCommands(fixture, 10);
        for (int id : {2, 3, 5}) {
            CHECK(dynamic_cast<game::Worm*>(manager->FindEnemy(id)) != nullptr);
        }
        fixture.engine.SetPreUpdateEnabled(true);
        fixture.engine.SetInGame(true);
        fixture.RunFrames(12);
    }
    {
        GameFixture fixture;
        LoadRealMap(fixture, 1020, 3);
        auto* manager = fixture.scene->GetUnitManager();
        manager->PrepareDayEnemies(3);
        auto& script = fixture.engine.GetScriptEngine();
        CHECK(script.LoadFromPak(u".\\day3\\ep1020",
                                 fixture.engine.GetResourceManager().GetFilePak()) == soft3d::S3D_OK);
        ExecuteEnemySpawnCommands(fixture, 3);
        CHECK(dynamic_cast<game::Ghost*>(manager->FindEnemy(2)) != nullptr);
        fixture.engine.SetPreUpdateEnabled(true);
        fixture.engine.SetInGame(true);
        fixture.RunFrames(12);
    }
#endif
}

void TestStage11EngineFrames()
{
    GameFixture fixture;
    LoadRealMap(fixture);
    auto* manager = fixture.scene->GetUnitManager();
    manager->PrepareDayEnemies(3);
    manager->PrepareDayEnemies(5);
    const soft3d::Vec3 origin = fixture.scene->GetPlayer()->GetPosition();
    const int types[] = {3, 4, 5, 10};
    for (int index = 0; index < 4; ++index) {
        fixture.Add(1100 + index, types[index], -1,
                    origin.x + (index + 1) * 0x40000, origin.z + 0x40000);
        CHECK(manager->FindEnemy(1100 + index) != nullptr);
    }
    CHECK(manager->GetBucketCount(0) == 4);
    fixture.RunFrames(30);
    for (int index = 0; index < 4; ++index) {
        CHECK(manager->FindEnemy(1100 + index) != nullptr);
        fixture.Execute(196, {Argument::Short(1100 + index)});
    }
    fixture.RunFrames(20);
    const auto* video = dynamic_cast<const soft3d::platform::DummyVideoBackend*>(
        fixture.engine.GetVideo().GetBackend());
    CHECK(video != nullptr && !video->GetPresentedPixels().empty());
    CHECK(fixture.scene->IsInitialized());
}

void TestStage12TypesAndResources()
{
    GameFixture fixture;
    auto* manager = fixture.scene->GetUnitManager();
    manager->PrepareDayEnemies(5);
    auto* victor = dynamic_cast<game::Victor*>(manager->GetPooledEnemy(12, 0));
    CHECK(victor != nullptr && manager->GetPooledEnemy(12, 1) == nullptr);
    CHECK(victor->GetObject(0) != nullptr && victor->GetAnimationResource(0) != nullptr &&
          victor->GetAnimationResource(5) != nullptr);
    CHECK(victor->GetLeapAnimation(0) != nullptr && victor->GetLeapAnimation(2) != nullptr);
    CHECK(victor->GetLeapSound(0) != nullptr && victor->GetLeapSound(1) == victor->GetLeapSound(2));
    CHECK(victor->GetMinimumLeapDistance() == 0x140000 && victor->GetMaximumLeapDistance() == 0x280000);
    auto* sam = dynamic_cast<game::Sam*>(manager->GetPooledEnemy(15, 0));
    CHECK(sam != nullptr && sam->GetObject(0) != nullptr && manager->GetPooledEnemy(15, 1) == nullptr);
    CHECK(sam->GetAnimationResource(0) == sam->GetAnimationResource(1));
    CHECK(sam->GetAnimationResource(2) == nullptr && sam->GetSoundResource(1) != nullptr &&
          sam->GetSoundResource(5) != nullptr);
    for (std::size_t slot = 0; slot < 8; ++slot) {
        auto* prisoner = dynamic_cast<game::Prisoner*>(manager->GetPooledEnemy(11, slot));
        CHECK(prisoner != nullptr && prisoner->GetObject(0) != nullptr);
        CHECK(prisoner->GetAnimationResource(0) != nullptr && prisoner->GetAnimationResource(1) != nullptr &&
              prisoner->GetAnimationResource(5) != nullptr && prisoner->GetGunExperienceReward() == 1);
    }
    CHECK(dynamic_cast<game::Lord*>(manager->GetPooledEnemy(8, 0)) != nullptr);
    CHECK(dynamic_cast<game::DarkKen*>(manager->GetPooledEnemy(14, 0)) != nullptr);
    CHECK(manager->GetPooledEnemy(8, 0)->GetObject(0) == nullptr);
    CHECK(manager->GetPooledEnemy(14, 0)->GetObject(0) == nullptr);

    manager->PrepareDayEnemies(6);
    auto* kate = dynamic_cast<game::Kate*>(manager->GetPooledEnemy(16, 0));
    auto* bully = dynamic_cast<game::Bully*>(manager->GetPooledEnemy(1, 0));
    CHECK(kate != nullptr && kate->GetObject(0) != nullptr && kate->GetLinkedBully() == bully);
    CHECK(kate->GetAnimationResource(0) != nullptr && kate->GetAnimationResource(3) == nullptr);
    CHECK(kate->GetSoundResource(1) == kate->GetSoundResource(2));
}

void TestVictorNativeChaseAndSounds()
{
    GameFixture fixture;
    auto* manager = fixture.scene->GetUnitManager();
    auto* player = fixture.scene->GetPlayer();
    VictorProbe victor(manager->GetContext(), manager->GetData());
    PrepareVariant(fixture, victor, u"r_victor_a");
    victor.SetBsp(nullptr);
    player->SetPosition({0, 0, 0x140000});
    player->SetCollisionBounds({{-0x10000, -0x10000, 0x130000}, {0x10000, 0x10000, 0x150000}});
    victor.ForceState(game::EnemyChase);
    victor.ForceDistance(0x140000);
    victor.ForceVisible(true);
    victor.forcePerception = true;

    // ARM 0x132e8 reads the entry mode; base follow clears it, but native still returns before Random.
    victor.FollowPlayer();
    manager->SetRandomSeed(2133);
    victor.UpdateChase();
    CHECK(*manager->GetRandomState() == 2133);
    CHECK(victor.GetMoveMode() == game::EnemyNoMovement && victor.GetState() == game::EnemyChase);

    // With mode zero at entry, seed 2133 produces selection 7004 and state 0x1b5c19c4.
    fixture.scene->GetAudio()->StopAllSounds();
    manager->SetRandomSeed(2133);
    victor.UpdateChase();
    CHECK(*manager->GetRandomState() == 0x1b5c19c4U);
    CHECK(victor.GetState() == 6 && victor.GetLeapPhase() == 0);
    CHECK(victor.GetPlayedSound() == victor.GetLeapSound(0));

    fixture.scene->GetAudio()->StopAllSounds();
    victor.ForceTraceState(true, true);
    victor.ForceFinished(true);
    victor.UpdateLeap();
    CHECK(victor.GetLeapPhase() == 1);
    CHECK(victor.GetPlayedSound() == victor.GetLeapSound(1));

    victor.ForceTraceState(false, true);
    victor.UpdateLeap();
    CHECK(victor.GetLeapPhase() == 1);
    fixture.scene->GetAudio()->StopAllSounds();
    victor.ForceTraceState(true, false);
    victor.UpdateLeap();
    CHECK(victor.GetLeapPhase() == 2);
    CHECK(victor.GetPlayedSound() == victor.GetLeapSound(2));

    victor.ForceFinished(true);
    victor.UpdateLeap();
    CHECK(victor.GetState() == game::EnemyIdle && victor.GetLeapPhase() == 0);
    player->SetCollisionBounds({{-0x1000000, -0x1000000, -0x1000000},
                                {0x1000000, 0x1000000, 0x1000000}});
    CHECK(victor.BeginLeapAtPlayer(7001));
    fixture.scene->GetAudio()->StopAllSounds();
    victor.ForceTraceState(false, false);
    victor.ForceFinished(true);
    victor.UpdateLeap();
    CHECK(victor.GetLeapPhase() == 2);
    CHECK(victor.GetPlayedSound() == victor.GetLeapSound(2));
    CHECK(victor.GetLeapSound(2) != victor.GetLeapSound(0));
}

void TestVictorSamAndPrisoner()
{
    GameFixture fixture;
    auto* manager = fixture.scene->GetUnitManager();
    auto* player = fixture.scene->GetPlayer();
    VictorProbe victor(manager->GetContext(), manager->GetData());
    PrepareVariant(fixture, victor, u"r_victor_a");
    victor.SetBsp(nullptr);
    player->SetPosition({0, 0, 0x140000});
    player->SetCollisionBounds({{-0x10000, -0x10000, 0x130000}, {0x10000, 0x10000, 0x150000}});
    victor.ForceDistance(0x140000);
    CHECK(victor.BeginLeapAtPlayer(7000) == false);
    CHECK(victor.BeginLeapAtPlayer(7001) && victor.GetState() == 6 && victor.GetStateTime() == 18);
    victor.ForceTraceState(true, true);
    victor.ForceFinished(true);
    victor.UpdateLeap();
    CHECK(victor.GetLeapPhase() == 1);
    CHECK((victor.GetPhysicsFlags() & soft3d::PhysicUseMoveSlide) == 0);
    CHECK(!victor.MovementTraceCollision() && victor.GroundTraceCollision());
    victor.ForceTraceState(false, true);
    victor.UpdateLeap();
    CHECK(victor.GetLeapPhase() == 1);
    victor.ForceTraceState(true, false);
    victor.UpdateLeap();
    CHECK(victor.GetLeapPhase() == 2 && victor.GetVelocity().x == 0 && victor.GetVelocity().z == 0);
    victor.ForceFinished(true);
    victor.UpdateLeap();
    CHECK(victor.GetState() == game::EnemyIdle && victor.GetLeapPhase() == 0 &&
          victor.GetAttackCooldown() == victor.GetAttackInterval());
    victor.ForceDistance(0x280001);
    CHECK(!victor.BeginLeapAtPlayer(9999));
    victor.BeginAttack();
    CHECK(victor.GetAttackStart() == 7 && victor.GetAttackEnd() == 9);

    SamProbe sam(manager->GetContext(), manager->GetData());
    PrepareVariant(fixture, sam, u"r_sam_b");
    CHECK(!sam.UpdatePerception() && sam.SelectAttack() == 0);
    CHECK(sam.GetObject(0)->GetMaterialBlendMode(0) == 0);
    const int32_t kills = player->GetKillCount();
    const int32_t experience = player->GetGunExperience();
    sam.Die();
    CHECK(sam.GetState() == game::EnemyDying && sam.GetDeathCountdown() == 16);
    CHECK(player->GetKillCount() == kills + 1 && player->GetGunExperience() == experience + 10);
    sam.ForceDeathCountdown(13);
    sam.UpdateDeath();
    CHECK(sam.GetObject(0)->GetMaterialBlendMode(0) == 3);
    sam.ForceDeathCountdown(9);
    sam.UpdateDeath();
    CHECK(sam.GetObject(0)->GetMaterialBlendMode(0) == 2);
    sam.ForceDeathCountdown(5);
    sam.UpdateDeath();
    CHECK(sam.GetObject(0)->GetMaterialBlendMode(0) == 1);
    sam.ForceDeathCountdown(1);
    sam.UpdateDeath();
    CHECK(sam.GetState() == game::EnemyRemoved && sam.GetBloodLife() == 0);

    VariantProbe<game::Prisoner> prisoner(manager->GetContext(), manager->GetData());
    PrepareVariant(fixture, prisoner, u"r_qiutu_a");
    CHECK(!prisoner.UpdatePerception() && prisoner.SelectAttack() == 0);
    for (int32_t variant = 0; variant < 3; ++variant) {
        uint32_t seed = 0;
        for (; seed < 10000; ++seed) {
            manager->SetRandomSeed(seed);
            const uint32_t value = manager->NextRandom() % 30000;
            const int32_t selected = value < 11000 ? 0 : value < 19000 ? 1 : 2;
            if (selected == variant) break;
        }
        CHECK(seed < 10000);
        prisoner.Spawn({});
        manager->SetRandomSeed(seed);
        prisoner.ForceState(game::EnemyIdle);
        prisoner.ForceFinished(true);
        prisoner.Update();
        CHECK(prisoner.GetIdleVariant() == variant);
    }
    const int32_t prisonerKills = player->GetKillCount();
    prisoner.SetHealth(0);
    CHECK(player->GetKillCount() == prisonerKills + 1);
    for (int index = 0; index < 12; ++index) {
        prisoner.ForceFinished(true);
        prisoner.UpdateDeath();
    }
    CHECK(prisoner.GetState() == game::EnemyRemoved);
}

void TestDarkKenNativeRegionRules()
{
    GameFixture fixture;
    auto* manager = fixture.scene->GetUnitManager();
    auto* player = fixture.scene->GetPlayer();
    DarkKenProbe dark(manager->GetContext(), manager->GetData());
    dark.SetManager(manager);
    dark.SetPlayer(player);
    dark.Spawn({});

    // Expected values come from Unicorn execution of ARM DarkKen_ChooseNextRegion (0x21c24).
    auto run = [&](const soft3d::Vec3& enemy, const soft3d::Vec3& playerPosition,
                   int32_t current, const std::array<int32_t, 3>& recent,
                   const soft3d::Vec3& initialTarget, const soft3d::Vec3& expectedTarget,
                   int32_t expectedCurrent, const std::array<int32_t, 3>& expectedRecent) {
        dark.SetPosition(enemy);
        player->SetPosition(playerPosition);
        dark.ForceRegionState(current, recent, initialTarget);
        dark.ChooseNextRegion();
        CHECK_VEC(dark.GetRegionTarget(), {expectedTarget});
        CHECK(dark.GetCurrentRegion() == expectedCurrent);
        CHECK(dark.GetRecentRegions() == expectedRecent);
    };

    run({-1633124,359710,-681246}, {-1659771,359698,-1703936}, -1, {-1,-1,-1},
        {-1633124,359710,-681246}, {589824,359710,2097152}, 1, {-1,-1,-1});
    run({-1703936,359718,2162688}, {-1638400,359703,-2555904}, -1, {-1,-1,-1},
        {-1703936,359718,2162688}, {589824,359718,2097152}, 1, {-1,-1,-1});

    run({589824,98304,2097152}, {-2195456,98304,-2359296}, 7, {2,3,4},
        {11,22,33}, {11,22,33}, 7, {2,3,4});
    run({-1081344,98304,2097152}, {-2195456,98304,-2359296}, 7, {1,0,-1},
        {11,22,33}, {11,22,33}, 7, {1,0,-1});
    run({-1081344,98304,-688128}, {-2195456,98304,-2359296}, -1, {1,0,-1},
        {11,22,33}, {-1081344,98304,2097152}, 9, {-1,1,0});

    run({-4980736,-1193046,983040}, {-2195456,98304,-2359296}, 7, {2,3,4},
        {11,22,33}, {589824,-1193046,2097152}, 1, {7,2,3});
    run({-524288,6636321,-1245184}, {-2195456,98304,-2359296}, 7, {2,3,4},
        {11,22,33}, {589824,6636321,2097152}, 1, {7,2,3});

    run({-1572864,360448,1310720}, {6553600,360448,0}, 5, {4,3,2},
        {11,22,33}, {-1081344,360448,425984}, 5, {4,3,2});
    run({-1572864,360448,1310720}, {6553600,360448,0}, 0x12345680, {-1,-1,-1},
        {11,22,33}, {11,22,33}, -128, {0x12345680,-1,-1});
    run({6553600,360448,0}, {-6553600,360448,0}, -1, {-1,-1,-1},
        {11,22,33}, {11,22,33}, -1, {-1,-1,-1});

    dark.ForceRegionNeighbors(1, {1,2,3,1,2,3,1,2,3,1,2,3,1,2,3});
    run({-3866624,98304,425984}, {589824,98304,2097152}, 7, {1,2,3},
        {11,22,33}, {589824,98304,2097152}, 7, {1,2,3});
}

void TestDarkKenAttackLifecycleAndResources()
{
    GameFixture fixture;
    auto* manager = fixture.scene->GetUnitManager();
    auto* player = fixture.scene->GetPlayer();
    DarkKenProbe dark(manager->GetContext(), manager->GetData());
    dark.SetManager(manager);
    dark.SetPlayer(player);
    dark.Spawn({});
    CHECK(dark.GetCacheLevel() == 3);

    for (soft3d::Object* gun : {dark.GetGunObject(0), dark.GetGunObject(1)}) {
        gun->SetAnimation(dark.GetExtraAnimation(0));
        gun->SetAnimationPlayback(1, true);
        gun->SetAnimationSpeed(100);
    }
    const int32_t primaryTime = dark.GetGunObject(0)->GetAnimationTime();
    const int32_t secondaryTime = dark.GetGunObject(1)->GetAnimationTime();
    dark.SetAnimation(nullptr);
    dark.PostUpdate();
    CHECK(dark.GetGunObject(0)->GetAnimationTime() == primaryTime);
    CHECK(dark.GetGunObject(1)->GetAnimationTime() == secondaryTime);
    dark.SetAnimation(dark.GetExtraAnimation(0), 1, false);
    dark.PostUpdate();
    CHECK(dark.GetGunObject(0)->GetAnimationTime() == primaryTime + 100);
    CHECK(dark.GetGunObject(1)->GetAnimationTime() == secondaryTime + 100);

    dark.SetBsp(nullptr);
    dark.SetPosition({});
    dark.SetLocalBounds({{0,0,0}, {0,0x100000,0}});
    player->SetPosition({0,0,0x10000});
    player->SetCollisionBounds({{-0x10000,-0x200000,0}, {0x10000,0x200000,0x20000}});
    player->SetHealth(100);
    dark.ForceDistance(0x10000);
    dark.SetDirection(soft3d::Subtract(player->GetPosition(), dark.GetPosition()));

    // ARM Enemy_BeginAttack (0x74cd0) resets both phase halfwords and the hit latch.
    dark.BeginAttack();
    CHECK(dark.GetState() == game::EnemyAttack && dark.GetAttackPhase() == 0 &&
          dark.GetAttackStep() == 0 && !dark.IsAttackHitDone());
    dark.ForceStateTime(1);
    CHECK(dark.TestAttackHit());
    CHECK(dark.IsAttackHitDone() && player->GetHealth() == 65);
    CHECK(!dark.TestAttackHit() && player->GetHealth() == 65);
    dark.ForceFinished(true);
    dark.UpdateAttack();
    CHECK(dark.GetAttackPhase() == 1 && dark.GetAttackStep() == 1);
    dark.ForceFinished(true);
    dark.UpdateAttack();
    CHECK(dark.GetState() == game::EnemyIdle && dark.GetAttackPhase() == 0 &&
          dark.GetAttackStep() == 1 && dark.GetAttackCooldown() == 40);

    dark.BeginAttack();
    CHECK(dark.GetAttackPhase() == 0 && dark.GetAttackStep() == 0 && !dark.IsAttackHitDone());
    dark.ForceStateTime(1);
    CHECK(dark.TestAttackHit() && player->GetHealth() == 30);
    CHECK(!dark.TestAttackHit() && player->GetHealth() == 30);

    const soft3d::Animation* base = dark.GetAnimationResource(0);
    CHECK(base != nullptr);
    auto& resources = fixture.engine.GetResourceManager();
    resources.ClearCache(2);
    auto* reloaded = resources.GetResource(soft3d::ResourceAnimation, 3,
        manager->GetData().GetAnimationName(25));
    CHECK(reloaded != nullptr && reloaded != base);
}

void TestKateAndDarkKen()
{
    GameFixture fixture;
    auto* manager = fixture.scene->GetUnitManager();
    auto* player = fixture.scene->GetPlayer();
    VariantProbe<game::Kate> kate(manager->GetContext(), manager->GetData());
    VariantProbe<game::Bully> bully(manager->GetContext(), manager->GetData());
    PrepareVariant(fixture, kate, u"r_kate_a");
    PrepareVariant(fixture, bully, u"r_bully_a");
    kate.SetLinkedBully(&bully);
    CHECK(kate.UpdatePerception() && kate.SelectAttack() == -1);
    kate.ForceDistance(0x50000);
    kate.UpdateIdle();
    CHECK(kate.GetState() == game::EnemyIdle);
    kate.ForceDistance(0x50001);
    kate.UpdateIdle();
    CHECK(kate.GetState() == game::EnemyChase);
    kate.ForceState(game::EnemyIdle);
    CHECK(!bully.IsPlayerVisible());
    kate.Update();
    CHECK(bully.IsPlayerVisible());

    auto* playerShadow = player->GetShadowObject();
    DarkKenProbe dark(manager->GetContext(), manager->GetData());
    dark.SetManager(manager);
    dark.SetPlayer(fixture.scene->GetPlayer());
    dark.Spawn({});
    CHECK(player->GetShadowObject() == playerShadow);
    CHECK(dark.GetShadowObject() != nullptr && dark.GetShadowObject()->GetModel() != nullptr);
    DarkKenProbe lower(manager->GetContext(), manager->GetData());
    DarkKenProbe higher(manager->GetContext(), manager->GetData());
    DarkKenProbe equal(manager->GetContext(), manager->GetData());
    lower.ForceDistance(0x20000);
    higher.ForceDistance(0x30000);
    equal.ForceDistance(0x30000);
    const game::Enemy* lowerPointer = &lower;
    const game::Enemy* higherPointer = &higher;
    const game::Enemy* equalPointer = &equal;
    CHECK(game::CompareDarkKenRegionDistanceDescending(&higherPointer, &lowerPointer) == 1);
    CHECK(game::CompareDarkKenRegionDistanceDescending(&lowerPointer, &higherPointer) == -1);
    CHECK(game::CompareDarkKenRegionDistanceDescending(&higherPointer, &equalPointer) == 0);
    CHECK(dark.GetObject(0) != nullptr && dark.GetGunObject(0)->GetModel() != nullptr &&
          dark.GetGunObject(1)->GetModel() != nullptr);
    CHECK(dark.GetAnimationResource(0) != nullptr && dark.GetExtraAnimation(7) != nullptr &&
          dark.GetExtraSound(0) != nullptr);
    CHECK(dark.GetRegion(0).minimum.x == -0x4c0000 && dark.GetRegion(15).maximum.z == -0x130000);
    static constexpr std::array<std::array<int32_t, 15>, 16> expectedNeighbors{{
        {3, 13, 15, 14, 12, 2, 1, 7, 5, 6, 11, 9, 4, 8, 10},
        {2, 14, 11, 10, 15, 3, 0, 6, 4, 7, 13, 8, 5, 12, 9},
        {1, 9, 12, 13, 8, 3, 0, 5, 4, 7, 15, 10, 6, 14, 11},
        {0, 10, 8, 11, 9, 2, 1, 4, 6, 5, 12, 14, 7, 15, 13},
        {3, 2, 1, 13, 15, 12, 14, 0, 11, 9, 8, 10, 7, 5, 6},
        {2, 3, 0, 11, 14, 10, 15, 1, 13, 8, 12, 9, 6, 4, 7},
        {1, 3, 0, 12, 9, 13, 8, 2, 10, 15, 14, 11, 5, 4, 7},
        {0, 2, 1, 10, 8, 9, 11, 3, 12, 14, 15, 13, 4, 5, 6},
        {3, 2, 15, 14, 13, 11, 12, 7, 6, 1, 10, 5, 4, 0, 9},
        {2, 3, 14, 15, 11, 13, 10, 6, 7, 0, 12, 4, 1, 5, 8},
        {3, 1, 13, 12, 15, 9, 14, 7, 5, 2, 8, 6, 4, 0, 11},
        {1, 3, 12, 13, 9, 15, 8, 5, 7, 0, 14, 4, 2, 6, 10},
        {2, 0, 11, 10, 14, 8, 15, 6, 4, 3, 9, 7, 1, 5, 13},
        {0, 2, 10, 11, 8, 9, 14, 4, 6, 1, 15, 5, 3, 7, 12},
        {1, 0, 9, 8, 12, 13, 10, 5, 3, 4, 11, 7, 2, 6, 15},
        {0, 1, 8, 9, 10, 11, 12, 4, 2, 5, 13, 6, 7, 3, 14},
    }};
    for (std::size_t region = 0; region < 16; ++region) {
        std::array<bool, 16> seen{};
        seen[region] = true;
        soft3d::Fixed previous = INT32_MAX;
        for (std::size_t index = 0; index < 15; ++index) {
            const int32_t other = dark.GetRegionNeighbor(region, index);
            CHECK(other == expectedNeighbors[region][index]);
            CHECK(other >= 0 && other < 16 && !seen[static_cast<std::size_t>(other)]);
            seen[static_cast<std::size_t>(other)] = true;
            const soft3d::Fixed distance = soft3d::Length(soft3d::Subtract(
                soft3d::ShiftRight(soft3d::Add(dark.GetRegion(region).minimum, dark.GetRegion(region).maximum), 1),
                soft3d::ShiftRight(soft3d::Add(dark.GetRegion(static_cast<std::size_t>(other)).minimum,
                                               dark.GetRegion(static_cast<std::size_t>(other)).maximum), 1)));
            CHECK(previous >= distance);
            previous = distance;
        }
    }
    dark.SetLocalBounds({{0, 0, 0}, {0, 0x100000, 0}});
    dark.SetPosition({-0x3b0000, 0x10000, 0x80000});
    player->SetPosition({-0x3b0000, 0x10000, 0x200000});
    dark.ChooseNextRegion();
    CHECK(dark.GetCurrentRegion() == 3);
    CHECK_VEC(dark.GetRegionTarget(), {0x90000, 0x10000, -0x240000});
    dark.SetBsp(nullptr);
    dark.ForceDistance(0x1d0000);
    CHECK(dark.SelectAttack() == 0);
    dark.ForceDistance(0x1e0000);
    CHECK(dark.SelectAttack() == 1);
    dark.ForceAttackCooldown(1);
    CHECK(dark.SelectAttack() == 0);
    dark.ForceAttackCooldown(0);
    dark.BeginAttack();
    dark.ForceFinished(true);
    dark.UpdateAttack();
    CHECK(dark.GetAttackPhase() == 1 && dark.GetAttackStep() == 0 &&
          dark.GetGunObject(0)->GetAnimation() == dark.GetExtraAnimation(6));
    dark.ForceFinished(true);
    dark.UpdateAttack();
    CHECK(dark.GetAttackPhase() == 1 && dark.GetAttackStep() == 1 &&
          dark.GetGunObject(1)->GetAnimation() == dark.GetExtraAnimation(7));
    dark.ForceFinished(true);
    dark.UpdateAttack();
    CHECK(dark.GetState() == game::EnemyIdle && dark.GetAttackCooldown() == 40 &&
          dark.GetAttackPhase() == 0);

    dark.GetObject(0)->SetObjectIntensity(0x12345);
    dark.GetGunObject(0)->SetObjectIntensity(0);
    dark.GetGunObject(1)->SetObjectIntensity(0x777);
    dark.GetGunObject(0)->sortKey = 0x111;
    dark.GetGunObject(1)->sortKey = 0x222;
    soft3d::Matrix4 shadowTransform;
    shadowTransform.values.fill(0x123456);
    dark.GetShadowObject()->SetSecondaryTransform(shadowTransform);
    soft3d::Matrix4 primaryTransform;
    primaryTransform.values.fill(0x654321);
    dark.GetObject(0)->SetSecondaryTransform(primaryTransform);
    soft3d::RenderQueues queues;
    dark.SubmitRenderables(queues);
    CHECK(dark.GetGunObject(0)->GetObjectIntensity() == 0x12345);
    CHECK(dark.GetGunObject(1)->GetObjectIntensity() == 0x777);
    CHECK(dark.GetGunObject(0)->sortKey == 0x111 && dark.GetGunObject(1)->sortKey == 0x222);
    CHECK(dark.GetGunObject(1)->GetSecondaryTransform().values == shadowTransform.values);

    dark.SetPosition({0x90000, 0x10000, -0x240000});
    dark.ForceDistance(0);
    dark.ForceTauntCooldown(1);
    CHECK(dark.GetExtraSound(1) != nullptr);
    fixture.scene->GetAudio()->StopAllSounds();
    dark.UpdateIdle();
    int activeVoices = 0;
    for (int voice = 0; voice < soft3d::s3dAudioDevice::voiceCount; ++voice) {
        if (!fixture.scene->GetAudio()->GetDevice().IsVoiceFinished(voice)) ++activeVoices;
    }
    CHECK(activeVoices == 1);

    {
        DarkKenProbe syncDark(manager->GetContext(), manager->GetData());
        syncDark.SetManager(manager);
        syncDark.SetPlayer(player);
        syncDark.Spawn({});
        auto* body = syncDark.GetObject(0);
        auto* gun = syncDark.GetGunObject(0);
        auto* secondary = syncDark.GetGunObject(1);
        body->SetAxisX({0x20000, 0, 0});
        body->SetAxisY({0, 0x10000, 0});
        body->SetAxisZ({0, 0, 0x30000});
        gun->SetAxisX({0x18000, 0, 0});
        gun->SetAxisY({0, 0x28000, 0});
        gun->SetAxisZ({0, 0, 0x38000});
        secondary->SetAxisX({0x14000, 0, 0});
        secondary->SetAxisY({0, 0x24000, 0});
        secondary->SetAxisZ({0, 0, 0x34000});
        const std::array<soft3d::Fixed, 3> gunLengths{gun->GetAxisLengthX(),
            gun->GetAxisLengthY(), gun->GetAxisLengthZ()};
        const std::array<soft3d::Fixed, 3> secondaryLengths{secondary->GetAxisLengthX(),
            secondary->GetAxisLengthY(), secondary->GetAxisLengthZ()};
        syncDark.Update();
        for (soft3d::Object* object : {gun, secondary}) {
            CHECK_VEC(object->GetAxisX(), {body->GetAxisX()});
            CHECK_VEC(object->GetAxisY(), {body->GetAxisY()});
            CHECK_VEC(object->GetAxisZ(), {body->GetAxisZ()});
            CHECK_VEC(object->GetPosition(), {syncDark.GetPosition()});
        }
        CHECK(gun->GetAxisLengthX() == gunLengths[0] && gun->GetAxisLengthY() == gunLengths[1] &&
              gun->GetAxisLengthZ() == gunLengths[2]);
        CHECK(secondary->GetAxisLengthX() == secondaryLengths[0] &&
              secondary->GetAxisLengthY() == secondaryLengths[1] &&
              secondary->GetAxisLengthZ() == secondaryLengths[2]);
    }
}

void TestLordEncounter()
{
    GameFixture fixture;
    auto* manager = fixture.scene->GetUnitManager();
    auto* player = fixture.scene->GetPlayer();
    LordProbe lord(manager->GetContext(), manager->GetData());
    lord.SetManager(manager);
    lord.SetPlayer(player);
    lord.Spawn({});
    CHECK(lord.GetObject(0) != nullptr && lord.GetSwordObject()->GetModel() != nullptr &&
          lord.GetShieldObject()->GetModel() != nullptr);
    CHECK(lord.GetBodyAnimation(18) != nullptr && lord.GetSwordAnimation(15) != nullptr &&
          lord.GetShieldAnimation(12) != nullptr && lord.GetExtraSound(6) != nullptr);
    CHECK(manager->GetBucketCount(2) == 5 && manager->GetBucketCount(4) == 5);
    CHECK(lord.GetEncounterPhase() == 1 && lord.GetEncounterTimer() == 4 && lord.GetEquipmentStage() == 0);
    CHECK(lord.GetObject(0)->GetMaterialTextureState(0)[3] == 0x60000);
    CHECK(lord.GetShieldObject()->GetMaterialTextureState(0)[2] == -0x60000);
    CHECK(!lord.ReceivePlayerAttack());

    auto* firstCrystalTrigger = dynamic_cast<game::ActTrigger*>(manager->FindUnit(4, 1));
    CHECK(firstCrystalTrigger != nullptr);
    firstCrystalTrigger->SetEnabled(true);
    player->SetPosition({0x14a8000, -0x1f0000, 0xa60000});
    manager->Update();
    fixture.engine.GetInput().ClearKey();
    fixture.engine.GetInput().KeyDown(soft3d::Key::Accept);
    fixture.engine.GetInput().KeyUp(soft3d::Key::Accept);
    manager->Update();
    fixture.scene->GetGameUi()->CloseDialog();
    fixture.scene->GetGameUi()->SetDialogResult(-1);
    manager->Update();
    CHECK(firstCrystalTrigger->GetSelection() == 0);
    lord.ForceEncounter(3, 1);
    lord.UpdateEncounter();
    CHECK(lord.GetEncounterPhase() == 2 && lord.GetEncounterTimer() == 4);

    lord.GetObject(0)->SetObjectIntensity(0x12345);
    lord.GetSwordObject()->SetObjectIntensity(0x111);
    lord.GetShieldObject()->SetObjectIntensity(0x222);
    lord.GetSwordObject()->sortKey = 0x333;
    lord.GetShieldObject()->sortKey = 0x444;
    soft3d::RenderQueues lordQueues;
    lord.SubmitRenderables(lordQueues);
    CHECK(lord.GetSwordObject()->GetObjectIntensity() == 0x12345);
    CHECK(lord.GetShieldObject()->GetObjectIntensity() == 0x12345);
    CHECK(lord.GetSwordObject()->sortKey == 0x333 && lord.GetShieldObject()->sortKey == 0x444);

    player->PrepareWeapon(manager->GetData(), 1);
    player->SetWeapon(1);
    player->ChangeState(game::PlayerAttackA2);
    player->Update();
    lord.ForceEquipment(1);
    lord.SetHealth(161);
    lord.SetCollisionBounds({{INT32_MIN, INT32_MIN, INT32_MIN}, {INT32_MAX, INT32_MAX, INT32_MAX}});
    CHECK(!lord.ReceivePlayerAttack());
    CHECK(lord.GetEncounterPhase() == 12 && lord.GetState() == 7);

    lord.SetEquipmentStage(2);
    CHECK(lord.GetHealth() == 160 && lord.GetHitDistance() == 0xa0000 &&
          lord.GetAttackRange() == 0x90000 && lord.GetAnimationResource(0) == lord.GetBodyAnimation(0));
    CHECK(lord.GetPrimaryImpulse() == soft3d::fixedOne && lord.GetAlternateImpulse() == 0x20000);
    lord.SetEquipmentStage(3);
    CHECK(lord.GetHealth() == 80 && lord.GetHitDistance() == 0x78000 &&
          lord.GetAttackRange() == 0x88000 && lord.GetAnimationResource(3) == lord.GetBodyAnimation(5));
    CHECK(lord.GetPrimaryImpulse() == 0x8000 && lord.GetAlternateImpulse() == 0x10000);
    lord.ForceEquipment(2);
    lord.ForceState(game::EnemyIdle);
    lord.ForceAttackWindow(0, static_cast<int16_t>(0x8000));
    lord.ForceStateTime(0);
    player->SetCollisionBounds({{INT32_MIN, INT32_MIN, INT32_MIN}, {INT32_MAX, INT32_MAX, INT32_MAX}});
    CHECK(lord.TestAttackHit());
    lord.ForceHaste(1);
    lord.ForceFinished(true);
    lord.UpdateAttack();
    CHECK(lord.GetHaste() == 0 && lord.GetAlternateAttackStart() == 11);
    lord.ForceDistance(0x100000);
    lord.ForceStateTime(1);
    CHECK(lord.TryBeginLeap() && lord.GetState() == 6 && lord.GetStateTime() == 8);
    lord.ForceFinished(true);
    lord.UpdateLeap();
    CHECK(lord.GetLeapPhase() == 1 && lord.GetVelocity().y != 0);
    lord.ForceVerticalVelocity(-1);
    lord.ForceGroundCollision(true);
    lord.UpdateLeap();
    CHECK(lord.GetLeapPhase() == 2 && lord.GetStateTime() == 0);
    lord.ForceFinished(true);
    lord.UpdateLeap();
    CHECK(lord.GetState() == game::EnemyIdle && lord.GetHaste() == 0);

    for (int32_t phase : {18, 30, 42}) {
        fixture.scene->GetAudio()->StopAllSounds();
        lord.PlaySound(lord.GetExtraSound(3), true);
        lord.ForceEncounter(phase, 1);
        lord.UpdateEncounter();
        CHECK(lord.GetEncounterPhase() == phase + 1);
        int activeVoices = 0;
        for (int voice = 0; voice < soft3d::s3dAudioDevice::voiceCount; ++voice) {
            if (!fixture.scene->GetAudio()->GetDevice().IsVoiceFinished(voice)) ++activeVoices;
        }
        CHECK(activeVoices == (phase == 42 ? 0 : 1));
    }

    manager->RemoveUnitById(0, 2, true);
    lord.ForceState(7);
    lord.ForceEncounter(43, 1);
    lord.UpdateEncounter();
    CHECK(lord.GetEncounterPhase() == 44);
    lord.ForceFinished(true);
    lord.UpdateEncounter();
    CHECK(lord.GetEncounterPhase() == 45);
    auto* corpse = dynamic_cast<soft3d::VisUnit*>(manager->FindUnit(2, 0));
    CHECK(corpse != nullptr && corpse->GetAnimation() != nullptr && !corpse->IsCollisionEnabled());
    corpse->SetAnimationTime(corpse->GetAnimation()->GetEndTime());
    corpse->PostUpdate();
    CHECK(corpse->IsAnimationFinished());
    lord.ForceEncounter(45, 1);
    lord.UpdateEncounter();
    CHECK(lord.GetEncounterPhase() == 46);
    lord.ForceEncounter(46, 1);
    lord.UpdateEncounter();
    CHECK(lord.GetEquipmentStage() == 4 && lord.GetEncounterPhase() == 47);
    CHECK(fixture.scene->GetCameraController()->GetShakeFrames() == 64);
    lord.ForceEncounter(47, 1);
    lord.UpdateEncounter();
    CHECK(lord.GetState() == game::EnemyDead && lord.GetEncounterPhase() == 48);
    player->SetVisible(true);
    lord.ForceEncounter(7, 1);
    lord.UpdateEncounter();
    CHECK(player->IsVisible() && !player->IsPresentationVisible());
    player->SetVisible(false);
    lord.RestorePlayerAndCamera();
    CHECK(!player->IsVisible() && player->IsPresentationVisible());

    {
        LordProbe syncLord(manager->GetContext(), manager->GetData());
        syncLord.SetManager(manager);
        syncLord.SetPlayer(player);
        syncLord.Spawn({});
        CHECK(syncLord.GetEquipmentStage() == 0);
        auto* body = syncLord.GetObject(0);
        auto* sword = syncLord.GetSwordObject();
        auto* shield = syncLord.GetShieldObject();
        body->SetAxisX({0x20000, 0, 0});
        body->SetAxisY({0, 0x10000, 0});
        body->SetAxisZ({0, 0, 0x30000});
        sword->SetAxisX({0x18000, 0, 0});
        sword->SetAxisY({0, 0x28000, 0});
        sword->SetAxisZ({0, 0, 0x38000});
        shield->SetAxisX({0x14000, 0, 0});
        shield->SetAxisY({0, 0x24000, 0});
        shield->SetAxisZ({0, 0, 0x34000});
        const std::array<soft3d::Fixed, 3> swordLengths{sword->GetAxisLengthX(),
            sword->GetAxisLengthY(), sword->GetAxisLengthZ()};
        const std::array<soft3d::Fixed, 3> shieldLengths{shield->GetAxisLengthX(),
            shield->GetAxisLengthY(), shield->GetAxisLengthZ()};
        syncLord.Update();
        for (soft3d::Object* object : {sword, shield}) {
            CHECK_VEC(object->GetAxisX(), {body->GetAxisX()});
            CHECK_VEC(object->GetAxisY(), {body->GetAxisY()});
            CHECK_VEC(object->GetAxisZ(), {body->GetAxisZ()});
            CHECK_VEC(object->GetPosition(), {syncLord.GetPosition()});
        }
        CHECK(sword->GetAxisLengthX() == swordLengths[0] &&
              sword->GetAxisLengthY() == swordLengths[1] &&
              sword->GetAxisLengthZ() == swordLengths[2]);
        CHECK(shield->GetAxisLengthX() == shieldLengths[0] &&
              shield->GetAxisLengthY() == shieldLengths[1] &&
              shield->GetAxisLengthZ() == shieldLengths[2]);
    }
}

void TestBossLifecycle()
{
    GameFixture fixture;
    auto* manager = fixture.scene->GetUnitManager();
    auto* player = fixture.scene->GetPlayer();
    BossProbe boss(manager->GetContext());
    boss.SetEnemyType(0);
    boss.ConfigureCommonDefaults(game::GetEnemyCommonConfig(0));
    boss.SetManager(manager);
    boss.SetPlayer(player);
    boss.LoadResources(u"r_nvyong_a", nullptr, nullptr);
    const auto* attack = dynamic_cast<const soft3d::Animation*>(
        fixture.engine.GetResourceManager().GetResource(
            soft3d::ResourceAnimation, 2, manager->GetData().GetAnimationName(87)));
    CHECK(attack != nullptr);
    boss.SetAttackAnimation(0, attack);
    boss.Spawn({});
    boss.SetUnitId(1300);
    manager->AddUnit(&boss, 0);
    fixture.RunFrames(2);
    player->SetPosition({0, 0, 0x40000});
    boss.UpdateIdle();
    CHECK(boss.GetState() == game::EnemyIdle && boss.GetMoveMode() == game::EnemyNoMovement);
    boss.FollowPlayer();
    boss.UpdateIdle();
    CHECK(boss.GetState() == game::EnemyChase && boss.GetMoveMode() == game::EnemyFollowPlayer);
    boss.Spawn({});

    boss.ConfigureSequences({{{3, 7}, {-1, -1}, {0, 0}}});
    CHECK(boss.StartSequence(0));
    boss.Update();
    CHECK(boss.GetState() == game::EnemyAttack && boss.GetCurrentAction() == 3 &&
          boss.GetCurrentActionIndex() == 1 && boss.GetAttackAnimationIndex() == 0);
    boss.ForceFinished(true);
    boss.Update();
    CHECK(boss.GetState() == game::EnemyIdle);
    boss.Update();
    CHECK(boss.GetCurrentSequence() == -1 && boss.GetCurrentAction() == 7);

    boss.ConfigureSequences({{{0, 7}, {2, -1}, {0, 0}}});
    CHECK(boss.StartSequence(0));
    boss.Update();
    CHECK(boss.GetDelayTimer() == 2 && boss.GetCurrentActionIndex() == 1);
    boss.Update();
    CHECK(boss.GetDelayTimer() == 1 && boss.GetCurrentActionIndex() == 1);
    boss.Update();
    CHECK(boss.GetDelayTimer() == -1 && boss.GetCurrentActionIndex() == 1);
    boss.Update();
    CHECK(boss.GetCurrentSequence() == -1 && boss.GetCurrentAction() == 7);

    constexpr uint32_t seed = 0x12345678;
    boss.ConfigureSequences({{{0, 7}, {INT32_MAX, -1}, {0x10000, 0}}});
    CHECK(boss.StartSequence(0));
    manager->SetRandomSeed(seed);
    uint32_t random = manager->NextRandom();
    const int32_t expectedWrappedDelay = soft3d::AddFixed(
        INT32_MAX, static_cast<int32_t>((random % 0x1000000) >> 8));
    manager->SetRandomSeed(seed);
    boss.Update();
    CHECK(boss.GetDelayTimer() == expectedWrappedDelay);

    boss.ConfigureSequences({{{0, 7}, {0, -1}, {0x800000, 0}}});
    CHECK(boss.StartSequence(0));
    manager->SetRandomSeed(seed);
    random = manager->NextRandom();
    const int32_t expectedShiftedDelay = static_cast<int32_t>((random % 0x80000000U) >> 8);
    manager->SetRandomSeed(seed);
    boss.Update();
    CHECK(boss.GetDelayTimer() == expectedShiftedDelay);

    const int32_t kills = player->GetKillCount();
    boss.SetHealth(0);
    CHECK(boss.GetState() == game::EnemyDying && player->GetKillCount() == kills + 1);
    for (int index = 0; index < 12; ++index) {
        boss.ForceFinished(true);
        boss.UpdateDeath();
    }
    CHECK(boss.GetState() == game::EnemyDead);
    manager->RemoveUnit(&boss, 0, false);
}

void TestStage12RealContent()
{
#ifndef SOFT3D_SPK_ENGLISH_LAYOUT
    struct Encounter { int map; int day; int type; const char16_t* script; int id; };
    static constexpr Encounter encounters[] = {
        {1051, 5, 8, u".\\day5\\ep1051", 5},
        {1051, 5, 11, u".\\day5\\ep1056", 3},
        {1060, 5, 12, u".\\day5\\ep1060", 1},
        {1051, 5, 15, u".\\day5\\ep2052", 7},
        {2066, 5, 14, u".\\day5\\ep2066", 2},
        {2008, 6, 16, u".\\day6\\ep6004", 50},
    };
    for (const Encounter& encounter : encounters) {
        GameFixture fixture;
        LoadRealMap(fixture, encounter.map, encounter.day);
        auto* manager = fixture.scene->GetUnitManager();
        auto& script = fixture.engine.GetScriptEngine();
        CHECK(script.LoadFromPak(encounter.script,
                                 fixture.engine.GetResourceManager().GetFilePak()) == soft3d::S3D_OK);
        ExecuteEnemySpawnCommands(fixture, encounter.type);
        CHECK(manager->FindEnemy(encounter.id) != nullptr);
        CHECK(manager->FindEnemy(encounter.id)->GetEnemyType() == encounter.type);
        fixture.RunFrames(5);
    }
#endif
}

void TestStage12EngineFrames()
{
    GameFixture fixture;
    LoadRealMap(fixture);
    auto* manager = fixture.scene->GetUnitManager();
    manager->PrepareDayEnemies(5);
    manager->PrepareDayEnemies(6);
    const soft3d::Vec3 origin = fixture.scene->GetPlayer()->GetPosition();
    const int types[] = {8, 11, 12, 14, 15, 16};
    for (int index = 0; index < 6; ++index) {
        const soft3d::Fixed x = types[index] == 12
            ? origin.x - 0x100000
            : origin.x + (index + 1) * 0x40000;
        fixture.Add(1200 + index, types[index], -1, x, origin.z + 0x40000);
        CHECK(manager->FindEnemy(1200 + index) != nullptr);
    }
    CHECK(manager->GetBucketCount(0) == 6);
    fixture.RunFrames(10);
    for (int index = 0; index < 6; ++index) {
        CHECK(manager->FindEnemy(1200 + index) != nullptr);
        fixture.Execute(196, {Argument::Short(1200 + index)});
    }
    fixture.RunFrames(15);
    const auto* video = dynamic_cast<const soft3d::platform::DummyVideoBackend*>(
        fixture.engine.GetVideo().GetBackend());
    CHECK(video != nullptr && !video->GetPresentedPixels().empty());
    CHECK(fixture.scene->IsInitialized());
}

void Run(const char* name, void (*test)())
{
    test();
    std::cout << "PASS " << name << '\n';
}

} // namespace

int main()
{
    try {
        Run("constructor defaults", TestConstructorDefaults);
        Run("common AI and persistence", TestCommonAiAndPersistence);
        Run("blood vibration gate", TestBloodVibrationGate);
        Run("pools and commands", TestPoolsAndCommands);
        Run("real enemy data and StayBox", TestRealEnemyDataAndStayBox);
        Run("pool failure reuse", TestPoolFailureReuse);
        Run("day content record lifetime", TestDayContentRecordLifetime);
        Run("engine frame combat", TestEngineFrameCombat);
        Run("map 1004 hidden route", TestMap1004HiddenRoute);
        Run("map 1004 interrupted route", TestMap1004InterruptedRoute);
        Run("map 1004 native idle-hide edge", TestMap1004IdleHide);
        Run("stage 10 types and resources", TestStage10TypesAndResources);
        Run("Maid3 and Bully attacks", TestMaid3AndBullyAttacks);
        Run("FatMaid projectile", TestFatMaidProjectile);
        Run("FatMaid native throw geometry", TestFatMaidNativeThrowGeometry);
        Run("BullyDay3 encounter", TestBullyDay3Encounter);
        Run("BullyDay5 encounter", TestBullyDay5Encounter);
        Run("stage 10 engine frames", TestStage10EngineFrames);
        Run("stage 11 types and resources", TestStage11TypesAndResources);
        Run("Worm colors and attack", TestWormColorsAndAttack);
        Run("Worm native alert fields", TestWormNativeAlertFields);
        Run("Ghost encounter", TestGhostEncounter);
        Run("Lamper encounter", TestLamperEncounter);
        Run("Lamper native hit center", TestLamperNativeHitCenter);
        Run("Weed encounter", TestWeedEncounter);
        Run("stage 11 real content", TestStage11RealContent);
        Run("stage 11 engine frames", TestStage11EngineFrames);
        Run("stage 12 types and resources", TestStage12TypesAndResources);
        Run("Victor native chase and sounds", TestVictorNativeChaseAndSounds);
        Run("Victor, Sam, and Prisoner", TestVictorSamAndPrisoner);
        Run("DarkKen native region rules", TestDarkKenNativeRegionRules);
        Run("DarkKen attack lifecycle and resources", TestDarkKenAttackLifecycleAndResources);
        Run("Kate and DarkKen", TestKateAndDarkKen);
        Run("Lord encounter", TestLordEncounter);
        Run("Boss lifecycle", TestBossLifecycle);
        Run("stage 12 real content", TestStage12RealContent);
        Run("stage 12 engine frames", TestStage12EngineFrames);
    } catch (const std::exception& error) {
        std::cerr << "FAIL: " << error.what() << '\n';
        return 1;
    }
    return 0;
}
