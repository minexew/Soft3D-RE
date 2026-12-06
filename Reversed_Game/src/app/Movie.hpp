#pragma once

#include "soft3d/GameContent.hpp"
#include "soft3d/Input.hpp"

#include <array>
#include <cstdint>
#include <cstdio>
#include <deque>
#include <filesystem>
#include <optional>
#include <string>
#include <vector>

namespace app {

constexpr uint16_t movieFormatVersion = 2;
constexpr uint32_t movieFrameDrivenAudioFlag = 8;

enum class MovieStartMode : uint8_t {
    Boot = 0,
    NewGame = 1,
    Save = 2,
};

struct ResourceIdentity {
    uint64_t size = 0;
    std::array<uint8_t, 32> sha256{};
};

struct EmbeddedMovieFile {
    std::string name;
    std::vector<uint8_t> bytes;
};

struct MovieHeader {
    MovieStartMode startMode = MovieStartMode::Boot;
    uint8_t startSlot = 0;
    soft3d::NewGameOptions newGameOptions;
    uint32_t initialRandomState = 0;
    uint32_t syncFlags = 0;
    std::string buildIdentifier;
    ResourceIdentity resource;
    std::vector<EmbeddedMovieFile> files;
};

std::string GetMovieBuildIdentifier();
uint32_t GetMovieSyncFlags();
ResourceIdentity IdentifyResource(const std::filesystem::path& path);
std::string FormatResourceHash(const ResourceIdentity& identity);

class MovieWriter {
public:
    MovieWriter(const std::filesystem::path& path, const MovieHeader& header);
    ~MovieWriter();

    MovieWriter(const MovieWriter&) = delete;
    MovieWriter& operator=(const MovieWriter&) = delete;

    void WriteInput(uint32_t frame, const soft3d::Input& input);
    void WriteSeed(uint32_t frame, uint32_t seed);
    void Finish(uint32_t nextFrame);
    void Abort() noexcept;

private:
    void WriteBytes(const void* data, std::size_t size);
    void WriteRecord(const std::vector<uint8_t>& record);

    std::filesystem::path path;
    std::FILE* file = nullptr;
    bool active = true;
};

class MovieReader {
public:
    MovieReader(const std::filesystem::path& path, const ResourceIdentity& currentResource,
                uint32_t currentSyncFlags, const std::string& currentBuildIdentifier);
    ~MovieReader();

    MovieReader(const MovieReader&) = delete;
    MovieReader& operator=(const MovieReader&) = delete;

    const MovieHeader& GetHeader() const { return header; }
    const std::vector<std::string>& GetWarnings() const { return warnings; }
    bool PrepareFrame(uint32_t frame);
    const soft3d::Input::StateSnapshot& GetPreparedInput() const { return preparedInput; }
    uint32_t TakeSeed(uint32_t frame);
    void FinishFrame(uint32_t frame);
    bool HasEndMarker() const { return hasEndMarker; }
    bool IsAtEof() const { return atEof; }
    std::optional<uint32_t> GetEndFrame() const { return endFrame; }

private:
    struct Record {
        uint8_t type = 0;
        uint32_t frame = 0;
        uint32_t seed = 0;
        soft3d::Input::StateSnapshot input{};
    };

    bool ReadRecord(Record& record);
    void ReadBytes(void* data, std::size_t size);
    void RequireRecordBoundaryEof();

    std::filesystem::path path;
    std::FILE* file = nullptr;
    MovieHeader header;
    std::vector<std::string> warnings;
    std::optional<Record> lookahead;
    std::deque<uint32_t> pendingSeeds;
    soft3d::Input::StateSnapshot preparedInput{};
    uint32_t preparedFrame = 0;
    bool prepared = false;
    bool inputReady = false;
    bool hasEndMarker = false;
    bool atEof = false;
    std::optional<uint32_t> endFrame;
};

} // namespace app
