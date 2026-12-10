#include "TestTemporaryDirectory.hpp"
#include "platform/dummy/DummyVideoBackend.hpp"
#include "soft3d/GameEngine.hpp"
#include "soft3d/GameUIDlg.hpp"
#include "soft3d/MenuBackdrop.hpp"
#include "soft3d/MenuDialogs.hpp"

#include <array>
#include <cstdint>
#include <cstring>
#include <filesystem>
#include <fstream>
#include <iostream>
#include <stdexcept>
#include <string>

namespace {

#define CHECK(condition) Check((condition), __LINE__)

void Check(bool condition, int line)
{
    if (!condition) {
        throw std::runtime_error("check failed at line " + std::to_string(line));
    }
}

using TemporaryDirectory = soft3d_test::TemporaryDirectory;

std::u16string Wide(const std::string& text)
{
    return std::u16string(text.begin(), text.end());
}

void Click(soft3d::GameEngine& engine, soft3d::Key key)
{
    engine.GetInput().KeyDown(key);
    engine.GetInput().KeyUp(key);
    CHECK(engine.RunFrame());
}

void RunFrames(soft3d::GameEngine& engine, int count)
{
    for (int index = 0; index < count; ++index) {
        CHECK(engine.RunFrame());
    }
}

void RunUntilMode(soft3d::GameEngine& engine, int mode)
{
    for (int count = 0; count < 300 && engine.GetMainMenu()->GetMode() != mode; ++count) {
        CHECK(engine.RunFrame());
    }
    CHECK(engine.GetMainMenu()->GetMode() == mode);
}

bool AnyVoiceActive(soft3d::GameEngine& engine)
{
    for (int voice = 1; voice < 16; ++voice) {
        if (!engine.GetAudioManager().IsVoiceFinished(voice)) {
            return true;
        }
    }
    return false;
}

uint32_t PresentHash(soft3d::GameEngine& engine)
{
    engine.GetRenderer().Present();
    CHECK(engine.GetVideo().Update());
    const auto* backend = dynamic_cast<const soft3d::platform::DummyVideoBackend*>(
        engine.GetVideo().GetBackend());
    CHECK(backend != nullptr);
    uint32_t hash = 2166136261U;
    for (uint32_t pixel : backend->GetPresentedPixels()) hash = (hash ^ pixel) * 16777619U;
    return hash;
}

void TestConfigurationBytes()
{
    soft3d::GameConfiguration source;
    for (size_t index = 0; index < source.controlBindings.size(); ++index) {
        source.controlBindings[index] = static_cast<uint32_t>(index + 2);
    }
    source.masterVolume = 128;
    source.vibrationEnabled = 1;
    for (size_t index = 0; index < soft3d::gameUnlockCount; ++index) {
        source.unlocks.models[index] = static_cast<uint32_t>(index + 10);
        source.unlocks.documents[index] = static_cast<uint32_t>(index + 110);
        source.unlocks.photos[index] = static_cast<uint32_t>(index + 210);
    }
    source.unlocks.extraWeapon0 = 1;
    source.unlocks.extraWeapon1 = 2;
    source.unlocks.newGameOptions = 3;

    const auto bytes = soft3d::SerializeGameConfiguration(source);
    CHECK(bytes.size() == 1252);
    auto word = [&](size_t offset) {
        uint32_t value;
        std::memcpy(&value, bytes.data() + offset, 4);
        return value;
    };
    CHECK(word(0) == 2 && word(28) == 9);
    CHECK(word(32) == 128 && word(36) == 1);
    CHECK(word(40) == 10 && word(436) == 109);
    CHECK(word(440) == 110 && word(836) == 209);
    CHECK(word(840) == 210 && word(1236) == 309);
    CHECK(word(1240) == 1 && word(1244) == 2 && word(1248) == 3);

    soft3d::GameConfiguration loaded;
    CHECK(soft3d::DeserializeGameConfiguration(bytes.data(), bytes.size(), loaded) == soft3d::S3D_OK);
    CHECK(loaded.controlBindings == source.controlBindings);
    CHECK(loaded.masterVolume == 128 && loaded.vibrationEnabled == 1);
    CHECK(loaded.unlocks.models == source.unlocks.models);
    CHECK(loaded.unlocks.documents == source.unlocks.documents);
    CHECK(loaded.unlocks.photos == source.unlocks.photos);
    CHECK(loaded.unlocks.extraWeapon0 == 1 && loaded.unlocks.extraWeapon1 == 2);
    CHECK(loaded.unlocks.newGameOptions == 3);
    CHECK(soft3d::DeserializeGameConfiguration(bytes.data(), bytes.size() - 1, loaded) ==
          soft3d::S3D_FORMAT);
}

void CreateSlot(const TemporaryDirectory& directory, int slot, uint32_t day, uint32_t playTime)
{
    std::array<uint32_t, 11> words{};
    words[0] = day;
    words[5] = playTime;
    std::ofstream output(directory.path / ("slot" + std::to_string(slot) + ".sav"),
                         std::ios::binary);
    output.write(reinterpret_cast<const char*>(words.data()), sizeof(words));
    CHECK(output.good());
}

void TestMenuFlow(const TemporaryDirectory& directory)
{
    soft3d::EngineConfig config;
    config.width = 320;
    config.height = 240;
    config.videoBackend = std::make_unique<soft3d::platform::DummyVideoBackend>();
    soft3d::GameEngine engine(std::move(config));
    engine.SetResourceArchive(SOFT3D_TEST_ARCHIVE);
    engine.SetPersistenceDirectory(Wide(directory.path.string()));

    int newGames = 0;
    int saveCalls = 0;
    int savedSlot = 0;
    int loadedSlot = 0;
    int modelFrames = 0;
    int clearOnlyModelFrames = 0;
    int mapFrames = 0;
    int exits = 0;
    bool loadSucceeds = true;
    soft3d::NewGameOptions lastOptions;
    soft3d::GameplayHooks hooks;
    hooks.startNewGame = [&](const soft3d::NewGameOptions& options) {
        ++newGames;
        lastOptions = options;
    };
    hooks.loadGame = [&](int slot) {
        loadedSlot = slot;
        return loadSucceeds;
    };
    hooks.saveGame = [&](int slot) {
        ++saveCalls;
        savedSlot = slot;
        return true;
    };
    hooks.renderAboutModel = [&](int model, int, int, int) {
        if (model < 0) {
            ++clearOnlyModelFrames;
            return;
        }
        CHECK(model == 1 || model == 99);
        ++modelFrames;
    };
    hooks.renderMap = [&](int) { ++mapFrames; };
    hooks.exitGame = [&] { ++exits; };
    engine.SetGameplayHooks(hooks);
    CreateSlot(directory, 1, 1, 1234);
    soft3d::GameConfiguration fileConfiguration;
    fileConfiguration.masterVolume = 8;
    const auto fileBytes = soft3d::SerializeGameConfiguration(fileConfiguration);
    std::ofstream configOutput(directory.path / "config.sdt", std::ios::binary);
    configOutput.write(reinterpret_cast<const char*>(fileBytes.data()), fileBytes.size());
    configOutput.close();
    const uint32_t initialVolume = engine.GetConfiguration().masterVolume;
    CHECK(initialVolume != fileConfiguration.masterVolume);

    CHECK(engine.Init() == soft3d::S3D_OK);
    CHECK(engine.GetConfiguration().masterVolume == initialVolume);
    engine.LoadGameState();
    CHECK(engine.GetConfiguration().masterVolume == fileConfiguration.masterVolume);
    CHECK(engine.GetUiManager()->GetDialogCount() == 7);
    CHECK(dynamic_cast<soft3d::MainUIDlg*>(engine.GetUiManager()->GetDialogRuntime(0)) != nullptr);
    CHECK(dynamic_cast<soft3d::OptionDlg*>(engine.GetUiManager()->GetDialogRuntime(1)) != nullptr);
    CHECK(dynamic_cast<soft3d::AboutDlg*>(engine.GetUiManager()->GetDialogRuntime(2)) != nullptr);
    CHECK(dynamic_cast<soft3d::HelpDlg*>(engine.GetUiManager()->GetDialogRuntime(3)) != nullptr);
    CHECK(dynamic_cast<soft3d::PlayDlg*>(engine.GetUiManager()->GetDialogRuntime(4)) != nullptr);
    CHECK(dynamic_cast<soft3d::LoadDlg*>(engine.GetUiManager()->GetDialogRuntime(5)) != nullptr);
    CHECK(dynamic_cast<soft3d::GameUIDlg*>(engine.GetUiManager()->GetDialogRuntime(6)) != nullptr);
    auto* play = static_cast<soft3d::PlayDlg*>(engine.GetUiManager()->GetDialogRuntime(4));
    CHECK(play->HandleInput(1, static_cast<int>(soft3d::Key::Up), 0) == 1);
    CHECK(play->HandleInput(8, static_cast<int>(soft3d::Key::Number9), 0) == 1);
    CHECK(play->HandleInput(0, static_cast<int>(soft3d::Key::Up), 0) == 0);
    CHECK(newGames == 0);
    CHECK(engine.GetMainMenu()->GetMode() == soft3d::MainUIDlg::Handedness);
    engine.Start();

    Click(engine, soft3d::Key::Right);
    CHECK(engine.GetMainMenu()->GetSelection() == 1);
    CHECK(engine.GetControlMap().GetOrientation() == 0);
    Click(engine, soft3d::Key::Accept);
    CHECK(engine.GetControlMap().GetOrientation() == 2);
    RunUntilMode(engine, soft3d::MainUIDlg::SoundPrompt);
    CHECK(engine.GetSaveSlots()[0].present);
    CHECK(engine.GetSaveSlots()[0].GetDay() == 1);
    CHECK(engine.GetSaveSlots()[0].GetSaveNumber() == 1234);

    Click(engine, soft3d::Key::Right);
    CHECK(engine.GetMainMenu()->IsSoundEnabled());
    CHECK(AnyVoiceActive(engine));
    Click(engine, soft3d::Key::Down);
    CHECK(!engine.GetMainMenu()->IsSoundEnabled());
    Click(engine, soft3d::Key::Accept);
    CHECK(engine.GetMainMenu()->GetMode() == soft3d::MainUIDlg::MainMenu);
    CHECK(engine.GetAudioManager().GetDevice().GetMasterVolume() == 1);
    CHECK(engine.GetMenuBackdrop()->IsLoaded());

    Click(engine, soft3d::Key::Left);
    CHECK(engine.GetMainMenu()->GetSelection() == 1);
    Click(engine, soft3d::Key::Accept);
    CHECK(engine.GetUiManager()->GetDialogRuntime(1)->IsActive());
    Click(engine, soft3d::Key::Down);
    CHECK(engine.GetAudioManager().GetDevice().GetMasterVolume() == 4);
    engine.GetAudioManager().SetGlobalVolume(0);
    engine.GetAudioManager().StopAllSounds();
    Click(engine, soft3d::Key::Down);
    CHECK(engine.GetAudioManager().GetDevice().GetMasterVolume() == 4);
    CHECK(!AnyVoiceActive(engine));
    Click(engine, soft3d::Key::Up);
    CHECK(engine.GetAudioManager().GetDevice().GetMasterVolume() == 2);
    engine.GetAudioManager().StopAllSounds();
    Click(engine, soft3d::Key::Up);
    CHECK(engine.GetAudioManager().GetDevice().GetMasterVolume() == 1);
    CHECK(AnyVoiceActive(engine));
    engine.GetAudioManager().SetGlobalVolume(4);
    Click(engine, soft3d::Key::Left);
    Click(engine, soft3d::Key::Left);
    Click(engine, soft3d::Key::Up);
    CHECK(engine.GetConfiguration().vibrationEnabled == 1);
    auto* options = static_cast<soft3d::OptionDlg*>(engine.GetUiManager()->GetDialogRuntime(1));
    Click(engine, soft3d::Key::Down);
    CHECK(options->GetSelection() != 0);
    Click(engine, soft3d::Key::SoftRight);
    CHECK(engine.GetMainMenu()->GetMode() == soft3d::MainUIDlg::MainMenu);
    CHECK(engine.GetMainMenu()->GetSelection() == 1);
    Click(engine, soft3d::Key::Accept);
    CHECK(options->IsActive());
    CHECK(options->GetSelection() == 0);
    Click(engine, soft3d::Key::Right);
    Click(engine, soft3d::Key::Accept);
    CHECK(options->GetPage() == 2);
    engine.GetAudioManager().StopAllSounds();
    Click(engine, soft3d::Key::Up);
    engine.GetAudioManager().StopAllSounds();
    Click(engine, soft3d::Key::Up);
    CHECK(AnyVoiceActive(engine));
    Click(engine, soft3d::Key::Accept);
    CHECK(options->GetPage() == 3);
    Click(engine, soft3d::Key::Accept);
    CHECK(options->GetPage() == 0);
    CHECK(engine.GetControlMap().GetOrientation() == 1);
    Click(engine, soft3d::Key::SoftRight);
    engine.SetControlOrientation(2);

    engine.GetConfiguration().unlocks.models[1] = 1;
    engine.GetConfiguration().unlocks.documents[1] = 1;
    engine.GetConfiguration().unlocks.photos[1] = 1;
    engine.ShowMainMenu(2);
    Click(engine, soft3d::Key::Accept);
    CHECK(engine.GetUiManager()->GetDialogRuntime(2)->IsActive());
    CHECK(engine.RunFrame());
    CHECK(clearOnlyModelFrames > 0);
    Click(engine, soft3d::Key::Accept);
    CHECK(engine.GetAboutDialog()->GetPage() == 1);
    CHECK(engine.GetAboutDialog()->GetModelIndex() == 1);
    CHECK(engine.RunFrame());
    CHECK(modelFrames > 0);
    Click(engine, soft3d::Key::Down);
    RunFrames(engine, 7);
    engine.GetConfiguration().unlocks.models[1] = 0;
    CHECK(engine.RunFrame());
    CHECK(engine.GetAboutDialog()->GetModelIndex() == 1);
    Click(engine, soft3d::Key::SoftRight);
    CHECK(engine.GetAboutDialog()->GetPage() == 0);
    CHECK(!engine.GetAboutDialog()->IsActive());
    CHECK(engine.GetMainMenu()->IsActive());
    CHECK(engine.GetMainMenu()->GetMode() == soft3d::MainUIDlg::MainMenu);
    CHECK(engine.GetMainMenu()->GetSelection() == 2);
    engine.GetConfiguration().unlocks.models[99] = 1;
    Click(engine, soft3d::Key::Accept);
    Click(engine, soft3d::Key::Accept);
    CHECK(engine.GetAboutDialog()->GetPage() == 1);
    CHECK(engine.GetAboutDialog()->GetModelIndex() == 99);
    Click(engine, soft3d::Key::SoftRight);
    engine.GetConfiguration().unlocks.models[1] = 1;
    engine.GetConfiguration().unlocks.models[99] = 0;
    Click(engine, soft3d::Key::Accept);
    Click(engine, soft3d::Key::Accept);
    CHECK(engine.GetAboutDialog()->GetPage() == 1);
    CHECK(engine.GetAboutDialog()->GetModelIndex() == 1);
    Click(engine, soft3d::Key::Number9);
    Click(engine, soft3d::Key::Down);
    CHECK(engine.GetAboutDialog()->GetPage() == 2);
    Click(engine, soft3d::Key::Accept);
    CHECK(engine.GetAboutDialog()->GetPage() == 3);
    CHECK(!engine.GetAboutDialog()->IsPhotoMode());
    CHECK(engine.GetAboutDialog()->GetTextIndex() == 1);
    Click(engine, soft3d::Key::Down);
    CHECK(engine.GetAboutDialog()->IsPhotoMode());
    Click(engine, soft3d::Key::Up);
    CHECK(!engine.GetAboutDialog()->IsPhotoMode());
    Click(engine, soft3d::Key::Number9);
    Click(engine, soft3d::Key::Number9);
    CHECK(engine.GetMainMenu()->GetMode() == soft3d::MainUIDlg::MainMenu);

    engine.GetConfiguration().unlocks.documents.fill(0);
    engine.GetConfiguration().unlocks.photos.fill(0);
    engine.GetConfiguration().unlocks.documents[2] = 1;
    Click(engine, soft3d::Key::Accept);
    Click(engine, soft3d::Key::Down);
    Click(engine, soft3d::Key::Accept);
    CHECK(engine.GetAboutDialog()->GetPage() == 3);
    CHECK(!engine.GetAboutDialog()->IsPhotoMode());
    CHECK(engine.GetAboutDialog()->GetTextIndex() == 2);
    engine.GetAudioManager().StopAllSounds();
    Click(engine, soft3d::Key::Down);
    CHECK(engine.GetAboutDialog()->GetTextIndex() == 2);
    CHECK(!engine.GetAboutDialog()->IsPhotoMode());
    CHECK(AnyVoiceActive(engine));
    engine.GetConfiguration().unlocks.documents[1] = 1;
    engine.GetConfiguration().unlocks.photos[1] = 1;
    Click(engine, soft3d::Key::Number9);
    Click(engine, soft3d::Key::Number9);

    engine.ShowMainMenu(5);
    Click(engine, soft3d::Key::Accept);
    CHECK(engine.GetMainMenu()->GetMode() == soft3d::MainUIDlg::ExitConfirmation);
    engine.GetAudioManager().StopMusic();
    engine.GetAudioManager().StopAllSounds();
    Click(engine, soft3d::Key::Accept);
    CHECK(exits == 1);
    CHECK(AnyVoiceActive(engine));

    engine.ShowMainMenu(3);
    Click(engine, soft3d::Key::Accept);
    CHECK(engine.GetUiManager()->GetDialogRuntime(3)->IsActive());
    Click(engine, soft3d::Key::SoftRight);
    CHECK(engine.GetMainMenu()->GetMode() == soft3d::MainUIDlg::MainMenu);
    engine.ActivateMenuDialog(3);
    auto* help = static_cast<soft3d::HelpDlg*>(engine.GetUiManager()->GetDialogRuntime(3));
    help->ShowStatistics();
    CHECK(help->HandleInput(1, static_cast<int>(soft3d::Key::Accept), 0) == 0);
    Click(engine, soft3d::Key::SoftRight);
    engine.GetContent().statistics.elapsedSeconds = 3661;
    CHECK(engine.RunFrame());
    const auto checkScore = [&](int32_t expectedTime) {
        CHECK(engine.RunFrame());
        soft3d::Dialog* help = engine.GetUiManager()->GetDialogRuntime(3);
        const soft3d::SdtElement& rank = help->GetData().states[2].elements[3];
        const soft3d::SdtVisual* visual = help->GetVisual(rank.visualIndex);
        const soft3d::SdtAnimationKey* key = help->GetKey(2, 3, expectedTime);
        CHECK(visual != nullptr && !visual->hidden && key != nullptr);
        CHECK(visual->x == static_cast<int16_t>(key->x) &&
              visual->y == static_cast<int16_t>(key->y));
    };
    engine.GetContent().statistics = {4, 6, 0, 20, 5, 10};
    checkScore(1);
    engine.GetContent().statistics = {0, 0, 18900, 0, 0, 30};
    checkScore(1);
    engine.GetContent().statistics = {0, 0, 18000, 0, 0, 30};
    checkScore(0);

    engine.ActivateMenuDialog(4);
    RunFrames(engine, 2);
    Click(engine, soft3d::Key::Accept);
    CHECK(newGames == 1);
    CHECK(engine.GetUiManager()->GetDialogRuntime(6)->IsActive());
    CHECK(lastOptions.weapon == 0 && lastOptions.outfit == 0);

    engine.GetConfiguration().unlocks.newGameOptions = 1;
    engine.ShowMainMenu(6);
    Click(engine, soft3d::Key::Accept);
    CHECK(engine.GetMainMenu()->GetMode() == soft3d::MainUIDlg::NewGameOptions);
    const auto nextOption = static_cast<soft3d::Key>(engine.GetControlMap().GetPrimaryBinding(2));
    Click(engine, nextOption);
    Click(engine, nextOption);
    CHECK(engine.GetMainMenu()->GetSelection() == 2);
    Click(engine, soft3d::Key::Accept);
    CHECK(newGames == 2);
    CHECK(engine.GetMainMenu()->GetMode() == soft3d::MainUIDlg::MainMenu);

    engine.GetGameUi()->OpenMenu();
    RunFrames(engine, 12);
    CHECK(engine.GetGameUi()->GetMode() == 1);
    Click(engine, soft3d::Key::Right);
    CHECK(engine.GetGameUi()->GetSelection() == 3);
    Click(engine, soft3d::Key::Accept);
    CHECK(engine.GetGameUi()->GetMode() == 5);
    Click(engine, soft3d::Key::Down);
    CHECK(engine.GetAudioManager().GetDevice().GetMasterVolume() == 8);
    const auto gameUiNext = static_cast<soft3d::Key>(engine.GetControlMap().GetPrimaryBinding(2));
    const auto gameUiPrevious = static_cast<soft3d::Key>(engine.GetControlMap().GetPrimaryBinding(1));
    Click(engine, gameUiNext);
    Click(engine, gameUiNext);
    CHECK(engine.GetGameUi()->GetSelection() == 2);
    Click(engine, gameUiPrevious);
    CHECK(engine.GetGameUi()->GetSelection() == 1);
    Click(engine, soft3d::Key::Accept);
    CHECK(engine.GetGameUi()->GetMode() == 7);
    CHECK(engine.GetControlMap().GetBinding(1) == 9);
    const auto changeBinding = static_cast<soft3d::Key>(engine.GetControlMap().GetPrimaryBinding(4));
    Click(engine, changeBinding);
    CHECK(engine.GetControlMap().GetBinding(1) == 10);
    Click(engine, soft3d::Key::SoftRight);
    CHECK(engine.GetGameUi()->GetMode() == 5);
    CHECK(engine.GetGameUi()->GetSelection() == 1);
    Click(engine, gameUiNext);
    Click(engine, gameUiNext);
    CHECK(engine.GetGameUi()->GetSelection() == 3);
    Click(engine, soft3d::Key::Accept);
    CHECK(engine.GetGameUi()->GetMode() == 9);
    Click(engine, soft3d::Key::SoftLeft);
    CHECK(engine.GetGameUi()->GetMode() == 9);
    CHECK(exits == 1);
    Click(engine, soft3d::Key::SoftRight);
    CHECK(engine.GetGameUi()->GetMode() == 5);
    CHECK(engine.GetGameUi()->GetSelection() == 3);
    Click(engine, soft3d::Key::SoftRight);
    CHECK(engine.GetGameUi()->GetMode() == 1);
    Click(engine, soft3d::Key::SoftRight);
    RunFrames(engine, 12);
    CHECK(!engine.GetGameUi()->IsMenuOpen());

    engine.GetContent().inventory[0] = 1;
    engine.GetGameUi()->OpenMenu();
    RunFrames(engine, 12);
    Click(engine, soft3d::Key::Accept);
    CHECK(engine.GetGameUi()->GetMode() == 2);
    Click(engine, soft3d::Key::Accept);
    CHECK(engine.GetGameUi()->GetMode() == 10);
    Click(engine, soft3d::Key::Right);
    Click(engine, soft3d::Key::Accept);
    CHECK(engine.GetGameUi()->GetMode() == 6);
    Click(engine, soft3d::Key::SoftRight);
    CHECK(engine.GetGameUi()->GetMode() == 2);
    Click(engine, soft3d::Key::SoftRight);
    Click(engine, soft3d::Key::SoftRight);
    RunFrames(engine, 12);

    engine.GetGameUi()->OpenMenu();
    RunFrames(engine, 12);
    Click(engine, soft3d::Key::Left);
    Click(engine, soft3d::Key::Accept);
    CHECK(engine.GetGameUi()->GetMode() == 3);
    CHECK(engine.RunFrame());
    CHECK(mapFrames > 0);
    Click(engine, soft3d::Key::SoftRight);
    RunFrames(engine, 12);

    engine.ShowMainMenu(0);
    Click(engine, soft3d::Key::Accept);
    CHECK(engine.GetUiManager()->GetDialogRuntime(5)->IsActive());
    auto& slot = engine.GetSaveSlots()[0];
    slot.words[5] = 1234;
    slot.words[9] = 0;
    soft3d::Dialog* load = engine.GetUiManager()->GetDialogRuntime(5);
    load->Render(0);
    const uint32_t loadSaveNumber = PresentHash(engine);
    slot.words[9] = 5678;
    load->Render(0);
    CHECK(PresentHash(engine) == loadSaveNumber);
    slot.words[5] = 1235;
    load->Render(0);
    CHECK(PresentHash(engine) != loadSaveNumber);
    slot.words[5] = 1234;
    CHECK(std::filesystem::remove(directory.path / "slot1.sav"));
    Click(engine, soft3d::Key::Accept);
    CHECK(loadedSlot == 0 && load->IsActive());
    CreateSlot(directory, 1, 1, 1234);
    loadSucceeds = false;
    Click(engine, soft3d::Key::Accept);
    CHECK(loadedSlot == 1 && !load->IsActive());
    engine.ActivateMenuDialog(5);
    loadSucceeds = true;
    Click(engine, soft3d::Key::Accept);
    CHECK(loadedSlot == 1);
    CHECK(engine.GetUiManager()->GetDialogRuntime(6)->IsActive());

    auto* gameUi = engine.GetGameUi();
    gameUi->OpenSaveMenu();
    slot.words[9] = 0;
    gameUi->Render(0);
    const uint32_t gameSaveNumber = PresentHash(engine);
    slot.words[9] = 5678;
    gameUi->Render(0);
    CHECK(PresentHash(engine) == gameSaveNumber);
    slot.words[5] = 1235;
    gameUi->Render(0);
    CHECK(PresentHash(engine) != gameSaveNumber);
    Click(engine, soft3d::Key::Accept);
    Click(engine, soft3d::Key::Accept);
    CHECK(engine.RunFrame());
    CHECK(saveCalls == 0);
    CHECK(engine.RunFrame());
    CHECK(saveCalls == 1 && savedSlot == 1);
    Click(engine, soft3d::Key::SoftRight);
    CHECK(!gameUi->IsMenuOpen() && gameUi->GetMode() == -1);
    CHECK(gameUi->GetSelection() == 0 && !gameUi->IsDirectMap());
    CHECK(engine.IsPrepareEnabled());

    engine.SetControlOrientation(2);
    engine.GetConfiguration().controlBindings[1] = 12;
    engine.SetVibrationEnabled(true);
    engine.GetConfiguration().unlocks.extraWeapon0 = 1;
    engine.GetConfiguration().unlocks.extraWeapon1 = 1;
    engine.GetConfiguration().unlocks.newGameOptions = 1;
    engine.SaveGameState();
    engine.GetConfiguration() = soft3d::GameConfiguration{};
    engine.LoadGameState();
    CHECK(engine.GetConfiguration().controlBindings[1] == 12);
    CHECK(engine.GetControlMap().GetPrimaryBinding(1) == 14);
    CHECK(engine.GetControlMap().GetOrientation() == 2);
    CHECK(engine.GetConfiguration().masterVolume == 8);
    CHECK(engine.GetConfiguration().vibrationEnabled == 1);
    CHECK(engine.GetConfiguration().unlocks.models[1] == 1);
    CHECK(engine.GetConfiguration().unlocks.documents[1] == 1);
    CHECK(engine.GetConfiguration().unlocks.photos[1] == 1);
    CHECK(engine.GetConfiguration().unlocks.extraWeapon0 == 1);
    CHECK(engine.GetConfiguration().unlocks.extraWeapon1 == 1);
    CHECK(engine.GetConfiguration().unlocks.newGameOptions == 1);
    CHECK(std::filesystem::file_size(directory.path / "config.sdt") == 1252);

    soft3d::EngineConfig restartConfig;
    restartConfig.width = 320;
    restartConfig.height = 240;
    restartConfig.videoBackend = std::make_unique<soft3d::platform::DummyVideoBackend>();
    soft3d::GameEngine restarted(std::move(restartConfig));
    restarted.SetPersistenceDirectory(Wide(directory.path.string()));
    restarted.SetControlOrientation(2);
    restarted.LoadGameState();
    CHECK(restarted.GetConfiguration().controlBindings[1] == 12);
    CHECK(restarted.GetControlMap().GetPrimaryBinding(1) == 14);
    CHECK(restarted.GetConfiguration().masterVolume == 8);
    CHECK(restarted.GetConfiguration().unlocks.extraWeapon0 == 1);
    CHECK(restarted.GetConfiguration().unlocks.extraWeapon1 == 1);
    CHECK(restarted.GetConfiguration().unlocks.newGameOptions == 1);
    for (const auto& saveSlot : restarted.GetSaveSlots()) {
        CHECK(!saveSlot.present);
        CHECK(saveSlot.words == soft3d::SaveSlotInfo{}.words);
    }

    TemporaryDirectory emptyDirectory;
    soft3d::EngineConfig freshConfig;
    freshConfig.width = 320;
    freshConfig.height = 240;
    freshConfig.videoBackend = std::make_unique<soft3d::platform::DummyVideoBackend>();
    soft3d::GameEngine fresh(std::move(freshConfig));
    fresh.SetPersistenceDirectory(Wide(emptyDirectory.path.string()));
    fresh.SetControlOrientation(1);
    const auto freshBytes = soft3d::SerializeGameConfiguration(fresh.GetConfiguration());
    fresh.LoadGameState();
    CHECK(soft3d::SerializeGameConfiguration(fresh.GetConfiguration()) == freshBytes);
    CHECK(fresh.GetControlMap().GetPrimaryBinding(1) == 13);
    CHECK(!fresh.HasSaveSlots());
}

} // namespace

int main()
{
    try {
        TestConfigurationBytes();
        TemporaryDirectory directory;
        TestMenuFlow(directory);
    } catch (const std::exception& error) {
        std::cerr << error.what() << '\n';
        return 1;
    }
    std::cout << "Menu flow, concrete dialogs, and configuration tests passed\n";
    return 0;
}
