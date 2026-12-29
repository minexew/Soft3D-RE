#include "platform/sdl/SdlAudioBackend.hpp"

#ifdef _WIN32
namespace {

int WasapiPrebufferTargetBytes(SDL_AudioStream* stream, int sampleRate, int channels)
{
    constexpr int mixSamples = soft3d::s3dAudioDevice::mixSampleCount;
    int targetSamples = 3 * mixSamples;
    SDL_AudioSpec deviceSpecification{};
    int deviceSampleFrames = 0;
    if (SDL_GetAudioDeviceFormat(SDL_GetAudioStreamDevice(stream), &deviceSpecification,
                                 &deviceSampleFrames) &&
        deviceSpecification.freq > 0 && deviceSampleFrames > 0) {
        const int64_t periodSourceSamples =
            (static_cast<int64_t>(deviceSampleFrames) * sampleRate + deviceSpecification.freq - 1) /
            deviceSpecification.freq;
        const int64_t requiredSamples = periodSourceSamples + mixSamples;
        targetSamples = static_cast<int>(
            (requiredSamples + mixSamples - 1) / mixSamples * mixSamples);
    }
    return targetSamples * channels * static_cast<int>(sizeof(int16_t));
}

} // namespace
#endif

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
#ifdef _WIN32
    const char* driver = SDL_GetCurrentAudioDriver();
    wasapiPrebuffer = driver != nullptr && SDL_strcmp(driver, "wasapi") == 0;
    if (wasapiPrebuffer) {
        prebufferTargetBytes = WasapiPrebufferTargetBytes(stream, sampleRate, channels);
        pendingBytes = 0;
        playbackResumed = false;
        return true;
    }
#endif
    if (!SDL_ResumeAudioStreamDevice(stream)) {
        Stop();
        return false;
    }
    return true;
}

void SdlAudioBackend::Stop()
{
    if (stream != nullptr) {
        SDL_DestroyAudioStream(stream);
        stream = nullptr;
        SDL_QuitSubSystem(SDL_INIT_AUDIO);
    }
#ifdef _WIN32
    wasapiPrebuffer = false;
    playbackResumed = false;
    prebufferTargetBytes = 0;
    pendingBytes = 0;
#endif
}

bool SdlAudioBackend::Submit(const int16_t* samples, std::size_t sampleCount)
{
#ifdef _WIN32
    if (stream == nullptr) {
        return false;
    }
    const int byteCount = static_cast<int>(sampleCount * sizeof(int16_t));
    if (!SDL_PutAudioStreamData(stream, samples, byteCount)) {
        return false;
    }
    if (wasapiPrebuffer && !playbackResumed) {
        pendingBytes += byteCount;
        if (pendingBytes < prebufferTargetBytes) {
            return true;
        }
        if (!SDL_ResumeAudioStreamDevice(stream)) {
            return false;
        }
        playbackResumed = true;
    }
    return true;
#else
    return stream != nullptr && SDL_PutAudioStreamData(
        stream, samples, static_cast<int>(sampleCount * sizeof(int16_t)));
#endif
}

bool SdlAudioBackend::ClearQueuedAudio()
{
#ifdef _WIN32
    if (stream == nullptr) {
        return false;
    }
    if (wasapiPrebuffer) {
        if (!SDL_PauseAudioStreamDevice(stream) || !SDL_ClearAudioStream(stream)) {
            return false;
        }
        playbackResumed = false;
        pendingBytes = 0;
        return true;
    }
    return SDL_ClearAudioStream(stream);
#else
    return stream != nullptr && SDL_ClearAudioStream(stream);
#endif
}

} // namespace soft3d::platform
