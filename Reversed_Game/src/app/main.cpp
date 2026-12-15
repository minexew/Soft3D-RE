#include "app/Application.hpp"

#include <SDL3/SDL.h>

#include <charconv>
#include <exception>
#include <filesystem>
#include <fstream>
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
                 "Controls: arrows/WASD, Space/Enter action, Escape pause menu/back, F11 or Alt+Enter"
                 " fullscreen; Tab fast-forwards,"
                 " F6 toggles frame advance, F7 steps, F8 stops recording/replay.\n"
                 "       [--fullscreen | --windowed] [--exclusive] [--resolution WxH]"
                 " [--integer-scale] [--smooth] [--no-vsync] [--no-settings]\n"
                 "       [--render original|screen|WxH] [--keep-4-3] [--speed 25..400]\n"
                 "--render sets the 3D resolution (HD/widescreen); the UI is scaled to match.\n"
                 "Auto uses portrait handedness, then landscape with screen-relative controls.\n"
                 "Settings are read from settings.ini beside the executable; options override it.\n";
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

bool ParseResolution(std::string_view text, int& width, int& height)
{
    const std::size_t separator = text.find_first_of("xX");
    if (separator == std::string_view::npos) {
        return false;
    }
    int parsedWidth = 0;
    int parsedHeight = 0;
    if (!ParseInteger(text.substr(0, separator), parsedWidth) ||
        !ParseInteger(text.substr(separator + 1), parsedHeight) ||
        parsedWidth < 0 || parsedHeight < 0) {
        return false;
    }
    width = parsedWidth;
    height = parsedHeight;
    return true;
}

bool ParseOrientation(std::string_view value, app::DisplayOrientation& orientation)
{
    if (value == "auto") {
        orientation = app::DisplayOrientation::Automatic;
    } else if (value == "landscape") {
        orientation = app::DisplayOrientation::Landscape;
    } else if (value == "portrait") {
        orientation = app::DisplayOrientation::Portrait;
    } else {
        return false;
    }
    return true;
}

std::string_view Trim(std::string_view text)
{
    while (!text.empty() && (text.front() == ' ' || text.front() == '\t')) text.remove_prefix(1);
    while (!text.empty() && (text.back() == ' ' || text.back() == '\t' || text.back() == '\r')) {
        text.remove_suffix(1);
    }
    return text;
}

bool IsTrue(std::string_view value)
{
    return value == "1" || value == "true" || value == "yes" || value == "on";
}

// Reads simple key=value lines; unknown keys and bad values are ignored.
void LoadSettingsFile(const std::filesystem::path& path, app::ApplicationConfig& config)
{
    std::ifstream file(path);
    if (!file) {
        return;
    }
    std::string line;
    while (std::getline(file, line)) {
        const std::string_view text = Trim(line);
        if (text.empty() || text.front() == '#' || text.front() == ';' || text.front() == '[') {
            continue;
        }
        const std::size_t equals = text.find('=');
        if (equals == std::string_view::npos) {
            continue;
        }
        const std::string_view key = Trim(text.substr(0, equals));
        const std::string_view value = Trim(text.substr(equals + 1));
        int number = 0;
        if (key == "fullscreen") {
            config.fullscreen = IsTrue(value);
        } else if (key == "fullscreen_mode") {
            config.exclusiveFullscreen = value == "exclusive";
        } else if (key == "width" && ParseInteger(value, number) && number >= 0) {
            config.windowWidth = number;
        } else if (key == "height" && ParseInteger(value, number) && number >= 0) {
            config.windowHeight = number;
        } else if (key == "integer_scale") {
            config.integerScale = IsTrue(value);
        } else if (key == "smooth") {
            config.smoothFilter = IsTrue(value);
        } else if (key == "vsync") {
            config.vsync = IsTrue(value);
        } else if (key == "audio") {
            config.enableAudio = IsTrue(value);
        } else if (key == "show_fps") {
            config.showFps = IsTrue(value);
        } else if (key == "scale" && ParseInteger(value, number) && number >= 1 && number <= 4) {
            config.scale = number;
        } else if (key == "orientation") {
            ParseOrientation(value, config.displayOrientation);
        } else if (key == "renderer" && !value.empty()) {
            config.renderer = std::string(value);
        } else if (key == "render_resolution") {
            // "original", "screen", or WxH
            config.renderMatchScreen = value == "screen";
            if (value == "original") {
                config.renderWidth = 0;
                config.renderHeight = 0;
            } else if (!config.renderMatchScreen) {
                ParseResolution(value, config.renderWidth, config.renderHeight);
            }
        } else if (key == "keep_4_3") {
            config.keepClassicAspect = IsTrue(value);
        } else if (key == "game_speed" && ParseInteger(value, number) && number >= 25 &&
                   number <= 400) {
            config.speedPercent = number;
        }
    }
}

} // namespace

int main(int argc, char** argv)
{
    app::ApplicationConfig config;

    bool useSettings = true;
    for (int index = 1; index < argc; ++index) {
        if (std::string_view(argv[index]) == "--no-settings") {
            useSettings = false;
        }
    }
    if (useSettings) {
        if (const char* basePath = SDL_GetBasePath()) {
            LoadSettingsFile(std::filesystem::path(basePath) / "settings.ini", config);
        }
    }

    for (int index = 1; index < argc; ++index) {
        const std::string_view argument = argv[index];
        if (argument == "--help") {
            PrintUsage(argv[0]);
            return 0;
        }
        if (argument == "--no-settings") {
            continue;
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
        if (argument == "--fullscreen") {
            config.fullscreen = true;
            continue;
        }
        if (argument == "--windowed") {
            config.fullscreen = false;
            continue;
        }
        if (argument == "--exclusive") {
            config.exclusiveFullscreen = true;
            continue;
        }
        if (argument == "--integer-scale") {
            config.integerScale = true;
            continue;
        }
        if (argument == "--smooth") {
            config.smoothFilter = true;
            continue;
        }
        if (argument == "--no-vsync") {
            config.vsync = false;
            continue;
        }
        if (argument == "--keep-4-3") {
            config.keepClassicAspect = true;
            continue;
        }
        if (argument == "--renderer" || argument == "--scale" || argument == "--frames" ||
            argument == "--resources" || argument == "--orientation" ||
            argument == "--record" || argument == "--play" || argument == "--trace" ||
            argument == "--load-slot" || argument == "--fast-forward-to" ||
            argument == "--replay-directory" ||
            argument == "--resolution" || argument == "--render" || argument == "--speed" ||
            argument == "--debug-day") {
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
                if (!ParseOrientation(value, config.displayOrientation)) {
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
            } else if (argument == "--debug-day") {
                if (!ParseInteger(value, config.debugDay) || config.debugDay < 1 ||
                    config.debugDay > 7) {
                    std::cerr << "--debug-day must be 1..7 (use with --new-game).\n";
                    return 2;
                }
            } else if (argument == "--speed") {
                if (!ParseInteger(value, config.speedPercent) || config.speedPercent < 25 ||
                    config.speedPercent > 400) {
                    std::cerr << "--speed must be a percentage between 25 and 400.\n";
                    return 2;
                }
            } else if (argument == "--render") {
                config.renderMatchScreen = value == "screen";
                config.renderWidth = 0;
                config.renderHeight = 0;
                if (value != "original" && !config.renderMatchScreen &&
                    !ParseResolution(value, config.renderWidth, config.renderHeight)) {
                    std::cerr << "--render must be original, screen, or WxH (e.g. 1280x720).\n";
                    return 2;
                }
            } else if (argument == "--resolution") {
                if (!ParseResolution(value, config.windowWidth, config.windowHeight)) {
                    std::cerr << "Resolution must look like 1280x720 (0x0 = default size).\n";
                    return 2;
                }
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
