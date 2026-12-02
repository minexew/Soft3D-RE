#include "platform/File.hpp"

#include <filesystem>
#include <string>

namespace soft3d::platform {
namespace {

bool NormalizeMode(const char16_t* mode, std::u16string& normalized,
                   bool& createIfMissing, bool& seekToEnd)
{
    uint32_t flags = 0;
    for (; *mode != u'\0'; ++mode) {
        switch (*mode) {
        case u'r':
        case u't':
            break;
        case u'w':
            flags |= 0x6;
            break;
        case u'a':
            flags |= 0x1a;
            break;
        case u'b':
            flags |= 0x1;
            break;
        case u'+':
            flags |= 0x2;
            break;
        default:
            return false;
        }
    }

    createIfMissing = (flags & 0x8) != 0 && (flags & 0x4) == 0;
    seekToEnd = (flags & 0x10) != 0;
    if ((flags & 0x4) != 0) {
        normalized = u"w";
    } else if (createIfMissing) {
        normalized = u"r+";
    } else {
        normalized = u"r";
    }
    if (!createIfMissing && (flags & 0x2) != 0) {
        normalized += u'+';
    }
    if ((flags & 0x1) != 0) {
        normalized += u'b';
    }
    return true;
}

#ifdef _WIN32
std::wstring Wide(const char16_t* text, bool path)
{
    std::wstring result;
    for (; *text != u'\0'; ++text) {
        wchar_t c = static_cast<wchar_t>(*text);
        if (path && c == L'\\') {
            c = L'/';
        }
        result.push_back(c);
    }
    return result;
}
#else
std::string Narrow(const char16_t* text, bool path)
{
    std::string result;
    for (; *text != u'\0'; ++text) {
        char c = static_cast<char>(*text);
        if (path && c == '\\') {
            c = '/';
        }
        result.push_back(c);
    }
    return result;
}
#endif

} // namespace

File::~File()
{
    Close();
}

bool File::Open(const char16_t* path, const char16_t* mode)
{
    std::u16string normalizedMode;
    bool createIfMissing = false;
    bool seekToEnd = false;
    if (!NormalizeMode(mode, normalizedMode, createIfMissing, seekToEnd)) {
        handle = nullptr;
        return false;
    }
#ifdef _WIN32
    const auto hostPath = Wide(path, true);
#else
    const auto hostPath = Narrow(path, true);
#endif
    if (createIfMissing) {
        std::error_code error;
        const bool exists = std::filesystem::exists(std::filesystem::path(hostPath), error);
        if (!error && !exists) {
            normalizedMode[0] = u'w';
        }
    }
#ifdef _WIN32
    const auto hostMode = Wide(normalizedMode.c_str(), false);
    std::FILE* opened = _wfopen(hostPath.c_str(), hostMode.c_str());
#else
    const auto hostMode = Narrow(normalizedMode.c_str(), false);
    std::FILE* opened = std::fopen(hostPath.c_str(), hostMode.c_str());
#endif
    if (opened == nullptr) {
        handle = nullptr;
        return false;
    }
    if (seekToEnd) {
        std::fseek(opened, 0, SEEK_END);
    }

    handle = opened;
    return true;
}

void File::Close()
{
    if (handle != nullptr) {
        std::fclose(handle);
        handle = nullptr;
    }
}

void File::Seek(uint32_t offset, int whence)
{
    std::fseek(handle, static_cast<long>(offset), whence);
}

uint32_t File::Tell() const
{
    return static_cast<uint32_t>(std::ftell(handle));
}

uint32_t File::Read(void* destination, uint32_t bytes)
{
    return static_cast<uint32_t>(std::fread(destination, 1, bytes, handle));
}

uint32_t File::Read(void* destination, uint32_t size, uint32_t count)
{
    return Read(destination, size * count);
}

int File::Write(const void* source, uint32_t bytes)
{
    return std::fwrite(source, 1, bytes, handle) == bytes ? 0 : -1;
}

} // namespace soft3d::platform
