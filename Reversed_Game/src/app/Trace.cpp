#include "app/Trace.hpp"

#include <stdexcept>

namespace app {
namespace {

std::string Text(std::u16string_view input)
{
    std::string output;
    output.reserve(input.size());
    for (char16_t character : input) {
        if (character == u'\t' || character == u'\n' || character == u'\r') {
            output.push_back(' ');
        } else {
            output.push_back(static_cast<char>(character & 0xff));
        }
    }
    return output;
}

std::string MapFile(int map)
{
    return map >= 0 && map < 1000 ? "0_" + std::to_string(map) + ".sbp"
                                  : std::to_string(map) + ".sbp";
}

} // namespace

TraceLog::TraceLog(const std::filesystem::path& tracePath) : path(tracePath)
{
    file = std::fopen(path.string().c_str(), "wbx");
    if (file == nullptr) {
        throw std::runtime_error(path.string() +
                                 ": cannot create trace (an existing file is never overwritten)");
    }
    if (std::setvbuf(file, nullptr, _IONBF, 0) != 0) {
        std::fclose(file);
        file = nullptr;
        throw std::runtime_error(path.string() + ": cannot disable trace buffering");
    }
    Write("# Soft3D-RE trace v1\n");
}

TraceLog::~TraceLog()
{
    Close();
}

void TraceLog::Write(const std::string& line)
{
    if (!active) {
        return;
    }
    if (std::fwrite(line.data(), 1, line.size(), file) != line.size() || std::fflush(file) != 0) {
        throw std::runtime_error(path.string() + ": trace write failed");
    }
}

void TraceLog::OnFrameBegin(uint64_t frame)
{
    Write("frame\t" + std::to_string(frame) + "\tbegin\n");
}

void TraceLog::OnFrameEnd(uint64_t frame, bool succeeded)
{
    Write("frame\t" + std::to_string(frame) + "\tend\tok=" + (succeeded ? "1" : "0") + "\n");
}

void TraceLog::OnScriptCommand(uint64_t frame, std::u16string_view scriptName, int32_t task,
                               uint32_t command, uint32_t ordinal)
{
    const std::string name = Text(scriptName);
    Write("script\tframe=" + std::to_string(frame) + "\tname=" + name +
          "\ttask=" + std::to_string(task) + "\tcommand=" + std::to_string(command) +
          "\tordinal=" + std::to_string(ordinal) + "\n");
    CoverageKey key{name, task, command, ordinal};
    CoverageValue& value = coverage[key];
    if (value.calls == 0) {
        value.firstFrame = frame;
    }
    ++value.calls;
    value.lastFrame = frame;
}

void TraceLog::OnUnit(uint64_t frame, bool added, bool destroy, int bucket,
                      int32_t unitId, int32_t unitType)
{
    Write(std::string("unit\tframe=") + std::to_string(frame) + "\tevent=" +
          (added ? "add" : "remove") + "\tdestroy=" + (destroy ? "1" : "0") +
          "\tbucket=" + std::to_string(bucket) + "\tid=" + std::to_string(unitId) +
          "\ttype=" + std::to_string(unitType) + "\n");
}

void TraceLog::CaptureScene(uint64_t frame, const game::Scene& scene, bool initial)
{
    const std::u16string& currentScript = scene.GetScriptName();
    const int currentMapProgress = scene.GetMapProgress();
    const int progressMarker = currentMapProgress == 0 || currentMapProgress == 100 ||
                                       currentMapProgress == -1
                                   ? currentMapProgress
                                   : -2;
    const bool sceneChanged = !hasScene || day != scene.GetDay() || map != scene.GetMapId() ||
                              script != currentScript ||
                              transitionStage != scene.GetTransitionStage() ||
                              nextMap != scene.GetNextMapId() ||
                              nextEpisode != scene.GetNextEpisodeId() ||
                              day1Fallback != scene.IsUsingDay1Fallback() ||
                              (progressMarker != -2 && progressMarker != mapProgress);
    if (sceneChanged) {
        Write("scene\tframe=" + std::to_string(frame) + "\tphase=" + (initial ? "init" : "post") +
              "\tday=" + std::to_string(scene.GetDay()) + "\tmap=" + std::to_string(scene.GetMapId()) +
              "\tmap_file=" + MapFile(scene.GetMapId()) + "\tscript=" + Text(currentScript) +
              "\tprogress=" + std::to_string(currentMapProgress) +
              "\ttransition=" + std::to_string(scene.GetTransitionStage()) +
              "\tnext_map=" + std::to_string(scene.GetNextMapId()) +
              "\tnext_episode=" + std::to_string(scene.GetNextEpisodeId()) +
              "\tday1_fallback=" + (scene.IsUsingDay1Fallback() ? "1" : "0") + "\n");
    }

    const int currentPlayerState = scene.GetPlayer() != nullptr ? scene.GetPlayer()->GetCurrentStateId() : -1;
    if (!hasScene || playerState != currentPlayerState) {
        Write("player\tframe=" + std::to_string(frame) + "\tstate=" +
              std::to_string(playerState) + "->" + std::to_string(currentPlayerState) + "\n");
    }

    hasScene = true;
    day = scene.GetDay();
    map = scene.GetMapId();
    mapProgress = currentMapProgress;
    transitionStage = scene.GetTransitionStage();
    nextMap = scene.GetNextMapId();
    nextEpisode = scene.GetNextEpisodeId();
    day1Fallback = scene.IsUsingDay1Fallback();
    playerState = currentPlayerState;
    script = currentScript;
}

bool TraceLog::CoverageKey::operator<(const CoverageKey& other) const
{
    if (script != other.script) return script < other.script;
    if (task != other.task) return task < other.task;
    if (command != other.command) return command < other.command;
    return ordinal < other.ordinal;
}

void TraceLog::Close() noexcept
{
    if (!active) {
        return;
    }
    active = false;
    for (const auto& entry : coverage) {
        const CoverageKey& key = entry.first;
        const CoverageValue& value = entry.second;
        const std::string line = "coverage\tscript=" + key.script + "\ttask=" +
            std::to_string(key.task) + "\tcommand=" + std::to_string(key.command) +
            "\tordinal=" + std::to_string(key.ordinal) + "\tcalls=" + std::to_string(value.calls) +
            "\tfirst_frame=" + std::to_string(value.firstFrame) + "\tlast_frame=" +
            std::to_string(value.lastFrame) + "\n";
        if (std::fwrite(line.data(), 1, line.size(), file) != line.size()) {
            break;
        }
    }
    const std::string total = "coverage-total\trecords=" + std::to_string(coverage.size()) + "\n";
    std::fwrite(total.data(), 1, total.size(), file);
    std::fclose(file);
    file = nullptr;
}

} // namespace app
