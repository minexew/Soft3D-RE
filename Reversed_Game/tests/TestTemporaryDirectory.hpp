#ifndef SOFT3D_TEST_TEMPORARY_DIRECTORY_HPP
#define SOFT3D_TEST_TEMPORARY_DIRECTORY_HPP

#include <atomic>
#include <chrono>
#include <cstdint>
#include <filesystem>
#include <stdexcept>
#include <string>
#include <system_error>

#ifdef _WIN32
#include <process.h>
#else
#include <unistd.h>
#endif

namespace soft3d_test {

inline std::uint64_t ProcessId()
{
#ifdef _WIN32
    return static_cast<std::uint64_t>(_getpid());
#else
    return static_cast<std::uint64_t>(getpid());
#endif
}

class TemporaryDirectory {
public:
    explicit TemporaryDirectory(const std::string& name = "soft3d-test")
    {
        static std::atomic<std::uint64_t> sequence{0};
        const auto timestamp = std::chrono::high_resolution_clock::now().time_since_epoch().count();
        const std::string prefix = name + "-" + std::to_string(ProcessId()) + "-" +
            std::to_string(timestamp) + "-";
        for (unsigned int attempt = 0; attempt < 100; ++attempt) {
            path = std::filesystem::temp_directory_path() /
                (prefix + std::to_string(sequence.fetch_add(1)));
            std::error_code error;
            if (std::filesystem::create_directory(path, error)) {
                return;
            }
            if (error) {
                throw std::system_error(error, "cannot create temporary test directory");
            }
        }
        throw std::runtime_error("cannot allocate a unique temporary test directory");
    }

    ~TemporaryDirectory()
    {
        std::error_code error;
        std::filesystem::remove_all(path, error);
    }

    TemporaryDirectory(const TemporaryDirectory&) = delete;
    TemporaryDirectory& operator=(const TemporaryDirectory&) = delete;

    std::filesystem::path path;
};

class TemporaryFile {
public:
    explicit TemporaryFile(const std::string& name)
        : directory(name)
        , path(directory.path / name)
    {
    }

    std::u16string WidePath() const
    {
        const std::string narrow = path.string();
        return std::u16string(narrow.begin(), narrow.end());
    }

    TemporaryDirectory directory;
    std::filesystem::path path;
};

} // namespace soft3d_test

#endif
