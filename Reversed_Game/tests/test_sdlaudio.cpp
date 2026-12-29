#include "soft3d/AudioDevice.hpp"

#include <SDL3/SDL.h>

#define private public
#include "platform/sdl/SdlAudioBackend.hpp"
#undef private

#include <array>
#include <cstdint>
#include <iostream>
#include <stdexcept>
#include <string>

namespace {

void Check(bool condition, int line)
{
    if (!condition) {
        throw std::runtime_error("check failed at line " + std::to_string(line));
    }
}

#define CHECK(condition) Check((condition), __LINE__)

void TestImmediatePlayback(soft3d::platform::SdlAudioBackend& backend)
{
    const std::array<int16_t, soft3d::s3dAudioDevice::mixSampleCount> samples{};
    CHECK(!SDL_AudioStreamDevicePaused(backend.stream));
    CHECK(backend.Submit(samples.data(), samples.size()));
    CHECK(backend.ClearQueuedAudio());
    CHECK(SDL_GetAudioStreamQueued(backend.stream) == 0);
    CHECK(!SDL_AudioStreamDevicePaused(backend.stream));
}

#ifdef _WIN32
void TestWasapiPlayback(soft3d::platform::SdlAudioBackend& backend)
{
    constexpr int mixSamples = soft3d::s3dAudioDevice::mixSampleCount;
    constexpr int blockBytes = mixSamples * sizeof(int16_t);
    SDL_AudioSpec deviceSpecification{};
    int deviceSampleFrames = 0;
    CHECK(SDL_GetAudioDeviceFormat(SDL_GetAudioStreamDevice(backend.stream), &deviceSpecification,
                                   &deviceSampleFrames));
    CHECK(deviceSpecification.freq > 0);
    CHECK(deviceSampleFrames > 0);
    const int64_t periodSourceSamples =
        (static_cast<int64_t>(deviceSampleFrames) * soft3d::s3dAudioDevice::sampleRate +
         deviceSpecification.freq - 1) /
        deviceSpecification.freq;
    const int64_t requiredSamples = periodSourceSamples + mixSamples;
    const int targetBytes = static_cast<int>(
        (requiredSamples + mixSamples - 1) / mixSamples * blockBytes);
    const std::array<int16_t, mixSamples> samples{};

    CHECK(SDL_AudioStreamDevicePaused(backend.stream));
    int queuedBytes = 0;
    while (queuedBytes < targetBytes) {
        CHECK(backend.Submit(samples.data(), samples.size()));
        queuedBytes += blockBytes;
        if (queuedBytes < targetBytes) {
            CHECK(SDL_AudioStreamDevicePaused(backend.stream));
            CHECK(SDL_GetAudioStreamQueued(backend.stream) == queuedBytes);
        }
    }
    CHECK(!SDL_AudioStreamDevicePaused(backend.stream));

    CHECK(backend.ClearQueuedAudio());
    CHECK(SDL_AudioStreamDevicePaused(backend.stream));
    CHECK(SDL_GetAudioStreamQueued(backend.stream) == 0);
    CHECK(backend.Submit(samples.data(), samples.size()));
    CHECK(SDL_GetAudioStreamQueued(backend.stream) == blockBytes);
    CHECK(SDL_AudioStreamDevicePaused(backend.stream));
}
#endif

} // namespace

int main()
{
    try {
        soft3d::platform::SdlAudioBackend backend;
        CHECK(backend.Start(soft3d::s3dAudioDevice::sampleRate, 1));
        CHECK(backend.stream != nullptr);
        const char* driver = SDL_GetCurrentAudioDriver();
        CHECK(driver != nullptr);
        std::cout << "SDL audio driver: " << driver << '\n';
#ifdef _WIN32
        if (SDL_strcmp(driver, "wasapi") == 0) {
            TestWasapiPlayback(backend);
        } else {
            TestImmediatePlayback(backend);
        }
#else
        TestImmediatePlayback(backend);
#endif
        backend.Stop();
        SDL_Quit();
    } catch (const std::exception& error) {
        std::cerr << error.what() << '\n';
        return 1;
    }
    std::cout << "SDL audio backend tests passed\n";
    return 0;
}
