#include "soft3d/s3dMemory.hpp"

#include <windows.h>

namespace soft3d {
namespace {

int64_t QueryMemory(bool freeMemory)
{
    MEMORYSTATUSEX information{};
    information.dwLength = sizeof(information);
    if (!GlobalMemoryStatusEx(&information)) {
        return -1;
    }
    return static_cast<int64_t>(freeMemory ? information.ullAvailPhys : information.ullTotalPhys);
}

} // namespace

int64_t MemTotal()
{
    return QueryMemory(false);
}

int64_t MemRemain()
{
    return QueryMemory(true);
}

} // namespace soft3d
