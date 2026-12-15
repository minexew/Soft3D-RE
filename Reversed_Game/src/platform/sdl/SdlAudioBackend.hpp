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
    int QueuedSamples() const override;

private:
    SDL_AudioStream* stream = nullptr;
    // Diagnostics (printed on Stop when S3D_AUDIO_DEBUG is set).
    int submitCount = 0;
    int starvedCount = 0;
    int minimumQueued = -1;
};

} // namespace soft3d::platform
