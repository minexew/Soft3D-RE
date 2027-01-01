#include "TestTemporaryDirectory.hpp"
#include "game/GameSI.hpp"
#include "game/License.hpp"
#include "game/Scene.hpp"
#include "platform/dummy/DummyServices.hpp"
#include "platform/dummy/DummyVideoBackend.hpp"
#include "platform/TestServices.hpp"
#include "soft3d/MenuDialogs.hpp"
#include "soft3d/s3dFilePak.hpp"

#include <array>
#include <cstdint>
#include <cstring>
#include <filesystem>
#include <fstream>
#include <iostream>
#include <stdexcept>
#include <string>
#include <vector>

namespace {

#define CHECK(condition) Check((condition), __LINE__)

void Check(bool condition, int line)
{
    if (!condition) {
        throw std::runtime_error("check failed at line " + std::to_string(line));
    }
}

std::vector<uint8_t> Hex(const char* text)
{
    std::vector<uint8_t> output;
    for (size_t index = 0; text[index] != 0 && text[index + 1] != 0; index += 2) {
        const auto digit = [](char value) -> unsigned {
            if (value >= '0' && value <= '9') return value - '0';
            if (value >= 'a' && value <= 'f') return value - 'a' + 10;
            return value - 'A' + 10;
        };
        output.push_back(static_cast<uint8_t>((digit(text[index]) << 4) | digit(text[index + 1])));
    }
    return output;
}

void Append16(std::vector<uint8_t>& output, uint16_t value)
{
    output.push_back(static_cast<uint8_t>(value >> 8));
    output.push_back(static_cast<uint8_t>(value));
}

void Append32(std::vector<uint8_t>& output, uint32_t value)
{
    output.push_back(static_cast<uint8_t>(value >> 24));
    output.push_back(static_cast<uint8_t>(value >> 16));
    output.push_back(static_cast<uint8_t>(value >> 8));
    output.push_back(static_cast<uint8_t>(value));
}

std::vector<uint8_t> ReadFile(const std::filesystem::path& path)
{
    std::ifstream input(path, std::ios::binary);
    return std::vector<uint8_t>(std::istreambuf_iterator<char>(input), {});
}

void WriteFile(const std::filesystem::path& path, const std::vector<uint8_t>& bytes)
{
    std::ofstream output(path, std::ios::binary | std::ios::trunc);
    output.write(reinterpret_cast<const char*>(bytes.data()), bytes.size());
    CHECK(output.good());
}

class RawDeviceIdentity final : public soft3d::platform::DeviceIdentityProvider {
public:
    bool GetDeviceIdentity(std::string& identity) override
    {
        identity = "host-identity";
        return true;
    }

    bool GetDeviceIdentityBuffers(std::array<uint8_t, 256>& firstValue,
                                  std::array<uint8_t, 256>& secondValue) override
    {
        firstValue = first;
        secondValue = second;
        return true;
    }

    std::array<uint8_t, 256> first{};
    std::array<uint8_t, 256> second{};
};

void TestCryptographyAndResources()
{
    const std::string text = "abc";
    const auto digest = game::License::Md5(text.data(), text.size());
    CHECK(Hex("900150983cd24fb0d6963f7d28e17f72") ==
          std::vector<uint8_t>(digest.begin(), digest.end()));
    static constexpr struct {
        size_t size;
        const char* expected;
    } nativeMd5[] = {
        {0, "d41d8cd98f00b204e9800998ecf8427e"},
        {1, "13c8ffd977013703a701cf8e11deac65"},
        {55, "d872aa0473a24da995ce4ac518ade767"},
        {56, "e23567645846677c205de80f9779081b"},
        {57, "1fe5e4a27e12484d7203d0b60c21c51f"},
        {63, "4775b66278a8fc132ff80923378216cd"},
        {64, "71e123b70c7aa64826fcfe472694cd1c"},
        {65, "5949948f26e35203661075214faa3966"},
        {127, "520bdc2dbab7c25d64263ffb242d9e98"},
        {128, "3e93b378458b77da96b2357c3bda8cc2"},
        {129, "d1ae06bbf9128955a34bedb6231eee62"},
        {255, "e69ce3a96f27a14cc830d6b8b44b1c74"},
        {256, "d2fc7db3ff87e1ebaabbcb16c0c92ea2"},
        {1024, "d4883a545d61557ce12ff4e95350e997"},
    };
    for (const auto& test : nativeMd5) {
        std::vector<uint8_t> input(test.size);
        for (size_t index = 0; index < input.size(); ++index) {
            input[index] = static_cast<uint8_t>(index * 37 + 11);
        }
        const auto actual = game::License::Md5(input.data(), input.size());
        CHECK(std::vector<uint8_t>(actual.begin(), actual.end()) == Hex(test.expected));
    }
    game::License license;
    const auto input = Hex("a364748285f5e2549f9af291507a67fb");
    const auto expected = Hex("3132312e31322e3132342e3132320000");
    const auto decrypted = game::License::EncryptBlocks(input.data(), input.size(),
                                                        license.GetInitialKeySchedule(), true);
    std::array<uint8_t, 128> zeroKey{};
    std::array<uint8_t, 8> zeroBlock{};
    const auto zeroResult = game::License::EncryptBlocks(zeroBlock.data(), 8, zeroKey, false);
    CHECK(zeroResult == Hex("cca35cbd80a422b6"));
    CHECK(decrypted == expected);
    CHECK(game::License::EncryptBlocks(decrypted.data(), decrypted.size(),
                                       license.GetInitialKeySchedule(), false) == input);
    std::array<uint8_t, 8> plainBlock{0, 1, 2, 3, 4, 5, 6, 7};
    CHECK(game::License::EncryptBlocks(plainBlock.data(), plainBlock.size(),
                                       license.GetInitialKeySchedule(), false) ==
          Hex("f2f5b611b058b8da"));
    const auto filename = game::License::EncryptBlocks(
        Hex("a6f228046dbd2f95c46bc0a87b6dfbd1").data(), 16, license.GetInitialKeySchedule(), true);
    CHECK(filename == Hex("37646179732e62696e00000000000000"));
    CHECK(game::License::EncryptBlocks(input.data(), 7, license.GetInitialKeySchedule(), true).empty());

    soft3d::s3dFilePak pak;
    CHECK(pak.Open(SOFT3D_TEST_ARCHIVE, 1) == soft3d::S3D_OK);
    CHECK(pak.Select(u".\\common\\message.sdt") == soft3d::S3D_OK);
    std::array<uint8_t, 512> message{};
    CHECK(pak.Read(message.data(), message.size()) == soft3d::S3D_OK);
    CHECK(message[0] == 0xb4 && message[0x100] == 0x34);
    CHECK(pak.Select(u".\\common\\domain.sdt") == soft3d::S3D_OK);
    std::array<uint8_t, 36> domain{};
    CHECK(pak.Read(domain.data(), domain.size()) == soft3d::S3D_OK);
    CHECK(std::equal(input.begin(), input.end(), domain.begin()));

    const std::vector<uint8_t> plain = {0, 1, 2, 3, 4, 5, 6, 7, 8, 9};
    const auto packet = game::License::EncodePacket(plain, license.GetInitialKeySchedule());
    CHECK(packet.size() == 12 && packet[0] == 0 && packet[1] == 10);
    CHECK(packet[2] == 0 && packet[3] == 1);
    CHECK(game::License::EncodePacket({}, license.GetInitialKeySchedule()).empty());
}

void TestProtocolAndPolicy()
{
    auto identity = std::make_shared<RawDeviceIdentity>();
    auto network = std::make_shared<soft3d::platform::DummyNetworkSession>();
    auto sms = std::make_shared<soft3d::platform::DummySmsSession>();
    for (size_t index = 0; index < identity->first.size(); ++index) {
        identity->first[index] = static_cast<uint8_t>(index);
        identity->second[index] = static_cast<uint8_t>(255 - index);
    }
    game::License license;
    license.SetServices(identity, network, sms);
    license.SetServer("recorded.invalid", 1234);
    network->exchanges.push_back({{}, {}});
    CHECK(license.ConnectSession());
    CHECK(network->connected && network->host == "recorded.invalid" && network->port == 1234);
    CHECK(network->lastPacket.size() == 140);
    CHECK(network->lastPacket[0] == 0 && network->lastPacket[1] == 138);
    CHECK(network->lastPacket[2] == 0 && network->lastPacket[3] == 0);

    std::array<uint8_t, 128> sessionKey{};
    for (size_t index = 0; index < sessionKey.size(); ++index) sessionKey[index] = index;
    std::vector<uint8_t> handshake;
    Append16(handshake, 100);
    const auto encryptedKey = game::License::EncryptBlocks(sessionKey.data(), sessionKey.size(),
                                                           license.GetInitialKeySchedule(), false);
    handshake.insert(handshake.end(), encryptedKey.begin(), encryptedKey.end());
    network->exchanges.push_back({{}, {}});
    CHECK(license.HandleResponse(handshake.data(), handshake.size()));
    CHECK(license.HasSessionKey());
    CHECK(license.GetSessionKeySchedule() == sessionKey);
    CHECK(network->lastPacket.size() == 28 && network->lastPacket[0] == 0 && network->lastPacket[1] == 26);
    const auto followup = game::License::EncryptBlocks(network->lastPacket.data() + 4,
                                                        network->lastPacket.size() - 4,
                                                        license.GetSessionKeySchedule(), true);
    const auto identityDigest = game::License::Md5(identity->first.data(), identity->first.size());
    CHECK(followup.size() == 24 && followup[0] == 0 && followup[1] == 1);
    CHECK(std::equal(identityDigest.begin(), identityDigest.end(), followup.begin() + 2));
    CHECK(license.SendVerification(3, "abc"));

    int menuResult = -1;
    int payloadCalls = 0;
    license.SetMenuResultHandler([&](int result) { menuResult = result; });
    license.SetPayloadHandler([&](const std::vector<uint8_t>& payload) {
        ++payloadCalls;
        CHECK(payload.empty());
    });
    std::vector<uint8_t> plain;
    Append32(plain, 1);
    Append32(plain, 0);
    std::vector<uint8_t> response;
    Append16(response, 101);
    const auto encrypted = game::License::EncryptBlocks(plain.data(), plain.size(),
                                                        license.GetSessionKeySchedule(), false);
    response.insert(response.end(), encrypted.begin(), encrypted.end());
    CHECK(license.HandleResponse(response.data(), response.size()));
    CHECK(menuResult == 4);
    CHECK(license.GetVerificationWords()[0] == 1);
    CHECK(payloadCalls == 1);
    CHECK(license.HandleResponse(response.data(), response.size()));
    CHECK(payloadCalls == 1);
    CHECK(!license.HandleResponse(response.data(), 3));
    CHECK(!license.HandleResponse(response.data(), 9));

    license.ClearVerification();
    for (int index = 0; index < 9; ++index) license.SetVerification(index);
    CHECK(license.CheckVerification(7) == 1);
    CHECK(license.CheckVerification(0) == 1);
    license.SetCheckPolicy(game::LicenseCheckPolicy::Parameterized);
    CHECK(license.CheckVerification(7) == -9);
    license.SetVerification(9);
    license.ClearVerification();
    CHECK(license.CheckVerification(0) == 1);
    license.SetVerification(0);
    CHECK(license.CheckVerification(0) == -1);
    license.ResetSession();
    CHECK(!license.HasSessionKey());
    CHECK(license.GetSessionKeySchedule() == sessionKey);

    game::License unsupported;
    CHECK(!unsupported.ConnectSession());
}

void TestRegistrationPersistence()
{
    soft3d_test::TemporaryFile registration("7days.bin");
    const std::array<uint8_t, 24> payload = {
        0x01, 0x91, 0xff, 0xff, 0x01, 0x00, 0x00, 0x00,
        0x01, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
        0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
    };
    game::License license;
    for (int index = 0; index < 9; ++index) license.SetVerification(index);
    CHECK(license.SaveRegistrationData(registration.WidePath().c_str(), payload));
    const auto saved = ReadFile(registration.path);
    CHECK(saved.size() == 248);
    uint32_t hash = 2166136261U;
    for (uint8_t byte : saved) hash = (hash ^ byte) * 16777619U;
    CHECK(hash == 0xbd86df91U);

    game::License restored;
    restored.SetVerification(15);
    CHECK(restored.LoadRegistrationData(registration.WidePath().c_str()));
    CHECK(restored.GetVerificationWords() == license.GetVerificationWords());
    CHECK(!restored.HasSessionKey());

    auto rejected = saved;
    rejected[128] ^= 1;
    WriteFile(registration.path, rejected);
    game::License corruptSchedule;
    corruptSchedule.SetVerification(0);
    CHECK(!corruptSchedule.LoadRegistrationData(registration.WidePath().c_str()));
    CHECK(corruptSchedule.GetVerificationWords()[0] == 1);
    CHECK(corruptSchedule.GetVerificationWords()[1] == 0);

    rejected = saved;
    rejected[144] ^= 1;
    WriteFile(registration.path, rejected);
    game::License corruptIdentity;
    corruptIdentity.SetVerification(0);
    CHECK(!corruptIdentity.LoadRegistrationData(registration.WidePath().c_str()));
    CHECK(corruptIdentity.GetVerificationWords()[0] == 1);
    CHECK(corruptIdentity.GetVerificationWords()[1] == 0);

    WriteFile(registration.path, std::vector<uint8_t>(saved.begin(), saved.end() - 1));
    CHECK(!restored.LoadRegistrationData(registration.WidePath().c_str()));
    WriteFile(registration.path, saved);
    auto otherIdentity = std::make_shared<soft3d::platform::DummyDeviceIdentity>();
    otherIdentity->identity = "123456789012345";
    restored.SetServices(otherIdentity, nullptr, nullptr);
    CHECK(!restored.LoadRegistrationData(registration.WidePath().c_str()));
    CHECK(restored.GetVerificationWords() == license.GetVerificationWords());
}

void TestSceneAuthorizationAndVibration()
{
    auto sms = std::make_shared<soft3d::platform::DummySmsSession>();
    game::License license;
    license.SetServices(nullptr, nullptr, sms);
    sms->completionStatus = 1;
    CHECK(license.BeginSceneAuthorization() == 2);
    for (int count = 0; count < 8; ++count) CHECK(license.UpdateSceneAuthorization() == 2);
    CHECK(license.UpdateSceneAuthorization() == 4);
    CHECK(license.GetAuthorizationAttempts() == 10);
    CHECK(license.GetVerificationWords()[8] == 1);

    license.ClearVerification();
    license.SetCheckPolicy(game::LicenseCheckPolicy::Parameterized);
    CHECK(license.BeginSceneAuthorization() == 2);
    CHECK(license.UpdateSceneAuthorization() == 4);
    CHECK(license.GetAuthorizationAttempts() == 1);

    game::License failed;
    failed.SetServices(nullptr, nullptr, sms);
    sms->completionStatus = 2;
    failed.BeginSceneAuthorization();
    CHECK(failed.UpdateSceneAuthorization() == 5);
    sms->completionStatus = 0;
    failed.BeginSceneAuthorization();
    for (int count = 0; count < 2881; ++count) failed.UpdateSceneAuthorization();
    CHECK(failed.UpdateSceneAuthorization() == 5);

    soft3d::platform::DummyVibrationBackend vibration;
    CHECK(vibration.IsSupported());
    CHECK(!vibration.Vibrate(20));
    vibration.SetEnabled(true);
    CHECK(vibration.Vibrate(20));
    CHECK(vibration.pulses == std::vector<uint32_t>{20});
    vibration.supported = false;
    CHECK(!vibration.Vibrate(20));
    soft3d::platform::UnsupportedVibrationBackend unsupported;
    CHECK(!unsupported.IsSupported() && !unsupported.Vibrate(20));
}

struct EngineFixture {
    explicit EngineFixture(std::u16string persistence = {}, bool withScripts = false)
        : persistenceDirectory(persistence.empty() ? temporary.path.u16string() : std::move(persistence))
    {
        soft3d::EngineConfig config;
        config.width = 320;
        config.height = 240;
        config.videoBackend = std::make_unique<soft3d::platform::DummyVideoBackend>();
        auto vibrationBackend = std::make_unique<soft3d::platform::DummyVibrationBackend>();
        vibration = vibrationBackend.get();
        config.vibrationBackend = std::move(vibrationBackend);
        engine = std::make_unique<soft3d::GameEngine>(std::move(config));
        engine->SetPersistenceDirectory(persistenceDirectory);
        engine->SetResourceArchive(SOFT3D_TEST_ARCHIVE);
        CHECK(engine->Init() == soft3d::S3D_OK);
        engine->LoadGameState();
        auto sceneOwner = std::make_unique<game::Scene>(*engine);
        scene = sceneOwner.get();
        CHECK(sceneOwner->Initialize() == soft3d::S3D_OK);
        engine->SetSceneHost(std::move(sceneOwner));
        engine->SetAuthorizationHost(scene->GetLicense());
        if (withScripts) {
            gameInterface = std::make_unique<game::GameSI>();
            gameInterface->Bind({scene, scene->GetUnitManager(), scene->GetCameraController(),
                                 scene->GetPlayer(), scene->GetGameUi(), scene->GetAudio(),
                                 scene->GetResources(), scene->GetBsp(), scene->GetControlMap()});
            engine->SetScriptInterface(gameInterface.get());
        }
        soft3d::GameplayHooks hooks;
        hooks.startNewGame = [this](const soft3d::NewGameOptions& options) {
            scene->StartNewGame(options);
        };
        hooks.loadGame = [this](int slot) { return scene->LoadSaveSlot(slot); };
        hooks.returnToMenu = [this] { scene->ReturnToMainMenu(); };
        engine->SetGameplayHooks(std::move(hooks));
        engine->Start();
    }

    ~EngineFixture()
    {
        if (gameInterface != nullptr) engine->SetScriptInterface(nullptr);
    }

    void Click(soft3d::Key key)
    {
        engine->GetInput().KeyDown(key);
        engine->GetInput().KeyUp(key);
        CHECK(engine->RunFrame());
    }

    void RunFrames(int count)
    {
        for (int index = 0; index < count; ++index) CHECK(engine->RunFrame());
    }

    uint32_t HashFrame() const
    {
        uint32_t hash = 2166136261U;
        const uint32_t* pixels = engine->GetVideo().GetBackBufferPtr();
        for (int index = 0; index < 320 * 240; ++index) {
            hash = (hash ^ pixels[index]) * 16777619U;
        }
        return hash;
    }

    soft3d_test::TemporaryDirectory temporary{"soft3d-license-engine"};
    std::u16string persistenceDirectory;
    std::unique_ptr<soft3d::GameEngine> engine;
    game::Scene* scene = nullptr;
    std::unique_ptr<game::GameSI> gameInterface;
    soft3d::platform::DummyVibrationBackend* vibration = nullptr;
};

void TestRegistrationEngineReload()
{
    soft3d_test::TemporaryDirectory shared{"soft3d-license-reload"};
    const std::u16string persistence = shared.path.u16string();
    {
        EngineFixture fixture(persistence, true);
        fixture.engine->StartNewGame();
        CHECK(fixture.scene->LoadDay(2) == soft3d::S3D_OK);
        CHECK(fixture.engine->RunFrame());
        CHECK(fixture.scene->GetAuthorizationStage() == 1);
        fixture.Click(soft3d::Key::Accept);
        fixture.RunFrames(9);
        CHECK(fixture.scene->GetAuthorizationStage() == 4);
        CHECK(fixture.scene->GetAuthorizationActive() == 0);
        fixture.RunFrames(70);
        CHECK(fixture.scene->SaveSaveSlot(1));
        CHECK(std::filesystem::file_size(shared.path / "7days.bin") == 248);
    }
    {
        EngineFixture fixture(persistence, true);
        CHECK(fixture.scene->GetLicense()->CheckVerification(7) == 1);
        CHECK(fixture.engine->LoadSaveSlot(1));
        CHECK(fixture.scene->GetDay() == 2);
        CHECK(fixture.engine->RunFrame());
        CHECK(fixture.scene->GetAuthorizationActive() == 0);
        CHECK(fixture.scene->GetLicense()->CheckVerification(9) == 1);
        CHECK(fixture.scene->GetLicense()->CheckVerification(12) == 1);
        CHECK(fixture.scene->GetLicense()->CheckVerification(14) == 1);
    }
}

void TestEngineAuthorizationFlow()
{
    {
        EngineFixture fixture;
        CHECK(fixture.scene->GetDoorAuthorizationStatus() == 0);
        fixture.engine->StartNewGame();
        fixture.scene->BeginAuthorization();
        CHECK(fixture.engine->RunFrame());
        CHECK(fixture.scene->GetAuthorizationStage() == 1);
        const uint32_t promptHash = fixture.HashFrame();
        CHECK(promptHash == 0xd893fa55);
        fixture.Click(soft3d::Key::Accept);
        CHECK(fixture.scene->GetAuthorizationStage() == 2);
        // HashFrame does not advance the engine, so this is still the stage-1 framebuffer.
        const uint32_t progressHash = fixture.HashFrame();
        CHECK(progressHash == 0xd893fa55);
        fixture.RunFrames(9);
        CHECK(fixture.scene->GetAuthorizationStage() == 4);
        CHECK(fixture.scene->GetAuthorizationActive() == 0);
        CHECK(fixture.scene->GetLicense()->GetAuthorizationAttempts() == 10);
    }
    {
        EngineFixture fixture;
        auto sms = std::make_shared<soft3d::platform::UnsupportedSmsSession>();
        fixture.scene->GetLicense()->SetServices(nullptr, nullptr, sms);
        fixture.engine->StartNewGame();
        fixture.scene->BeginAuthorization();
        fixture.Click(soft3d::Key::Accept);
        CHECK(fixture.engine->RunFrame());
        CHECK(fixture.scene->GetAuthorizationStage() == 5);
        // State 2 draws before UpdateSceneAuthorization selects state 5, so this is the
        // progress framebuffer from that same frame, with native cursor positions.
        const uint32_t failureHash = fixture.HashFrame();
        CHECK(failureHash == 0x52a2258dU);
        CHECK(fixture.engine->RunFrame());
        CHECK(fixture.scene->GetAuthorizationStage() == 5);
        const uint32_t stage5FailureHash = fixture.HashFrame();
        CHECK(stage5FailureHash == 0xae67eecdU);
        fixture.Click(soft3d::Key::SoftRight);
        CHECK(!fixture.engine->IsInGame());
        CHECK(fixture.scene->GetAuthorizationActive() == 0);
    }
    {
        EngineFixture fixture;
        fixture.engine->StartNewGame();
        CHECK(fixture.scene->LoadDay(2) == soft3d::S3D_OK);
        CHECK(fixture.engine->RunFrame());
        CHECK(fixture.scene->GetAuthorizationStage() == 1);
        CHECK(fixture.scene->GetAuthorizationActive() == 1);
        fixture.scene->GetLicense()->SetCheckPolicy(game::LicenseCheckPolicy::OfflineAuthorized);
        fixture.scene->ReturnToMainMenu();
        fixture.engine->SetInGame(true);
        CHECK(fixture.scene->LoadDay(2) == soft3d::S3D_OK);
        CHECK(fixture.engine->RunFrame());
        CHECK(fixture.scene->GetAuthorizationActive() == 0);
    }
    {
        EngineFixture fixture;
        fixture.engine->GetMainMenu()->ShowAuthorization(0);
        fixture.Click(soft3d::Key::SoftRight);
        CHECK(fixture.engine->GetMainMenu()->GetAuthorizationState() == 2);
        fixture.Click(soft3d::Key::Accept);
        CHECK(fixture.engine->GetMainMenu()->GetMode() == soft3d::MainUIDlg::MainMenu);
    }
    {
        EngineFixture fixture;
        fixture.engine->GetRenderer().Clear(0);
        fixture.engine->GetMainMenu()->ShowAuthorization(1);
        CHECK(fixture.engine->RunFrame());
        fixture.Click(soft3d::Key::Accept);
        CHECK(fixture.engine->GetMainMenu()->GetAuthorizationState() == 4);
        const uint32_t menuFailureHash = fixture.HashFrame();
        CHECK(menuFailureHash == 0x4f70a5fd);
        fixture.Click(soft3d::Key::Accept);
        CHECK(fixture.engine->GetMainMenu()->GetMode() == soft3d::MainUIDlg::MainMenu);
    }
    {
        EngineFixture fixture;
        CHECK(fixture.vibration->IsSupported());
        CHECK(!fixture.engine->Vibrate(25));
        fixture.engine->SetVibrationEnabled(true);
        CHECK(fixture.engine->Vibrate(25));
        CHECK(fixture.vibration->pulses == std::vector<uint32_t>{25});
        fixture.vibration->supported = false;
        CHECK(!fixture.engine->IsVibrationSupported());
        CHECK(!fixture.engine->Vibrate(25));
    }
}

void TestLinuxIdentityAndCancellation()
{
    soft3d::platform::TestDeviceIdentityProvider provider;
    std::string identity;
    CHECK(provider.GetDeviceIdentity(identity));
    CHECK(identity == "001001000000007");
    int sum = 0;
    for (int index = 0; index < 15; ++index) {
        int digit = identity[14 - index] - '0';
        if ((index & 1) == 1) {
            digit *= 2;
            if (digit > 9) digit -= 9;
        }
        sum += digit;
    }
    CHECK(sum % 10 == 0);

    auto network = std::make_shared<soft3d::platform::DummyNetworkSession>();
    game::License license;
    license.SetServices(nullptr, network, nullptr);
    network->connected = true;
    CHECK(license.PollSession());
    license.CancelSession();
    CHECK(!license.PollSession());
    auto identityFailure = std::make_shared<soft3d::platform::DummyDeviceIdentity>();
    identityFailure->available = false;
    license.SetServices(identityFailure, network, nullptr);
    CHECK(!license.ConnectSession());
}

} // namespace

int main()
{
    try {
        TestCryptographyAndResources();
        TestProtocolAndPolicy();
        TestRegistrationPersistence();
        TestSceneAuthorizationAndVibration();
        TestLinuxIdentityAndCancellation();
        TestEngineAuthorizationFlow();
        TestRegistrationEngineReload();
    } catch (const std::exception& error) {
        std::cerr << error.what() << '\n';
        return 1;
    }
    std::cout << "License protocol, policy, resources, and vibration tests passed\n";
    return 0;
}
