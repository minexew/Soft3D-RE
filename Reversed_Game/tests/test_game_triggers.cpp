#include "game/GameSI.hpp"
#include "game/GameUiController.hpp"
#include "game/Scene.hpp"
#include "game/Triggers.hpp"
#include "platform/dummy/DummyVideoBackend.hpp"
#include "soft3d/GameUIDlg.hpp"

#include <array>
#include <cstdint>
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
    std::string text;
    static Argument Int(int32_t value) { return {soft3d::ScriptValueType::Int, value, {}}; }
    static Argument Short(int16_t value) { return {soft3d::ScriptValueType::Short, value, {}}; }
    static Argument Fixed(int32_t value) { return {soft3d::ScriptValueType::Fixed, value, {}}; }
    static Argument Bool(bool value) { return {soft3d::ScriptValueType::Bool, value, {}}; }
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
        engine.GetControlMap().SetBinding(5, static_cast<uint32_t>(soft3d::Key::Accept));
        SetInside(true);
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

    void SetInside(bool inside)
    {
        scene->GetPlayer()->SetCollisionBounds(inside
            ? soft3d::ObjectBounds{{-1, -1, -1}, {1, 1, 1}}
            : soft3d::ObjectBounds{{0x100000, 0x100000, 0x100000},
                                   {0x100001, 0x100001, 0x100001}});
    }

    void Click()
    {
        engine.GetInput().ClearKey();
        engine.GetInput().KeyDown(soft3d::Key::Accept);
        engine.GetInput().KeyUp(soft3d::Key::Accept);
    }

    soft3d::GameUIDlg& Ui() { return *scene->GetGameUi(); }

    soft3d::GameEngine engine;
    game::Scene* scene = nullptr;
    std::unique_ptr<game::GameSI> gameInterface;
};

std::vector<Argument> BoundsArguments(int)
{
    return {Argument::Fixed(-0x10000), Argument::Fixed(-0x10000), Argument::Fixed(-0x10000),
            Argument::Fixed(0x10000), Argument::Fixed(0x10000), Argument::Fixed(0x10000)};
}

std::vector<Argument> AddThingArguments(int id, const char* model = "oi_yaoping_a")
{
    return {Argument::Short(static_cast<int16_t>(id)), Argument::Int(3), Argument::Int(-1),
        Argument::String(model), Argument::Fixed(0), Argument::Fixed(0), Argument::Fixed(0),
        Argument::Fixed(0x10000), Argument::Fixed(0), Argument::Fixed(0), Argument::Fixed(0),
        Argument::Fixed(0x10000), Argument::Fixed(0), Argument::Fixed(0), Argument::Fixed(0),
        Argument::Fixed(0x10000), Argument::Bool(true)};
}

std::vector<Argument> AddDoorArguments(int id, int item, int text, int resource, int map, int episode)
{
    std::vector<Argument> result = {Argument::Short(static_cast<int16_t>(id)),
        Argument::Short(static_cast<int16_t>(item)), Argument::Short(static_cast<int16_t>(text)),
        Argument::Short(static_cast<int16_t>(resource)), Argument::Short(static_cast<int16_t>(map)),
        Argument::Short(static_cast<int16_t>(episode)), Argument::Fixed(1), Argument::Fixed(2),
        Argument::Fixed(3), Argument::Fixed(0), Argument::Fixed(0), Argument::Fixed(0x10000)};
    const auto bounds = BoundsArguments(12);
    result.insert(result.end(), bounds.begin(), bounds.end());
    return result;
}

void CheckSecondSave(const soft3d::GameUnit& original, soft3d::GameUnit& restored)
{
    soft3d::OutputDataStream first;
    original.SaveState(first);
    soft3d::InputDataStream input;
    input.SetData(first.GetData(), first.GetSize());
    int32_t type = 0;
    input.ReadInt32(type);
    restored.LoadState(input);
    soft3d::OutputDataStream second;
    restored.SaveState(second);
    CHECK(second.GetSize() == first.GetSize());
    CHECK(std::memcmp(second.GetData(), first.GetData(), first.GetSize()) == 0);
}

void TestEventTrigger()
{
    GameFixture fixture;
    auto arguments = std::vector<Argument>{Argument::Short(1), Argument::Int(2), Argument::Short(77)};
    const auto bounds = BoundsArguments(3);
    arguments.insert(arguments.end(), bounds.begin(), bounds.end());
    fixture.Execute(149, arguments);
    auto* trigger = dynamic_cast<game::EventTrigger*>(fixture.scene->GetUnitManager()->FindUnit(4, 1));
    CHECK(trigger != nullptr && trigger->GetUnitType() == 0x1b);
    CHECK(trigger->GetRemainingCount() == 2 && trigger->GetTextId() == 77);
    CHECK(!trigger->IsInside());
    fixture.Execute(151, {Argument::Short(1), Argument::Short(78)});
    fixture.Execute(150, {Argument::Short(1), Argument::Int(1)});
    fixture.scene->GetUnitManager()->Update();
    CHECK(trigger->GetRemainingCount() == 0 && trigger->IsInside());
    CHECK(fixture.Execute(152, {Argument::Short(1)}, true) == 1);
    CHECK(fixture.Ui().GetDialogKind() == 0 && fixture.Ui().GetDialogTextId() == 78);
    CHECK(fixture.scene->GetUnitManager()->IsPaused());
    fixture.Ui().CloseDialog(); fixture.Ui().SetDialogResult(0);
    fixture.SetInside(false);
    fixture.scene->GetUnitManager()->Update();
    CHECK(trigger->IsInside());
    CHECK(fixture.Execute(152, {Argument::Short(1)}, true) == 1);
    fixture.SetInside(true);
    fixture.scene->GetUnitManager()->Update();
    CHECK(fixture.Ui().GetDialogTextId() == 78 && !fixture.scene->GetUnitManager()->IsPaused());

    fixture.SetInside(false);
    fixture.Execute(150, {Argument::Short(1), Argument::Int(-1)});
    fixture.scene->GetUnitManager()->Update();
    CHECK(!trigger->IsInside() && !fixture.scene->GetUnitManager()->IsPaused());
    fixture.SetInside(true);
    fixture.scene->GetUnitManager()->Update();
    CHECK(trigger->GetRemainingCount() == -1 && fixture.scene->GetUnitManager()->IsPaused());
    fixture.Ui().CloseDialog(); fixture.Ui().SetDialogResult(0);
    fixture.SetInside(false);
    fixture.scene->GetUnitManager()->Update();
    fixture.SetInside(true);
    fixture.scene->GetUnitManager()->Update();
    CHECK(trigger->GetRemainingCount() == -1 && fixture.scene->GetUnitManager()->IsPaused());
    fixture.Ui().CloseDialog(); fixture.Ui().SetDialogResult(0);

    trigger->SetRemainingCount(-3);
    trigger->SetTextId(1234);
    game::EventTrigger restored;
    CheckSecondSave(*trigger, restored);
    CHECK(restored.GetRemainingCount() == -3 && restored.GetTextId() == 1234);
    CHECK(restored.IsInside());
}

void TestPickTrigger()
{
    GameFixture fixture;
    auto* manager = fixture.scene->GetUnitManager();
    fixture.Execute(221, AddThingArguments(10));
    fixture.Execute(223, {Argument::Short(10), Argument::Short(2)});
    auto arguments = std::vector<Argument>{Argument::Short(20), Argument::Short(10), Argument::Short(7)};
    const auto bounds = BoundsArguments(3);
    arguments.insert(arguments.end(), bounds.begin(), bounds.end());
    fixture.Execute(153, arguments);
    auto* trigger = dynamic_cast<game::PickTrigger*>(manager->FindUnit(4, 20));
    auto* pickable = dynamic_cast<game::Pickable*>(manager->FindUnit(2, 10));
    CHECK(trigger != nullptr && pickable != nullptr && trigger->GetUnitType() == 0x25);
    CHECK(trigger->GetDialogTitleId() == 7 && trigger->IsAvailable());

    manager->Update();
    CHECK(trigger->IsPromptActive() && fixture.Ui().GetInteractionPrompt() == 0);
    CHECK(fixture.scene->GetPlayer()->AreAttacksDisabled());
    fixture.Click();
    manager->Update();
    CHECK(trigger->IsDialogActive() && manager->IsPaused());
    CHECK(fixture.scene->GetPlayer()->IsNavigationEnabled());
    CHECK(!fixture.engine.GetControlMap().ActionClick(fixture.engine.GetInput(), 5, false));
    CHECK(fixture.Ui().GetDialogKind() == 1 && fixture.Ui().GetDialogTextId() == 7);
    CHECK(fixture.Ui().GetDialogOptionCount() == 2);
    CHECK(fixture.Ui().GetDialogOption(0) == 3 && fixture.Ui().GetDialogOption(1) == 4);
    CHECK(fixture.Ui().GetDialogOption(4) == -1);
    fixture.Ui().CloseDialog(); fixture.Ui().SetDialogResult(1);
    manager->Update();
    CHECK(!trigger->IsDialogActive() && manager->FindUnit(2, 10) == pickable);

    soft3d::OutputDataStream saved;
    trigger->SaveState(saved);
    game::PickTrigger restored;
    soft3d::InputDataStream input;
    input.SetData(saved.GetData(), saved.GetSize());
    int32_t type = 0;
    int32_t linkedId = 0;
    input.ReadInt32(type);
    restored.LoadState(input);
    input.ReadInt32(linkedId);
    CHECK(type == 0x25 && linkedId == 10 && restored.GetDialogTitleId() == 7);
    restored.Configure(pickable, manager, fixture.scene->GetPlayer(), fixture.scene->GetControlMap(),
                       fixture.scene->GetUiController());
    soft3d::OutputDataStream second;
    restored.SaveState(second);
    CHECK(second.GetSize() == saved.GetSize());
    CHECK(std::memcmp(second.GetData(), saved.GetData(), saved.GetSize()) == 0);

    fixture.Click();
    manager->Update();
    CHECK(trigger->IsDialogActive());
    fixture.Ui().CloseDialog(); fixture.Ui().SetDialogResult(0);
    manager->Update();
    CHECK(manager->FindUnit(2, 10) == nullptr && trigger->GetPickable() == nullptr);
    CHECK(fixture.scene->GetPlayer()->HasItem(2));
    CHECK(trigger->IsPromptActive() && !trigger->IsDialogActive());
    CHECK(fixture.scene->GetPlayer()->AreAttacksDisabled());
    manager->Update();
    CHECK(!trigger->IsPromptActive() && !fixture.scene->GetPlayer()->AreAttacksDisabled());

    fixture.Execute(221, AddThingArguments(11));
    fixture.Execute(223, {Argument::Short(11), Argument::Short(3)});
    arguments[0] = Argument::Short(21);
    arguments[1] = Argument::Short(11);
    fixture.Execute(153, arguments);
    auto* fullTrigger = dynamic_cast<game::PickTrigger*>(manager->FindUnit(4, 21));
    for (int item = 10; item < 19; ++item) fixture.scene->GetPlayer()->AddItem(item, false);
    fixture.Click();
    manager->Update();
    CHECK(fullTrigger != nullptr && !fullTrigger->IsDialogActive());
    CHECK(fixture.Ui().GetDialogKind() == 3 && fixture.Ui().GetDialogTextId() == 5);
    CHECK(manager->FindUnit(2, 11) != nullptr && !fixture.scene->GetPlayer()->HasItem(3));
    fixture.Ui().CloseDialog(); fixture.Ui().SetDialogResult(0);
    fixture.Execute(154, {Argument::Short(21), Argument::Bool(false)});
    CHECK(!fullTrigger->IsEnabled() && fixture.Ui().GetInteractionPrompt() == -1);
    manager->Update();
    CHECK(!fullTrigger->IsPromptActive() && !fixture.scene->GetPlayer()->AreAttacksDisabled());
}

void TestDoorTrigger()
{
    GameFixture fixture;
    auto* manager = fixture.scene->GetUnitManager();
    fixture.Execute(155, AddDoorArguments(30, 12, 99, 4, 2010, 2020));
    auto* door = dynamic_cast<game::DoorTrigger*>(manager->FindUnit(4, 30));
    CHECK(door != nullptr && door->GetUnitType() == 0x22 && door->IsEnabled());
    fixture.Execute(156, {Argument::Short(30), Argument::Short(13)});
    fixture.Execute(157, {Argument::Short(30), Argument::Short(100)});
    fixture.Click();
    manager->Update();
    CHECK(door->IsDialogActive() && fixture.Ui().GetDialogTextId() == 100);
    CHECK(!fixture.scene->IsNextLevelPending() && !door->IsUnlocking());
    fixture.Ui().CloseDialog(); fixture.Ui().SetDialogResult(0);
    manager->Update();
    CHECK(!door->IsDialogActive());

    fixture.scene->GetPlayer()->AddItem(13, false);
    fixture.Click();
    manager->Update();
    CHECK(door->IsUnlocking() && door->GetUnlockTimer() == 0);
    CHECK(!fixture.scene->GetPlayer()->HasItem(13));
    for (int frame = 0; frame < 7; ++frame) manager->Update();
    CHECK(door->GetUnlockTimer() == 7 && !fixture.scene->IsNextLevelPending());
    manager->Update();
    CHECK(door->GetUnlockTimer() == 8 && fixture.scene->IsNextLevelPending());
    CHECK(fixture.scene->GetNextMapId() == 2010 && fixture.scene->GetNextEpisodeId() == 2020);
    CHECK(fixture.scene->GetDoorResourceIndex() == 4);
    CHECK(fixture.scene->GetSpawnPosition().x == 1 && fixture.scene->GetSpawnDirection().z == 0x10000);

    fixture.Execute(155, AddDoorArguments(10001, -1, 101, 5, 2011, 2021));
    auto* tracked = dynamic_cast<game::DoorTrigger*>(manager->FindUnit(4, 10001));
    fixture.Click();
    manager->Update();
    CHECK(tracked != nullptr && manager->GetDoorState(10001) == 3);
    fixture.Ui().CloseDialog(); fixture.Ui().SetDialogResult(0);
    manager->Update();
    fixture.Execute(156, {Argument::Short(10001), Argument::Short(14)});
    fixture.Click();
    manager->Update();
    CHECK(manager->GetDoorState(10001) == 2);
    fixture.Ui().CloseDialog(); fixture.Ui().SetDialogResult(0);
    manager->Update();
    fixture.scene->GetPlayer()->AddItem(14, false);
    fixture.Click();
    manager->Update();
    CHECK(manager->GetDoorState(10001) == 1 && tracked->IsUnlocking());
    fixture.Execute(158, {Argument::Short(10001), Argument::Bool(false)});
    CHECK(!tracked->IsEnabled() && !tracked->IsUnlocking() && tracked->GetUnlockTimer() == 0);
    fixture.Execute(158, {Argument::Short(999), Argument::Bool(false)});

    fixture.Execute(155, AddDoorArguments(10000, 0, 102, 6, 2012, 2022));
    fixture.Click();
    manager->Update();
    CHECK(fixture.scene->GetAuthorizationActive() == 0);
    fixture.Execute(155, AddDoorArguments(10056, 0, 102, 6, 2012, 2022));
    fixture.Click();
    manager->Update();
    CHECK(fixture.scene->GetAuthorizationStage() == 1 && fixture.scene->GetAuthorizationActive() == 1);
    CHECK(manager->GetDoorState(10056) == 1 && fixture.scene->GetNextMapId() == 2012);

    game::DoorTrigger restored;
    CheckSecondSave(*tracked, restored);
    CHECK(!restored.IsEnabled());
    CHECK(restored.GetRequiredItem() == 14 && restored.GetLockedText() == 101);
    CHECK(restored.GetNextMap() == 2011 && restored.GetNextEpisode() == 2021);
    CHECK(restored.GetSpawnPosition().y == 2 && restored.GetSpawnDirection().z == 0x10000);
}

class AttackingEnemy final : public soft3d::GameUnit, public game::CombatTarget {
public:
    bool IsAttackable() const override { return true; }
    bool IsRemoved() const override { return false; }
    bool IsAttacking() const override { return true; }
    int32_t GetAttackPower() const override { return 1; }
    soft3d::Fixed GetPlayerDistance() const override { return 0; }
};

void TestActTrigger()
{
    GameFixture fixture;
    auto* manager = fixture.scene->GetUnitManager();
    auto arguments = std::vector<Argument>{Argument::Short(40)};
    const auto bounds = BoundsArguments(1);
    arguments.insert(arguments.end(), bounds.begin(), bounds.end());
    fixture.Execute(159, arguments);
    auto* trigger = dynamic_cast<game::ActTrigger*>(manager->FindUnit(4, 40));
    CHECK(trigger != nullptr && trigger->GetUnitType() == 0x21);
    CHECK(fixture.Execute(162, {Argument::Short(40)}, true) == 0);
    fixture.Execute(163, {Argument::Short(40)});
    CHECK(fixture.Execute(162, {Argument::Short(40)}, true) == -1);
    CHECK(fixture.Execute(162, {Argument::Short(999)}, true) == 0);
    fixture.Execute(163, {Argument::Short(999)});
    fixture.Execute(164, {Argument::Short(999), Argument::Fixed(0), Argument::Fixed(0),
        Argument::Fixed(0), Argument::Fixed(0), Argument::Fixed(0), Argument::Fixed(0)});

    fixture.Execute(161, {Argument::Short(40), Argument::Int(5), Argument::Short(200)});
    fixture.Execute(161, {Argument::Short(40), Argument::Int(1), Argument::Short(3)});
    fixture.Execute(161, {Argument::Short(40), Argument::Int(2), Argument::Short(4)});
    fixture.Execute(161, {Argument::Short(40), Argument::Int(0), Argument::Short(15)});
    fixture.Execute(161, {Argument::Short(40), Argument::Int(6), Argument::Short(205)});
    fixture.Execute(160, {Argument::Short(40), Argument::Int(2)});
    fixture.Execute(164, {Argument::Short(40), Argument::Fixed(0), Argument::Fixed(0),
        Argument::Fixed(0), Argument::Fixed(0), Argument::Fixed(0), Argument::Fixed(0x10000)});
    manager->Update();
    CHECK(trigger->IsPromptActive() && fixture.Ui().GetInteractionPrompt() == 3);
    fixture.Click();
    manager->Update();
    CHECK(trigger->IsDialogActive() && fixture.Ui().GetDialogTextId() == 15);
    CHECK(fixture.Ui().GetDialogOptionCount() == 2 && fixture.Ui().GetDialogOption(0) == 3);
    CHECK(fixture.Ui().GetDialogOption(1) == 4);
    CHECK(fixture.scene->GetCameraController()->IsFrozen());
    CHECK(fixture.scene->GetPlayer()->IsVisible() &&
          !fixture.scene->GetPlayer()->IsPresentationVisible());
    fixture.Ui().CloseDialog(); fixture.Ui().SetDialogResult(1);
    manager->Update();
    CHECK(!trigger->IsDialogActive() && fixture.Execute(162, {Argument::Short(40)}, true) == 2);
    CHECK(!fixture.scene->GetCameraController()->IsFrozen());
    CHECK(fixture.scene->GetCameraController()->IsInstant() && fixture.scene->GetPlayer()->IsVisible());
    CHECK(fixture.scene->GetPlayer()->IsPresentationVisible());
    fixture.Execute(163, {Argument::Short(40)});
    CHECK(fixture.Execute(162, {Argument::Short(40)}, true) == -1);

    fixture.Execute(165, {Argument::Short(40), Argument::Bool(false)});
    CHECK(!trigger->IsEnabled() && trigger->GetCameraPosition().x == trigger->GetCameraTarget().x);
    manager->Update();
    CHECK(!trigger->IsPromptActive() && !fixture.scene->GetPlayer()->AreAttacksDisabled());
    fixture.engine.GetInput().ClearKey();

    manager->RemoveUnitById(40, 4, true);
    arguments[0] = Argument::Short(41);
    fixture.Execute(159, arguments);
    auto* simple = dynamic_cast<game::ActTrigger*>(manager->FindUnit(4, 41));
    fixture.Execute(161, {Argument::Short(41), Argument::Int(5), Argument::Short(300)});
    AttackingEnemy enemy;
    manager->AddUnit(&enemy, 0);
    manager->Update();
    CHECK(!simple->IsPromptActive() && fixture.Ui().GetInteractionPrompt() == -1);
    fixture.Execute(160, {Argument::Short(41), Argument::Int(1)});
    manager->Update();
    CHECK(simple->IsPromptActive());
    manager->RemoveUnit(&enemy, 0, false);
    fixture.Execute(160, {Argument::Short(41), Argument::Int(0)});
    manager->Update();
    CHECK(simple->IsPromptActive());
    CHECK(simple->GetOptionCount() == 0 && simple->IsEnabled());
    fixture.Click();
    manager->Update();
    CHECK(simple->IsDialogActive() && fixture.Ui().GetDialogKind() == 3);
    CHECK(fixture.Ui().GetDialogTextId() == 300);
    fixture.Ui().CloseDialog(); fixture.Ui().SetDialogResult(0);
    manager->Update();
    CHECK(simple->GetSelection() == 1);

    for (int index = 2; index <= 6; ++index) {
        fixture.Execute(161, {Argument::Short(41), Argument::Int(index),
                              Argument::Short(static_cast<int16_t>(400 + index))});
    }
    fixture.Execute(161, {Argument::Short(41), Argument::Int(1), Argument::Short(401)});
    CHECK(simple->IsPromptActive());
    game::ActTrigger restored;
    CheckSecondSave(*simple, restored);
    CHECK(restored.GetTitleId() == 405);
    CHECK(restored.GetOptionId(0) == 401 && restored.GetOptionId(1) == 402);
    CHECK(restored.GetOptionId(2) == 403 && restored.GetOptionId(3) == 404);
    CHECK(restored.GetOptionId(4) == -1 && !restored.IsPromptActive());
}

void TestHideTrigger()
{
    GameFixture fixture;
    auto* manager = fixture.scene->GetUnitManager();
    std::vector<Argument> arguments = {Argument::Short(50), Argument::Short(3),
        Argument::Fixed(0x20000), Argument::Fixed(0x30000), Argument::Fixed(0x40000),
        Argument::Fixed(0), Argument::Fixed(0), Argument::Fixed(0x10000)};
    const auto bounds = BoundsArguments(8);
    arguments.insert(arguments.end(), bounds.begin(), bounds.end());
    fixture.Execute(166, arguments);
    auto* trigger = dynamic_cast<game::HideTrigger*>(manager->FindUnit(4, 50));
    CHECK(trigger != nullptr && trigger->GetUnitType() == 0x23 && trigger->GetMaskIndex() == 2);
    CHECK(trigger->GetHidePosition().y == 0x30000 && trigger->GetCameraDirection().z == 0x10000);
    CHECK(trigger->GetHorizontalLimit() == 0x9999 && trigger->GetVerticalLimit() == 0xcccc);
    fixture.Execute(167, {Argument::Short(50), Argument::Fixed(0x1111), Argument::Fixed(0x2222)});
    CHECK(trigger->GetHorizontalLimit() == 0x1111 && trigger->GetVerticalLimit() == 0x2222);
    manager->Update();
    CHECK(trigger->IsPromptActive() && fixture.Ui().GetInteractionPrompt() == 4);
    CHECK(fixture.scene->GetPlayer()->AreAttacksDisabled());
    fixture.Click();
    manager->Update();
    CHECK(trigger->IsDialogActive() && fixture.Ui().GetDialogTextId() == 0x18);
    CHECK(fixture.Ui().GetDialogOption(0) == 3 && fixture.Ui().GetDialogOption(1) == 4);
    fixture.Ui().CloseDialog(); fixture.Ui().SetDialogResult(1);
    manager->Update();
    CHECK(!trigger->IsDialogActive() && !fixture.scene->GetPlayer()->IsHiddenOrFPS());
    fixture.Click();
    manager->Update();
    fixture.Ui().CloseDialog(); fixture.Ui().SetDialogResult(0);
    manager->Update();
    CHECK(fixture.scene->GetPlayer()->IsHiddenOrFPS());
    CHECK(fixture.scene->GetPlayer()->GetCurrentStateId() == game::PlayerHide);
    CHECK(fixture.scene->GetPlayer()->GetPosition().x == 0x20000);
    CHECK(fixture.scene->GetHideMask() == 2 && fixture.scene->IsHideMaskActive());
    CHECK(!trigger->IsDialogActive() && trigger->IsPromptActive());
    CHECK(fixture.Ui().GetInteractionPrompt() == -1);
    manager->Update();
    CHECK(!trigger->IsPromptActive());
    auto* camera = fixture.scene->GetCameraController();
    CHECK(camera->GetMode() == game::CameraController::FirstPerson);
    const soft3d::Vec3 originalView = camera->GetTarget();
    fixture.engine.GetInput().ClearKey();
    fixture.engine.GetInput().KeyDown(soft3d::Key::Right);
    camera->Update();
    CHECK(camera->GetTarget().x != originalView.x || camera->GetTarget().z != originalView.z);
    fixture.engine.GetInput().ClearKey();
    fixture.engine.GetInput().KeyDown(soft3d::Key::SoftRight);
    fixture.engine.GetInput().KeyUp(soft3d::Key::SoftRight);
    fixture.scene->GetPlayer()->Update();
    CHECK(!fixture.scene->GetPlayer()->IsHiddenOrFPS() && !fixture.scene->IsHideMaskActive());
    CHECK(fixture.scene->GetPlayer()->GetCurrentStateId() == game::PlayerStand);

    game::HideTrigger restored;
    CheckSecondSave(*trigger, restored);
    CHECK(restored.GetMaskIndex() == 2 && restored.GetHidePosition().z == 0x40000);
    CHECK(restored.GetHorizontalLimit() == 0x9999 && restored.GetVerticalLimit() == 0xcccc);
    CHECK(!restored.IsPromptActive() && !restored.IsDialogActive());
    manager->Update();
    CHECK(fixture.scene->GetPlayer()->GetCurrentStateId() == game::PlayerStand);
    CHECK(!fixture.scene->GetPlayer()->IsHiddenOrFPS());
    fixture.Execute(168, {Argument::Short(50), Argument::Bool(false)});
    CHECK(!trigger->IsEnabled());

    arguments[0] = Argument::Short(51);
    arguments[1] = Argument::Short(0);
    fixture.Execute(166, arguments);
    auto* immediate = dynamic_cast<game::HideTrigger*>(manager->FindUnit(4, 51));
    fixture.Click();
    manager->Update();
    CHECK(immediate != nullptr && fixture.scene->GetPlayer()->IsHiddenOrFPS());
    CHECK(!immediate->IsDialogActive());
}

void TestItemTrigger()
{
    GameFixture fixture;
    auto* manager = fixture.scene->GetUnitManager();
    auto arguments = std::vector<Argument>{Argument::Short(60), Argument::Short(5)};
    const auto bounds = BoundsArguments(2);
    arguments.insert(arguments.end(), bounds.begin(), bounds.end());
    fixture.Execute(169, arguments);
    auto* trigger = dynamic_cast<game::ItemTrigger*>(manager->FindUnit(4, 60));
    CHECK(trigger != nullptr && trigger->GetUnitType() == 0x27 && trigger->AcceptsItem(5));
    for (int item = 6; item <= 13; ++item) {
        fixture.Execute(170, {Argument::Short(60), Argument::Short(static_cast<int16_t>(item))});
    }
    CHECK(trigger->GetItemIds()[7] == 12 && !trigger->AcceptsItem(13));
    manager->Update();
    CHECK(fixture.scene->GetPlayer()->GetItemTriggerCount() == 1);
    fixture.scene->GetPlayer()->AddItem(5, false);
    CHECK(fixture.scene->GetPlayer()->UseItem(0) == 2);
    CHECK(fixture.scene->GetPlayer()->GetUsedItem() == 5);
    CHECK(fixture.scene->GetPlayer()->HasItem(5));
    fixture.scene->GetPlayer()->Update();
    CHECK(fixture.scene->GetPlayer()->GetItemTriggerCount() == 0);
    fixture.scene->GetPlayer()->ClearUsedItem();
    CHECK(fixture.scene->GetPlayer()->UseItem(0) == 0);
    manager->SetPaused(true);
    manager->Update();
    CHECK(fixture.scene->GetPlayer()->GetItemTriggerCount() == 1);
    CHECK(fixture.scene->GetPlayer()->UseItem(0) == 2);
    fixture.scene->GetPlayer()->Update();
    fixture.scene->GetPlayer()->ClearUsedItem();
    fixture.Execute(171, {Argument::Short(60), Argument::Bool(false)});
    manager->Update();
    CHECK(!trigger->IsEnabled() && fixture.scene->GetPlayer()->GetItemTriggerCount() == 0);
    CHECK(fixture.scene->GetPlayer()->UseItem(0) == 0);

    fixture.Execute(171, {Argument::Short(60), Argument::Bool(true)});
    game::ItemTrigger restored;
    CheckSecondSave(*trigger, restored);
    CHECK(restored.IsEnabled() && restored.GetItemIds()[0] == 5 && restored.GetItemIds()[7] == 12);
    fixture.Execute(179, {Argument::Short(60)});
    CHECK(manager->FindUnit(4, 60) == nullptr);
}

void TestItemTriggerActAlias()
{
    GameFixture fixture;
    auto* manager = fixture.scene->GetUnitManager();
    const auto bounds = BoundsArguments(2);
    auto itemArguments = std::vector<Argument>{Argument::Short(1), Argument::Short(51)};
    itemArguments.insert(itemArguments.end(), bounds.begin(), bounds.end());
    fixture.Execute(169, itemArguments);
    auto actArguments = std::vector<Argument>{Argument::Short(3)};
    actArguments.insert(actArguments.end(), bounds.begin(), bounds.end());
    fixture.Execute(159, actArguments);
    auto* item = dynamic_cast<game::ItemTrigger*>(manager->FindUnit(4, 1));
    auto* act = dynamic_cast<game::ActTrigger*>(manager->FindUnit(4, 3));
    CHECK(item != nullptr && act != nullptr);
    fixture.Execute(164, {Argument::Short(3), Argument::Fixed(1), Argument::Fixed(2),
        Argument::Fixed(3), Argument::Fixed(4), Argument::Fixed(5), Argument::Fixed(6)});
    manager->Update();
    CHECK(item->IsEnabled() && act->IsEnabled() && act->IsPromptActive());
    CHECK(fixture.Ui().GetInteractionPrompt() == 3);
    const soft3d::Vec3 cameraPosition = act->GetCameraPosition();
    const soft3d::Vec3 cameraTarget = act->GetCameraTarget();
    const auto cameraUnchanged = [&] {
        return act->GetCameraPosition().x == cameraPosition.x &&
            act->GetCameraPosition().y == cameraPosition.y &&
            act->GetCameraPosition().z == cameraPosition.z &&
            act->GetCameraTarget().x == cameraTarget.x &&
            act->GetCameraTarget().y == cameraTarget.y &&
            act->GetCameraTarget().z == cameraTarget.z;
    };

    fixture.Execute(171, {Argument::Short(3), Argument::Bool(false)});
    CHECK(!act->IsEnabled() && item->IsEnabled());
    CHECK(act->IsPromptActive() && fixture.Ui().GetInteractionPrompt() == 3);
    CHECK(cameraUnchanged());
    manager->Update();
    CHECK(!act->IsPromptActive() && fixture.Ui().GetInteractionPrompt() == -1);
    CHECK(cameraUnchanged());

    fixture.Execute(171, {Argument::Short(3), Argument::Bool(true)});
    CHECK(act->IsEnabled() && item->IsEnabled() && cameraUnchanged());
    fixture.Execute(171, {Argument::Short(1), Argument::Bool(false)});
    CHECK(!item->IsEnabled() && act->IsEnabled());
}

void TestItemTriggerDuplicateIds()
{
    const auto bounds = BoundsArguments(2);
    auto itemArguments = std::vector<Argument>{Argument::Short(2), Argument::Short(72)};
    itemArguments.insert(itemArguments.end(), bounds.begin(), bounds.end());
    auto actArguments = std::vector<Argument>{Argument::Short(2)};
    actArguments.insert(actArguments.end(), bounds.begin(), bounds.end());
    {
        GameFixture fixture;
        auto* manager = fixture.scene->GetUnitManager();
        fixture.Execute(169, itemArguments);
        auto* item = dynamic_cast<game::ItemTrigger*>(manager->FindUnit(4, 2));
        fixture.Execute(159, actArguments);
        auto* act = dynamic_cast<game::ActTrigger*>(manager->FindUnit(4, 2));
        CHECK(item != nullptr && act != nullptr && manager->FindUnit(4, 2) == act);
        fixture.Execute(171, {Argument::Short(2), Argument::Bool(false)});
        CHECK(item->IsEnabled() && !act->IsEnabled());
    }
    {
        GameFixture fixture;
        auto* manager = fixture.scene->GetUnitManager();
        fixture.Execute(159, actArguments);
        auto* act = dynamic_cast<game::ActTrigger*>(manager->FindUnit(4, 2));
        fixture.Execute(169, itemArguments);
        auto* item = dynamic_cast<game::ItemTrigger*>(manager->FindUnit(4, 2));
        CHECK(item != nullptr && act != nullptr && manager->FindUnit(4, 2) == item);
        fixture.Execute(171, {Argument::Short(2), Argument::Bool(false)});
        CHECK(!item->IsEnabled() && act->IsEnabled());
    }
}

void TestItemTriggerEnabledAliases()
{
    const auto bounds = BoundsArguments(2);
    {
        GameFixture fixture;
        auto* manager = fixture.scene->GetUnitManager();
        fixture.Execute(221, AddThingArguments(10));
        fixture.Execute(223, {Argument::Short(10), Argument::Short(2)});
        auto arguments = std::vector<Argument>{Argument::Short(20), Argument::Short(10),
            Argument::Short(7)};
        arguments.insert(arguments.end(), bounds.begin(), bounds.end());
        fixture.Execute(153, arguments);
        auto* trigger = dynamic_cast<game::PickTrigger*>(manager->FindUnit(4, 20));
        CHECK(trigger != nullptr && trigger->IsAvailable());
        manager->Update();
        const auto* linked = trigger->GetPickable();
        CHECK(trigger->IsPromptActive() && fixture.Ui().GetInteractionPrompt() == 0);
        fixture.Execute(171, {Argument::Short(20), Argument::Bool(false)});
        CHECK(!trigger->IsEnabled() && trigger->IsPromptActive());
        CHECK(fixture.Ui().GetInteractionPrompt() == 0 &&
              trigger->GetPickable() == linked && trigger->GetDialogTitleId() == 7);
        fixture.Execute(171, {Argument::Short(20), Argument::Bool(true)});
        CHECK(trigger->IsEnabled() && trigger->IsAvailable() && trigger->IsPromptActive());
        CHECK(fixture.Ui().GetInteractionPrompt() == 0 &&
              trigger->GetPickable() == linked && trigger->GetDialogTitleId() == 7);
    }
    {
        GameFixture fixture;
        auto* manager = fixture.scene->GetUnitManager();
        auto arguments = std::vector<Argument>{Argument::Short(21), Argument::Short(3),
            Argument::Fixed(0x20000), Argument::Fixed(0x30000), Argument::Fixed(0x40000),
            Argument::Fixed(0), Argument::Fixed(0), Argument::Fixed(0x10000)};
        arguments.insert(arguments.end(), bounds.begin(), bounds.end());
        fixture.Execute(166, arguments);
        auto* trigger = dynamic_cast<game::HideTrigger*>(manager->FindUnit(4, 21));
        CHECK(trigger != nullptr);
        manager->Update();
        CHECK(trigger->IsPromptActive() && fixture.Ui().GetInteractionPrompt() == 4);
        fixture.Execute(171, {Argument::Short(21), Argument::Bool(false)});
        CHECK(!trigger->IsEnabled() && trigger->IsPromptActive());
        CHECK(fixture.Ui().GetInteractionPrompt() == 4 && trigger->GetMaskIndex() == 2 &&
              trigger->GetHidePosition().y == 0x30000 &&
              trigger->GetCameraDirection().z == 0x10000);
        fixture.Execute(171, {Argument::Short(21), Argument::Bool(true)});
        CHECK(trigger->IsEnabled() && trigger->IsPromptActive());
        CHECK(fixture.Ui().GetInteractionPrompt() == 4 && trigger->GetMaskIndex() == 2 &&
              trigger->GetHidePosition().y == 0x30000 &&
              trigger->GetCameraDirection().z == 0x10000);
    }
    {
        GameFixture fixture;
        auto* manager = fixture.scene->GetUnitManager();
        auto arguments = std::vector<Argument>{Argument::Short(22)};
        arguments.insert(arguments.end(), bounds.begin(), bounds.end());
        arguments.push_back(Argument::Bool(false));
        fixture.Execute(172, arguments);
        fixture.Execute(175, {Argument::Short(22), Argument::Short(301),
            Argument::Short(0), Argument::Short(-1)});
        auto* trigger = dynamic_cast<game::TalkTrigger*>(manager->FindUnit(4, 22));
        CHECK(trigger != nullptr);
        manager->Update();
        CHECK(trigger->IsPromptActive() && fixture.Ui().GetInteractionPrompt() == 5);
        fixture.scene->GetPlayer()->SetNavigationEnabled(false);
        fixture.Click();
        manager->Update();
        CHECK(trigger->IsEnabled() && trigger->IsPromptActive() && trigger->GetTimer() == 5 &&
              trigger->GetLineIndex() == 0);
        fixture.Execute(171, {Argument::Short(22), Argument::Bool(false)});
        CHECK(!trigger->IsEnabled() && trigger->IsPromptActive() && trigger->GetTimer() == 5 &&
              trigger->GetLineIndex() == 0 && fixture.Ui().GetInteractionPrompt() == 5);
        fixture.Execute(171, {Argument::Short(22), Argument::Bool(true)});
        CHECK(trigger->IsEnabled() && trigger->IsPromptActive() && trigger->GetTimer() == 5 &&
              trigger->GetLineIndex() == 0 && fixture.Ui().GetInteractionPrompt() == 5);
    }
}

void ExpectItemTriggerError(GameFixture& fixture, int16_t id)
{
    try {
        fixture.Execute(171, {Argument::Short(id), Argument::Bool(false)});
    } catch (const game::GameSIError& error) {
        CHECK(error.GetCommandId() == 171 && error.GetArmAddress() == 0x00069ca0);
        return;
    }
    CHECK(false);
}

void TestItemTriggerAliasErrors()
{
    GameFixture fixture;
    auto* manager = fixture.scene->GetUnitManager();
    const auto bounds = BoundsArguments(2);
    auto eventArguments = std::vector<Argument>{Argument::Short(80), Argument::Int(2),
        Argument::Short(77)};
    eventArguments.insert(eventArguments.end(), bounds.begin(), bounds.end());
    fixture.Execute(149, eventArguments);
    auto* event = dynamic_cast<game::EventTrigger*>(manager->FindUnit(4, 80));
    CHECK(event != nullptr);
    ExpectItemTriggerError(fixture, 80);
    CHECK(event->GetRemainingCount() == 2 && event->GetTextId() == 77);

    fixture.Execute(155, AddDoorArguments(81, 12, 99, 4, 2010, 2020));
    auto* door = dynamic_cast<game::DoorTrigger*>(manager->FindUnit(4, 81));
    CHECK(door != nullptr);
    ExpectItemTriggerError(fixture, 81);
    CHECK(door->IsEnabled() && !door->IsUnlocking() && door->GetUnlockTimer() == 0 &&
          door->GetNextMap() == 2010 && !door->IsPromptActive());
    ExpectItemTriggerError(fixture, 999);
}

void CheckVec3(const soft3d::Vec3& actual, const soft3d::Vec3& expected)
{
    CHECK(actual.x == expected.x && actual.y == expected.y && actual.z == expected.z);
}

void CheckUnitTransform(soft3d::VisUnit* actor, const soft3d::Vec3& position,
                        const soft3d::Vec3& axisX, const soft3d::Vec3& axisY,
                        const soft3d::Vec3& axisZ, soft3d::Fixed lengthX = soft3d::fixedOne,
                        soft3d::Fixed lengthY = soft3d::fixedOne,
                        soft3d::Fixed lengthZ = soft3d::fixedOne)
{
    CHECK(actor != nullptr);
    CheckVec3(actor->GetPosition(), position);
    soft3d::Object* object = actor->GetObject(0);
    CHECK(object != nullptr);
    CheckVec3(object->GetAxisX(), axisX);
    CheckVec3(object->GetAxisY(), axisY);
    CheckVec3(object->GetAxisZ(), axisZ);
    CHECK(object->GetAxisLengthX() == lengthX && object->GetAxisLengthY() == lengthY &&
          object->GetAxisLengthZ() == lengthZ);
    const auto& matrix = object->GetModelMatrix().values;
    for (int index = 0; index < 3; ++index) {
        CHECK(matrix[index] == (&axisX.x)[index]);
        CHECK(matrix[4 + index] == (&axisY.x)[index]);
        CHECK(matrix[8 + index] == (&axisZ.x)[index]);
        CHECK(matrix[12 + index] == (&position.x)[index]);
    }
    CHECK(matrix[3] == 0 && matrix[7] == 0 && matrix[11] == 0 && matrix[15] == soft3d::fixedOne);
}

void CheckCameraLookAt(game::CameraController* camera, const soft3d::Vec3& position,
                       const soft3d::Vec3& target)
{
    CHECK(camera->GetMode() == game::CameraController::FixedMode);
    CheckVec3(camera->GetPosition(), position);
    CheckVec3(camera->GetTarget(), target);
    CheckVec3(camera->GetDirection(), soft3d::Subtract(target, position));
}

void TestTalkTrigger()
{
    GameFixture fixture;
    auto* manager = fixture.scene->GetUnitManager();
    auto arguments = std::vector<Argument>{Argument::Short(70)};
    const auto bounds = BoundsArguments(1);
    arguments.insert(arguments.end(), bounds.begin(), bounds.end());
    arguments.push_back(Argument::Bool(false));
    fixture.Execute(172, arguments);
    auto* trigger = dynamic_cast<game::TalkTrigger*>(manager->FindUnit(4, 70));
    CHECK(trigger != nullptr && trigger->GetUnitType() == 0x28 && !trigger->GetFadeAtEnd());
    CHECK(fixture.Execute(176, {Argument::Short(70)}, true) == 0);
    CHECK(fixture.Execute(177, {Argument::Short(70)}, true) == 0);
    CHECK(fixture.Execute(176, {Argument::Short(999)}, true) == 0);
    CHECK(fixture.Execute(177, {Argument::Short(999)}, true) == 0);
    fixture.Execute(173, {Argument::Short(70), Argument::Fixed(0x30000),
        Argument::Fixed(0x40000), Argument::Fixed(0x50000)});
    fixture.Execute(174, {Argument::Short(70), Argument::Short(-1),
        Argument::Fixed(9), Argument::Fixed(9), Argument::Fixed(9),
        Argument::Fixed(0x10000), Argument::Fixed(0), Argument::Fixed(0)});
    fixture.Execute(175, {Argument::Short(70), Argument::Short(301), Argument::Short(7),
        Argument::Short(0)});
    fixture.Execute(175, {Argument::Short(70), Argument::Short(302), Argument::Short(0),
        Argument::Short(0)});
    CHECK(trigger->GetCameraPosition().z == 0x50000 && trigger->GetCameras().size() == 1);
    CHECK(trigger->GetLines()[0].textId == 301 && trigger->GetLines()[0].duration == 7);

    auto* player = fixture.scene->GetPlayer();
    player->SetPosition({1, 2, 3});
    auto* playerObject = player->GetObject(0);
    CHECK(playerObject != nullptr);
    playerObject->SetAxisX({0x20000, 0, 0});
    playerObject->SetAxisY({0, 0x18000, 0});
    playerObject->SetAxisZ({0, 0, 0x30000});

    manager->Update();
    CHECK(trigger->IsPromptActive() && fixture.Ui().GetInteractionPrompt() == 5);
    fixture.scene->GetPlayer()->SetNavigationEnabled(true);
    fixture.Click();
    manager->Update();
    CHECK(trigger->GetTimer() == 0 && !trigger->IsActive());
    fixture.scene->GetPlayer()->SetNavigationEnabled(false);
    fixture.Click();
    manager->Update();
    CHECK(trigger->GetTimer() == 5 && !trigger->IsActive());
    manager->Update();
    manager->Update();
    manager->Update();
    CHECK(trigger->IsActive() && trigger->GetTimer() == 6 && manager->IsPaused());
    CHECK(fixture.Ui().GetDialogTextId() == 301 && fixture.Execute(176, {Argument::Short(70)}, true) == 1);
    CHECK(fixture.scene->GetCameraController()->IsFrozen());
    CHECK(fixture.scene->GetCameraController()->GetPosition().x == 0x30000);
    CheckVec3(trigger->GetCameras()[0].position, {9, 9, 9});
    CheckVec3(trigger->GetCameras()[0].direction, {0x10000, 0, 0});
    CheckUnitTransform(player, {9, 9, 9}, {0, 0, -0x20000}, {0, 0x18000, 0},
                       {0x30000, 0, 0}, 0x20000, 0x18000, 0x30000);
    CheckCameraLookAt(fixture.scene->GetCameraController(), {0x30000, 0x40000, 0x50000},
                      {9, 9 + 0x10000, 9});
    CHECK(trigger->GetLines()[0].duration == 12);
    for (int update = 0; update < 6; ++update) manager->Update();
    CHECK(trigger->GetTimer() == 0 && fixture.Ui().IsDialogActive());
    fixture.Ui().CloseDialog();
    manager->Update();
    CHECK(trigger->GetLineIndex() == 1 && fixture.Ui().GetDialogTextId() == 302);
    CHECK(!trigger->IsCompleted());
    fixture.Ui().CloseDialog();
    manager->Update();
    CHECK(trigger->GetPhase() == 1 && trigger->GetTimer() == 5);
    manager->Update();
    CHECK(trigger->GetPhase() == 1 && trigger->GetTimer() == 3);
    manager->Update();
    CHECK(trigger->GetPhase() == 1 && trigger->GetTimer() == 1);
    manager->Update();
    CHECK(!trigger->IsActive() && trigger->IsCompleted() && trigger->GetPhase() == 0);
    CHECK(fixture.Execute(177, {Argument::Short(70)}, true) == 1);
    CHECK(!fixture.scene->GetCameraController()->IsFrozen());
    CHECK(fixture.scene->GetCameraController()->IsInstant());
    CHECK(!manager->IsPaused());

    game::TalkTrigger restored;
    CheckSecondSave(*trigger, restored);
    CHECK(restored.GetLines().size() == 2 && restored.GetLines()[0].duration == 12);
    CHECK(restored.GetLines()[1].textId == 302 && restored.GetCameras()[0].actorId == -1);
    CheckVec3(restored.GetCameras()[0].position, {9, 9, 9});
    CheckVec3(restored.GetCameras()[0].direction, {0x10000, 0, 0});
    CHECK(!restored.IsActive() && !restored.IsCompleted() && !restored.IsPromptActive());
    fixture.Execute(178, {Argument::Short(70), Argument::Bool(false)});
    CHECK(!trigger->IsEnabled() && trigger->GetLineIndex() == 0 && trigger->GetTimer() == 0);
    fixture.Execute(178, {Argument::Short(70), Argument::Bool(true)});
    fixture.Execute(179, {Argument::Short(70)});
    CHECK(manager->FindUnit(4, 70) == nullptr);
}

void TestTalkTriggerFadeAtEnd()
{
    GameFixture fixture;
    auto arguments = std::vector<Argument>{Argument::Short(71)};
    const auto bounds = BoundsArguments(1);
    arguments.insert(arguments.end(), bounds.begin(), bounds.end());
    arguments.push_back(Argument::Bool(true));
    fixture.Execute(172, arguments);
    auto* trigger = dynamic_cast<game::TalkTrigger*>(fixture.scene->GetUnitManager()->FindUnit(4, 71));
    fixture.Execute(174, {Argument::Short(71), Argument::Short(-1),
        Argument::Fixed(0), Argument::Fixed(0), Argument::Fixed(0),
        Argument::Fixed(0x10000), Argument::Fixed(0), Argument::Fixed(0)});
    fixture.Execute(175, {Argument::Short(71), Argument::Short(303), Argument::Short(0),
        Argument::Short(0)});
    trigger->Update();
    fixture.Click();
    trigger->Update();
    for (int update = 0; update < 7; ++update) trigger->Update();
    CHECK(trigger->IsActive() && fixture.Ui().GetDialogTextId() == 303);
    for (int update = 0; update < 6; ++update) trigger->Update();
    fixture.Ui().CloseDialog();
    trigger->Update();
    CHECK(trigger->GetPhase() == 1 && trigger->GetTimer() == 6);
    for (int update = 0; update < 6; ++update) trigger->Update();
    CHECK(trigger->GetPhase() == 1 && trigger->GetTimer() == 0 && trigger->IsActive());
    trigger->Update();
    CHECK(trigger->GetPhase() == 2 && trigger->GetTimer() == 6 && trigger->IsActive());
    CHECK(!trigger->IsCompleted() && !fixture.scene->GetCameraController()->IsFrozen());
    for (int update = 0; update < 6; ++update) trigger->Update();
    CHECK(trigger->GetPhase() == 2 && trigger->GetTimer() == 0 && trigger->IsActive());
    trigger->Update();
    CHECK(!trigger->IsActive() && trigger->IsCompleted() && trigger->GetPhase() == 0);
    fixture.Execute(179, {Argument::Short(71)});
}

void TestTalkTriggerNativeSaveLayout()
{
    game::TalkTrigger trigger;
    trigger.SetUnitId(70);
    trigger.SetFadeAtEnd(true);
    trigger.SetCameraPosition({1, 2, 3});
    const soft3d::Vec3 direction0{0x11121314, 0x15161718, 0x191a1b1c};
    const soft3d::Vec3 position0{0x04030201, 0x05060708, 0x090a0b0c};
    const soft3d::Vec3 direction1{0x31323334, 0x35363738, 0x393a3b3c};
    const soft3d::Vec3 position1{0x21222324, 0x25262728, 0x292a2b2c};
    trigger.AddCamera(-1, position0, direction0);
    trigger.AddCamera(1, position1, direction1);
    trigger.AddLine(0x1234, 0x56, -2);

    soft3d::OutputDataStream saved;
    trigger.SaveState(saved);
    std::array<int32_t, 42> expected{};
    expected[0] = 0x28;
    expected[1] = 70;
    expected[2] = 1;
    expected[18] = 1;
    expected[19] = 1;
    expected[20] = 1;
    expected[21] = 2;
    expected[22] = 3;
    expected[23] = 2;
    expected[24] = -1;
    expected[25] = direction0.x;
    expected[26] = direction0.y;
    expected[27] = direction0.z;
    expected[28] = position0.x;
    expected[29] = position0.y;
    expected[30] = position0.z;
    expected[31] = 1;
    expected[32] = direction1.x;
    expected[33] = direction1.y;
    expected[34] = direction1.z;
    expected[35] = position1.x;
    expected[36] = position1.y;
    expected[37] = position1.z;
    expected[38] = 1;
    expected[39] = 0x56;
    expected[40] = 0x1234;
    expected[41] = -2;

    CHECK(saved.GetSize() == static_cast<int32_t>(expected.size() * sizeof(int32_t)));
    soft3d::InputDataStream input;
    input.SetData(saved.GetData(), saved.GetSize());
    std::array<int32_t, 42> actual{};
    for (int32_t& value : actual) {
        input.ReadInt32(value);
    }
    CHECK(actual == expected);
    const uint8_t* bytes = saved.GetData();
    CHECK(bytes[28 * sizeof(int32_t)] == 0x04 && bytes[28 * sizeof(int32_t) + 1] == 0x03 &&
          bytes[28 * sizeof(int32_t) + 2] == 0x02 && bytes[28 * sizeof(int32_t) + 3] == 0x01);

    game::TalkTrigger restored;
    soft3d::InputDataStream nativeInput;
    nativeInput.SetData(saved.GetData(), saved.GetSize());
    int32_t type = 0;
    nativeInput.ReadInt32(type);
    restored.LoadState(nativeInput);
    CHECK(type == 0x28 && restored.GetUnitId() == 70 && restored.GetFadeAtEnd());
    CheckVec3(restored.GetCameraPosition(), {1, 2, 3});
    CHECK(restored.GetCameras().size() == 2 && restored.GetCameras()[0].actorId == -1 &&
          restored.GetCameras()[1].actorId == 1);
    CheckVec3(restored.GetCameras()[0].position, position0);
    CheckVec3(restored.GetCameras()[0].direction, direction0);
    CheckVec3(restored.GetCameras()[1].position, position1);
    CheckVec3(restored.GetCameras()[1].direction, direction1);
    CHECK(restored.GetLines().size() == 1 && restored.GetLines()[0].duration == 0x56 &&
          restored.GetLines()[0].textId == 0x1234 && restored.GetLines()[0].cameraIndex == -2);
    soft3d::OutputDataStream second;
    restored.SaveState(second);
    CHECK(second.GetSize() == saved.GetSize());
    CHECK(std::memcmp(second.GetData(), saved.GetData(), saved.GetSize()) == 0);
}

void TestTalkTriggerDiagonalCamera()
{
    GameFixture fixture;
    auto* manager = fixture.scene->GetUnitManager();
    auto* frank = manager->AddThing(1, 0, -1, true, u"r_frank_stand_a", {},
        {0x10000, 0, 0}, {0, 0x10000, 0}, {0, 0, 0x10000});
    CHECK(frank != nullptr);
    const soft3d::ObjectBounds bounds{{-0x10000, -0x10000, -0x10000},
                                      {0x10000, 0x10000, 0x10000}};
    auto* trigger = manager->AddTalkTrigger(72, bounds, false);
    CHECK(trigger != nullptr);
    const soft3d::Vec3 cameraPosition{-3437802, -135036, 12081378};
    const soft3d::Vec3 kenPosition{-3014249, -619859, 11869690};
    const soft3d::Vec3 frankPosition{-2793354, -628935, 12117862};
    const soft3d::Vec3 direction{0x10000, 0, 0x10000};
    trigger->SetCameraPosition(cameraPosition);
    trigger->AddCamera(-1, kenPosition, direction);
    trigger->AddCamera(1, frankPosition, direction);
    trigger->AddLine(125, 0, 1);
    auto* player = fixture.scene->GetPlayer();
    player->SetPosition({1, 2, 3});
    player->SetCollisionBounds(bounds);
    player->SetNavigationEnabled(false);
    trigger->Update();
    fixture.Click();
    trigger->Update();
    for (int update = 0; update < 7; ++update) trigger->Update();
    CHECK(trigger->IsActive() && trigger->GetLines()[0].cameraIndex == 1);
    CheckUnitTransform(player, kenPosition, {46342, 0, -46343}, {0, 0x10000, 0},
                       {46340, 0, 46340});
    CheckUnitTransform(frank, frankPosition, {46342, 0, -46343}, {0, 0x10000, 0},
                       {46340, 0, 46340});
    CheckVec3(trigger->GetCameras()[0].position, kenPosition);
    CheckVec3(trigger->GetCameras()[1].position, frankPosition);
    CheckVec3(trigger->GetCameras()[0].direction, direction);
    CheckVec3(trigger->GetCameras()[1].direction, direction);
    CheckCameraLookAt(fixture.scene->GetCameraController(), cameraPosition,
                      {-2793354, -563399, 12117862});
}

void TestCameraAndLightPersistence()
{
    game::CameraTrigger camera;
    camera.SetUnitId(81);
    camera.SetMode(3, {1, 2, 3}, {4, 5, 6}, 7, nullptr, 8, true, 4);
    game::CameraTrigger restoredCamera;
    CheckSecondSave(camera, restoredCamera);
    CHECK(restoredCamera.GetMode() == 3 && restoredCamera.GetPosition().z == 3);
    CHECK(restoredCamera.GetDirection().y == 5 && restoredCamera.GetTime() == 7);
    CHECK(restoredCamera.GetPathSpeed() == 8 && restoredCamera.GetSnap());
    CHECK(restoredCamera.GetTargetMode() == 4 && restoredCamera.IsOutside());

    game::LightTrigger light;
    light.SetUnitId(82);
    light.SetUsePlayerDirection(true);
    light.SetLightDirection({11, 12, 13});
    game::LightTrigger restoredLight;
    CheckSecondSave(light, restoredLight);
    CHECK(restoredLight.UsesPlayerDirection() && restoredLight.GetLightDirection().x == 11);
    CHECK(restoredLight.GetLightDirection().z == 13);
}

void LoadRealMap(GameFixture& fixture, int mapId)
{
    fixture.engine.StartNewGame();
    fixture.RunFrames(57);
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

void LoadRealDayMap(GameFixture& fixture, int day, int mapId, const char16_t* scriptName)
{
    fixture.engine.StartNewGame();
    fixture.scene->GetLicense()->SetCheckPolicy(game::LicenseCheckPolicy::OfflineAuthorized);
    CHECK(fixture.scene->LoadDay(day) == soft3d::S3D_OK);
    fixture.RunFrames(57);
    auto& script = fixture.engine.GetScriptEngine();
    script.Unload();
    CHECK(script.LoadFromPak(scriptName, fixture.engine.GetResourceManager().GetFilePak()) ==
          soft3d::S3D_OK);
    script.Start();
    CHECK(fixture.scene->LoadMap(mapId) == 0);
    for (int frame = 0; frame < 100 && !fixture.scene->IsMapLoaded(); ++frame) {
        fixture.RunFrames(1);
    }
    CHECK(fixture.scene->IsMapLoaded());
    for (int frame = 0; frame < 100 && !fixture.scene->GetUnitManager()->IsMapReady(); ++frame) {
        fixture.RunFrames(1);
    }
    CHECK(fixture.scene->GetUnitManager()->IsMapReady());
}

void TestRealTalkTriggerTransform()
{
    GameFixture fixture;
    LoadRealDayMap(fixture, 5, 2056, u".\\day5\\ep2056");
    auto* manager = fixture.scene->GetUnitManager();
    auto* player = fixture.scene->GetPlayer();
    for (int frame = 0; frame < 100 && manager->FindUnit(4, 2) == nullptr; ++frame) {
        fixture.RunFrames(1);
    }
    auto* trigger = dynamic_cast<game::TalkTrigger*>(manager->FindUnit(4, 2));
    auto* frank = dynamic_cast<soft3d::VisUnit*>(manager->FindUnit(2, 1));
    CHECK(trigger != nullptr && frank != nullptr);
    const soft3d::Vec3 cameraPosition{-3228211, -200114, 12335507};
    const soft3d::Vec3 kenPosition{-3366807, -624151, 11491259};
    const soft3d::Vec3 frankPosition{-2908061, -631432, 11505657};
    const soft3d::Vec3 direction{0x10000, 0, 0};
    const soft3d::Vec3 inside{-45 * soft3d::fixedOne, -13 * soft3d::fixedOne,
                              175 * soft3d::fixedOne};
    player->SetPosition(inside);
    player->SetCollisionBounds(soft3d::Translate(player->GetLocalBounds(), inside));
    player->SetNavigationEnabled(false);
    for (int frame = 0; frame < 32 && !trigger->IsActive(); ++frame) {
        fixture.Click();
        fixture.RunFrames(1);
    }
    CHECK(trigger->IsActive());
    CHECK(trigger->GetCameras().size() == 2 && trigger->GetLines()[0].cameraIndex == 0);
    CheckUnitTransform(player, kenPosition, {0, 0, -0x10000}, {0, 0x10000, 0},
                       {0x10000, 0, 0});
    CheckUnitTransform(frank, frankPosition, {0, 0, -0x10000}, {0, 0x10000, 0},
                       {0x10000, 0, 0});
    CheckVec3(trigger->GetCameras()[0].position, kenPosition);
    CheckVec3(trigger->GetCameras()[1].position, frankPosition);
    CheckVec3(trigger->GetCameras()[0].direction, direction);
    CheckVec3(trigger->GetCameras()[1].direction, direction);
    CheckCameraLookAt(fixture.scene->GetCameraController(), cameraPosition,
                      {-3366807, -558615, 11491259});

    for (int frame = 0; frame < 1500 && !trigger->IsCompleted(); ++frame) {
        if (fixture.Ui().IsDialogActive()) {
            fixture.Click();
        }
        fixture.RunFrames(1);
    }
    CHECK(trigger->IsCompleted());
    CheckUnitTransform(player, kenPosition, {0, 0, -0x10000}, {0, 0x10000, 0},
                       {0x10000, 0, 0});
    CheckVec3(trigger->GetCameras()[0].position, kenPosition);
    CheckVec3(trigger->GetCameras()[1].position, frankPosition);
    CheckVec3(trigger->GetCameras()[0].direction, direction);
    CheckVec3(trigger->GetCameras()[1].direction, direction);

    fixture.engine.GetInput().KeyDown(soft3d::Key::Up);
    fixture.RunFrames(2);
    const soft3d::Vec3& velocity = player->GetVelocity();
    CHECK(soft3d::AbsFixed(velocity.x) >= 0x28f || soft3d::AbsFixed(velocity.z) >= 0x28f);
    const soft3d::Object* movedObject = player->GetObject(0);
    CHECK(movedObject != nullptr && movedObject->GetAxisLengthX() == soft3d::fixedOne &&
          movedObject->GetAxisLengthY() == soft3d::fixedOne &&
          movedObject->GetAxisLengthZ() == soft3d::fixedOne);
    CHECK(soft3d::AbsFixed(soft3d::Dot(movedObject->GetAxisX(), movedObject->GetAxisZ())) <= 0x28f);
    const auto& matrix = movedObject->GetModelMatrix().values;
    for (int index = 0; index < 3; ++index) {
        CHECK(matrix[index] == (&movedObject->GetAxisX().x)[index]);
        CHECK(matrix[4 + index] == (&movedObject->GetAxisY().x)[index]);
        CHECK(matrix[8 + index] == (&movedObject->GetAxisZ().x)[index]);
        CHECK(matrix[12 + index] == (&player->GetPosition().x)[index]);
    }
    fixture.engine.GetInput().KeyUp(soft3d::Key::Up);
    fixture.RunFrames(1);
}

void TestRealMapItems()
{
    {
        GameFixture fixture;
        LoadRealMap(fixture, 2008);
        auto* manager = fixture.scene->GetUnitManager();
        auto* pickable = dynamic_cast<game::Pickable*>(manager->FindUnit(2, 9999));
        auto* trigger = dynamic_cast<game::PickTrigger*>(manager->FindUnit(4, 9999));
        CHECK(pickable != nullptr && trigger != nullptr && trigger->GetPickable() == pickable);
        CHECK(pickable->GetItemId() == 1005 && trigger->GetDialogTitleId() == 26);
        game::GameItemGroup* group = manager->GetData().FindGameItemGroup(2008);
        CHECK(group != nullptr && group->records.size() == 1 && group->records[0].itemId == 1005);
        pickable->PickUp(fixture.scene->GetPlayer());
        CHECK(group->records[0].itemId == 0 && fixture.scene->GetPlayer()->HasItem(1005));
        manager->SpawnMapItems();
        CHECK(manager->FindUnit(2, 9998) == nullptr && manager->FindUnit(4, 9998) == nullptr);
    }
    {
        GameFixture fixture;
        LoadRealMap(fixture, 2008);
        auto* manager = fixture.scene->GetUnitManager();
        manager->ClearBucket(2, true);
        manager->ClearBucket(4, true);
        manager->FinishMapLoad(true);
        CHECK(manager->FindUnit(2, 9999) == nullptr && manager->FindUnit(4, 9999) == nullptr);
    }
}

void TestStage7EngineIntegration()
{
    GameFixture fixture;
    LoadRealMap(fixture, 2008);
    fixture.SetInside(true);
    auto arguments = std::vector<Argument>{Argument::Short(90), Argument::Short(5),
        Argument::Fixed(-0x1000000), Argument::Fixed(-0x1000000), Argument::Fixed(-0x1000000),
        Argument::Fixed(0x1000000), Argument::Fixed(0x1000000), Argument::Fixed(0x1000000)};
    fixture.Execute(169, arguments);
    fixture.scene->GetPlayer()->AddItem(5, false);
    CHECK(fixture.scene->GetUnitManager()->FindUnit(4, 90) != nullptr);
    fixture.RunFrames(3);
    CHECK(fixture.scene->GetPlayer()->GetItemTriggerCount() >= 1);
    CHECK(fixture.scene->GetPlayer()->UseItem(0) == 2);
    CHECK(fixture.scene->GetPlayer()->GetUsedItem() == 5);
}

void TestRealStartupControlAndPickup()
{
    GameFixture fixture;
    fixture.engine.StartNewGame({2, 1});
    bool sawTimedMessage = false;
    int framesAfterMessage = 0;
    for (int frame = 0; frame < 1200; ++frame) {
        auto* ui = fixture.scene->GetGameUi();
        if (ui->IsDialogActive() && (ui->GetDialogKind() == 0 || ui->GetDialogKind() == 3)) {
            fixture.Click();
        }
        fixture.RunFrames(1);
        if (ui->IsDialogActive() && ui->GetDialogKind() == 2 && ui->GetDialogTextId() == 47) {
            sawTimedMessage = true;
        }
        if (sawTimedMessage && !ui->IsDialogActive() && ++framesAfterMessage == 3) {
            break;
        }
    }
    CHECK(sawTimedMessage);
    CHECK(!fixture.scene->GetUnitManager()->IsPaused());
    CHECK(fixture.scene->GetPlayer()->GetGroundTrace().startSolid);
    CHECK(fixture.Ui().GetInteractionPrompt() == 0);
    auto* visibleLetter = dynamic_cast<game::Pickable*>(fixture.scene->GetUnitManager()->FindUnit(2, 9999));
    CHECK(visibleLetter != nullptr);
    CHECK(visibleLetter->GetObject()->GetPosition().x == visibleLetter->GetPosition().x &&
          visibleLetter->GetObject()->GetPosition().y == visibleLetter->GetPosition().y &&
          visibleLetter->GetObject()->GetPosition().z == visibleLetter->GetPosition().z);
    soft3d::RenderQueues letterQueues;
    visibleLetter->SubmitRenderables(letterQueues);
    CHECK(letterQueues.GetCount(3) + letterQueues.GetCount(4) == 1);
    fixture.Click();
    fixture.RunFrames(3);
    CHECK(fixture.Ui().IsDialogActive() && !fixture.scene->GetPlayer()->HasItem(1005));
    fixture.Click();
    fixture.RunFrames(1);
    CHECK(fixture.Ui().GetDialogResult() == 0);
    CHECK(!fixture.scene->GetUnitManager()->IsPaused());
    fixture.RunFrames(1);
    CHECK(fixture.scene->GetPlayer()->HasItem(1005));
    CHECK(fixture.scene->GetPlayer()->GetSelectedNoteSlot() >= 0);
    CHECK(fixture.Ui().IsMenuOpen() && fixture.Ui().GetMode() == 4);
    CHECK(fixture.engine.GetScriptEngine().GetState() == soft3d::ScriptState::Initialized);
    fixture.engine.GetInput().KeyDown(soft3d::Key::SoftRight);
    fixture.engine.GetInput().KeyUp(soft3d::Key::SoftRight);
    fixture.RunFrames(1);
    CHECK(fixture.scene->GetPlayer()->GetSelectedNoteSlot() == -1);
    CHECK(!fixture.Ui().IsMenuOpen());
    CHECK(!fixture.scene->GetUnitManager()->IsPaused());
    CHECK(fixture.engine.GetScriptEngine().GetState() == soft3d::ScriptState::Running);
    CHECK(!fixture.Ui().IsDialogActive());
    fixture.RunFrames(1);
    CHECK(fixture.Ui().IsDialogActive() && fixture.Ui().GetDialogKind() == 0 &&
          fixture.Ui().GetDialogTextId() == 48);
    for (int frame = 0; frame < 16 && fixture.Ui().GetDialogTextId() != 72; ++frame) {
        fixture.Click();
        fixture.RunFrames(1);
    }
    CHECK(fixture.Ui().IsDialogActive() && fixture.Ui().GetDialogTextId() == 72);
    for (int frame = 0; frame < 16 && fixture.Ui().IsDialogActive(); ++frame) {
        fixture.Click();
        fixture.RunFrames(1);
    }
    CHECK(!fixture.Ui().IsDialogActive());
    CHECK(!fixture.scene->GetUnitManager()->IsPaused());

    const soft3d::Vec3 initial = fixture.scene->GetPlayer()->GetPosition();
    fixture.engine.GetInput().KeyDown(soft3d::Key::Left);
    fixture.RunFrames(12);
    fixture.engine.GetInput().KeyUp(soft3d::Key::Left);
    fixture.RunFrames(2);
    const soft3d::Vec3 moved = fixture.scene->GetPlayer()->GetPosition();
    CHECK((moved.x != initial.x || moved.z != initial.z));
    CHECK(soft3d::AbsFixed(soft3d::SubtractFixed(moved.y, initial.y)) <= 0x4000);

}

void TestRealProximityEvent()
{
    GameFixture fixture;
    fixture.engine.StartNewGame();
    fixture.RunFrames(57);
    fixture.scene->LoadNextLevel(1013, 1013);
    for (int frame = 0; frame < 50 && !fixture.scene->IsMapLoaded(); ++frame) {
        fixture.RunFrames(1);
    }
    CHECK(fixture.scene->IsMapLoaded());
    for (int frame = 0; frame < 50 && fixture.scene->GetTransitionStage() != 0; ++frame) {
        fixture.RunFrames(1);
    }
    CHECK(fixture.scene->GetTransitionStage() == 0);
    CHECK(!fixture.scene->GetEventFlag(54));
    const soft3d::Vec3 position{16 * soft3d::fixedOne + 0x8000, -30 * soft3d::fixedOne,
                                122 * soft3d::fixedOne + 0x8000};
    fixture.scene->GetPlayer()->SetPosition(position);
    fixture.scene->GetPlayer()->SetCollisionBounds(soft3d::Translate(
        fixture.scene->GetPlayer()->GetLocalBounds(), position));
    fixture.RunFrames(1);
    CHECK(fixture.scene->GetEventFlag(54));
}

void TestRealStartupBoundary()
{
    GameFixture fixture;
    fixture.engine.StartNewGame({2, 1});
    fixture.RunFrames(57);
    for (int frame = 0; frame < 40 && !fixture.scene->IsMapLoaded(); ++frame) {
        fixture.RunFrames(1);
    }
    CHECK(fixture.scene->IsMapLoaded());
    fixture.RunFrames(40);
    CHECK(fixture.scene->GetMapProgress() == -1);
    CHECK(fixture.engine.GetScriptEngine().GetState() == soft3d::ScriptState::Running);
}

} // namespace

int main()
{
    try {
        TestEventTrigger();
        TestPickTrigger();
        TestDoorTrigger();
        TestActTrigger();
        TestHideTrigger();
        TestItemTrigger();
        TestItemTriggerActAlias();
        TestItemTriggerDuplicateIds();
        TestItemTriggerEnabledAliases();
        TestItemTriggerAliasErrors();
        TestTalkTrigger();
        TestTalkTriggerFadeAtEnd();
        TestTalkTriggerNativeSaveLayout();
        TestTalkTriggerDiagonalCamera();
        TestCameraAndLightPersistence();
        TestRealTalkTriggerTransform();
        TestRealMapItems();
        TestStage7EngineIntegration();
        TestRealStartupControlAndPickup();
        TestRealProximityEvent();
        TestRealStartupBoundary();
        std::cout << "game trigger tests passed\n";
        return 0;
    } catch (const std::exception& error) {
        std::cerr << error.what() << '\n';
        return 1;
    }
}
