#include "platform/sdl/SdlVideoBackend.hpp"

#include <algorithm>
#include <iostream>
#include <utility>

namespace soft3d::platform {

void RestoreLandscapeFrame(const uint32_t* source, int width, int height,
                           int controlOrientation, uint32_t* destination)
{
    for (int y = 0; y < height; ++y) {
        for (int x = 0; x < width; ++x) {
            const int sourceIndex = controlOrientation == 2
                ? height * x + (height - 1 - y)
                : height * (width - 1 - x) + y;
            destination[y * width + x] = source[sourceIndex];
        }
    }
}

SdlVideoBackend::SdlVideoBackend(int windowScale, std::string rendererName, bool landscapeDisplay,
                                 SdlDisplaySettings display)
    : scale(windowScale)
    , displaySettings(display)
    , requestedRenderer(std::move(rendererName))
    , landscape(landscapeDisplay)
{
}

SdlVideoBackend::~SdlVideoBackend()
{
    Stop();
    if (window != nullptr) {
        SDL_DestroyWindow(window);
        window = nullptr;
    }
}

void SdlVideoBackend::SetControlOrientationSource(ControlOrientationSource source)
{
    controlOrientationSource = std::move(source);
}

void SdlVideoBackend::SetLandscapeSource(LandscapeSource source)
{
    landscapeSource = std::move(source);
}

bool SdlVideoBackend::Start(int width, int height)
{
    if (frameTexture != nullptr) {
        return true;
    }
    presentationWidth = height;
    sourceWidth = width;
    sourceHeight = height;
    if (window == nullptr) {
        const int displayWidth = landscape ? width : height;
        const int displayHeight = landscape ? height : width;
        int windowWidth = displaySettings.width;
        int windowHeight = displaySettings.height;
        if (!HasFixedWindowSize()) {
            DefaultWindowSize(displayWidth, displayHeight, windowWidth, windowHeight);
        }
        window = SDL_CreateWindow("7 Days: Salvation - Soft3D reconstruction",
                                  windowWidth, windowHeight,
                                  SDL_WINDOW_RESIZABLE | SDL_WINDOW_HIDDEN);
        if (window == nullptr) {
            std::cerr << "Window creation failed: " << SDL_GetError() << '\n';
            return false;
        }
        if (displaySettings.fullscreen) {
            ApplyFullscreen(true);
        }
        SDL_ShowWindow(window);
    }

    if (renderer == nullptr) {
        const char* requested = requestedRenderer == "auto" ? nullptr : requestedRenderer.c_str();
        renderer = SDL_CreateRenderer(window, requested);
        if (renderer == nullptr && requestedRenderer != "software") {
            std::cerr << "Requested renderer unavailable; trying SDL software renderer: "
                      << SDL_GetError() << '\n';
            renderer = SDL_CreateRenderer(window, "software");
        }
        if (renderer == nullptr) {
            std::cerr << "Renderer creation failed: " << SDL_GetError() << '\n';
            Stop();
            return false;
        }
    }
    SDL_SetRenderVSync(renderer, displaySettings.vsync ? 1 : 0);
    if (!ConfigureDisplay(landscape)) {
        Stop();
        return false;
    }
    return true;
}

bool SdlVideoBackend::ConfigureDisplay(bool landscapeDisplay)
{
    const int displayWidth = landscapeDisplay ? sourceWidth : sourceHeight;
    const int displayHeight = landscapeDisplay ? sourceHeight : sourceWidth;
    SDL_Texture* newTexture = SDL_CreateTexture(renderer, SDL_PIXELFORMAT_XRGB8888,
                                                SDL_TEXTUREACCESS_STREAMING,
                                                displayWidth, displayHeight);
    if (newTexture == nullptr) {
        std::cerr << "Framebuffer texture creation failed: " << SDL_GetError() << '\n';
        return false;
    }
    if (frameTexture != nullptr) {
        SDL_DestroyTexture(frameTexture);
    }
    frameTexture = newTexture;
    landscape = landscapeDisplay;
    SDL_SetTextureScaleMode(frameTexture, displaySettings.smoothFilter ? SDL_SCALEMODE_LINEAR
                                                                       : SDL_SCALEMODE_NEAREST);
    // Only the original scale-based window follows the portrait/landscape switch; a chosen
    // resolution or fullscreen keeps its size and letterboxes instead.
    if (!isFullscreen && !HasFixedWindowSize()) {
        int windowWidth = 0;
        int windowHeight = 0;
        DefaultWindowSize(displayWidth, displayHeight, windowWidth, windowHeight);
        SDL_SetWindowSize(window, windowWidth, windowHeight);
    }
    landscapeFrame.resize(landscape ? static_cast<std::size_t>(sourceWidth) * sourceHeight : 0);
    return SDL_SetRenderLogicalPresentation(renderer, displayWidth, displayHeight,
        displaySettings.integerScale ? SDL_LOGICAL_PRESENTATION_INTEGER_SCALE
                                     : SDL_LOGICAL_PRESENTATION_LETTERBOX);
}

bool SdlVideoBackend::HasFixedWindowSize() const
{
    return displaySettings.width > 0 && displaySettings.height > 0;
}

void SdlVideoBackend::DefaultWindowSize(int displayWidth, int displayHeight,
                                        int& width, int& height) const
{
    // Original 320x240 framebuffer: integer window scale. High-resolution framebuffer: one
    // window pixel per frame pixel, shrunk to fit the desktop.
    if (displayWidth * displayHeight <= 320 * 240) {
        width = displayWidth * scale;
        height = displayHeight * scale;
        return;
    }
    width = displayWidth;
    height = displayHeight;
    SDL_Rect usable{};
    const SDL_DisplayID displayId = window != nullptr ? SDL_GetDisplayForWindow(window)
                                                      : SDL_GetPrimaryDisplay();
    if (SDL_GetDisplayUsableBounds(displayId, &usable) && usable.w > 0 && usable.h > 0) {
        const int maximumWidth = usable.w * 9 / 10;
        const int maximumHeight = usable.h * 9 / 10;
        if (width > maximumWidth || height > maximumHeight) {
            const double factor = std::min(static_cast<double>(maximumWidth) / width,
                                           static_cast<double>(maximumHeight) / height);
            width = static_cast<int>(width * factor);
            height = static_cast<int>(height * factor);
        }
    }
}

bool SdlVideoBackend::ApplyFullscreen(bool enable)
{
    if (window == nullptr) {
        return false;
    }
    if (enable && displaySettings.exclusiveFullscreen && HasFixedWindowSize()) {
        SDL_DisplayMode mode{};
        const SDL_DisplayID displayId = SDL_GetDisplayForWindow(window);
        if (SDL_GetClosestFullscreenDisplayMode(displayId, displaySettings.width,
                                                displaySettings.height, 0.0f, true, &mode)) {
            SDL_SetWindowFullscreenMode(window, &mode);
        } else {
            std::cerr << "No matching display mode; using desktop fullscreen: "
                      << SDL_GetError() << '\n';
            SDL_SetWindowFullscreenMode(window, nullptr);
        }
    } else if (enable) {
        SDL_SetWindowFullscreenMode(window, nullptr);   // borderless at desktop resolution
    }
    if (!SDL_SetWindowFullscreen(window, enable)) {
        std::cerr << "Fullscreen change failed: " << SDL_GetError() << '\n';
        return false;
    }
    isFullscreen = enable;
    if (enable) {
        SDL_HideCursor();
    } else {
        SDL_ShowCursor();
    }
    return true;
}

void SdlVideoBackend::ToggleFullscreen()
{
    const bool wasFullscreen = isFullscreen;
    if (ApplyFullscreen(!wasFullscreen) && wasFullscreen && frameTexture != nullptr) {
        SDL_SyncWindow(window);
        if (!HasFixedWindowSize()) {
            const int displayWidth = landscape ? sourceWidth : sourceHeight;
            const int displayHeight = landscape ? sourceHeight : sourceWidth;
            int windowWidth = 0;
            int windowHeight = 0;
            DefaultWindowSize(displayWidth, displayHeight, windowWidth, windowHeight);
            SDL_SetWindowSize(window, windowWidth, windowHeight);
        }
    }
}

void SdlVideoBackend::Stop()
{
    if (frameTexture != nullptr) {
        SDL_DestroyTexture(frameTexture);
        frameTexture = nullptr;
    }
    if (renderer != nullptr) {
        SDL_DestroyRenderer(renderer);
        renderer = nullptr;
    }
}

int SdlVideoBackend::BeginUpdate(VideoBufferInfo&)
{
    return frameTexture != nullptr ? 0 : -1;
}

bool SdlVideoBackend::EndUpdate(const VideoBufferInfo& buffer)
{
    if (landscapeSource && landscapeSource() != landscape && !ConfigureDisplay(!landscape)) {
        pendingText.clear();
        return false;
    }
    const uint32_t* pixels = buffer.address;
    int uploadWidth = presentationWidth;
    if (landscape) {
        const int controlOrientation = controlOrientationSource ? controlOrientationSource() : 1;
        RestoreLandscapeFrame(buffer.address, sourceWidth, sourceHeight,
                              controlOrientation, landscapeFrame.data());
        pixels = landscapeFrame.data();
        uploadWidth = sourceWidth;
    }
    bool updated = SDL_UpdateTexture(frameTexture, nullptr, pixels,
                                     uploadWidth * static_cast<int>(sizeof(uint32_t))) &&
                   SDL_RenderClear(renderer) &&
                   SDL_RenderTexture(renderer, frameTexture, nullptr, nullptr);
    if (!updated) {
        pendingText.clear();
        return false;
    }
    for (const SdlDrawTextRequest& text : pendingText) {
        updated = SDL_RenderDebugText(renderer, text.x, text.y, text.text.c_str()) && updated;
    }
    pendingText.clear();
    return SDL_RenderPresent(renderer) && updated;
}

void SdlVideoBackend::DrawText(std::u16string_view text, int x, int y)
{
    std::string narrow;
    narrow.reserve(text.size());
    for (char16_t character : text) {
        narrow.push_back(character <= 0x7f ? static_cast<char>(character) : '?');
    }
    pendingText.push_back({std::move(narrow),
                           static_cast<float>(landscape ? x : sourceWidth - 1 - x),
                           static_cast<float>(y)});
}

const char* SdlVideoBackend::GetName() const
{
    return renderer != nullptr ? SDL_GetRendererName(renderer) : "not started";
}

} // namespace soft3d::platform
