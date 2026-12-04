#include "app/Application.hpp"

#include <charconv>
#include <exception>
#include <iostream>
#include <limits>
#include <string>
#include <string_view>

namespace {

void PrintUsage(const char* executable)
{
    std::cout << "Usage: " << executable
              << " [--renderer auto|software|NAME] [--scale 1..4]"
                 " [--orientation auto|landscape|portrait] [--frames N] [--resources PATH]"
                 " [--no-audio] [--show-fps] [--new-game]\n"
                 "  [--load-slot 1..3] [--record MOVIE.s3m | --play MOVIE.s3m]"
                 " [--trace FILE] [--frame-advance]\n"
                 "  [--fast-forward-to N | --fast-forward-to-end]"
                 " [--replay-directory EMPTY_DIR]\n"
                 "--record starts from the menu unless --new-game or --load-slot is selected."
                 " Playback takes its start state from the movie.\n"
                 "Controls: arrows/WASD, Space/Enter action, Escape quits; Tab fast-forwards,"
                 " F6 toggles frame advance, F7 steps, F8 stops recording/replay.\n";
}

bool ParseInteger(std::string_view text, int& value)
{
    const char* end = text.data() + text.size();
    const auto result = std::from_chars(text.data(), end, value);
    return result.ec == std::errc{} && result.ptr == end;
}

bool ParseUnsigned(std::string_view text, uint64_t& value)
{
    const char* end = text.data() + text.size();
    const auto result = std::from_chars(text.data(), end, value);
    return result.ec == std::errc{} && result.ptr == end;
}

} // namespace

int main(int argc, char** argv)
{
    app::ApplicationConfig config;
    for (int index = 1; index < argc; ++index) {
        const std::string_view argument = argv[index];
        if (argument == "--help") {
            PrintUsage(argv[0]);
            return 0;
        }
        if (argument == "--no-audio") {
            config.enableAudio = false;
            continue;
        }
        if (argument == "--show-fps") {
            config.showFps = true;
            continue;
        }
        if (argument == "--new-game") {
            config.startNewGame = true;
            continue;
        }
        if (argument == "--frame-advance") {
            config.frameAdvance = true;
            continue;
        }
        if (argument == "--fast-forward-to-end") {
            config.fastForwardToEnd = true;
            continue;
        }
        if (argument == "--renderer" || argument == "--scale" || argument == "--frames" ||
            argument == "--resources" || argument == "--orientation" ||
            argument == "--record" || argument == "--play" || argument == "--trace" ||
            argument == "--load-slot" || argument == "--fast-forward-to" ||
            argument == "--replay-directory") {
            if (index + 1 >= argc) {
                std::cerr << "Missing value for " << argument << '\n';
                return 2;
            }
            const std::string_view value = argv[++index];
            if (argument == "--renderer") {
                config.renderer = std::string(value);
            } else if (argument == "--resources") {
                config.resourceArchive = std::string(value);
            } else if (argument == "--record") {
                config.recordMovie = std::string(value);
            } else if (argument == "--play") {
                config.playMovie = std::string(value);
            } else if (argument == "--trace") {
                config.traceFile = std::string(value);
            } else if (argument == "--replay-directory") {
                config.replayDirectory = std::string(value);
            } else if (argument == "--orientation") {
                if (value == "auto") {
                    config.displayOrientation = app::DisplayOrientation::Automatic;
                } else if (value == "landscape") {
                    config.displayOrientation = app::DisplayOrientation::Landscape;
                } else if (value == "portrait") {
                    config.displayOrientation = app::DisplayOrientation::Portrait;
                } else {
                    std::cerr << "Orientation must be auto, landscape, or portrait.\n";
                    return 2;
                }
            } else if (argument == "--fast-forward-to") {
                uint64_t frame = 0;
                if (!ParseUnsigned(value, frame)) {
                    std::cerr << "Invalid value for --fast-forward-to: " << value << '\n';
                    return 2;
                }
                config.fastForwardTo = frame;
            } else if (!ParseInteger(value, argument == "--scale" ? config.scale
                                       : argument == "--load-slot" ? config.loadSlot
                                                                  : config.maximumFrames)) {
                std::cerr << "Invalid value for " << argument << ": " << value << '\n';
                return 2;
            }
            continue;
        }
        std::cerr << "Unknown option: " << argument << '\n';
        PrintUsage(argv[0]);
        return 2;
    }
    if (config.scale < 1 || config.scale > 4 || config.maximumFrames < 0) {
        std::cerr << "Scale must be 1..4 and frame count must be nonnegative.\n";
        return 2;
    }
    if (config.loadSlot < 0 || config.loadSlot > 3 ||
        (config.startNewGame && config.loadSlot != 0)) {
        std::cerr << "Load slot must be 1..3 and cannot be combined with --new-game.\n";
        return 2;
    }
    if (!config.recordMovie.empty() && !config.playMovie.empty()) {
        std::cerr << "--record and --play are mutually exclusive.\n";
        return 2;
    }
    if (!config.playMovie.empty() && (config.startNewGame || config.loadSlot != 0)) {
        std::cerr << "Playback uses the movie's start state; do not add --new-game or --load-slot.\n";
        return 2;
    }
    if (!config.replayDirectory.empty() && config.playMovie.empty()) {
        std::cerr << "--replay-directory requires --play.\n";
        return 2;
    }
    if ((config.fastForwardTo || config.fastForwardToEnd) && config.playMovie.empty()) {
        std::cerr << "Fast-forward targets require --play.\n";
        return 2;
    }
    if (config.fastForwardTo && config.fastForwardToEnd) {
        std::cerr << "--fast-forward-to and --fast-forward-to-end are mutually exclusive.\n";
        return 2;
    }
    if (config.fastForwardTo && *config.fastForwardTo > std::numeric_limits<uint32_t>::max()) {
        std::cerr << "Fast-forward target exceeds the movie's 32-bit frame range.\n";
        return 2;
    }
    if (!config.traceFile.empty() &&
        (config.traceFile == config.recordMovie || config.traceFile == config.playMovie)) {
        std::cerr << "Trace and movie paths must be different.\n";
        return 2;
    }

    try {
        app::Application application(config);
        return application.Run();
    } catch (const std::exception& error) {
        std::cerr << "Fatal error: " << error.what() << '\n';
        return 1;
    }
}
