# 7 Days: Salvation — Soft3D reconstruction

This directory is a self-contained C++17/CMake reconstruction of the Soft3D engine and an SDL3
application shell for **7 Days: Salvation**. It is based on reverse engineering of the original
binaries and preserves recovered behavior, including fixed-point arithmetic, lookup tables,
rendering quirks, and known original bugs where they affect observable behavior.

The reusable engine and game reconstruction implements startup and handedness selection, logos and
sound setup, the animated 3D main-menu background, menu/dialog navigation, configuration
persistence, concrete scene gameplay, the complete 218-slot GameSI, camera and trigger behavior, the
20-state player, map units, all nine interaction trigger classes, GameUI/progression, all 18
concrete enemy classes, deterministic scene/script-sidecar save/load, and recovered license/device
services.

A new game loads day 1, selects `day1/ep0`, incrementally loads its initial map through the real
engine loop, spawns real map items, and continues through the running script. All 217 shipped
episodes and all 152 shipped SBP files have integration coverage, with a real save/load continuation
on every day. Recovered public engine APIs include fixed-point scalar/vector/matrix/quaternion
operations, geometry and projection, texture targets, sprite/span rendering, dynamic lights,
input/audio/dialog helpers, base math, sorting, and conversion utilities.

Automated fixed-frame coverage is not a human full playthrough or exhaustive audiovisual parity. See
`../Reverse_Docs/status/validation_limits.md` and the other current status documents for limits and
open issues.

No parent repository, analysis tools, Ghidra installation, or external format documentation is
required to build or use this directory.

## Contents

- `CMakeLists.txt` — library, application, build options, and CTest definitions.
- `src/soft3d/` — reusable engine: archives/resources, IO/streams, textures/images, fonts/strings,
  SDT UI, SOJ/SAI, SBP/SPL, rendering/effects/shaders, input/timing, audio, SST VM, units/state, and
  fixed-point math/geometry.
- `src/game/` — the `seven_days_game` library: game data, concrete Scene/GameSI, camera, player, map
  units, triggers, GameUI/progression, common and concrete enemies, save/load, license policy, and
  the opt-in recovered debug console.
- `cmake/` — MinGW-w64 toolchain files for 64-bit and 32-bit Windows cross-builds.
- `src/platform/` — device identity, network, SMS, and vibration interfaces; shared
  file/clock/logging/test-identity/SMS support, Linux and Windows memory queries, SDL3
  video/audio/input/clock/haptic backends, and deterministic dummy video/audio/license/vibration
  backends.
- `src/app/` — the `seven_days` SDL application.
- `src/resources/res.spk` — the reference resource archive used by the application and real-resource
  tests.
- `tests/` — synthetic and real-resource tests, including exact rendering/audio checks.

The original game resources are proprietary. Preserve any applicable rights and restrictions when
copying this directory or distributing the archive.

## Requirements

- Linux, or a Windows target using MinGW-w64. Other target systems currently lack a platform
  backend.
- CMake 3.16 or later.
- A C++17 compiler.
- SDL3 with its CMake package configuration when building the application. MinGW cross-builds need
  SDL3 development files built for the matching MinGW architecture, not the host Linux package.

The `soft3d` library, dummy backends, and SDL-independent tests do **not** require SDL when the
application is disabled.

## Build

From this directory:

```sh
cmake -S . -B build
cmake --build build --parallel
```

This builds the `soft3d` and `seven_days_game` static libraries, the `seven_days` executable when
SDL3 is available, and the test executables. Building the application also copies `res.spk` beside
the executable.

To build only the engine and SDL-independent tests:

```sh
cmake -S . -B build-core -DSOFT3D_BUILD_APP=OFF
cmake --build build-core --parallel
```

### Windows cross-builds with MinGW-w64

Install the MinGW-w64 cross-compilers and obtain an SDL3 MinGW development package. Its
architecture-specific prefixes normally end in `x86_64-w64-mingw32` and `i686-w64-mingw32`; each
contains `lib/cmake/SDL3`. Set `CMAKE_PREFIX_PATH` to that architecture-specific prefix. The
official prebuilt MinGW package may contain only shared SDL3; a `STATIC` build requires an SDL3
installation built with `SDL_SHARED=OFF` and `SDL_STATIC=ON` using the same target architecture.

For a 64-bit executable using dynamic SDL3:

```sh
cmake -S . -B build-windows-x64-shared \
  -DCMAKE_TOOLCHAIN_FILE=cmake/mingw-w64-x86_64.cmake \
  -DCMAKE_PREFIX_PATH=/path/to/SDL3/x86_64-w64-mingw32 \
  -DSOFT3D_SDL3_LINKAGE=SHARED
cmake --build build-windows-x64-shared --parallel
```

For a 32-bit executable using static SDL3:

```sh
cmake -S . -B build-windows-x86-static \
  -DCMAKE_TOOLCHAIN_FILE=cmake/mingw-w64-i686.cmake \
  -DCMAKE_PREFIX_PATH=/path/to/SDL3/i686-w64-mingw32 \
  -DSOFT3D_SDL3_LINKAGE=STATIC
cmake --build build-windows-x86-static --parallel
```

Either toolchain can be combined with either `SHARED` or `STATIC`, giving all four
architecture/linkage variants. Use separate build directories. The default `AUTO` selects shared
SDL3 when available and otherwise static SDL3.

The resulting `seven_days.exe` and a copy of `res.spk` are placed in the selected build directory. A
`SHARED` build also copies the matching `SDL3.dll` there. The executable uses that archive by
default, regardless of the process working directory. Static SDL3 removes only the `SDL3.dll`
dependency; if the MinGW C++/GCC runtime is linked dynamically, its DLLs must also be distributed or
made static through the toolchain's linker flags.

To compile the Windows engine and tests without an SDL3 development package:

```sh
cmake -S . -B build-windows-x64-core \
  -DCMAKE_TOOLCHAIN_FILE=cmake/mingw-w64-x86_64.cmake \
  -DSOFT3D_BUILD_APP=OFF
cmake --build build-windows-x64-core --parallel
```

## Run

Run the application directly after a build; it first looks for `res.spk` beside the executable:

```sh
./build/seven_days
```

The archive location can still be overridden explicitly:

```sh
./build/seven_days --resources src/resources/res.spk
```

The application opens a resizable window and starts at the handedness-selection screen. It uses
320×240 internal rendering, a software rasterizer, and 16 kHz mono audio. SDL's software renderer is
available as a fallback.

Useful options:

```text
--renderer auto|software|NAME   SDL renderer selection; default: auto
--scale 1..4                   Integer window scale; default: 3
--orientation auto|landscape|portrait
                               Display orientation; default: auto
--frames N                     Exit after N frames; zero means unlimited
--resources PATH               Resource archive path
--no-audio                     Disable audio initialization/output
--show-fps                     Restore the dormant FPS text helper
--new-game                     Start day 1 immediately; print scene state on exit
--load-slot 1..3               Load a save during startup or when recording
--record FILE                  Record a reconstruction .s3m movie
--play FILE                    Replay a movie's embedded start state and inputs
--trace FILE                   Write opt-in frame/scene/script/player/unit tracing
--frame-advance                Start paused; F6 resumes and F7 steps one frame
--fast-forward-to N            Unlimit replay until N frames have completed
--fast-forward-to-end          Unlimit replay until its end or crash tail
--replay-directory DIR         Use an absent/empty isolated replay save directory
--fullscreen | --windowed      Borderless fullscreen or a window
--exclusive                    Exclusive fullscreen at --resolution
--resolution WxH               Window (or exclusive fullscreen) size
--render original|screen|WxH   3D render resolution (HD/widescreen); default: original
--keep-4-3                     Keep the 4:3 frame when rendering above 320x240
--integer-scale | --smooth     Integer letterboxing / linear filtering of the final image
--no-vsync                     Disable renderer VSync
--speed 25..400                Game speed in percent of the original 17 FPS; default: 100
--no-settings                  Ignore settings.ini beside the executable
--debug-day N                  Developer: with --new-game, jump to day N after startup
--help                         Print command-line help
```

### PC extensions

These are deliberate non-parity conveniences; with defaults (no `settings.ini`, no options) the
original presentation and timing are unchanged and the exact-frame tests still apply.

- **High resolution and widescreen.** `--render` separates the 3D framebuffer from the 2D UI. The
  original 320x240 UI canvas is scaled uniformly and centered (`UiTransform` in `ScreenBlitter`,
  also used by `StringManager` text); UI images are clipped to that canvas while full-width fills
  extend to the frame edges. Above 320x240 the rasterizer, renderer clipping/projection and BSP span
  walker use 64-bit/extra-precision paths, because the original 32-bit fixed-point math overflows
  at large screen coordinates.
- **`settings.ini` and launcher.** `SevenDays_Launcher.exe` (Windows only, Win32, no SDL) edits
  `settings.ini` beside the game (resolution, window mode, 3D quality, 4:3, orientation, filters,
  VSync, sound, speed) and starts `seven_days.exe` from its folder.
- **Controls.** Escape/Backspace map to the right soft key (pause menu / back) instead of quitting;
  F11 or Alt+Enter toggles fullscreen.
- **Audio pacing.** When the backend reports its queue (`AudioBackend::QueuedSamples`), the mixer keeps
  about 75 ms queued instead of sleeping a fixed 25 ms per block, which underran on desktop systems.
- **Diagnostics.** Besides `--trace`, `S3D_TRACE_SCRIPT=<file>` logs every game-script command with
  its arguments and the first/last frame of each script wait (useful to locate a hanging cutscene),
  and `S3D_AUDIO_DEBUG=1` reports audio queue starvation on exit.

Automatic orientation presents handedness selection in portrait with direct phone-style directions,
then switches to landscape and compensates for the selected handedness so controls remain
screen-relative. Explicit orientation modes force one presentation throughout. Losing window focus
suspends engine frames, video, and audio; regaining focus restarts them and clears held key state.

`--show-fps` enables the recovered text helper, but the original game does not update the underlying
real-FPS field in this frame path; it should not be interpreted as a new FPS counter.

### Replay and diagnostics

```sh
./build/seven_days --new-game --record blocker.s3m --trace blocker.trace
./build/seven_days --play blocker.s3m --fast-forward-to-end
./build/seven_days --load-slot 2 --record from-save.s3m
```

A movie embeds configuration, an existing `7days.bin` registration record, and existing
save/sidecar files, the initial RNG state, later seed checkpoints, and exact per-frame Soft3D input
snapshots. Recording refuses to overwrite an existing
file and writes input before running its frame with buffering disabled. Playback uses a unique
isolated persistence directory, which is retained after completion or F8 takeover so later saves do
not overwrite normal player files. `--replay-directory` selects an explicit empty location.
The format and trace grammar are documented in `../Reverse_Docs/engine/replay_diagnostics.md`.
This invented **S3DM** format is specific to the reconstruction; it is neither an original Soft3D
resource format nor Scream Tracker audio. Current movies use version 2 with frame-driven logical
audio. Version 1 is rejected because its wall-clock audio timing can change RNG-dependent behavior;
record a new movie instead. `--no-audio` silences output without disabling logical audio in movie
mode. Fast-forward also suppresses audible output and clears queued PCM on transitions while logical
voice state continues advancing; active sounds resume at their current positions at normal pacing.

### Controls

- Arrow keys or WASD: navigate/change selection.
- Space or Enter: accept/activate and interact.
- Q / E: phone left/right soft keys; E opens the in-game menu when allowed.
- M, Shift+8 (`*`), or keypad `*`: phone asterisk; opens the in-game map when allowed.
- Number keys retain their phone-key bindings (1 is the native secondary menu binding; 9 is used by
  native direct-number back paths). About uses 9 for local page Back and E/soft-right for a full exit
  to Main; other dialogs retain their own native action-7/soft-right paths.
- Hold Tab: temporarily fast-forward without changing simulation frames; audible output is muted.
- F6: toggle paused frame-advance mode; F7: run one frame while paused.
- F8: stop recording or interrupt replay and take control without stopping the engine.
- Escape or Backspace: right soft key (opens the pause menu in game, goes back in menus). Quit with
  the game's own Exit option or by closing the window.
- F11 or Alt+Enter: toggle fullscreen.

Choosing **Exit Game** and confirming writes `config.sdt` in the process working directory. The
configuration contains sound, vibration, control, and unlock-related state and remains separate from
slot progression. In-game saves write `slot%d.sav` plus `spt\\slot%d.sav`; loading reconstructs the
full scene, concrete units, player, content, and script task/local state rather than only reading
the display header.

License checks default to the recovered cracked-binary behavior. Authorization writes the native
248-byte `7days.bin` registration record beside the other persistence files and restores it on
startup, so a successful activation survives later save loads and process restarts. The application
uses the explicit test IMEI `001001000000007` and deterministic host SMS completion on both Linux
and Windows, while network access is unsupported unless a host injects a transport. Menu
authorization can be skipped through its native back path. `OfflineAuthorized` is a separate
test/host policy, not the default.
SDL haptic rumble is used when available; unsupported vibration returns false.

The recovered debug console has no caller in the original build and is disabled by default here as
well. Library hosts can opt in with `Scene::SetDebugConsoleEnabled`; the normal SDL application
exposes no cheat shortcut.

For a nonvisual smoke run:

```sh
SDL_VIDEODRIVER=dummy SDL_AUDIODRIVER=dummy \
  ./build/seven_days --resources src/resources/res.spk \
  --renderer software --frames 3
```

## Build options

Pass options with `-DNAME=VALUE` during CMake configuration. Use separate build directories for
incompatible variants.

| Option | Default | Purpose |
|---|---|---|
| `SOFT3D_BUILD_APP` | `ON` | Build the SDL3 application. Disable it to remove the SDL dependency. |
| `SOFT3D_SDL3_LINKAGE` | `AUTO` | Select `SHARED`, `STATIC`, or `AUTO` (shared when available, otherwise static). The selected SDL3 CMake package must provide the requested target. |
| `BUILD_TESTING` | `ON` through CTest | Build/register the test suite. |
| `SOFT3D_BUILD_ID` | Auto-detected Git description | Identifier stored in movies; set explicitly for standalone/reproducible builds. |
| `SOFT3D_LOG_BACKEND` | `NULL` | `NULL` preserves release-like disabled logging; `STDIO` writes UTF-16LE `log.log` output. |
| `SOFT3D_AUDIO_REVERSE_NIBBLE_ORDER` | `OFF` | Decode high-nibble-first WAR instead of the default low-nibble-first SAU stream order. Select this only for matching resources. |
| `SOFT3D_SPK_ENGLISH_LAYOUT` | `OFF` | Use English archives with 32-byte path entries instead of the bundled Chinese archive's 64-byte entries. |
| `SOFT3D_TRIG_USE_MATH` | `OFF` | Use host trigonometry instead of the original 2049-entry sine and tangent lookup tables. This is an explicit compatibility/accuracy tradeoff, not the faithful default. |

Examples:

```sh
cmake -S . -B build-log -DSOFT3D_LOG_BACKEND=STDIO
cmake --build build-log --parallel

cmake -S . -B build-math -DSOFT3D_TRIG_USE_MATH=ON
cmake --build build-math --parallel
```

The bundled archive uses the Chinese SPK layout and SAU audio. Do not enable the English-layout or
WAR-decoder options for it unless converting or replacing the corresponding resources.

## Test

After a default build:

```sh
ctest --test-dir build --output-on-failure --parallel
```

Tests use unique temporary directories and per-test working directories, so both parallel CTest
execution and concurrent variant builds are supported.

MinGW cross-builds compile Windows test executables, but running them requires Windows or a
compatible Wine setup; Linux CTest does not automatically add an emulator.

The default suite includes SDL application smoke tests and a real new-game/map-load run. The first
application smoke test deliberately omits `--resources` and runs from an isolated working directory,
covering executable-directory `res.spk` lookup. An application-disabled build omits the
SDL-dependent tests.

Coverage includes:

- native-derived fixed-point scalar/vector/quaternion, matrix/projection, Plane/Ray/frustum,
  PointCloud, RNG, sorting, and conversion behavior;
- public engine-only consumer linkage, resource/archive parsing, cache and ownership lifecycles, and
  malformed inputs;
- every GameSI slot, all shipped episodes/maps and host-call records, real startup, repeated
  teardown, and daily save/load continuation;
- camera modes/triggers/transitions, every player state, map units, interaction triggers,
  UI/progression, and common/concrete enemy behavior;
- exact representative renderer/raster/BSP/shader pixels, lightmaps and blood splats, fonts/dialogs,
  audio mixing, and positional/fade behavior;
- full scene/unit/script-sidecar persistence, invalid/truncated records, and resumed engine frames;
- license protocol outcomes and policies, device capability failures, SMS retry/timeout/cancel,
  authorization frames, and vibration;
- input translation, deterministic 17 FPS timing, generic scripts/units/physics, configuration round
  trips, and SDL/dummy application lifecycle;
- S3DM format validation, crash-tail parsing, new-game/save replay determinism, dynamic tracing,
  frame-limiter bypass, and executable-level replay persistence isolation.

The focused test names and detailed native-derived expectations are recorded in the relevant
documents under `../Reverse_Docs/`. Keep this README focused on how to build and run the suite
rather than duplicating every test case or historical result.

Variant builds should be tested independently:

```sh
ctest --test-dir build-core --output-on-failure --parallel
ctest --test-dir build-log --output-on-failure --parallel
ctest --test-dir build-math --output-on-failure --parallel
```

The English-layout option requires a matching English resource archive for real-archive tests; those
tests cannot use the bundled Chinese fixture.

Validation limits, including fixed frame budgets, Chinese-fixture exclusions, live-platform gaps,
and the distinction between automated and human completion, are maintained in
`../Reverse_Docs/status/validation_limits.md`. Historical per-session test matrices are not
duplicated here.

## Use as a library

The reusable engine target is `soft3d`; game data and content ownership are in `seven_days_game`,
which links it publicly. Public headers are under `src/`. An engine-only consumer needs only:

```cmake
target_link_libraries(your_target PRIVATE soft3d)
target_include_directories(your_target PRIVATE path/to/this/directory/src)
```

Link `seven_days_game` instead only when the consumer also wants the 7 Days game rules.
`test_sdk_consumer.cpp` is a working engine-only example that uses the recovered public APIs without
SDL or a resource archive.

A host normally supplies platform backends through `EngineConfig`, sets the resource archive on
`GameEngine`, initializes it, and drives `RunFrame`. The dummy backends are suitable for
deterministic/headless use; the SDL backends show the interactive equivalents.

`GameplayHooks`, `SceneHost`, and `ScriptInterface` are intentional boundaries for game-specific
behavior. They allow a host to supply episode startup/loading, scene processing, rendering, item
actions, and script commands without embedding game-specific episode semantics in the generic
engine.
