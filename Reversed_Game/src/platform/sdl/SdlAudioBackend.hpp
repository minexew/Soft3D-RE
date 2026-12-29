#pragma once

#include "soft3d/AudioDevice.hpp"

#include <SDL3/SDL.h>

namespace soft3d::platform {

class SdlAudioBackend final : public AudioBackend {
public:
    SdlAudioBackend() = default;
    ~SdlAudioBackend() override;

    bool Start(int sampleRate, int channels) override;
    void Stop() override;
    bool Submit(const int16_t* samples, std::size_t sampleCount) override;
    bool ClearQueuedAudio() override;

private:
    SDL_AudioStream* stream = nullptr;
#ifdef _WIN32
    bool wasapiPrebuffer = false;
    bool playbackResumed = false;
    int prebufferTargetBytes = 0;
    int pendingBytes = 0;
#endif
};

} // namespace soft3d::platform
