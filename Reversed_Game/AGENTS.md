# Reversed_Game agent guide

## Scope and architecture

This directory contains the portable C++17 reconstruction of Soft3D and **7 Days: Salvation**, plus
an SDL3 application and tests. Preserve original observable behavior confirmed by ARM disassembly,
including fixed-point arithmetic, timing, lookup tables, resource lifetime, serialization quirks,
and known bugs. Document deliberate safety differences instead of silently changing behavior.

Dependency direction is:

```text
app -> seven_days_game -> soft3d -> platform interfaces
```

- `src/soft3d/` contains reusable engine, format, renderer, audio, script, UI, math, and unit
  infrastructure.
- `src/game/` contains 7 Days scene, `GameSI`, player, triggers, enemies, progression, saves,
  license rules, and other episode-specific behavior.
- `src/platform/` contains shared host interfaces and SDL/dummy/Linux/Windows implementations.
- `src/app/` contains the `seven_days` SDL application.
- `src/resources/res.spk` is the Chinese reference archive used by the application and real-resource
  tests.
- `tests/` contains synthetic, real-resource, exact-output, integration, and application tests.

Do not move game rules into `soft3d` merely to share code. Do not reproduce Symbian application/UI
boilerplate, C++ runtime, vendor routines, duplicate compiled bodies, or original empty methods as
new reusable APIs.

Current validation limits and human-observed issues are tracked in `../Reverse_Docs/status/`.
Automated episode and map coverage is not a human full playthrough or exhaustive audiovisual parity.

## Build

From this directory:

```sh
cmake -S . -B build
cmake --build build --parallel
```

For an SDL-independent build:

```sh
cmake -S . -B build-core -DSOFT3D_BUILD_APP=OFF
cmake --build build-core --parallel
```

Requirements and Windows MinGW-w64 cross-build commands are in `README.md`. Use the toolchain files
in `cmake/` and an SDL3 development prefix matching the target architecture and linkage.

## Test

Run CTest within each build directory; tests have isolated temporary and working directories, so
parallel execution is supported:

```sh
ctest --test-dir build --output-on-failure --parallel
ctest --test-dir build-core --output-on-failure --parallel
```

After building each variant separately, run their CTest suites concurrently in their separate build
directories as well as using `--parallel` within each suite. Test temporary and working directories
are unique per test, so independent variants do not need to wait for one another. This is especially
valuable for the slower sanitizer suite; avoid a serial variant matrix unless a newly introduced
shared-resource race is being diagnosed. Do not assume that concurrently building all variants helps:
compilation already saturates the CPU, so sequential variant builds followed by concurrent test runs
are preferred.

Use separate directories for incompatible options:

| Option | Default | Purpose |
|---|---|---|
| `SOFT3D_BUILD_APP` | `ON` | Build the SDL3 application; disable for SDL-independent tests. |
| `SOFT3D_SDL3_LINKAGE` | `AUTO` | Select `AUTO`, `SHARED`, or `STATIC` for Windows builds. |
| `SOFT3D_LOG_BACKEND` | `NULL` | `STDIO` enables UTF-16LE `log.log` output. |
| `SOFT3D_AUDIO_REVERSE_NIBBLE_ORDER` | `OFF` | Select WAR's high-nibble-first decoding instead of SAU. |
| `SOFT3D_SPK_ENGLISH_LAYOUT` | `OFF` | Select English 32-byte SPK paths instead of Chinese 64-byte paths. |
| `SOFT3D_TRIG_USE_MATH` | `OFF` | Use host trigonometry instead of original lookup tables. |

The bundled archive requires the Chinese layout and SAU nibble order. English-layout tests need a
matching English archive; skips or exclusions are not successful English-resource validation.

After persistence, arithmetic, renderer, or build-option changes, run the applicable default, core,
STDIO, host-math, WAR, sanitizer, and English-layout suites independently. Also run the Python
converter suites from the repository root when their formats or tools change. Record only fresh
results for the current change, not cumulative historical test matrices.

## Run and validate the application

```sh
./build/seven_days
```

The executable looks for `res.spk` beside itself. Use `--resources PATH` to override it. Important
options include `--new-game`, `--frames N`, `--orientation auto|landscape|portrait`, `--renderer`,
`--scale`, `--no-audio`, and `--show-fps`. Diagnostic options are `--record`, `--play`, `--trace`,
`--frame-advance`, and the replay fast-forward targets; see `../Reverse_Docs/engine/replay_diagnostics.md`
for movie ownership, RNG checkpoints, controls, and isolated persistence.

For a nonvisual smoke run:

```sh
SDL_VIDEODRIVER=dummy SDL_AUDIODRIVER=dummy \
  ./build/seven_days --resources src/resources/res.spk \
  --renderer software --frames 3
```

For visual headless validation, Xvfb, xdotool, xwd, and ImageMagick are available. Focus the window
with `xdotool windowfocus` because there is no window manager; capture with `xwd` and convert with
`magick`.

`--show-fps` restores a dormant native text helper whose real-FPS field is not updated in this frame
path. The recovered debug console is disabled by default and has no normal application cheat
shortcut.

## Change discipline

- Add directed expectations from ARM or native data, not from current portable output.
- Exercise behavioral changes through real engine frames as well as focused tests.
- Preserve valid native behavior when adding malformed-input, ownership, bounds, or
  undefined-behavior guards; document the safety boundary.
- Keep generated logs, saves, build directories, and test artifacts out of source control.
- Update `README.md` for user-facing build, option, control, or library changes. Update the relevant
  active document under `../Reverse_Docs/`, not a completed plan or session log.
