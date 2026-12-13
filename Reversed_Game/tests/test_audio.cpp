#include "platform/dummy/DummyAudioBackend.hpp"
#include "soft3d/AudioData.hpp"
#include "soft3d/AudioDevice.hpp"
#include "soft3d/AudioManager.hpp"
#include "soft3d/SoundInstance.hpp"
#include "soft3d/s3dResManager.hpp"

#include <algorithm>
#include <array>
#include <chrono>
#include <cstdint>
#include <filesystem>
#include <functional>
#include <iostream>
#include <memory>
#include <stdexcept>
#include <string>
#include <thread>
#include <vector>

namespace {

void Check(bool condition, int line)
{
    if (!condition) {
        throw std::runtime_error("check failed at line " + std::to_string(line));
    }
}

#define CHECK(condition) Check((condition), __LINE__)

#ifndef SOFT3D_AUDIO_REVERSE_NIBBLE_ORDER
uint32_t HashPcm(const soft3d::AudioData& data)
{
    uint32_t hash = 2166136261U;
    for (uint32_t index = 0; index < data.GetPcmSampleCount(); ++index) {
        const uint16_t sample = static_cast<uint16_t>(data.GetPcmBuffer()[index]);
        hash = (hash ^ static_cast<uint8_t>(sample)) * 16777619U;
        hash = (hash ^ static_cast<uint8_t>(sample >> 8)) * 16777619U;
    }
    return hash;
}
#endif

void TestDirectMixingAndCompletion()
{
    soft3d::s3dAudioDevice device(nullptr);
    device.SetMasterVolume(255);
    device.SetVoiceVolumeMode(0, true);
    const std::array<int16_t, 4> pcm = {1000, -1000, 32767, -32768};
    device.StartVoice(pcm.data(), pcm.size(), 0, 128, false);
    CHECK(!device.IsVoiceFinished(0));
    CHECK(device.GetVoiceVolume(0) == 128);

    const auto& mixed = device.MixBlock();
    CHECK(mixed[0] == 500);
    CHECK(mixed[1] == -500);
    CHECK(mixed[2] == 16383);
    CHECK(mixed[3] == -16384);
    CHECK(std::all_of(mixed.begin() + 4, mixed.end(), [](int16_t sample) {
        return sample == 0;
    }));
    CHECK(device.IsVoiceFinished(0));
    CHECK(device.GetVoicePosition(0) == 4);
    CHECK(device.GetVoiceVolume(0) == 4096);

    device.StartVoice(pcm.data(), pcm.size(), 0, 255, false);
    CHECK(device.GetVoiceVolume(0) == 256);
    CHECK(device.MixBlock()[0] == 1000);
}

void TestNativeMixerDifferential()
{
    soft3d::s3dAudioDevice device(nullptr);
    device.SetMasterVolume(255);
    const std::array<int16_t, 4> directPcm = {1000, -1000, 32767, -32768};
    const std::array<int16_t, 4> shiftPcm = {1, 2, 3, 4};
    const std::array<int16_t, 1> skippedPcm = {999};
    const std::array<int16_t, 1> emptyPcm = {777};
    device.SetVoiceVolumeMode(0, true);
    device.StartVoice(directPcm.data(), directPcm.size(), 0, 128, false);
    device.StartVoice(shiftPcm.data(), shiftPcm.size(), 1, 127, false);
    device.SetVoiceVolumeMode(2, true);
    device.StartVoice(skippedPcm.data(), skippedPcm.size(), 2, 0, false);
    device.SetVoiceVolumeMode(3, true);
    device.StartVoice(emptyPcm.data(), 0, 3, 128, false);
    const auto& mixed = device.MixBlock();
    const std::array<int16_t, 4> expected = {889, -499, 16385, -16382};
    CHECK(std::equal(expected.begin(), expected.end(), mixed.begin()));
    CHECK(std::all_of(mixed.begin() + 4, mixed.end(), [](int16_t sample) { return sample == 0; }));
    uint32_t hash = 2166136261U;
    for (int16_t value : mixed) {
        const uint16_t sample = static_cast<uint16_t>(value);
        hash = (hash ^ static_cast<uint8_t>(sample)) * 16777619U;
        hash = (hash ^ static_cast<uint8_t>(sample >> 8)) * 16777619U;
    }
    CHECK(hash == 0x03c55681U);
    CHECK(device.GetVoicePosition(0) == 4);
    CHECK(device.GetVoicePosition(1) == 4);
    CHECK(device.GetVoicePosition(2) == 0);
    CHECK(device.GetVoicePosition(3) == 1);
    CHECK(device.IsVoiceFinished(3));
}

void TestShiftMixingLoopingAndSaturation()
{
    soft3d::s3dAudioDevice device(nullptr);
    device.SetMasterVolume(255);
    const std::array<int16_t, 4> pcm = {1, 2, 3, 4};
    device.StartVoice(pcm.data(), pcm.size(), 0, 127, false);
    const auto& shifted = device.MixBlock();
    CHECK(shifted[0] == 0);
    CHECK(shifted[1] == 1);
    CHECK(shifted[2] == 1);
    CHECK(shifted[3] == 2);

    const std::array<int16_t, 2> loopingPcm = {5, -5};
    device.StartVoice(loopingPcm.data(), loopingPcm.size(), 0, 255, true);
    const auto& looping = device.MixBlock();
    for (int index = 0; index < 6; ++index) {
        CHECK(looping[index] == (index % 2 == 0 ? 5 : -5));
    }
    CHECK(!device.IsVoiceFinished(0));
    CHECK(device.GetVoicePosition(0) == 0);
    CHECK(device.GetVoiceLooping(0));
    device.SetVoiceLooping(0, false);
    device.StopVoice(0);
    CHECK(device.IsVoiceFinished(0));
    CHECK(!device.GetVoiceLooping(0));
    device.StartVoice(loopingPcm.data(), loopingPcm.size(), 1, 255, true);
    device.StopVoice(1);
    CHECK(device.GetVoiceLooping(1));

    std::array<int16_t, 400> loud{};
    loud.fill(32767);
    for (int voice = 0; voice < 16; ++voice) {
        device.SetVoiceVolumeMode(voice, true);
        device.StartVoice(loud.data(), loud.size(), voice, 255, false);
    }
    const auto& saturated = device.MixBlock();
    CHECK(std::all_of(saturated.begin(), saturated.end(), [](int16_t sample) {
        return sample == 32767;
    }));

    loud.fill(-32768);
    for (int voice = 0; voice < 16; ++voice) {
        device.SetVoiceVolumeMode(voice, true);
        device.StartVoice(loud.data(), loud.size(), voice, 255, false);
    }
    const auto& negative = device.MixBlock();
    CHECK(std::all_of(negative.begin(), negative.end(), [](int16_t sample) {
        return sample == -32768;
    }));

    device.StartVoice(pcm.data(), pcm.size(), 0, 0, false);
    device.MixBlock();
    CHECK(!device.IsVoiceFinished(0));
    CHECK(device.GetVoicePosition(0) == 0);
    device.SetMasterVolume(127);
    CHECK(device.GetMasterVolume() == 128);
    device.StartVoice(pcm.data(), pcm.size(), 0, 255, false);
    CHECK(device.MixBlock()[1] == 1);
}

void TestFixedPointDistance()
{
    const soft3d::Vec3 origin{};
    CHECK(soft3d::CalculateFixedPointDistance(origin, origin) == 0);
    CHECK(soft3d::CalculateFixedPointDistance(origin, {3 << 16, 4 << 16, 0}) == 5 << 16);
    CHECK(soft3d::CalculateFixedPointDistance(origin, {10 << 16, 0, 0}) == 10 << 16);
    CHECK(soft3d::CalculateFixedPointDistance(origin, {1000 << 16, 0, 0}) == 1000 << 16);
    CHECK(soft3d::CalculateFixedPointDistance({-(3 << 16), -(4 << 16), 0}, origin) == 5 << 16);
    CHECK(soft3d::CalculateFixedPointDistance(origin, {0xb50000, 0, 0}) == 0xb50000);
    CHECK(soft3d::CalculateFixedPointDistance(origin, {0xb50001, 0, 0}) == 0xb50000);
    CHECK(soft3d::CalculateFixedPointDistance(origin, {0x16a0000, 0, 0}) == 0x16a0000);
    CHECK(soft3d::CalculateFixedPointDistance(origin, {INT32_MIN, 0, 0}) == 0);
}

void TestManagerWithRealAudio()
{
    const std::array<uint8_t, 1> shortInput = {0};
    std::array<int16_t, 2> shortPcm = {-1, -1};
    soft3d::DecodeSauAdpcm(shortInput.data(), shortInput.size(), shortPcm.data());
    CHECK(shortPcm[0] == 0 && shortPcm[1] == 0);

#ifndef SOFT3D_SPK_ENGLISH_LAYOUT
    soft3d::s3dResManager resources;
    const std::filesystem::path archive = SOFT3D_TEST_ARCHIVE;
    CHECK(soft3d::OpenGameResourceArchive(&resources, archive.u16string().c_str()) == soft3d::S3D_OK);
    soft3d::AudioManager manager(&resources, nullptr);

    manager.PlayMusic(u"7DaysPiano03", false);
    CHECK(!manager.IsVoiceFinished(0));
    bool audible = false;
    for (int block = 0; block < 10 && !audible; ++block) {
        const auto& mixed = manager.GetDevice().MixBlock();
        audible = std::any_of(mixed.begin(), mixed.end(), [](int16_t sample) {
            return sample != 0;
        });
    }
    CHECK(audible);

    auto* data = static_cast<soft3d::AudioData*>(resources.GetResource(
        soft3d::ResourceAudio, 3, u"7DaysPiano03", u".\\audio\\"));
    CHECK(data != nullptr);
#ifndef SOFT3D_AUDIO_REVERSE_NIBBLE_ORDER
    CHECK(HashPcm(*data) == 0x25cab805U);
#endif
    for (int voice = 1; voice < 16; ++voice) {
        CHECK(manager.PlaySound(data) == voice);
    }
    CHECK(manager.PlaySound(data) == -1);
    manager.StopVoice(7);
    CHECK(manager.PlaySound(data) == 7);
    manager.StopAllSounds();
    for (int voice = 0; voice < 16; ++voice) {
        CHECK(manager.IsVoiceFinished(voice));
    }
    auto* uiData = static_cast<soft3d::AudioData*>(resources.GetResource(
        soft3d::ResourceAudio, 3, u"ui_selectitem", u".\\audio\\"));
    CHECK(uiData != nullptr);
#ifndef SOFT3D_AUDIO_REVERSE_NIBBLE_ORDER
    CHECK(HashPcm(*uiData) == 0x900e2604U);
    CHECK(uiData->GetPcmBuffer()[uiData->GetPcmSampleCount() - 1] == 10);
#endif
    CHECK(manager.PlaySound(uiData) == 1);
    manager.StopAllSounds();

    manager.PlayMusic(u"7DaysPiano03", false, 4);
    const std::array<int, 5> fadeVolumes = {0, 192, 224, 224, 256};
    CHECK(manager.GetDevice().GetVoiceVolume(0) == fadeVolumes[0]);
    for (std::size_t index = 1; index < fadeVolumes.size(); ++index) {
        manager.Update();
        CHECK(manager.GetDevice().GetVoiceVolume(0) == fadeVolumes[index]);
    }
    manager.StopMusic(2);
    const std::array<int, 5> fadeOutVolumes = {256, 224, 0, 256, 256};
    CHECK(manager.GetDevice().GetVoiceVolume(0) == fadeOutVolumes[0]);
    for (std::size_t index = 1; index < fadeOutVolumes.size(); ++index) {
        manager.Update();
        CHECK(manager.GetDevice().GetVoiceVolume(0) == fadeOutVolumes[index]);
    }
    CHECK(!manager.IsVoiceFinished(0));
    manager.StopMusic();
    CHECK(manager.IsVoiceFinished(0));

    manager.SetGlobalVolume(0);
    manager.PlayMusic(u"7DaysPiano03", false);
    CHECK(manager.IsVoiceFinished(0));
    CHECK(manager.PlaySound(data) == -1);
    manager.SetGlobalVolume(255);
    CHECK(manager.GetDevice().GetMasterVolume() == 256);
#endif
}

void TestPositionalSoundWithRealAudio()
{
#ifndef SOFT3D_SPK_ENGLISH_LAYOUT
    soft3d::s3dResManager resources;
    const std::filesystem::path archive = SOFT3D_TEST_ARCHIVE;
    CHECK(soft3d::OpenGameResourceArchive(&resources, archive.u16string().c_str()) == soft3d::S3D_OK);
    auto* data = static_cast<soft3d::AudioData*>(resources.GetResource(
        soft3d::ResourceAudio, 3, u"7DaysPiano03", u".\\audio\\"));
    CHECK(data != nullptr);

    soft3d::AudioManager manager(&resources, nullptr);
    const int instanceIndex = manager.CreateSoundInstance(data, {}, false);
    CHECK(instanceIndex == 0);
    manager.Update();
    CHECK(!manager.IsVoiceFinished(1));

    manager.SetListenerPosition({10 << 16, 0, 0});
    manager.Update();
    CHECK(!manager.IsVoiceFinished(1));
    manager.SetListenerPosition({100 << 16, 0, 0});
    manager.Update();
    CHECK(manager.IsVoiceFinished(1));

    soft3d::SoundInstance external;
    external.Initialize(&manager, data, false, false);
    external.SetPosition({3 << 16, 4 << 16, 0});
    external.CalculateSpatialVolume();
    CHECK(external.GetDistance() == 5 << 16);
    CHECK(external.GetVolume() == 255);
    CHECK(manager.AddSoundInstance(&external) == 1);
    manager.Update();
    CHECK(external.IsActive());
    manager.ClearSoundInstances();
    CHECK(!external.IsActive());
#endif
}

void TestPositionalDisplacementWithRealAudio()
{
#ifndef SOFT3D_SPK_ENGLISH_LAYOUT
    soft3d::s3dResManager resources;
    const std::filesystem::path archive = SOFT3D_TEST_ARCHIVE;
    CHECK(soft3d::OpenGameResourceArchive(&resources, archive.u16string().c_str()) == soft3d::S3D_OK);
    auto* data = static_cast<soft3d::AudioData*>(resources.GetResource(
        soft3d::ResourceAudio, 3, u"7DaysPiano03", u".\\audio\\"));
    CHECK(data != nullptr);
    soft3d::AudioManager manager(&resources, nullptr);
    soft3d::SoundInstance distant;
    soft3d::SoundInstance closer;
    distant.Initialize(&manager, data, false, false);
    closer.Initialize(&manager, data, false, false);
    distant.SetPosition({10 << 16, 0, 0});
    closer.SetPosition({});
    distant.CalculateSpatialVolume();
    closer.CalculateSpatialVolume();
    CHECK(manager.AddSoundInstance(&distant) == 0);
    CHECK(manager.AddSoundInstance(&closer) == 1);
    manager.ScheduleSoundInstance(&distant);
    CHECK(distant.GetVoice() == 1);
    manager.ScheduleSoundInstance(&closer);
    CHECK(closer.GetVoice() == 2);
    CHECK(distant.GetVoice() == 1);
    CHECK(distant.IsActive() && closer.IsActive());
    manager.ScheduleSoundInstance(&closer);
    CHECK(closer.GetVoice() == 2 && distant.GetVoice() == 1);
    closer.SetPosition({200 << 16, 0, 0});
    closer.CalculateSpatialVolume();
    manager.Update();
    CHECK(!closer.IsActive());
    CHECK(closer.GetVoice() == -1 && closer.GetListIndex() == -1);
    CHECK(distant.GetVoice() == 1);
    manager.ClearSoundInstances();
#endif
}

bool WaitFor(const std::function<bool()>& predicate)
{
    const auto deadline = std::chrono::steady_clock::now() + std::chrono::seconds(2);
    while (std::chrono::steady_clock::now() < deadline) {
        if (predicate()) {
            return true;
        }
        std::this_thread::sleep_for(std::chrono::milliseconds(1));
    }
    return predicate();
}

void TestFrameDrivenBackend()
{
    auto backend = std::make_unique<soft3d::platform::DummyAudioBackend>();
    auto* dummy = backend.get();
    soft3d::s3dAudioDevice device(std::move(backend), true);
    std::array<int16_t, 1000> pcm{};
    pcm.fill(123);
    device.SetMasterVolume(255);
    device.StartVoice(pcm.data(), pcm.size(), 0, 255, false);
    CHECK(dummy->GetSubmittedSampleCount() == 0);
    CHECK(!device.IsVoiceFinished(0));

    device.Update();
    CHECK(dummy->GetSubmittedSampleCount() == 1200);
    CHECK(device.IsVoiceFinished(0));
    device.Pause();
    CHECK(dummy->GetStopCount() == 1);
    device.Update();
    CHECK(dummy->GetSubmittedSampleCount() == 1200);
    device.Resume();
    CHECK(dummy->GetStartCount() == 2);
    device.Update();
    CHECK(dummy->GetSubmittedSampleCount() == 2000);
    device.Update();
    CHECK(dummy->GetSubmittedSampleCount() == 3200);
}

void TestOutputSuppression()
{
    auto referenceBackend = std::make_unique<soft3d::platform::DummyAudioBackend>();
    auto* referenceDummy = referenceBackend.get();
    auto suppressedBackend = std::make_unique<soft3d::platform::DummyAudioBackend>();
    auto* suppressedDummy = suppressedBackend.get();
    soft3d::s3dAudioDevice reference(std::move(referenceBackend), true);
    soft3d::s3dAudioDevice suppressed(std::move(suppressedBackend), true);
    std::array<int16_t, 4600> pcm{};
    for (std::size_t index = 0; index < pcm.size(); ++index) {
        pcm[index] = static_cast<int16_t>(static_cast<int>(index % 2001) - 1000);
    }
    reference.SetMasterVolume(255);
    suppressed.SetMasterVolume(255);
    reference.StartVoice(pcm.data(), pcm.size(), 0, 255, false);
    suppressed.StartVoice(pcm.data(), pcm.size(), 0, 255, false);

    suppressed.SetOutputSuppressed(true);
    suppressed.SetOutputSuppressed(true);
    CHECK(suppressedDummy->GetClearCount() == 1);
    for (int frame = 0; frame < 3; ++frame) {
        reference.Update();
        suppressed.Update();
        CHECK(suppressed.GetVoicePosition(0) == reference.GetVoicePosition(0));
        CHECK(suppressed.IsVoiceFinished(0) == reference.IsVoiceFinished(0));
    }
    CHECK(reference.GetVoicePosition(0) == 3200);
    CHECK(referenceDummy->GetSubmittedSampleCount() == 3200);
    CHECK(suppressedDummy->GetSubmittedSampleCount() == 0);

    suppressed.SetOutputSuppressed(false);
    suppressed.SetOutputSuppressed(false);
    CHECK(suppressedDummy->GetClearCount() == 2);
    reference.Update();
    suppressed.Update();
    CHECK(reference.GetVoicePosition(0) == 4000);
    CHECK(suppressed.GetVoicePosition(0) == 4000);
    CHECK(!suppressed.IsVoiceFinished(0));
    CHECK(suppressedDummy->GetSubmittedSampleCount() == 800);
    CHECK(suppressedDummy->GetLastBlock() == referenceDummy->GetLastBlock());

    std::array<int16_t, 800> oneShot{};
    oneShot.fill(777);
    reference.StartVoice(oneShot.data(), oneShot.size(), 1, 255, false);
    suppressed.StartVoice(oneShot.data(), oneShot.size(), 1, 255, false);
    suppressed.SetOutputSuppressed(true);
    CHECK(suppressedDummy->GetClearCount() == 3);
    reference.Update();
    suppressed.Update();
    CHECK(reference.IsVoiceFinished(0) && reference.IsVoiceFinished(1));
    CHECK(suppressed.IsVoiceFinished(0) && suppressed.IsVoiceFinished(1));
    CHECK(suppressedDummy->GetSubmittedSampleCount() == 800);

    suppressed.SetOutputSuppressed(false);
    CHECK(suppressedDummy->GetClearCount() == 4);
    reference.Update();
    suppressed.Update();
    CHECK(suppressedDummy->GetSubmittedSampleCount() == 2000);
    const auto resumed = suppressedDummy->GetLastBlock();
    CHECK(resumed.size() == soft3d::s3dAudioDevice::mixSampleCount);
    CHECK(std::all_of(resumed.begin(), resumed.end(), [](int16_t sample) { return sample == 0; }));
    CHECK(resumed == referenceDummy->GetLastBlock());
}

void TestThreadedBackendLifecycle()
{
    auto backend = std::make_unique<soft3d::platform::DummyAudioBackend>();
    auto* dummy = backend.get();
    soft3d::s3dAudioDevice device(std::move(backend));
    CHECK(device.IsRunning());
    CHECK(dummy->GetStartCount() == 1);

    std::array<int16_t, 400> pcm{};
    pcm.fill(123);
    device.SetMasterVolume(255);
    device.StartVoice(pcm.data(), pcm.size(), 0, 255, true);
    CHECK(WaitFor([&] {
        const auto block = dummy->GetLastBlock();
        return dummy->GetSubmittedSampleCount() >= 800 && !block.empty() && block[0] == 123;
    }));

    device.SetOutputSuppressed(true);
    CHECK(dummy->GetClearCount() == 1);
    const uint64_t suppressedSamples = dummy->GetSubmittedSampleCount();
    std::this_thread::sleep_for(std::chrono::milliseconds(50));
    CHECK(dummy->GetSubmittedSampleCount() == suppressedSamples);
    device.SetOutputSuppressed(false);
    CHECK(dummy->GetClearCount() == 2);
    CHECK(WaitFor([&] { return dummy->GetSubmittedSampleCount() > suppressedSamples; }));

    device.Pause();
    CHECK(WaitFor([&] { return !dummy->IsRunning(); }));
    CHECK(dummy->GetStopCount() == 1);
    device.Pause();
    CHECK(dummy->GetStopCount() == 1);
    device.Resume();
    CHECK(WaitFor([&] { return dummy->IsRunning(); }));
    CHECK(dummy->GetStartCount() == 2);
    device.Stop();
    CHECK(!device.IsRunning());
    CHECK(!dummy->IsRunning());
}

void TestErrorRecoveryCycle()
{
    auto backend = std::make_unique<soft3d::platform::DummyAudioBackend>();
    auto* dummy = backend.get();
    soft3d::s3dAudioDevice device(std::move(backend), true);
    dummy->SetSubmitResult(false);
    device.Update();
    for (int update = 0; update < 45; ++update) device.Update();
    CHECK(dummy->GetStopCount() == 1);
    CHECK(!device.IsRunning());
    dummy->SetSubmitResult(true);
    for (int update = 0; update < 45; ++update) device.Update();
    CHECK(dummy->GetStartCount() == 2);
    CHECK(device.IsRunning());
}

void TestBackendStartFailure()
{
    auto backend = std::make_unique<soft3d::platform::DummyAudioBackend>();
    auto* dummy = backend.get();
    dummy->SetStartResult(false);
    soft3d::s3dAudioDevice device(std::move(backend));
    CHECK(!device.IsRunning());
    CHECK(dummy->GetStartCount() == 1);
    dummy->SetStartResult(true);
    CHECK(device.Start());
    CHECK(dummy->GetStartCount() == 2);
}

} // namespace

int main()
{
    try {
        TestDirectMixingAndCompletion();
        TestNativeMixerDifferential();
        TestShiftMixingLoopingAndSaturation();
        TestFixedPointDistance();
        TestManagerWithRealAudio();
        TestPositionalSoundWithRealAudio();
        TestPositionalDisplacementWithRealAudio();
        TestFrameDrivenBackend();
        TestOutputSuppression();
        TestThreadedBackendLifecycle();
        TestErrorRecoveryCycle();
        TestBackendStartFailure();
    } catch (const std::exception& error) {
        std::cerr << error.what() << '\n';
        return 1;
    }
    return 0;
}
