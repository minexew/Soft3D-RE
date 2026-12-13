#include "app/Movie.hpp"

#include <algorithm>
#include <cstring>
#include <fstream>
#include <iomanip>
#include <limits>
#include <set>
#include <sstream>
#include <stdexcept>
#include <system_error>

#ifndef SOFT3D_BUILD_ID
#define SOFT3D_BUILD_ID "unknown"
#endif

namespace app {
namespace {

constexpr uint8_t recordInput = 1;
constexpr uint8_t recordSeed = 2;
constexpr uint8_t recordEnd = 0xff;
constexpr uint32_t knownSyncFlags = 15;
constexpr std::size_t maximumEmbeddedFiles = 8;
constexpr uint64_t maximumEmbeddedFileSize = 64 * 1024 * 1024;
constexpr uint64_t maximumEmbeddedTotalSize = 128 * 1024 * 1024;

[[noreturn]] void Fail(const std::filesystem::path& path, const std::string& message)
{
    throw std::runtime_error(path.string() + ": " + message);
}

uint16_t ReadLe16(std::FILE* file, const std::filesystem::path& path)
{
    uint8_t bytes[2];
    if (std::fread(bytes, 1, sizeof(bytes), file) != sizeof(bytes)) {
        Fail(path, "truncated header");
    }
    return static_cast<uint16_t>(bytes[0]) | static_cast<uint16_t>(bytes[1]) << 8;
}

uint32_t ReadLe32(std::FILE* file, const std::filesystem::path& path)
{
    uint8_t bytes[4];
    if (std::fread(bytes, 1, sizeof(bytes), file) != sizeof(bytes)) {
        Fail(path, "truncated header or record");
    }
    return static_cast<uint32_t>(bytes[0]) | static_cast<uint32_t>(bytes[1]) << 8 |
           static_cast<uint32_t>(bytes[2]) << 16 | static_cast<uint32_t>(bytes[3]) << 24;
}

uint64_t ReadLe64(std::FILE* file, const std::filesystem::path& path)
{
    const uint64_t low = ReadLe32(file, path);
    return low | static_cast<uint64_t>(ReadLe32(file, path)) << 32;
}

void AppendLe16(std::vector<uint8_t>& output, uint16_t value)
{
    output.push_back(static_cast<uint8_t>(value));
    output.push_back(static_cast<uint8_t>(value >> 8));
}

void AppendLe32(std::vector<uint8_t>& output, uint32_t value)
{
    output.push_back(static_cast<uint8_t>(value));
    output.push_back(static_cast<uint8_t>(value >> 8));
    output.push_back(static_cast<uint8_t>(value >> 16));
    output.push_back(static_cast<uint8_t>(value >> 24));
}

bool IsEmbeddedName(const std::string& name)
{
    if (name == "config.sdt" || name == "7days.bin") {
        return true;
    }
    for (int slot = 1; slot <= 3; ++slot) {
        if (name == "slot" + std::to_string(slot) + ".sav" ||
            name == "spt/slot" + std::to_string(slot) + ".sav") {
            return true;
        }
    }
    return false;
}

void ValidateHeader(const MovieHeader& header, const std::filesystem::path& path)
{
    const auto mode = static_cast<uint8_t>(header.startMode);
    if (mode > static_cast<uint8_t>(MovieStartMode::Save)) {
        Fail(path, "unknown start mode");
    }
    if ((header.startMode == MovieStartMode::Save && (header.startSlot < 1 || header.startSlot > 3)) ||
        (header.startMode != MovieStartMode::Save && header.startSlot != 0)) {
        Fail(path, "invalid start slot");
    }
    if ((header.syncFlags & ~knownSyncFlags) != 0) {
        Fail(path, "unknown synchronization flags");
    }
    if ((header.syncFlags & movieFrameDrivenAudioFlag) == 0) {
        Fail(path, "version 2 requires frame-driven logical audio");
    }
    if (header.buildIdentifier.size() > 4096) {
        Fail(path, "build identifier is too long");
    }
    if (header.files.empty() || header.files.size() > maximumEmbeddedFiles) {
        Fail(path, "embedded file count is invalid");
    }

    std::set<std::string> names;
    uint64_t totalSize = 0;
    for (const EmbeddedMovieFile& embedded : header.files) {
        if (!IsEmbeddedName(embedded.name)) {
            Fail(path, "unsafe or unknown embedded path: " + embedded.name);
        }
        if (!names.insert(embedded.name).second) {
            Fail(path, "duplicate embedded path: " + embedded.name);
        }
        if (embedded.bytes.size() > maximumEmbeddedFileSize ||
            totalSize + embedded.bytes.size() > maximumEmbeddedTotalSize) {
            Fail(path, "embedded files exceed size limits");
        }
        totalSize += embedded.bytes.size();
    }
    if (names.count("config.sdt") == 0) {
        Fail(path, "config.sdt is missing");
    }
    if (header.startMode == MovieStartMode::Save) {
        const std::string stem = "slot" + std::to_string(header.startSlot) + ".sav";
        if (names.count(stem) == 0 || names.count("spt/" + stem) == 0) {
            Fail(path, "the initial save and script sidecar must both be embedded");
        }
    }
}

class Sha256 {
public:
    void Update(const uint8_t* data, std::size_t size)
    {
        totalBytes += size;
        while (size != 0) {
            const std::size_t count = std::min(size, buffer.size() - buffered);
            std::memcpy(buffer.data() + buffered, data, count);
            buffered += count;
            data += count;
            size -= count;
            if (buffered == buffer.size()) {
                Transform(buffer.data());
                buffered = 0;
            }
        }
    }

    std::array<uint8_t, 32> Finish()
    {
        const uint64_t bitCount = totalBytes * 8;
        buffer[buffered++] = 0x80;
        if (buffered > 56) {
            std::fill(buffer.begin() + buffered, buffer.end(), 0);
            Transform(buffer.data());
            buffered = 0;
        }
        std::fill(buffer.begin() + buffered, buffer.begin() + 56, 0);
        for (std::size_t index = 0; index < 8; ++index) {
            buffer[63 - index] = static_cast<uint8_t>(bitCount >> (index * 8));
        }
        Transform(buffer.data());

        std::array<uint8_t, 32> output{};
        for (std::size_t index = 0; index < state.size(); ++index) {
            output[index * 4] = static_cast<uint8_t>(state[index] >> 24);
            output[index * 4 + 1] = static_cast<uint8_t>(state[index] >> 16);
            output[index * 4 + 2] = static_cast<uint8_t>(state[index] >> 8);
            output[index * 4 + 3] = static_cast<uint8_t>(state[index]);
        }
        return output;
    }

private:
    static uint32_t Rotate(uint32_t value, unsigned bits)
    {
        return value >> bits | value << (32 - bits);
    }

    void Transform(const uint8_t* block)
    {
        static constexpr std::array<uint32_t, 64> constants = {
            0x428a2f98, 0x71374491, 0xb5c0fbcf, 0xe9b5dba5, 0x3956c25b, 0x59f111f1, 0x923f82a4, 0xab1c5ed5,
            0xd807aa98, 0x12835b01, 0x243185be, 0x550c7dc3, 0x72be5d74, 0x80deb1fe, 0x9bdc06a7, 0xc19bf174,
            0xe49b69c1, 0xefbe4786, 0x0fc19dc6, 0x240ca1cc, 0x2de92c6f, 0x4a7484aa, 0x5cb0a9dc, 0x76f988da,
            0x983e5152, 0xa831c66d, 0xb00327c8, 0xbf597fc7, 0xc6e00bf3, 0xd5a79147, 0x06ca6351, 0x14292967,
            0x27b70a85, 0x2e1b2138, 0x4d2c6dfc, 0x53380d13, 0x650a7354, 0x766a0abb, 0x81c2c92e, 0x92722c85,
            0xa2bfe8a1, 0xa81a664b, 0xc24b8b70, 0xc76c51a3, 0xd192e819, 0xd6990624, 0xf40e3585, 0x106aa070,
            0x19a4c116, 0x1e376c08, 0x2748774c, 0x34b0bcb5, 0x391c0cb3, 0x4ed8aa4a, 0x5b9cca4f, 0x682e6ff3,
            0x748f82ee, 0x78a5636f, 0x84c87814, 0x8cc70208, 0x90befffa, 0xa4506ceb, 0xbef9a3f7, 0xc67178f2,
        };
        uint32_t words[64];
        for (std::size_t index = 0; index < 16; ++index) {
            words[index] = static_cast<uint32_t>(block[index * 4]) << 24 |
                           static_cast<uint32_t>(block[index * 4 + 1]) << 16 |
                           static_cast<uint32_t>(block[index * 4 + 2]) << 8 | block[index * 4 + 3];
        }
        for (std::size_t index = 16; index < 64; ++index) {
            const uint32_t s0 = Rotate(words[index - 15], 7) ^ Rotate(words[index - 15], 18) ^
                                (words[index - 15] >> 3);
            const uint32_t s1 = Rotate(words[index - 2], 17) ^ Rotate(words[index - 2], 19) ^
                                (words[index - 2] >> 10);
            words[index] = words[index - 16] + s0 + words[index - 7] + s1;
        }

        uint32_t a = state[0];
        uint32_t b = state[1];
        uint32_t c = state[2];
        uint32_t d = state[3];
        uint32_t e = state[4];
        uint32_t f = state[5];
        uint32_t g = state[6];
        uint32_t h = state[7];
        for (std::size_t index = 0; index < 64; ++index) {
            const uint32_t sum1 = Rotate(e, 6) ^ Rotate(e, 11) ^ Rotate(e, 25);
            const uint32_t choice = (e & f) ^ (~e & g);
            const uint32_t first = h + sum1 + choice + constants[index] + words[index];
            const uint32_t sum0 = Rotate(a, 2) ^ Rotate(a, 13) ^ Rotate(a, 22);
            const uint32_t majority = (a & b) ^ (a & c) ^ (b & c);
            const uint32_t second = sum0 + majority;
            h = g;
            g = f;
            f = e;
            e = d + first;
            d = c;
            c = b;
            b = a;
            a = first + second;
        }
        state[0] += a;
        state[1] += b;
        state[2] += c;
        state[3] += d;
        state[4] += e;
        state[5] += f;
        state[6] += g;
        state[7] += h;
    }

    std::array<uint32_t, 8> state = {
        0x6a09e667, 0xbb67ae85, 0x3c6ef372, 0xa54ff53a,
        0x510e527f, 0x9b05688c, 0x1f83d9ab, 0x5be0cd19,
    };
    std::array<uint8_t, 64> buffer{};
    std::size_t buffered = 0;
    uint64_t totalBytes = 0;
};

} // namespace

std::string GetMovieBuildIdentifier()
{
    return SOFT3D_BUILD_ID;
}

uint32_t GetMovieSyncFlags()
{
    uint32_t flags = 0;
#ifdef SOFT3D_SPK_ENGLISH_LAYOUT
    flags |= 1;
#endif
#ifdef SOFT3D_TRIG_USE_MATH
    flags |= 2;
#endif
#ifdef SOFT3D_AUDIO_REVERSE_NIBBLE_ORDER
    flags |= 4;
#endif
    flags |= movieFrameDrivenAudioFlag;
    return flags;
}

ResourceIdentity IdentifyResource(const std::filesystem::path& path)
{
    std::error_code error;
    ResourceIdentity identity;
    identity.size = std::filesystem::file_size(path, error);
    if (error) {
        throw std::runtime_error("Cannot determine resource archive size: " + path.string());
    }

    std::ifstream input(path, std::ios::binary);
    if (!input) {
        throw std::runtime_error("Cannot open resource archive for identification: " + path.string());
    }
    Sha256 hash;
    std::array<uint8_t, 64 * 1024> buffer{};
    uint64_t total = 0;
    while (input) {
        input.read(reinterpret_cast<char*>(buffer.data()), buffer.size());
        const std::streamsize count = input.gcount();
        if (count > 0) {
            hash.Update(buffer.data(), static_cast<std::size_t>(count));
            total += static_cast<uint64_t>(count);
        }
    }
    if (!input.eof() || total != identity.size) {
        throw std::runtime_error("Resource archive changed or could not be read: " + path.string());
    }
    identity.sha256 = hash.Finish();
    return identity;
}

std::string FormatResourceHash(const ResourceIdentity& identity)
{
    std::ostringstream output;
    output << std::hex << std::setfill('0');
    for (uint8_t byte : identity.sha256) {
        output << std::setw(2) << static_cast<unsigned>(byte);
    }
    return output.str();
}

MovieWriter::MovieWriter(const std::filesystem::path& moviePath, const MovieHeader& movieHeader)
    : path(moviePath)
{
    ValidateHeader(movieHeader, path);
    file = std::fopen(path.string().c_str(), "wbx");
    if (file == nullptr) {
        Fail(path, "cannot create movie (an existing file is never overwritten)");
    }
    if (std::setvbuf(file, nullptr, _IONBF, 0) != 0) {
        Abort();
        Fail(path, "cannot disable movie buffering");
    }

    try {
        WriteBytes("S3DM", 4);
        std::vector<uint8_t> fixed;
        AppendLe16(fixed, movieFormatVersion);
        AppendLe16(fixed, 0);
        fixed.push_back(static_cast<uint8_t>(movieHeader.startMode));
        fixed.push_back(movieHeader.startSlot);
        AppendLe16(fixed, 0);
        AppendLe32(fixed, movieHeader.initialRandomState);
        AppendLe32(fixed, static_cast<uint32_t>(movieHeader.newGameOptions.weapon));
        AppendLe32(fixed, static_cast<uint32_t>(movieHeader.newGameOptions.outfit));
        AppendLe32(fixed, movieHeader.syncFlags);
        AppendLe32(fixed, static_cast<uint32_t>(movieHeader.resource.size));
        AppendLe32(fixed, static_cast<uint32_t>(movieHeader.resource.size >> 32));
        WriteBytes(fixed.data(), fixed.size());
        WriteBytes(movieHeader.resource.sha256.data(), movieHeader.resource.sha256.size());
        std::vector<uint8_t> length;
        AppendLe32(length, static_cast<uint32_t>(movieHeader.buildIdentifier.size()));
        WriteBytes(length.data(), length.size());
        WriteBytes(movieHeader.buildIdentifier.data(), movieHeader.buildIdentifier.size());
        length.clear();
        AppendLe32(length, static_cast<uint32_t>(movieHeader.files.size()));
        WriteBytes(length.data(), length.size());
        for (const EmbeddedMovieFile& embedded : movieHeader.files) {
            std::vector<uint8_t> fileHeader;
            AppendLe16(fileHeader, static_cast<uint16_t>(embedded.name.size()));
            WriteBytes(fileHeader.data(), fileHeader.size());
            WriteBytes(embedded.name.data(), embedded.name.size());
            fileHeader.clear();
            AppendLe32(fileHeader, static_cast<uint32_t>(embedded.bytes.size()));
            AppendLe32(fileHeader, static_cast<uint32_t>(embedded.bytes.size() >> 32));
            WriteBytes(fileHeader.data(), fileHeader.size());
            WriteBytes(embedded.bytes.data(), embedded.bytes.size());
        }
    } catch (...) {
        Abort();
        throw;
    }
}

MovieWriter::~MovieWriter()
{
    Abort();
}

void MovieWriter::WriteBytes(const void* data, std::size_t size)
{
    if (size != 0 && std::fwrite(data, 1, size, file) != size) {
        Fail(path, "movie write failed");
    }
}

void MovieWriter::WriteRecord(const std::vector<uint8_t>& record)
{
    if (!active) {
        Fail(path, "movie recording is already stopped");
    }
    WriteBytes(record.data(), record.size());
    if (std::fflush(file) != 0) {
        Fail(path, "movie flush failed");
    }
}

void MovieWriter::WriteInput(uint32_t frame, const soft3d::Input& input)
{
    std::vector<uint8_t> record;
    record.reserve(5 + soft3d::Input::keySlotCount * 2 + 1);
    record.push_back(recordInput);
    AppendLe32(record, frame);
    const auto state = input.CaptureState();
    record.insert(record.end(), state.begin(), state.end());
    WriteRecord(record);
}

void MovieWriter::WriteSeed(uint32_t frame, uint32_t seed)
{
    std::vector<uint8_t> record;
    record.reserve(9);
    record.push_back(recordSeed);
    AppendLe32(record, frame);
    AppendLe32(record, seed);
    WriteRecord(record);
}

void MovieWriter::Finish(uint32_t nextFrame)
{
    if (!active) {
        return;
    }
    std::vector<uint8_t> record;
    record.push_back(recordEnd);
    AppendLe32(record, nextFrame);
    WriteRecord(record);
    active = false;
    if (std::fclose(file) != 0) {
        file = nullptr;
        Fail(path, "movie close failed");
    }
    file = nullptr;
}

void MovieWriter::Abort() noexcept
{
    active = false;
    if (file != nullptr) {
        std::fclose(file);
        file = nullptr;
    }
}

MovieReader::MovieReader(const std::filesystem::path& moviePath, const ResourceIdentity& currentResource,
                         uint32_t currentSyncFlags, const std::string& currentBuildIdentifier)
    : path(moviePath)
{
    file = std::fopen(path.string().c_str(), "rb");
    if (file == nullptr) {
        Fail(path, "cannot open movie");
    }
    try {
        char magic[4];
        ReadBytes(magic, sizeof(magic));
        if (std::memcmp(magic, "S3DM", sizeof(magic)) != 0) {
            Fail(path, "not an S3DM movie");
        }
        const uint16_t version = ReadLe16(file, path);
        if (version != movieFormatVersion) {
            Fail(path, "unsupported movie version " + std::to_string(version) +
                       "; version 2 requires frame-driven logical audio");
        }
        if (ReadLe16(file, path) != 0) {
            Fail(path, "unsupported header flags");
        }
        uint8_t start[2];
        ReadBytes(start, sizeof(start));
        header.startMode = static_cast<MovieStartMode>(start[0]);
        header.startSlot = start[1];
        if (ReadLe16(file, path) != 0) {
            Fail(path, "nonzero reserved header field");
        }
        header.initialRandomState = ReadLe32(file, path);
        header.newGameOptions.weapon = static_cast<int32_t>(ReadLe32(file, path));
        header.newGameOptions.outfit = static_cast<int32_t>(ReadLe32(file, path));
        header.syncFlags = ReadLe32(file, path);
        header.resource.size = ReadLe64(file, path);
        ReadBytes(header.resource.sha256.data(), header.resource.sha256.size());

        const uint32_t buildSize = ReadLe32(file, path);
        if (buildSize > 4096) {
            Fail(path, "build identifier is too long");
        }
        header.buildIdentifier.resize(buildSize);
        ReadBytes(header.buildIdentifier.data(), header.buildIdentifier.size());
        const uint32_t fileCount = ReadLe32(file, path);
        if (fileCount == 0 || fileCount > maximumEmbeddedFiles) {
            Fail(path, "embedded file count is invalid");
        }
        uint64_t totalSize = 0;
        for (uint32_t index = 0; index < fileCount; ++index) {
            const uint16_t nameSize = ReadLe16(file, path);
            if (nameSize == 0 || nameSize > 64) {
                Fail(path, "embedded path length is invalid");
            }
            EmbeddedMovieFile embedded;
            embedded.name.resize(nameSize);
            ReadBytes(embedded.name.data(), embedded.name.size());
            const uint64_t byteCount = ReadLe64(file, path);
            if (byteCount > maximumEmbeddedFileSize ||
                totalSize + byteCount > maximumEmbeddedTotalSize) {
                Fail(path, "embedded files exceed size limits");
            }
            embedded.bytes.resize(static_cast<std::size_t>(byteCount));
            ReadBytes(embedded.bytes.data(), embedded.bytes.size());
            totalSize += byteCount;
            header.files.push_back(std::move(embedded));
        }
        ValidateHeader(header, path);

        if (header.resource.size != currentResource.size ||
            header.resource.sha256 != currentResource.sha256) {
            Fail(path, "resource mismatch; movie uses SHA-256 " + FormatResourceHash(header.resource) +
                       ", current archive is " + FormatResourceHash(currentResource));
        }
        if (header.syncFlags != currentSyncFlags) {
            Fail(path, "build synchronization flags differ; movie=" +
                       std::to_string(header.syncFlags) + ", current=" +
                       std::to_string(currentSyncFlags));
        }
        if (header.buildIdentifier != currentBuildIdentifier) {
            warnings.push_back("Build identifier differs; movie=" + header.buildIdentifier +
                               ", current=" + currentBuildIdentifier);
        }
    } catch (...) {
        if (file != nullptr) {
            std::fclose(file);
            file = nullptr;
        }
        throw;
    }
}

MovieReader::~MovieReader()
{
    if (file != nullptr) {
        std::fclose(file);
    }
}

void MovieReader::ReadBytes(void* data, std::size_t size)
{
    if (size != 0 && std::fread(data, 1, size, file) != size) {
        Fail(path, "truncated movie");
    }
}

bool MovieReader::ReadRecord(Record& record)
{
    const int type = std::fgetc(file);
    if (type == EOF) {
        if (std::ferror(file)) {
            Fail(path, "movie read failed");
        }
        return false;
    }
    record = {};
    record.type = static_cast<uint8_t>(type);
    record.frame = ReadLe32(file, path);
    switch (record.type) {
    case recordInput:
        ReadBytes(record.input.data(), record.input.size());
        break;
    case recordSeed:
        record.seed = ReadLe32(file, path);
        break;
    case recordEnd:
        break;
    default:
        Fail(path, "unknown record type " + std::to_string(record.type));
    }
    return true;
}

void MovieReader::RequireRecordBoundaryEof()
{
    if (std::fgetc(file) != EOF) {
        Fail(path, "data follows the end record");
    }
    if (std::ferror(file)) {
        Fail(path, "movie read failed after end record");
    }
    atEof = true;
}

bool MovieReader::PrepareFrame(uint32_t frame)
{
    if (prepared) {
        if (preparedFrame != frame) {
            Fail(path, "frame " + std::to_string(frame) + " was prepared out of order");
        }
        return inputReady && !(hasEndMarker && endFrame == frame);
    }
    prepared = true;
    preparedFrame = frame;
    inputReady = false;
    pendingSeeds.clear();

    while (!atEof && !hasEndMarker) {
        if (!lookahead) {
            Record record;
            if (!ReadRecord(record)) {
                atEof = true;
                break;
            }
            lookahead = std::move(record);
        }
        if (lookahead->frame < frame) {
            Fail(path, "record belongs to an earlier frame");
        }
        if (lookahead->frame > frame) {
            break;
        }
        Record record = *lookahead;
        lookahead.reset();
        if (record.type == recordSeed) {
            pendingSeeds.push_back(record.seed);
        } else if (record.type == recordInput) {
            if (inputReady) {
                Fail(path, "duplicate input record for frame " + std::to_string(frame));
            }
            preparedInput = record.input;
            inputReady = true;
        } else {
            if (inputReady) {
                Fail(path, "end record shares a frame with an input record");
            }
            hasEndMarker = true;
            endFrame = frame;
            RequireRecordBoundaryEof();
        }
    }

    if (hasEndMarker && endFrame == frame) {
        return false;
    }
    if (inputReady) {
        return true;
    }
    if (atEof || hasEndMarker) {
        return false;
    }
    Fail(path, "missing input record for frame " + std::to_string(frame));
}

uint32_t MovieReader::TakeSeed(uint32_t frame)
{
    if (!prepared || preparedFrame != frame) {
        Fail(path, "seed requested before its frame was prepared");
    }
    if (pendingSeeds.empty()) {
        Fail(path, "movie has no seed checkpoint for frame " + std::to_string(frame));
    }
    const uint32_t seed = pendingSeeds.front();
    pendingSeeds.pop_front();
    return seed;
}

void MovieReader::FinishFrame(uint32_t frame)
{
    if (!prepared || preparedFrame != frame || !inputReady) {
        Fail(path, "frame completion does not match the prepared input");
    }
    if (!pendingSeeds.empty()) {
        Fail(path, "replay did not consume all seed checkpoints for frame " + std::to_string(frame));
    }
    prepared = false;
}

} // namespace app
