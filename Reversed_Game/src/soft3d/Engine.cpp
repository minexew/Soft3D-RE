#include "soft3d/Engine.hpp"

#include "platform/SystemClock.hpp"
#include "soft3d/s3dIO.hpp"

namespace soft3d {

Engine::Engine(EngineConfig config)
    : clock(std::move(config.clock))
    , width(config.width)
    , height(config.height)
    , renderWidth(config.renderWidth > 0 ? config.renderWidth : config.width)
    , renderHeight(config.renderHeight > 0 ? config.renderHeight : config.height)
    , audioManager(&resourceManager, std::move(config.audioBackend), config.frameDrivenAudio)
    , renderer(renderWidth, renderHeight)
    , camera(renderWidth, renderHeight, &renderer)
    , video(renderWidth, renderHeight, std::move(config.videoBackend))
    , vibration(config.vibrationBackend ? std::move(config.vibrationBackend)
                                       : std::make_unique<platform::UnsupportedVibrationBackend>())
{
    if (clock == nullptr) {
        clock = std::make_unique<platform::SystemClock>();
    }
    screenBlitter.SetTexture(renderer.GetCurrentTexture());
    screenBlitter.SetUiTransform(UiTransform::Fit(width, height, renderWidth, renderHeight));
    memInfo.SetEngine(this);
    exitState.SetEngine(this);
    frameStart = clock->NowMicroseconds();
}

Engine::~Engine()
{
    video.Stop();
}

void Engine::Start()
{
    if (!running) {
        video.Start();
        renderer.SetBackBufferPtr(video.GetBackBufferPtr());
        screenBlitter.SetTexture(renderer.GetCurrentTexture());
        running = true;
        input.ClearKey();
    }
}

void Engine::Stop()
{
    running = false;
}

void Engine::Suspend()
{
    if (running) {
        video.Stop();
        audioManager.Pause();
        running = false;
    }
}

void Engine::Resume()
{
    if (running) {
        video.Start();
        renderer.SetBackBufferPtr(video.GetBackBufferPtr());
        screenBlitter.SetTexture(renderer.GetCurrentTexture());
        audioManager.Resume();
        running = true;
    }
}

bool Engine::RunFrame()
{
    uint32_t* backBuffer = video.GetBackBufferPtr();
    if (backBuffer == nullptr) {
        return false;
    }
    if (traceSink != nullptr) {
        traceSink->OnFrameBegin(traceFrame);
    }
    renderer.SetBackBufferPtr(backBuffer);
    if (preUpdateEnabled) {
        PreUpdate();
    }
    UpdateFrame();
    if (submitEnabled) {
        SubmitRenderables();
    }
    if (prepareEnabled) {
        PrepareRender();
    }
    RenderFrame();
    if (postUpdateEnabled) {
        PostUpdate();
    }
    audioManager.Update();
    if (!video.Update()) {
        if (traceSink != nullptr) {
            traceSink->OnFrameEnd(traceFrame, false);
        }
        return false;
    }
    input.Update();
    if (frameLimitingEnabled) {
        LimitFrameRate();
    } else {
        previousFrameStart = clock->NowMicroseconds();
        frameStart = previousFrameStart;
    }
    if (traceSink != nullptr) {
        traceSink->OnFrameEnd(traceFrame, true);
    }
    ++traceFrame;
    return true;
}

void Engine::UpdateFrame()
{
    renderQueues.Clear();
    Update();
}

void Engine::RenderFrame()
{
    renderQueues.SortSceneQueues(false);
    renderQueues.RenderSceneQueues();
    renderQueues.RenderOverlayQueue();
    PostRender();
    if (renderEnabled) {
        renderer.Present();
    }
    if (fpsDisplayEnabled) {
        Engine::DrawFPS();
    }
}

void Engine::StartGameEngineTimer(uint32_t fps)
{
    targetFps = fps;
    frameIntervalMicroseconds = 1000000 / fps;
    if (speedPercent != 100) {
        frameIntervalMicroseconds = static_cast<uint32_t>(
            static_cast<uint64_t>(frameIntervalMicroseconds) * 100 / speedPercent);
    }
}

void Engine::SetSpeedPercent(uint32_t percent)
{
    speedPercent = percent < 25 ? 25 : (percent > 400 ? 400 : percent);
    if (targetFps != 0) {
        StartGameEngineTimer(targetFps);
    }
}

void Engine::SetPreUpdateEnabled(bool enabled)
{
    preUpdateEnabled = enabled;
}

void Engine::SetPostUpdateEnabled(bool enabled)
{
    postUpdateEnabled = enabled;
}

void Engine::SetSubmitEnabled(bool enabled)
{
    submitEnabled = enabled;
}

void Engine::SetPrepareEnabled(bool enabled)
{
    prepareEnabled = enabled;
}

void Engine::LimitFrameRate()
{
    previousFrameStart = clock->NowMicroseconds();
    const uint32_t elapsed = previousFrameStart - frameStart;
    if (static_cast<int32_t>(elapsed) >= 0 && elapsed < frameIntervalMicroseconds) {
        clock->SleepMicroseconds(frameIntervalMicroseconds - elapsed);
    }
    frameStart = clock->NowMicroseconds();
}

uint32_t Engine::NextRandomSeed()
{
    return randomSeedSource ? randomSeedSource() : GetCurrentTime();
}

void Engine::SetRandomSeedSource(std::function<uint32_t()> source)
{
    randomSeedSource = std::move(source);
}

void Engine::DrawFPS()
{
    char16_t text[10];
    WideSprintf(text, u"%d", realFps);
    video.DrawText(text, renderWidth - 20, 10);
}

RenderQueues& Engine::GetRenderQueues()
{
    return renderQueues;
}

Renderer& Engine::GetRenderer()
{
    return renderer;
}

Camera& Engine::GetCamera()
{
    return camera;
}

s3dResManager& Engine::GetResourceManager()
{
    return resourceManager;
}

AudioManager& Engine::GetAudioManager()
{
    return audioManager;
}

ScreenBlitter& Engine::GetScreenBlitter()
{
    return screenBlitter;
}

VID_impl& Engine::GetVideo()
{
    return video;
}

Input& Engine::GetInput()
{
    return input;
}

uint32_t Engine::GetFrameIntervalMicroseconds() const
{
    return frameIntervalMicroseconds;
}

int32_t Engine::GetRealFps() const
{
    return realFps;
}

void Engine::SetFpsDisplayEnabled(bool enabled)
{
    fpsDisplayEnabled = enabled;
}

bool Engine::IsRunning() const
{
    return running;
}

} // namespace soft3d
