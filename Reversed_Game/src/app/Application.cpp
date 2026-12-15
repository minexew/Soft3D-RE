#include "app/Application.hpp"

#include "game/GameSI.hpp"
#include "game/GameUiController.hpp"
#include "game/Scene.hpp"
#include "platform/dummy/DummyAudioBackend.hpp"
#include "platform/sdl/SdlAudioBackend.hpp"
#include "platform/sdl/SdlClock.hpp"
#include "platform/sdl/SdlInput.hpp"
#include "platform/sdl/SdlVideoBackend.hpp"
#include "platform/sdl/SdlVibrationBackend.hpp"
#include "soft3d/MenuDialogs.hpp"

#include <algorithm>
#include <atomic>
#include <chrono>
#include <filesystem>
#include <fstream>
#include <iostream>
#include <limits>
#include <system_error>
#include <utility>
#include <vector>

namespace app {
namespace {

constexpr int frameWidth = 320;    // logical UI canvas (original resolution)
constexpr int frameHeight = 240;
constexpr uint64_t maximumEmbeddedInputSize = 64 * 1024 * 1024;
constexpr int maximumRenderWidth = 3840;
constexpr int maximumRenderHeight = 2160;

std::string FindResourceArchive(const std::string& configured)
{
    if (!configured.empty()) {
        return configured;
    }

    std::filesystem::path executableArchive;
    if (const char* basePath = SDL_GetBasePath()) {
        executableArchive = std::filesystem::path(basePath) / "res.spk";
        if (std::filesystem::is_regular_file(executableArchive)) {
            return executableArchive.string();
        }
    }

    const std::filesystem::path candidates[] = {
        "res.spk",
        "../src/resources/res.spk",
        "Reversed_Game/src/resources/res.spk",
    };
    for (const auto& candidate : candidates) {
        if (std::filesystem::is_regular_file(candidate)) {
            return candidate.string();
        }
    }
    if (!executableArchive.empty()) {
        return executableArchive.string();
    }
    return candidates[1].string();
}

std::u16string WidePath(const std::filesystem::path& path)
{
#ifdef _WIN32
    const auto& native = path.native();
    return std::u16string(native.begin(), native.end());
#else
    const std::string native = path.string();
    return std::u16string(native.begin(), native.end());
#endif
}

std::filesystem::path PersistenceHostPath(const std::u16string& path)
{
#ifdef _WIN32
    return std::filesystem::path(path);
#else
    std::string native;
    native.reserve(path.size());
    for (char16_t character : path) {
        native.push_back(character == u'\\' ? '/' : static_cast<char>(character & 0xff));
    }
    return std::filesystem::path(native);
#endif
}

std::vector<uint8_t> ReadPersistenceFile(const std::filesystem::path& path)
{
    std::error_code error;
    const uint64_t size = std::filesystem::file_size(path, error);
    if (error || size > maximumEmbeddedInputSize) {
        throw std::runtime_error("Cannot embed save file: " + path.string());
    }
    std::ifstream input(path, std::ios::binary);
    if (!input) {
        throw std::runtime_error("Cannot read save file for movie: " + path.string());
    }
    std::vector<uint8_t> bytes(static_cast<std::size_t>(size));
    if (!bytes.empty()) {
        input.read(reinterpret_cast<char*>(bytes.data()), bytes.size());
    }
    if (!input || static_cast<uint64_t>(input.gcount()) != size) {
        throw std::runtime_error("Save file changed while creating movie: " + path.string());
    }
    return bytes;
}

std::vector<EmbeddedMovieFile> CapturePersistence(soft3d::GameEngine& engine)
{
    std::vector<EmbeddedMovieFile> files;
    const auto configuration = soft3d::SerializeGameConfiguration(engine.GetConfiguration());
    files.push_back({"config.sdt", {configuration.begin(), configuration.end()}});
    const std::filesystem::path registration =
        PersistenceHostPath(engine.PersistencePath(u"7days.bin"));
    std::error_code registrationError;
    if (std::filesystem::exists(registration, registrationError)) {
        if (!std::filesystem::is_regular_file(registration, registrationError) || registrationError) {
            throw std::runtime_error("Movie registration input is not a regular file: " +
                                     registration.string());
        }
        files.push_back({"7days.bin", ReadPersistenceFile(registration)});
    } else if (registrationError) {
        throw std::runtime_error("Cannot inspect registration file: " + registration.string());
    }
    for (int slot = 1; slot <= 3; ++slot) {
        const std::string stem = "slot" + std::to_string(slot) + ".sav";
        const std::string names[] = {stem, "spt/" + stem};
        const std::u16string engineNames[] = {
            std::u16string(stem.begin(), stem.end()),
            u"spt\\" + std::u16string(stem.begin(), stem.end()),
        };
        for (std::size_t index = 0; index < 2; ++index) {
            const std::filesystem::path path =
                PersistenceHostPath(engine.PersistencePath(engineNames[index].c_str()));
            std::error_code error;
            const bool exists = std::filesystem::exists(path, error);
            if (error) {
                throw std::runtime_error("Cannot inspect save file: " + path.string());
            }
            if (!exists) {
                continue;
            }
            if (!std::filesystem::is_regular_file(path, error) || error) {
                throw std::runtime_error("Movie save input is not a regular file: " + path.string());
            }
            files.push_back({names[index], ReadPersistenceFile(path)});
        }
    }
    return files;
}

std::filesystem::path CreateReplayDirectory(const std::string& configured)
{
    if (!configured.empty()) {
        const std::filesystem::path path(configured);
        std::error_code error;
        if (std::filesystem::exists(path, error)) {
            if (error || !std::filesystem::is_directory(path) || !std::filesystem::is_empty(path)) {
                throw std::runtime_error("Replay directory must be absent or empty: " + path.string());
            }
        } else {
            if (error || !std::filesystem::create_directories(path, error) || error) {
                throw std::runtime_error("Cannot create replay directory: " + path.string());
            }
        }
        return path;
    }

    static std::atomic<uint64_t> sequence{0};
    const auto timestamp = std::chrono::high_resolution_clock::now().time_since_epoch().count();
    const std::string prefix = "seven-days-replay-" + std::to_string(timestamp) + "-";
    for (unsigned attempt = 0; attempt < 100; ++attempt) {
        const std::filesystem::path path = std::filesystem::temp_directory_path() /
            (prefix + std::to_string(sequence.fetch_add(1)));
        std::error_code error;
        if (std::filesystem::create_directory(path, error)) {
            return path;
        }
        if (error) {
            throw std::runtime_error("Cannot allocate replay directory: " + error.message());
        }
    }
    throw std::runtime_error("Cannot allocate a unique replay directory");
}

void ExtractPersistence(const MovieHeader& header, const std::filesystem::path& directory)
{
    for (const EmbeddedMovieFile& embedded : header.files) {
        const std::filesystem::path path = directory / std::filesystem::path(embedded.name);
        std::error_code error;
        if (!embedded.bytes.empty() || embedded.name.find('/') != std::string::npos) {
            std::filesystem::create_directories(path.parent_path(), error);
        }
        if (error) {
            throw std::runtime_error("Cannot create replay save directory: " + path.parent_path().string());
        }
        std::ofstream output(path, std::ios::binary | std::ios::trunc);
        if (!output) {
            throw std::runtime_error("Cannot create replay file: " + path.string());
        }
        if (!embedded.bytes.empty()) {
            output.write(reinterpret_cast<const char*>(embedded.bytes.data()), embedded.bytes.size());
        }
        if (!output) {
            throw std::runtime_error("Cannot write replay file: " + path.string());
        }
    }
}

const char* StartModeName(MovieStartMode mode)
{
    switch (mode) {
    case MovieStartMode::Boot: return "boot";
    case MovieStartMode::NewGame: return "new game";
    case MovieStartMode::Save: return "save";
    }
    return "unknown";
}

} // namespace

Application::Application(ApplicationConfig applicationConfig)
    : config(std::move(applicationConfig))
{
}

Application::~Application()
{
    Shutdown();
}

int Application::Run()
{
    if (!SDL_Init(SDL_INIT_VIDEO | SDL_INIT_EVENTS)) {
        std::cerr << "SDL initialization failed: " << SDL_GetError() << '\n';
        return 1;
    }
    if (!InitializeVideo()) {
        Shutdown();
        return 1;
    }
    if (config.enableAudio && !engine->GetAudioManager().IsRunning()) {
        std::cerr << "Audio unavailable; continuing silently: " << SDL_GetError() << '\n';
    }

    const bool reportNewGame = config.startNewGame ||
        (movieReader != nullptr && movieReader->GetHeader().startMode == MovieStartMode::NewGame);
    const char* display = "automatic";
    if (config.displayOrientation == DisplayOrientation::Landscape) {
        display = "landscape";
    } else if (config.displayOrientation == DisplayOrientation::Portrait) {
        display = "portrait";
    }
    std::cout << "Renderer: " << engine->GetVideo().GetBackendName() << '\n'
              << "Framebuffer: " << engine->GetRenderWidth() << 'x' << engine->GetRenderHeight()
              << " (CPU), display: "
              << display << ", audio: "
              << (engine->GetAudioManager().IsRunning()
                      ? config.enableAudio ? "16 kHz mono" : "disabled (frame-driven logical audio)"
                      : "disabled")
              << '\n';

    bool running = true;
    bool suspended = false;
    bool fastForwardHeld = false;
    while (running && (config.maximumFrames == 0 ||
                       currentFrame < static_cast<uint64_t>(config.maximumFrames))) {
        SDL_Event event{};
        while (SDL_PollEvent(&event)) {
            if (event.type == SDL_EVENT_QUIT) {
                running = false;
            }
            // PC extension: F11 / Alt+Enter toggle fullscreen. Escape is translated to the right
            // soft key (pause menu / back) by SdlInput; quit through the game's Exit option or by
            // closing the window.
            const bool isKey = event.type == SDL_EVENT_KEY_DOWN || event.type == SDL_EVENT_KEY_UP;
            const bool altEnter = isKey && (event.key.mod & SDL_KMOD_ALT) != 0 &&
                (event.key.key == SDLK_RETURN || event.key.key == SDLK_KP_ENTER);
            if (isKey && (event.key.key == SDLK_F11 || altEnter)) {
                if (event.type == SDL_EVENT_KEY_DOWN && !event.key.repeat && video != nullptr) {
                    video->ToggleFullscreen();
                }
                continue;   // never forward Alt+Enter as the game's Accept key
            }
            if (event.type == SDL_EVENT_KEY_DOWN && event.key.repeat == 0) {
                if (event.key.key == SDLK_F6) {
                    frameAdvance = !frameAdvance;
                    stepFrame = false;
                    std::cout << "Frame advance: " << (frameAdvance ? "paused" : "running") << '\n';
                } else if (event.key.key == SDLK_F7 && frameAdvance) {
                    stepFrame = true;
                } else if (event.key.key == SDLK_F8) {
                    StopRecording();
                    StopPlayback(true);
                }
            }
            if (event.type == SDL_EVENT_KEY_DOWN && event.key.key == SDLK_TAB) {
                fastForwardHeld = true;
            } else if (event.type == SDL_EVENT_KEY_UP && event.key.key == SDLK_TAB) {
                fastForwardHeld = false;
            }
            if (event.type == SDL_EVENT_WINDOW_FOCUS_LOST) {
                engine->Suspend();
                suspended = true;
                fastForwardHeld = false;
            } else if (event.type == SDL_EVENT_WINDOW_FOCUS_GAINED) {
                engine->Start();
                engine->Resume();
                suspended = false;
            }
            if (movieReader == nullptr) {
                sdlInput.ProcessEvent(
                    engine->GetInput(), event,
                    IsLandscapeDisplay() ? engine->GetControlMap().GetOrientation() : 0);
            }
        }
        if (!running) {
            break;
        }
        if (suspended || (frameAdvance && !stepFrame)) {
            SDL_Delay(1);
            continue;
        }
        if (!engine->IsRunning()) {
            break;
        }

        bool replayingFrame = false;
        if (movieReader != nullptr) {
            if (!movieReader->PrepareFrame(MovieFrame())) {
                StopPlayback(false);
            } else {
                engine->GetInput().RestoreState(movieReader->GetPreparedInput());
                replayingFrame = true;
            }
        }
        if (movieWriter != nullptr) {
            movieWriter->WriteInput(MovieFrame(), engine->GetInput());
        }
        UpdateFastForward(fastForwardHeld);

        if (config.debugDay > 1 && currentFrame == 10 && scene != nullptr) {
            scene->UnloadLevel();
            scene->LoadDay(config.debugDay);
        }
        if (!engine->RunFrame()) {
            if (movieWriter != nullptr) {
                movieWriter->Abort();
            }
            std::cerr << "Frame presentation failed: " << SDL_GetError() << '\n';
            Shutdown();
            return 1;
        }
        if (replayingFrame) {
            movieReader->FinishFrame(MovieFrame());
        }
        if (traceLog != nullptr) {
            traceLog->CaptureScene(currentFrame, *scene);
        }
        ++currentFrame;
        stepFrame = false;
    }

    StopRecording();
    if (reportNewGame && scene != nullptr) {
        std::cout << "New game: day " << scene->GetDay() << ", map " << scene->GetMapId()
                  << ", progress " << scene->GetMapProgress() << '\n';
    }
    Shutdown();
    return 0;
}

void Application::ResolveRenderSize(int& width, int& height) const
{
    width = frameWidth;
    height = frameHeight;
    if (config.renderMatchScreen) {
        int screenWidth = config.windowWidth;
        int screenHeight = config.windowHeight;
        if (config.fullscreen && !(config.exclusiveFullscreen && screenWidth > 0 && screenHeight > 0)) {
            if (const SDL_DisplayMode* mode = SDL_GetDesktopDisplayMode(SDL_GetPrimaryDisplay())) {
                screenWidth = mode->w;
                screenHeight = mode->h;
            }
        }
        if (screenWidth <= 0 || screenHeight <= 0) {
            screenWidth = frameWidth * config.scale;
            screenHeight = frameHeight * config.scale;
        }
        width = screenWidth;
        height = screenHeight;
    } else if (config.renderWidth > 0 && config.renderHeight > 0) {
        width = config.renderWidth;
        height = config.renderHeight;
    }
    if (config.keepClassicAspect) {
        width = std::min(width, height * frameWidth / frameHeight);
        height = std::min(height, width * frameHeight / frameWidth);
    }
    // Never below the original canvas, keep within sane limits, and keep sizes even.
    width = std::clamp(width, frameWidth, maximumRenderWidth) & ~1;
    height = std::clamp(height, frameHeight, maximumRenderHeight) & ~1;
}

bool Application::InitializeVideo()
{
    config.resourceArchive = FindResourceArchive(config.resourceArchive);
    if (!config.recordMovie.empty() || !config.playMovie.empty()) {
        resourceIdentity = IdentifyResource(config.resourceArchive);
    }
    if (!config.playMovie.empty()) {
        movieReader = std::make_unique<MovieReader>(config.playMovie, resourceIdentity,
                                                    GetMovieSyncFlags(), GetMovieBuildIdentifier());
        for (const std::string& warning : movieReader->GetWarnings()) {
            std::cout << "Movie warning: " << warning << '\n';
        }
        replayPersistencePath = CreateReplayDirectory(config.replayDirectory);
        std::cout << "Replay persistence (isolated and retained): " << replayPersistencePath << '\n';
        ExtractPersistence(movieReader->GetHeader(), replayPersistencePath);
    }
    if (!config.traceFile.empty()) {
        traceLog = std::make_unique<TraceLog>(config.traceFile);
    }

    soft3d::EngineConfig engineConfig;
    engineConfig.width = frameWidth;
    engineConfig.height = frameHeight;
    ResolveRenderSize(engineConfig.renderWidth, engineConfig.renderHeight);
    engineConfig.clock = std::make_unique<soft3d::platform::SdlClock>();
    soft3d::platform::SdlDisplaySettings display;
    display.fullscreen = config.fullscreen;
    display.exclusiveFullscreen = config.exclusiveFullscreen;
    display.width = config.windowWidth;
    display.height = config.windowHeight;
    display.integerScale = config.integerScale;
    display.smoothFilter = config.smoothFilter;
    display.vsync = config.vsync;
    auto videoBackend = std::make_unique<soft3d::platform::SdlVideoBackend>(
        config.scale, config.renderer,
        config.displayOrientation == DisplayOrientation::Landscape, display);
    auto* sdlVideo = videoBackend.get();
    video = sdlVideo;
    engineConfig.videoBackend = std::move(videoBackend);
    engineConfig.vibrationBackend = std::make_unique<soft3d::platform::SdlVibrationBackend>();
    const bool movieActive = !config.recordMovie.empty() || !config.playMovie.empty();
    engineConfig.frameDrivenAudio = movieActive;
    if (config.enableAudio) {
        engineConfig.audioBackend = std::make_unique<soft3d::platform::SdlAudioBackend>();
    } else if (movieActive) {
        engineConfig.audioBackend = std::make_unique<soft3d::platform::DummyAudioBackend>();
    }
    engine = std::make_unique<soft3d::GameEngine>(std::move(engineConfig));
    engine->SetTraceSink(traceLog.get());
    if (!replayPersistencePath.empty()) {
        engine->SetPersistenceDirectory(WidePath(replayPersistencePath));
    }
    sdlVideo->SetControlOrientationSource([game = engine.get()] {
        return game->GetControlMap().GetOrientation();
    });
    sdlVideo->SetLandscapeSource([this] { return IsLandscapeDisplay(); });
    engine->SetFpsDisplayEnabled(config.showFps);
    std::vector<char16_t> resourceArchive(config.resourceArchive.size() + 1);
    soft3d::ConvertAsciiToWide(resourceArchive.data(), config.resourceArchive.c_str());
    engine->SetResourceArchive(resourceArchive.data());
    if (engine->Init() != 0) {
        std::cerr << "Game initialization failed using resources: " << config.resourceArchive << '\n';
        return false;
    }
    if (config.speedPercent != 100) {
        engine->SetSpeedPercent(static_cast<uint32_t>(config.speedPercent));
    }

    auto sceneOwner = std::make_unique<game::Scene>(*engine);
    scene = sceneOwner.get();
    const soft3d::result sceneStatus = sceneOwner->Initialize();
    if (sceneStatus != soft3d::S3D_OK) {
        std::cerr << "Scene initialization failed with Soft3D result " << sceneStatus << '\n';
        scene = nullptr;
        return false;
    }
    engine->SetSceneHost(std::move(sceneOwner));
    engine->SetAuthorizationHost(scene->GetLicense());
    gameInterface = std::make_unique<game::GameSI>();
    gameInterface->Bind({scene, scene->GetUnitManager(), scene->GetCameraController(),
                         scene->GetPlayer(), scene->GetGameUi(), scene->GetAudio(),
                         scene->GetResources(), scene->GetBsp(), scene->GetControlMap()});
    engine->SetScriptInterface(gameInterface.get());

    soft3d::GameplayHooks hooks;
    hooks.startNewGame = [this](const soft3d::NewGameOptions& options) {
        scene->StartNewGame(options);
    };
    hooks.loadGame = [this](int slot) {
        return scene->LoadSaveSlot(slot);
    };
    hooks.returnToMenu = [this] {
        scene->ReturnToMainMenu();
    };
    engine->SetGameplayHooks(std::move(hooks));
    scene->GetUiController()->InstallHooks();
    engine->LoadGameState();

    if (!config.recordMovie.empty()) {
        MovieHeader header;
        header.startMode = config.startNewGame ? MovieStartMode::NewGame
            : config.loadSlot != 0 ? MovieStartMode::Save : MovieStartMode::Boot;
        header.startSlot = static_cast<uint8_t>(config.loadSlot);
        header.initialRandomState = *scene->GetUnitManager()->GetRandomState();
        header.syncFlags = GetMovieSyncFlags();
        header.buildIdentifier = GetMovieBuildIdentifier();
        header.resource = resourceIdentity;
        header.files = CapturePersistence(*engine);
        movieWriter = std::make_unique<MovieWriter>(config.recordMovie, header);
        std::cout << "Recording movie: " << config.recordMovie << " ("
                  << StartModeName(header.startMode) << ")\n";
    }
    if (movieWriter != nullptr || movieReader != nullptr) {
        engine->SetRandomSeedSource([this] { return NextMovieSeed(); });
    }
    engine->Start();

    MovieStartMode startMode = config.startNewGame ? MovieStartMode::NewGame
        : config.loadSlot != 0 ? MovieStartMode::Save : MovieStartMode::Boot;
    soft3d::NewGameOptions newGameOptions;
    int startSlot = config.loadSlot;
    if (movieReader != nullptr) {
        (void)movieReader->PrepareFrame(0);
        const MovieHeader& header = movieReader->GetHeader();
        startMode = header.startMode;
        startSlot = header.startSlot;
        newGameOptions = header.newGameOptions;
        scene->GetUnitManager()->SetRandomSeed(header.initialRandomState);
        std::cout << "Playing movie: " << config.playMovie << " (" << StartModeName(startMode)
                  << "), resource SHA-256 " << FormatResourceHash(header.resource) << '\n';
    }
    if (startMode == MovieStartMode::NewGame) {
        engine->StartNewGame(newGameOptions);
    } else if (startMode == MovieStartMode::Save && !engine->LoadSaveSlot(startSlot)) {
        std::cerr << "Movie initial save could not be loaded: slot " << startSlot << '\n';
        return false;
    }
    frameAdvance = config.frameAdvance;
    if (traceLog != nullptr) {
        traceLog->CaptureScene(0, *scene, true);
    }
    return engine->IsRunning();
}

uint32_t Application::MovieFrame() const
{
    if (currentFrame > std::numeric_limits<uint32_t>::max()) {
        throw std::runtime_error("Movie frame index exceeds 32-bit format capacity");
    }
    return static_cast<uint32_t>(currentFrame);
}

uint32_t Application::NextMovieSeed()
{
    if (movieReader != nullptr) {
        return movieReader->TakeSeed(MovieFrame());
    }
    const uint32_t seed = engine->GetCurrentTime();
    if (movieWriter != nullptr) {
        movieWriter->WriteSeed(MovieFrame(), seed);
    }
    return seed;
}

void Application::StopRecording()
{
    if (movieWriter == nullptr) {
        return;
    }
    const uint32_t frames = MovieFrame();
    movieWriter->Finish(frames);
    movieWriter.reset();
    std::cout << "Recording finished: " << config.recordMovie << " (" << frames << " frames)\n";
}

void Application::StopPlayback(bool interrupted)
{
    if (movieReader == nullptr) {
        return;
    }
    const bool clean = movieReader->HasEndMarker();
    movieReader.reset();
    engine->GetInput().ClearKey();
    sdlInput.Clear();
    std::cout << (interrupted ? "Replay interrupted" : clean ? "Replay finished" : "Replay crash tail")
              << ": " << config.playMovie << " at frame " << currentFrame
              << "; manual control, engine still running\n";
}

void Application::UpdateFastForward(bool fastForwardHeld)
{
    const bool automatic = movieReader != nullptr &&
        (config.fastForwardToEnd ||
         (config.fastForwardTo && currentFrame < *config.fastForwardTo));
    const bool fastForwarding = fastForwardHeld || automatic;
    engine->SetFrameLimitingEnabled(!fastForwarding);
    engine->GetAudioManager().GetDevice().SetOutputSuppressed(fastForwarding);
}

bool Application::IsLandscapeDisplay() const
{
    if (config.displayOrientation == DisplayOrientation::Landscape) {
        return true;
    }
    if (config.displayOrientation == DisplayOrientation::Portrait) {
        return false;
    }
    return engine != nullptr && engine->GetMainMenu() != nullptr &&
           engine->GetMainMenu()->GetMode() != soft3d::MainUIDlg::Handedness;
}

void Application::Shutdown()
{
    if (movieWriter != nullptr) {
        movieWriter->Abort();
        movieWriter.reset();
    }
    movieReader.reset();
    video = nullptr;
    if (engine != nullptr) {
        engine->SetRandomSeedSource(nullptr);
        engine->SetTraceSink(nullptr);
        engine->SetScriptInterface(nullptr);
        engine->SetAuthorizationHost(nullptr);
        engine->GetVideo().Stop();
        engine->Shutdown();
        engine.reset();
        gameInterface.reset();
        scene = nullptr;
    }
    if (traceLog != nullptr) {
        traceLog->Close();
        traceLog.reset();
    }
    SDL_Quit();
}

} // namespace app
