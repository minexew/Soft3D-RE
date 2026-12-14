#pragma once

#include "app/Movie.hpp"
#include "app/Trace.hpp"
#include "platform/sdl/SdlInput.hpp"
#include "soft3d/GameEngine.hpp"

#include <cstdint>
#include <filesystem>
#include <memory>
#include <optional>
#include <string>

namespace game {
class GameSI;
class Scene;
}

namespace soft3d::platform {
class SdlVideoBackend;
}

namespace app {

enum class DisplayOrientation {
    Automatic,
    Portrait,
    Landscape,
};

struct ApplicationConfig {
    int scale = 3;
    int maximumFrames = 0;
    std::string renderer = "auto";
    std::string resourceArchive;
    DisplayOrientation displayOrientation = DisplayOrientation::Automatic;
    bool enableAudio = true;
    bool showFps = false;
    bool startNewGame = false;
    int loadSlot = 0;
    std::string recordMovie;
    std::string playMovie;
    std::string traceFile;
    std::string replayDirectory;
    bool frameAdvance = false;
    std::optional<uint64_t> fastForwardTo;
    bool fastForwardToEnd = false;
    // PC display options (see SdlDisplaySettings).
    bool fullscreen = false;
    bool exclusiveFullscreen = false;
    int windowWidth = 0;
    int windowHeight = 0;
    bool integerScale = false;
    bool smoothFilter = false;
    bool vsync = true;
    // 3D render resolution. 0x0 = original 320x240; renderMatchScreen derives it from the
    // window/fullscreen size (widescreen on wide displays unless keepClassicAspect is set).
    int renderWidth = 0;
    int renderHeight = 0;
    bool renderMatchScreen = false;
    bool keepClassicAspect = false;
    int speedPercent = 100;   // 100 = original 17 FPS game speed
    int debugDay = 0;         // developer jump (same as the recovered debug console's day jump)
};

class Application {
public:
    explicit Application(ApplicationConfig config);
    ~Application();

    Application(const Application&) = delete;
    Application& operator=(const Application&) = delete;

    int Run();

private:
    bool InitializeVideo();
    void ResolveRenderSize(int& width, int& height) const;
    bool IsLandscapeDisplay() const;
    uint32_t MovieFrame() const;
    uint32_t NextMovieSeed();
    void StopRecording();
    void StopPlayback(bool interrupted);
    void UpdateFastForward(bool fastForwardHeld);
    void Shutdown();

    ApplicationConfig config;
    std::unique_ptr<game::GameSI> gameInterface;
    game::Scene* scene = nullptr;
    std::unique_ptr<soft3d::GameEngine> engine;
    soft3d::platform::SdlInput sdlInput;
    std::unique_ptr<MovieWriter> movieWriter;
    std::unique_ptr<MovieReader> movieReader;
    std::unique_ptr<TraceLog> traceLog;
    ResourceIdentity resourceIdentity;
    std::filesystem::path replayPersistencePath;
    soft3d::platform::SdlVideoBackend* video = nullptr;
    uint64_t currentFrame = 0;
    bool frameAdvance = false;
    bool stepFrame = false;
};

} // namespace app
