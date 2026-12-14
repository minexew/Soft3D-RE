#include "platform/sdl/SdlAudioBackend.hpp"

namespace soft3d::platform {

SdlAudioBackend::~SdlAudioBackend()
{
    Stop();
}

bool SdlAudioBackend::Start(int sampleRate, int channels)
{
    if (stream != nullptr) {
        return true;
    }
    if (!SDL_InitSubSystem(SDL_INIT_AUDIO)) {
        return false;
    }

    SDL_AudioSpec specification{};
    specification.format = SDL_AUDIO_S16;
    specification.channels = channels;
    specification.freq = sampleRate;
    stream = SDL_OpenAudioDeviceStream(SDL_AUDIO_DEVICE_DEFAULT_PLAYBACK, &specification,
                                       nullptr, nullptr);
    if (stream == nullptr) {
        SDL_QuitSubSystem(SDL_INIT_AUDIO);
        return false;
    }
    if (!SDL_ResumeAudioStreamDevice(stream)) {
        Stop();
        return false;
    }
    return true;
}

void SdlAudioBackend::Stop()
{
    if (stream != nullptr && SDL_getenv("S3D_AUDIO_DEBUG") != nullptr) {
        SDL_Log("audio: %d submits, %d starved (queue empty before submit), min queue %d samples",
                submitCount, starvedCount, minimumQueued < 0 ? 0 : minimumQueued);
    }
    if (stream != nullptr) {
        SDL_DestroyAudioStream(stream);
        stream = nullptr;
        SDL_QuitSubSystem(SDL_INIT_AUDIO);
    }
}

bool SdlAudioBackend::Submit(const int16_t* samples, std::size_t sampleCount)
{
    if (stream != nullptr) {
        const int queued = SDL_GetAudioStreamQueued(stream);
        if (submitCount > 4) {   // ignore the initial fill
            if (queued == 0) ++starvedCount;
            if (minimumQueued < 0 || queued / 2 < minimumQueued) minimumQueued = queued / 2;
        }
        ++submitCount;
    }
    return stream != nullptr && SDL_PutAudioStreamData(
        stream, samples, static_cast<int>(sampleCount * sizeof(int16_t)));
}

bool SdlAudioBackend::ClearQueuedAudio()
{
    return stream != nullptr && SDL_ClearAudioStream(stream);
}

int SdlAudioBackend::QueuedSamples() const
{
    if (stream == nullptr || SDL_getenv("S3D_AUDIO_LEGACY") != nullptr) {
        return -1;   // legacy fixed 25 ms pacing (diagnostic comparison)
    }
    const int bytes = SDL_GetAudioStreamQueued(stream);
    return bytes < 0 ? -1 : bytes / static_cast<int>(sizeof(int16_t));
}

} // namespace soft3d::platform
