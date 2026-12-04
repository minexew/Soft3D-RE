#pragma once

#include "game/Scene.hpp"
#include "soft3d/Trace.hpp"

#include <cstdint>
#include <cstdio>
#include <filesystem>
#include <map>
#include <string>

namespace app {

class TraceLog final : public soft3d::TraceSink {
public:
    explicit TraceLog(const std::filesystem::path& path);
    ~TraceLog() override;

    TraceLog(const TraceLog&) = delete;
    TraceLog& operator=(const TraceLog&) = delete;

    void OnFrameBegin(uint64_t frame) override;
    void OnFrameEnd(uint64_t frame, bool succeeded) override;
    void OnScriptCommand(uint64_t frame, std::u16string_view script, int32_t task,
                         uint32_t command, uint32_t ordinal) override;
    void OnUnit(uint64_t frame, bool added, bool destroy, int bucket,
                int32_t unitId, int32_t unitType) override;

    void CaptureScene(uint64_t frame, const game::Scene& scene, bool initial = false);
    void Close() noexcept;

private:
    struct CoverageKey {
        std::string script;
        int32_t task;
        uint32_t command;
        uint32_t ordinal;

        bool operator<(const CoverageKey& other) const;
    };
    struct CoverageValue {
        uint64_t calls = 0;
        uint64_t firstFrame = 0;
        uint64_t lastFrame = 0;
    };

    void Write(const std::string& line);

    std::filesystem::path path;
    std::FILE* file = nullptr;
    bool active = true;
    bool hasScene = false;
    int day = -1;
    int map = -1;
    int mapProgress = -2;
    int transitionStage = -1;
    int nextMap = -1;
    int nextEpisode = -1;
    int playerState = -2;
    bool day1Fallback = false;
    std::u16string script;
    std::map<CoverageKey, CoverageValue> coverage;
};

} // namespace app
