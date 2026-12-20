#include "TestTemporaryDirectory.hpp"
#include "app/Movie.hpp"
#include "app/Trace.hpp"
#include "game/GameSI.hpp"
#include "game/GameUiController.hpp"
#include "game/Scene.hpp"
#include "platform/dummy/DummyAudioBackend.hpp"
#include "platform/dummy/DummyVideoBackend.hpp"
#include "soft3d/GameUIDlg.hpp"

#include <algorithm>
#include <array>
#include <cstdint>
#include <filesystem>
#include <fstream>
#include <iostream>
#include <memory>
#include <stdexcept>
#include <string>
#include <vector>

namespace {

#define CHECK(condition) Check((condition), __LINE__)

void Check(bool condition, int line)
{
    if (!condition) throw std::runtime_error("check failed at line " + std::to_string(line));
}

using soft3d_test::TemporaryDirectory;
using app::EmbeddedMovieFile;
using app::MovieHeader;
using app::MovieReader;
using app::MovieStartMode;
using app::MovieWriter;
using app::ResourceIdentity;

std::vector<uint8_t> ReadFile(const std::filesystem::path& path)
{
    std::ifstream input(path, std::ios::binary);
    return std::vector<uint8_t>(std::istreambuf_iterator<char>(input), {});
}

void WriteFile(const std::filesystem::path& path, const std::vector<uint8_t>& bytes)
{
    std::filesystem::create_directories(path.parent_path());
    std::ofstream output(path, std::ios::binary | std::ios::trunc);
    if (!bytes.empty()) {
        output.write(reinterpret_cast<const char*>(bytes.data()),
                     static_cast<std::streamsize>(bytes.size()));
    }
    CHECK(output.good());
}

std::filesystem::path ResourcePath()
{
    std::string path;
    for (const char16_t* current = SOFT3D_TEST_ARCHIVE; *current != 0; ++current) {
        path.push_back(static_cast<char>(*current));
    }
    return path;
}

MovieHeader MakeHeader(const ResourceIdentity& resource)
{
    MovieHeader header;
    header.startMode = MovieStartMode::NewGame;
    header.newGameOptions = {2, 1};
    header.initialRandomState = 0x12345678;
    header.syncFlags = app::GetMovieSyncFlags();
    header.buildIdentifier = "format-test";
    header.resource = resource;
    std::vector<uint8_t> config(soft3d::gameConfigSerializedSize);
    for (std::size_t index = 0; index < config.size(); ++index) {
        config[index] = static_cast<uint8_t>(index);
    }
    header.files.push_back({"config.sdt", std::move(config)});
    header.files.push_back({"slot2.sav", {1, 2, 3, 4}});
    header.files.push_back({"spt/slot2.sav", {5, 6, 7}});
    header.files.push_back({"7days.bin", {8, 9, 10}});
    return header;
}

template<typename Callback>
void ExpectFailure(Callback callback)
{
    bool failed = false;
    try {
        callback();
    } catch (const std::exception&) {
        failed = true;
    }
    CHECK(failed);
}

void TestFormatAndInput(const TemporaryDirectory& temporary, const ResourceIdentity& resource)
{
    const std::filesystem::path moviePath = temporary.path / "roundtrip.s3m";
    soft3d::Input firstInput;
    firstInput.KeyDown(soft3d::Key::Left, true);
    firstInput.KeyPress(soft3d::Key::Accept, true);
    for (int repeat = 0; repeat < 6; ++repeat) firstInput.KeyDown(soft3d::Key::Left, true);
    const auto firstState = firstInput.CaptureState();
    soft3d::Input secondInput = firstInput;
    secondInput.KeyUp(soft3d::Key::Left, true);
    secondInput.KeyDown(soft3d::Key::Up, true);
    const auto secondState = secondInput.CaptureState();
    const auto thirdState = soft3d::Input{}.CaptureState();

    {
        MovieWriter writer(moviePath, MakeHeader(resource));
        writer.WriteSeed(0, 0x11223344);
        writer.WriteInput(0, firstInput);
        writer.WriteInput(1, secondInput);
        writer.WriteSeed(1, 0x55667788);
        writer.WriteInput(2, secondInput);
        writer.Finish(3);
    }
    const std::vector<uint8_t> bytes = ReadFile(moviePath);
    CHECK(std::equal(bytes.begin(), bytes.begin() + 4, std::array<uint8_t, 4>{'S', '3', 'D', 'M'}.begin()));
    CHECK(bytes[4] == 2 && bytes[5] == 0);
    std::vector<uint8_t> legacy = bytes;
    legacy[4] = 1;
    const std::filesystem::path legacyPath = temporary.path / "legacy-v1.s3m";
    WriteFile(legacyPath, legacy);
    ExpectFailure([&] {
        MovieReader incompatible(legacyPath, resource, app::GetMovieSyncFlags(), "format-test");
    });
    MovieHeader withoutFrameAudio = MakeHeader(resource);
    withoutFrameAudio.syncFlags &= ~8U;
    ExpectFailure([&] {
        MovieWriter incompatible(temporary.path / "without-frame-audio.s3m", withoutFrameAudio);
    });

    MovieReader reader(moviePath, resource, app::GetMovieSyncFlags(), "format-test");
    CHECK(reader.GetWarnings().empty());
    CHECK(reader.GetHeader().startMode == MovieStartMode::NewGame);
    CHECK(reader.GetHeader().newGameOptions.weapon == 2);
    CHECK(reader.GetHeader().newGameOptions.outfit == 1);
    CHECK(reader.GetHeader().initialRandomState == 0x12345678);
    CHECK(reader.GetHeader().files.size() == 4);
    CHECK(reader.GetHeader().files[1].bytes == std::vector<uint8_t>({1, 2, 3, 4}));
    CHECK(reader.GetHeader().files[3].name == "7days.bin");
    CHECK(reader.GetHeader().files[3].bytes == std::vector<uint8_t>({8, 9, 10}));
    CHECK(reader.PrepareFrame(0));
    CHECK(reader.TakeSeed(0) == 0x11223344);
    CHECK(reader.PrepareFrame(0));
    soft3d::Input restored;
    restored.RestoreState(reader.GetPreparedInput());
    CHECK(restored.CaptureState() == firstState);
    reader.FinishFrame(0);
    CHECK(reader.PrepareFrame(1));
    restored.RestoreState(reader.GetPreparedInput());
    CHECK(restored.CaptureState() == secondState);
    CHECK(reader.TakeSeed(1) == 0x55667788);
    reader.FinishFrame(1);
    CHECK(reader.PrepareFrame(2));
    reader.FinishFrame(2);
    CHECK(!reader.PrepareFrame(3));
    CHECK(reader.HasEndMarker() && reader.IsAtEof());
    CHECK(reader.GetEndFrame() && *reader.GetEndFrame() == 3);
    CHECK(thirdState == soft3d::Input{}.CaptureState());

    MovieReader otherBuild(moviePath, resource, app::GetMovieSyncFlags(), "other-build");
    CHECK(otherBuild.GetWarnings().size() == 1);
    ResourceIdentity wrongResource = resource;
    wrongResource.sha256[0] ^= 1;
    ExpectFailure([&] { MovieReader wrong(moviePath, wrongResource, app::GetMovieSyncFlags(), "format-test"); });
    ExpectFailure([&] { MovieReader wrong(moviePath, resource, app::GetMovieSyncFlags() ^ 1, "format-test"); });
    ExpectFailure([&] { MovieWriter existing(moviePath, MakeHeader(resource)); });
    CHECK(ReadFile(moviePath) == bytes);

    MovieHeader unsafe = MakeHeader(resource);
    unsafe.files.push_back({"../outside", {1}});
    ExpectFailure([&] { MovieWriter writer(temporary.path / "unsafe.s3m", unsafe); });

    const std::filesystem::path crashPath = temporary.path / "crash.s3m";
    {
        MovieWriter writer(crashPath, MakeHeader(resource));
        writer.WriteInput(0, firstInput);
        writer.Abort();
    }
    MovieReader crash(crashPath, resource, app::GetMovieSyncFlags(), "format-test");
    CHECK(crash.PrepareFrame(0));
    crash.FinishFrame(0);
    CHECK(!crash.PrepareFrame(1));
    CHECK(!crash.HasEndMarker() && crash.IsAtEof());

    std::vector<uint8_t> truncated = ReadFile(crashPath);
    truncated.pop_back();
    const std::filesystem::path truncatedPath = temporary.path / "truncated.s3m";
    WriteFile(truncatedPath, truncated);
    ExpectFailure([&] {
        MovieReader invalid(truncatedPath, resource, app::GetMovieSyncFlags(), "format-test");
        invalid.PrepareFrame(0);
    });

    std::vector<uint8_t> unknown = ReadFile(crashPath);
    unknown[unknown.size() - (5 + soft3d::Input::StateSnapshot{}.size())] = 99;
    const std::filesystem::path unknownPath = temporary.path / "unknown.s3m";
    WriteFile(unknownPath, unknown);
    ExpectFailure([&] {
        MovieReader invalid(unknownPath, resource, app::GetMovieSyncFlags(), "format-test");
        invalid.PrepareFrame(0);
    });

    const std::filesystem::path missingSeedPath = temporary.path / "missing-seed.s3m";
    {
        MovieWriter writer(missingSeedPath, MakeHeader(resource));
        writer.WriteInput(0, firstInput);
        writer.Finish(1);
    }
    ExpectFailure([&] {
        MovieReader missing(missingSeedPath, resource, app::GetMovieSyncFlags(), "format-test");
        CHECK(missing.PrepareFrame(0));
        missing.TakeSeed(0);
    });

    const std::filesystem::path unusedSeedPath = temporary.path / "unused-seed.s3m";
    {
        MovieWriter writer(unusedSeedPath, MakeHeader(resource));
        writer.WriteSeed(0, 7);
        writer.WriteInput(0, firstInput);
        writer.Finish(1);
    }
    ExpectFailure([&] {
        MovieReader unused(unusedSeedPath, resource, app::GetMovieSyncFlags(), "format-test");
        CHECK(unused.PrepareFrame(0));
        unused.FinishFrame(0);
    });

    const std::filesystem::path orderPath = temporary.path / "order.s3m";
    {
        MovieWriter writer(orderPath, MakeHeader(resource));
        writer.WriteInput(1, firstInput);
        writer.WriteInput(0, firstInput);
        writer.Finish(2);
    }
    ExpectFailure([&] {
        MovieReader ordered(orderPath, resource, app::GetMovieSyncFlags(), "format-test");
        ordered.PrepareFrame(0);
    });

    const std::filesystem::path emptyPath = temporary.path / "empty.s3m";
    {
        MovieWriter writer(emptyPath, MakeHeader(resource));
        writer.WriteSeed(0, 99);
        writer.Finish(0);
    }
    MovieReader empty(emptyPath, resource, app::GetMovieSyncFlags(), "format-test");
    CHECK(!empty.PrepareFrame(0));
    CHECK(empty.TakeSeed(0) == 99);
}

class TestClock final : public soft3d::EngineClock {
public:
    uint32_t NowMicroseconds() override { return 0; }
    void SleepMicroseconds(uint32_t) override {}
};

struct Fingerprint {
    int day;
    int map;
    int progress;
    int transition;
    int playerState;
    int health;
    soft3d::Vec3 position;
    soft3d::Vec3 velocity;
    std::u16string script;
    uint32_t randomState;
    soft3d::Input::StateSnapshot input;
    uint64_t pixels;

    bool operator==(const Fingerprint& other) const
    {
        return day == other.day && map == other.map && progress == other.progress &&
               transition == other.transition && playerState == other.playerState &&
               health == other.health && position.x == other.position.x &&
               position.y == other.position.y && position.z == other.position.z &&
               velocity.x == other.velocity.x && velocity.y == other.velocity.y &&
               velocity.z == other.velocity.z && script == other.script &&
               randomState == other.randomState && input == other.input && pixels == other.pixels;
    }
};

struct GameFixture {
    explicit GameFixture(const std::filesystem::path& persistence) : engine(MakeConfig(dummy))
    {
        engine.SetResourceArchive(SOFT3D_TEST_ARCHIVE);
        engine.SetPersistenceDirectory(persistence.u16string());
        CHECK(engine.Init() == soft3d::S3D_OK);
        auto sceneOwner = std::make_unique<game::Scene>(engine);
        scene = sceneOwner.get();
        CHECK(sceneOwner->Initialize() == soft3d::S3D_OK);
        engine.SetSceneHost(std::move(sceneOwner));
        interface = std::make_unique<game::GameSI>();
        interface->Bind({scene, scene->GetUnitManager(), scene->GetCameraController(),
                         scene->GetPlayer(), scene->GetGameUi(), scene->GetAudio(),
                         scene->GetResources(), scene->GetBsp(), scene->GetControlMap()});
        engine.SetScriptInterface(interface.get());
        soft3d::GameplayHooks hooks;
        hooks.startNewGame = [this](const soft3d::NewGameOptions& options) { scene->StartNewGame(options); };
        hooks.loadGame = [this](int slot) { return scene->LoadSaveSlot(slot); };
        hooks.returnToMenu = [this] { scene->ReturnToMainMenu(); };
        engine.SetGameplayHooks(std::move(hooks));
        scene->GetUiController()->InstallHooks();
        engine.LoadGameState();
        engine.Start();
    }

    ~GameFixture()
    {
        engine.SetTraceSink(nullptr);
        engine.SetScriptInterface(nullptr);
    }

    static soft3d::EngineConfig MakeConfig(soft3d::platform::DummyVideoBackend*& video)
    {
        soft3d::EngineConfig config;
        config.width = 320;
        config.height = 240;
        config.clock = std::make_unique<TestClock>();
        auto backend = std::make_unique<soft3d::platform::DummyVideoBackend>();
        video = backend.get();
        config.videoBackend = std::move(backend);
        config.audioBackend = std::make_unique<soft3d::platform::DummyAudioBackend>();
        config.frameDrivenAudio = true;
        return config;
    }

    soft3d::platform::DummyVideoBackend* dummy = nullptr;
    soft3d::GameEngine engine;
    game::Scene* scene = nullptr;
    std::unique_ptr<game::GameSI> interface;
};

uint32_t DeterministicSeed(uint32_t frame)
{
    return 0x12345678U + frame * 0x9e3779b9U;
}

void ApplyInput(soft3d::Input& input, uint32_t frame)
{
    if (frame == 10) input.KeyDown(soft3d::Key::Up, true);
    if (frame > 10 && frame <= 16) input.KeyDown(soft3d::Key::Up, true);
    if (frame == 17) input.KeyUp(soft3d::Key::Up, true);
    if (frame == 40) input.KeyDown(soft3d::Key::Left, true);
    if (frame > 40 && frame <= 46) input.KeyDown(soft3d::Key::Left, true);
    if (frame == 47) input.KeyUp(soft3d::Key::Left, true);
    if (frame == 65) input.KeyDown(soft3d::Key::Right, true);
    if (frame == 67) input.KeyUp(soft3d::Key::Right, true);
}

Fingerprint Capture(GameFixture& fixture)
{
    uint64_t pixels = 1469598103934665603ULL;
    for (uint32_t pixel : fixture.dummy->GetPresentedPixels()) {
        pixels ^= pixel;
        pixels *= 1099511628211ULL;
    }
    return {fixture.scene->GetDay(), fixture.scene->GetMapId(), fixture.scene->GetMapProgress(),
            fixture.scene->GetTransitionStage(), fixture.scene->GetPlayer()->GetCurrentStateId(),
            fixture.scene->GetPlayer()->GetHealth(), fixture.scene->GetPlayer()->GetPosition(),
            fixture.scene->GetPlayer()->GetVelocity(), fixture.scene->GetScriptName(),
            *fixture.scene->GetUnitManager()->GetRandomState(), fixture.engine.GetInput().CaptureState(), pixels};
}

MovieHeader EngineHeader(GameFixture& fixture, const ResourceIdentity& resource, MovieStartMode mode)
{
    MovieHeader header;
    header.startMode = mode;
    header.startSlot = mode == MovieStartMode::Save ? 1 : 0;
    header.initialRandomState = *fixture.scene->GetUnitManager()->GetRandomState();
    header.syncFlags = app::GetMovieSyncFlags();
    header.buildIdentifier = app::GetMovieBuildIdentifier();
    header.resource = resource;
    const auto config = soft3d::SerializeGameConfiguration(fixture.engine.GetConfiguration());
    header.files.push_back({"config.sdt", {config.begin(), config.end()}});
    return header;
}

void Extract(const MovieHeader& header, const std::filesystem::path& directory)
{
    for (const EmbeddedMovieFile& file : header.files) WriteFile(directory / file.name, file.bytes);
}

std::vector<Fingerprint> RunBaseline(const std::filesystem::path& persistence, uint32_t frames)
{
    GameFixture fixture(persistence);
    uint32_t currentFrame = 0;
    fixture.engine.SetRandomSeedSource([&] { return DeterministicSeed(currentFrame); });
    fixture.engine.StartNewGame();
    std::vector<Fingerprint> result;
    for (; currentFrame < frames; ++currentFrame) {
        ApplyInput(fixture.engine.GetInput(), currentFrame);
        CHECK(fixture.engine.RunFrame());
        result.push_back(Capture(fixture));
    }
    return result;
}

std::vector<Fingerprint> RunRecording(const std::filesystem::path& persistence,
                                      const std::filesystem::path& moviePath,
                                      const std::filesystem::path& tracePath,
                                      const ResourceIdentity& resource, uint32_t frames)
{
    app::TraceLog trace(tracePath);
    GameFixture fixture(persistence);
    fixture.engine.SetTraceSink(&trace);
    MovieWriter writer(moviePath, EngineHeader(fixture, resource, MovieStartMode::NewGame));
    uint32_t currentFrame = 0;
    fixture.engine.SetRandomSeedSource([&] {
        const uint32_t seed = DeterministicSeed(currentFrame);
        writer.WriteSeed(currentFrame, seed);
        return seed;
    });
    fixture.engine.StartNewGame();
    trace.CaptureScene(0, *fixture.scene, true);
    std::vector<Fingerprint> result;
    for (; currentFrame < frames; ++currentFrame) {
        ApplyInput(fixture.engine.GetInput(), currentFrame);
        writer.WriteInput(currentFrame, fixture.engine.GetInput());
        CHECK(fixture.engine.RunFrame());
        trace.CaptureScene(currentFrame, *fixture.scene);
        result.push_back(Capture(fixture));
    }
    writer.Finish(currentFrame);
    fixture.engine.SetTraceSink(nullptr);
    trace.Close();
    return result;
}

std::vector<Fingerprint> RunReplay(const std::filesystem::path& persistence,
                                   const std::filesystem::path& moviePath,
                                   const ResourceIdentity& resource, uint32_t frames,
                                   bool toggleFastForward = false)
{
    MovieReader reader(moviePath, resource, app::GetMovieSyncFlags(), app::GetMovieBuildIdentifier());
    Extract(reader.GetHeader(), persistence);
    GameFixture fixture(persistence);
    uint32_t currentFrame = 0;
    fixture.engine.SetRandomSeedSource([&] { return reader.TakeSeed(currentFrame); });
    fixture.scene->GetUnitManager()->SetRandomSeed(reader.GetHeader().initialRandomState);
    (void)reader.PrepareFrame(0);
    if (reader.GetHeader().startMode == MovieStartMode::NewGame) {
        fixture.engine.StartNewGame(reader.GetHeader().newGameOptions);
    } else {
        CHECK(fixture.engine.LoadSaveSlot(reader.GetHeader().startSlot));
    }
    std::vector<Fingerprint> result;
    for (; currentFrame < frames; ++currentFrame) {
        const bool fastForwarding = toggleFastForward && currentFrame < frames / 2;
        fixture.engine.SetFrameLimitingEnabled(!fastForwarding);
        fixture.engine.GetAudioManager().GetDevice().SetOutputSuppressed(fastForwarding);
        CHECK(reader.PrepareFrame(currentFrame));
        fixture.engine.GetInput().RestoreState(reader.GetPreparedInput());
        CHECK(fixture.engine.RunFrame());
        reader.FinishFrame(currentFrame);
        result.push_back(Capture(fixture));
    }
    CHECK(!reader.PrepareFrame(currentFrame));
    CHECK(reader.HasEndMarker());
    return result;
}

void TestRealEngineDeterminism(const TemporaryDirectory& temporary, const ResourceIdentity& resource)
{
    constexpr uint32_t frames = 83;
    const auto baseline = RunBaseline(temporary.path / "baseline", frames);
    const auto recorded = RunRecording(temporary.path / "recording", temporary.path / "engine.s3m",
                                       temporary.path / "engine.trace", resource, frames);
    CHECK(recorded == baseline);
    CHECK(recorded.back().map == 2008 && recorded.back().progress == 100);
    const auto replayed = RunReplay(temporary.path / "replay", temporary.path / "engine.s3m",
                                    resource, frames);
    CHECK(replayed == recorded);
    const auto fastForwarded = RunReplay(temporary.path / "fast-forward-replay",
                                         temporary.path / "engine.s3m", resource, frames, true);
    CHECK(fastForwarded == recorded);
    const std::string trace = [] (const std::filesystem::path& path) {
        const auto bytes = ReadFile(path);
        return std::string(bytes.begin(), bytes.end());
    }(temporary.path / "engine.trace");
    CHECK(trace.find("scene\t") != std::string::npos);
    CHECK(trace.find("map=2008") != std::string::npos);
    CHECK(trace.find("player\t") != std::string::npos);
    CHECK(trace.find("unit\t") != std::string::npos);
    CHECK(trace.find("script\t") != std::string::npos);
    CHECK(trace.find("coverage\t") != std::string::npos);
    CHECK(trace.find("coverage-total\trecords=") != std::string::npos);

    GameFixture mapFixture(temporary.path / "trace-map-name");
    CHECK(mapFixture.scene->LoadMap(101) == 0);
    const std::filesystem::path mapTracePath = temporary.path / "map-name.trace";
    app::TraceLog mapTrace(mapTracePath);
    mapTrace.CaptureScene(0, *mapFixture.scene, true);
    mapTrace.Close();
    const auto mapTraceBytes = ReadFile(mapTracePath);
    const std::string mapTraceText(mapTraceBytes.begin(), mapTraceBytes.end());
    CHECK(mapTraceText.find("map=101\tmap_file=0101.sbp") != std::string::npos);
    CHECK(mapTraceText.find("0_101.sbp") == std::string::npos);
}

void TestSaveAnchoredMovie(const TemporaryDirectory& temporary, const ResourceIdentity& resource)
{
    const std::filesystem::path source = temporary.path / "save-source";
    std::filesystem::create_directories(source);
    {
        GameFixture fixture(source);
        fixture.engine.SetRandomSeedSource([] { return uint32_t{0x42}; });
        fixture.engine.StartNewGame();
        for (int frame = 0; frame < 62; ++frame) CHECK(fixture.engine.RunFrame());
        CHECK(fixture.scene->SaveSaveSlot(1));
    }
    const std::vector<uint8_t> saved = ReadFile(source / "slot1.sav");
    const std::vector<uint8_t> sidecar = ReadFile(source / "spt" / "slot1.sav");

    GameFixture recordingFixture(source);
    MovieHeader header = EngineHeader(recordingFixture, resource, MovieStartMode::Save);
    header.files.push_back({"slot1.sav", saved});
    header.files.push_back({"spt/slot1.sav", sidecar});
    const std::filesystem::path finalMovie = temporary.path / "save-final.s3m";
    MovieWriter saveWriter(finalMovie, header);
    uint32_t currentFrame = 0;
    recordingFixture.engine.SetRandomSeedSource([&] {
        const uint32_t seed = DeterministicSeed(currentFrame + 100);
        saveWriter.WriteSeed(currentFrame, seed);
        return seed;
    });
    CHECK(recordingFixture.engine.LoadSaveSlot(1));
    std::vector<Fingerprint> recorded;
    for (; currentFrame < 12; ++currentFrame) {
        ApplyInput(recordingFixture.engine.GetInput(), currentFrame);
        saveWriter.WriteInput(currentFrame, recordingFixture.engine.GetInput());
        CHECK(recordingFixture.engine.RunFrame());
        recorded.push_back(Capture(recordingFixture));
    }
    saveWriter.Finish(currentFrame);
    const auto replayed = RunReplay(temporary.path / "save-replay", finalMovie, resource, currentFrame);
    CHECK(replayed == recorded);
    CHECK(ReadFile(source / "slot1.sav") == saved);
    CHECK(ReadFile(source / "spt" / "slot1.sav") == sidecar);
}

} // namespace

int main()
{
    try {
        TemporaryDirectory temporary("soft3d-movie");
        const std::filesystem::path sample = temporary.path / "abc.bin";
        WriteFile(sample, {'a', 'b', 'c'});
        const ResourceIdentity sampleIdentity = app::IdentifyResource(sample);
        CHECK(sampleIdentity.size == 3);
        CHECK(app::FormatResourceHash(sampleIdentity) ==
              "ba7816bf8f01cfea414140de5dae2223b00361a396177a9cb410ff61f20015ad");
        const ResourceIdentity resource = app::IdentifyResource(ResourcePath());
        TestFormatAndInput(temporary, resource);
        TestRealEngineDeterminism(temporary, resource);
        TestSaveAnchoredMovie(temporary, resource);
    } catch (const std::exception& error) {
        std::cerr << error.what() << '\n';
        return 1;
    }
    std::cout << "movie format, tracing, new-game replay, and save replay tests passed\n";
    return 0;
}
