#pragma once

#include "platform/PlatformServices.hpp"
#include "soft3d/AudioManager.hpp"
#include "soft3d/Camera.hpp"
#include "soft3d/EngineClock.hpp"
#include "soft3d/Input.hpp"
#include "soft3d/Renderable.hpp"
#include "soft3d/Renderer.hpp"
#include "soft3d/ScreenBlitter.hpp"
#include "soft3d/Trace.hpp"
#include "soft3d/VID_impl.hpp"
#include "soft3d/s3dBase.hpp"
#include "soft3d/s3dExit.hpp"
#include "soft3d/s3dMemInfo.hpp"
#include "soft3d/s3dResManager.hpp"

#include <cstdint>
#include <functional>
#include <memory>

namespace soft3d {

struct EngineConfig {
    // Logical (2D UI) canvas size; game code lays out menus and HUD in these units.
    int width = 320;
    int height = 240;
    // PC extension: 3D render/framebuffer size. Zero means "same as width/height".
    int renderWidth = 0;
    int renderHeight = 0;
    std::unique_ptr<EngineClock> clock;
    std::unique_ptr<VideoBackend> videoBackend;
    std::unique_ptr<AudioBackend> audioBackend;
    std::unique_ptr<platform::VibrationBackend> vibrationBackend;
    bool frameDrivenAudio = false;
};

class Engine : public s3dBase {
public:
    explicit Engine(EngineConfig config);
    ~Engine() override;

    virtual int Init() = 0;
    virtual void Shutdown() = 0;
    virtual void LoadGameState() = 0;
    virtual void SaveGameState() = 0;

    void Start();
    void Stop();
    virtual void Suspend();
    virtual void Resume();
    bool RunFrame();
    void StartGameEngineTimer(uint32_t targetFps);

    virtual void PreUpdate() = 0;
    virtual void PostUpdate() = 0;
    virtual void Update() = 0;
    virtual void PrepareRender() = 0;
    virtual void SubmitRenderables() = 0;
    virtual void PostRender() = 0;
    virtual void DrawFPS();

    RenderQueues& GetRenderQueues();
    Renderer& GetRenderer();
    Camera& GetCamera();
    s3dResManager& GetResourceManager();
    AudioManager& GetAudioManager();
    ScreenBlitter& GetScreenBlitter();
    VID_impl& GetVideo();
    Input& GetInput();
    uint32_t GetCurrentTime() const { return clock->NowMicroseconds(); }
    uint32_t NextRandomSeed();
    void SetRandomSeedSource(std::function<uint32_t()> source);
    uint32_t GetFrameIntervalMicroseconds() const;
    int32_t GetRealFps() const;
    void SetFpsDisplayEnabled(bool enabled);
    void SetPreUpdateEnabled(bool enabled);
    void SetPostUpdateEnabled(bool enabled);
    void SetSubmitEnabled(bool enabled);
    void SetPrepareEnabled(bool enabled);
    void SetFrameLimitingEnabled(bool enabled) { frameLimitingEnabled = enabled; }
    void SetTraceSink(TraceSink* sink) { traceSink = sink; }
    TraceSink* GetTraceSink() const { return traceSink; }
    uint64_t GetTraceFrame() const { return traceFrame; }
    bool IsRunning() const;
    bool IsPreUpdateEnabled() const { return preUpdateEnabled; }
    bool IsPrepareEnabled() const { return prepareEnabled; }
    // PC extension: scales the frame rate (and thus game speed); 100 = original 17 FPS.
    void SetSpeedPercent(uint32_t percent);
    int GetRenderWidth() const { return renderWidth; }
    int GetRenderHeight() const { return renderHeight; }

protected:
    void UpdateFrame();
    void RenderFrame();
    void LimitFrameRate();

    bool running = false;
    bool preUpdateEnabled = true;
    bool postUpdateEnabled = true;
    bool submitEnabled = true;
    bool prepareEnabled = true;
    bool renderEnabled = true;
    bool frameLimitingEnabled = true;
    uint32_t frameStart = 0;
    uint32_t previousFrameStart = 0;
    uint32_t targetFps = 0;
    int32_t realFps = 0;
    uint32_t frameIntervalMicroseconds = 0;
    uint32_t speedPercent = 100;
    bool fpsDisplayEnabled = false;
    std::function<uint32_t()> randomSeedSource;
    TraceSink* traceSink = nullptr;
    uint64_t traceFrame = 0;
    std::unique_ptr<EngineClock> clock;
    int width;
    int height;
    int renderWidth;
    int renderHeight;
    RenderQueues renderQueues;
    s3dResManager resourceManager;
    AudioManager audioManager;
    Input input;
    Renderer renderer;
    Camera camera;
    ScreenBlitter screenBlitter;
    s3dMemInfo memInfo;
    s3dExit exitState;
    VID_impl video;
    std::unique_ptr<platform::VibrationBackend> vibration;
};

} // namespace soft3d
