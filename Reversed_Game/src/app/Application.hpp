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
    bool IsLandscapeDisplay() const;
    uint32_t MovieFrame() const;
    uint32_t NextMovieSeed();
    void StopRecording();
    void StopPlayback(bool interrupted);
    void UpdateFrameLimiting(bool fastForwardHeld);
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
    uint64_t currentFrame = 0;
    bool frameAdvance = false;
    bool stepFrame = false;
};

} // namespace app
