#pragma once

#include <cstdint>
#include <string_view>

namespace soft3d {

class TraceSink {
public:
    virtual ~TraceSink() = default;

    virtual void OnFrameBegin(uint64_t) {}
    virtual void OnFrameEnd(uint64_t, bool) {}
    virtual void OnScriptCommand(uint64_t, std::u16string_view, int32_t, uint32_t, uint32_t) {}
    virtual void OnUnit(uint64_t, bool, bool, int, int32_t, int32_t) {}
};

} // namespace soft3d
