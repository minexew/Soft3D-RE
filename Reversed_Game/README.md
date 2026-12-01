# 7 Days: Salvation — Soft3D reconstruction

This directory is a self-contained C++17/CMake reconstruction of the Soft3D engine and an SDL3 application shell for **7 Days: Salvation**. It is based on reverse engineering of the original binaries and preserves recovered behavior, including fixed-point arithmetic, lookup tables, rendering quirks, and known original bugs where they affect observable behavior.

The reusable engine reconstruction is substantially complete. The application supports startup and handedness selection, logos and sound setup, the animated 3D main-menu background, menu/dialog navigation, UI audio, and configuration persistence. Stages 1–16 install concrete game data, `Scene`, the complete 218-slot `GameSI`, the eight-mode game camera, map camera/light triggers, door transitions, environment audio, scene presentation, the concrete player with all 20 states, Things/map-unit/trap/StayBox implementations, all nine interaction trigger classes, concrete GameUI/HUD/map/inventory/dialog/QTE/extras consumers, common enemy AI/pooling, all 18 concrete enemy classes with their script commands, deterministic full scene/script-sidecar save/load, and recovered license/device services with menu/scene authorization and vibration. A new game loads day 1, selects `day1/ep0`, incrementally loads its initial map through the real engine loop, spawns real map items, and continues through the running script. All 217 shipped episodes and all 152 shipped SBP files have integration coverage, with a real save/load continuation on every day. Stage 16 completes the native function/vtable inventory and source-layering audit. Phase-D Session 30 adds the recovered unused scalar conversion/reciprocal, Color4, Vec2/Vec3/Vec4, interpolation, and quaternion APIs with native-derived directed tests. Session 31 adds the missing matrix determinant/inversion/rotation/factory and projection variants, project/unproject and homogeneous transforms, public Plane/Ray/frustum/slide operations, and owning PointCloud construction/editing/clipping/validation APIs; Bezier, camera-path, and SPL storage were confirmed already complete. Session 32 adds standalone STX/`TextureTarget` loading and tiling, sprite submission/scaled drawing, clipped 16/32-bit color-span fills, and owned BSP dynamic lights with directed public-consumer tests. Session 33 adds any-key input/reset queries, sound-instance reset, dialog link/build/blend/current-visual/interpolated-key helpers, and the complete recovered `S3dPoint`/`ScreenRect` value surface with directed public-consumer tests. Session 34 completes the second native/SDK audit, adding public power-of-two helpers, `RandomGenerator`, native `Qsort`, and UTF-16-to-narrow conversion in `s3dBaseMath.*`/`s3dIO.*`, plus a standalone consumer that links only `soft3d`. Session 34A closes the game-owned object/helper inventory with ControlMap event/query/gate APIs, player/camera wrappers and trigger lifecycle, corrected orbit and ActionUp behavior, FadeShader renderer binding, and the distinct alternate DarkKen comparator; reserved dialog fields are explicitly excluded. Automated fixed-frame coverage is not a human full playthrough or a claim of exhaustive audiovisual parity; exact limits are recorded in `../Reverse_Docs/stage16_audit.md`.

No parent repository, analysis tools, Ghidra installation, or external format documentation is required to build or use this directory.

## Contents

- `CMakeLists.txt` — library, application, build options, and CTest definitions.
- `src/soft3d/` — the reconstructed engine:
  - SPK archives, resource caching, and file/stream IO;
  - STX textures, TGA image loading, SBN fonts and strings, and SDT UI data;
  - SOJ/SAI models and animation;
  - SBP maps, BSP rendering/collision/path queries, enemy blood-splat lightmap blending, S3DSTY light styles, and SPL camera paths;
  - software rasterization, render queues, objects, visual effects, and presentation shaders;
  - input, timing, dialogs, menu flow, configuration, and save-slot support;
  - SAU/WAR decoding, a 16-voice software mixer, fades, and positional sound;
  - the generic SST script loader, VM, task lifecycle, and host interface;
  - shared fixed-point scalar/vector/matrix operations, recovered Color4/interpolation/quaternion helpers, matrix inversion/rotation/projection and homogeneous project/unproject APIs, plus `Geometry.*` bounds, Plane/Ray/frustum/slide, and owning PointCloud construction/editing/clipping/validation; `Color.hpp` provides RGB565 and `Endian.hpp` raw-byte helpers.
- `src/game/` — the `seven_days_game` library: checked `itemdata`/`gameitem`/`einfo` parsing, fixed animation/sound/door resource tables, `MyGameUnitMgr`, the eight-mode `CameraController`, map camera/light and all seven script-created interaction triggers, concrete `Scene` loading/lifecycle/transitions/presentation, `Player`/`Sword` and all 20 player states, `MapUnits` (`Breakable`/`Pushable`/`Pickable`/`BspUnit`/`ElectricSaw`/`Trap`/`StayBox`), common `Enemy` AI/pooling/waypoints/combat/state serialization, concrete `MaidBully` classes, `SpecialEnemies` (Worm/Ghost/Lamper/Weed), `NamedEnemies` (Victor/Sam/Prisoner/Kate/DarkKen), the complete `Lord` encounter, and the separate `Boss` sequence controller. `SaveGame.cpp` implements full deterministic scene/slot persistence, typed unit reconstruction, and script sidecars. `License.*` implements recovered DES/MD5 verification, device state, SMS retry/timeout behavior, and default-cracked authorization gates. The directory also contains the complete 218-slot `GameSI` dispatch/context and `GameUiController` with concrete HUD/dialog/QTE/inventory/map/extras behavior. `DebugConsole.*` reconstructs the native dead debug tooling, disabled by default and available only through an explicit scene-host opt-in. Stage 16 deduplicates concrete enemy configuration/resource loading in `Enemy.*` and keeps episode behavior out of the reusable engine.
- `cmake/` — MinGW-w64 toolchain files for 64-bit and 32-bit Windows cross-builds.
- `src/platform/` — device identity, network, SMS, and vibration interfaces; shared file/clock/logging/test-identity/SMS support, Linux and Windows memory queries, SDL3 video/audio/input/clock/haptic backends, and deterministic dummy video/audio/license/vibration backends.
- `src/app/` — the `seven_days` SDL application.
- `src/resources/res.spk` — the reference resource archive used by the application and real-resource tests.
- `tests/` — synthetic and real-resource tests, including exact rendering/audio checks.

The original game resources are proprietary. Preserve any applicable rights and restrictions when copying this directory or distributing the archive.

## Requirements

- Linux, or a Windows target using MinGW-w64. Other target systems currently lack a platform backend.
- CMake 3.16 or later.
- A C++17 compiler.
- SDL3 with its CMake package configuration when building the application. MinGW cross-builds need SDL3 development files built for the matching MinGW architecture, not the host Linux package.

The `soft3d` library, dummy backends, and SDL-independent tests do **not** require SDL when the application is disabled.

## Build

From this directory:

```sh
cmake -S . -B build
cmake --build build --parallel
```

This builds the `soft3d` and `seven_days_game` static libraries, the `seven_days` executable when SDL3 is available, and the test executables. Building the application also copies `res.spk` beside the executable.

To build only the engine and SDL-independent tests:

```sh
cmake -S . -B build-core -DSOFT3D_BUILD_APP=OFF
cmake --build build-core --parallel
```

### Windows cross-builds with MinGW-w64

Install the MinGW-w64 cross-compilers and obtain an SDL3 MinGW development package. Its architecture-specific prefixes normally end in `x86_64-w64-mingw32` and `i686-w64-mingw32`; each contains `lib/cmake/SDL3`. Set `CMAKE_PREFIX_PATH` to that architecture-specific prefix. The official prebuilt MinGW package may contain only shared SDL3; a `STATIC` build requires an SDL3 installation built with `SDL_SHARED=OFF` and `SDL_STATIC=ON` using the same target architecture.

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

Either toolchain can be combined with either `SHARED` or `STATIC`, giving all four architecture/linkage variants. Use separate build directories. The default `AUTO` selects shared SDL3 when available and otherwise static SDL3.

The resulting `seven_days.exe` and a copy of `res.spk` are placed in the selected build directory. A `SHARED` build also copies the matching `SDL3.dll` there. The executable uses that archive by default, regardless of the process working directory. Static SDL3 removes only the `SDL3.dll` dependency; if the MinGW C++/GCC runtime is linked dynamically, its DLLs must also be distributed or made static through the toolchain's linker flags.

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

The application opens a resizable window and starts at the handedness-selection screen. It uses 320×240 internal rendering, a software rasterizer, and 16 kHz mono audio. SDL's software renderer is available as a fallback.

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
--help                         Print command-line help
```

Automatic orientation presents handedness selection in portrait with direct phone-style directions, then switches to landscape and compensates for the selected handedness so controls remain screen-relative. Explicit orientation modes force one presentation throughout.

`--show-fps` enables the recovered text helper, but the original game does not update the underlying real-FPS field in this frame path; it should not be interpreted as a new FPS counter.

### Controls

- Arrow keys or WASD: navigate/change selection.
- Space or Enter: accept/activate and interact.
- Q / E: phone left/right soft keys; E opens the in-game menu when allowed.
- M, Shift+8 (`*`), or keypad `*`: phone asterisk; opens the in-game map when allowed.
- Number keys retain their phone-key bindings (3 is the native secondary menu binding; 0 is used by native back paths).
- Escape: quit the application shell.

Choosing **Exit Game** and confirming writes `config.sdt` in the process working directory. The configuration contains sound, vibration, control, and unlock-related state and remains separate from slot progression. In-game saves write `slot%d.sav` plus `spt\\slot%d.sav`; loading reconstructs the full scene, concrete units, player, content, and script task/local state rather than only reading the display header.

License checks default to the recovered cracked-binary behavior. The application uses the explicit test IMEI `001001000000007` and deterministic host SMS completion on both Linux and Windows, while network access is unsupported unless a host injects a transport. Menu authorization can be skipped through its native back path. `OfflineAuthorized` is a separate test/host policy, not the default. SDL haptic rumble is used when available; unsupported vibration returns false.

The recovered debug console has no caller in the original build and is disabled by default here as well. Library hosts can opt in with `Scene::SetDebugConsoleEnabled`; the normal SDL application exposes no cheat shortcut.

For a nonvisual smoke run:

```sh
SDL_VIDEODRIVER=dummy SDL_AUDIODRIVER=dummy \
  ./build/seven_days --resources src/resources/res.spk \
  --renderer software --frames 3
```

## Build options

Pass options with `-DNAME=VALUE` during CMake configuration. Use separate build directories for incompatible variants.

| Option | Default | Purpose |
|---|---|---|
| `SOFT3D_BUILD_APP` | `ON` | Build the SDL3 application. Disable it to remove the SDL dependency. |
| `SOFT3D_SDL3_LINKAGE` | `AUTO` | Select `SHARED`, `STATIC`, or `AUTO` (shared when available, otherwise static). The selected SDL3 CMake package must provide the requested target. |
| `BUILD_TESTING` | `ON` through CTest | Build/register the test suite. |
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

The bundled archive uses the Chinese SPK layout and SAU audio. Do not enable the English-layout or WAR-decoder options for it unless converting or replacing the corresponding resources.

## Test

After a default build:

```sh
ctest --test-dir build --output-on-failure
```

Run tests serially within each build directory; some tests use fixed temporary filenames and can overwrite one another's files when run in parallel. MinGW cross-builds compile Windows test executables, but running them requires Windows or a compatible Wine setup; Linux CTest does not automatically add an emulator.

The default suite has 44 tests, including SDL application smoke tests and a real new-game/map-load run. The first application smoke test deliberately omits `--resources` and runs outside the build directory, covering the executable-directory `res.spk` lookup. A `SOFT3D_BUILD_APP=OFF` build has 37 tests. Coverage includes:

- native-derived fixed-point scalar conversions, reciprocal ranges, Color4 operations, Vec2/Vec3/Vec4 transforms/interpolation/normalization, quaternion conversions, matrix determinants/inversion/factories, all projection/sign variants, and project/unproject through `test_math.cpp`;
- Plane/Ray distances and thresholds, five-plane frusta, slide arithmetic, PointCloud ownership/construction/editing/clipping, degenerate inputs, and every polygon-validation result through `test_geometry.cpp`;
- Session-32 standalone STX/`TextureTarget` loading, real/synthetic tiling, sprite submission and exact scaled pixels/clipping, 16/32-bit span fills, and 32-entry BSP dynamic-light ownership/intensity through `test_sdk_resource.cpp`;
- Session-33 any-key reset/scans, sound reset/reuse, dialog links/templates/blend/deep copies/interpolated keys, exact rendered pixels, and point/rectangle signs, wrapping, union/intersection, and inclusive edges through `test_sdk_utility.cpp`;
- Session-34 exact power-of-two boundaries, RNG sequences, native sort ordering/widths, UTF-16/narrow conversion, public-header hygiene, ownership, and a standalone executable linked only to `soft3d` through `test_sdk_consumer.cpp`;
- Session-34A ControlMap any-key/action-event/gate bypass and exact ActionUp behavior, player facing/bounds/orbit wrappers, camera mode/saved-state/trigger/orbit corrections, FadeShader late renderer binding, and distinct DarkKen comparators through `test_input.cpp`, `test_game_player.cpp`, `test_game_camera.cpp`, `test_shaders.cpp`, and `test_game_enemy.cpp`, including real engine frames;
- resource/archive parsing and cache lifecycle;
- all shipped item/day data tables, fixed resource names, malformed data, missing files, and engine integration;
- all 218 `GameSI` records with explicit handlers, synthetic coverage of the 53 shipped-unused IDs and final slots, real `ep0` execution through input ID 47 and beyond, incremental SBP progress/finalization/fallback, null entities, and repeated scene/menu teardown;
- archive-derived execution of all 217 episodes through real engine frames and all 151 day maps plus the menu through the production BSP/entity factory, all 19,251 shipped host-call records, one real save/load continuation on each of days 1–7, and a final new-game/exit cycle through `test_game_integration.cpp`;
- the recovered debug console's real key/input, reset/seven-character behavior, health/weapon/item/healing cheats, map/day transitions, event preservation, rendering, and default-disabled policy through `test_game_scene.cpp`;
- every game-camera mode, binding/freeze/interpolation, timed/projected SPL playback, shake, nested trigger restoration, real map camera/light triggers, and type-102 values;
- every player state and virtual slot, attack chains/damage/hit windows, hurt/death, QTE input/results, hide/FPS, pushing, inventory/save fields, all player script commands, real input, and exact representative player frames;
- every AddThing variant and thing command, break/push/pickup/trap/StayBox behavior, derived persistence records, real `BspUnit` models, and a real lensflare entity;
- every interaction-trigger command, finite/infinite events, pickup accept/cancel/full-inventory flows, locked/tracked/special doors, act choices and camera warmup restoration, hide confirmation/masks, eight-item use zones, multi-line Talk timing and both completion modes, second-save bytes, and real map-2008 item spawning/use through the engine frame loop;
- stage-8 GameSI commands, dialog/result state, item use/combination and unlock progression, map calibration/markers, and exact HUD/dialog/QTE/inventory/map/extras frames through `test_game_ui.cpp`;
- all 17 enemy constructor configurations field-by-field, common states/perception/waypoints/combat/death, four-word state round trips, pool exhaustion/reuse, every enemy/collision command, real `einfo2` spawning, StayBox return behavior, all seven Maid/Bully variants and their extra resources, Bully hit windows, FatMaid projectile behavior, Day3 charge/QTE/death, Day5 saw states/segment hits/reward, all four stage-11 special enemies, Worm colour/jump/reward behavior, Ghost Twist/proximity effects, Lamper one-hit death, Weed custom damage, all seven stage-12 classes, Victor/Sam/Prisoner behavior and rewards, Kate/Bully linkage, DarkKen region/dual-gun combat, Lord's complete equipment/corpse encounter, Boss sequence/death behavior, real `einfo`/SST encounters, and real map combat through `test_game_enemy.cpp`;
- exact blood-splat palette/blend pixels, transparency, U/V flips, clipping, axis-plane behavior, and native normalized-reciprocal crossing through `test_bsprender.cpp`;
- full scene/header/environment/player/manager/unit/script-sidecar round trips, every reconstruction family, concrete enemy and StayBox persistence, invalid links/types, truncation, deterministic second-save bytes, and resumed real engine frames through `test_game_save.cpp`;
- native DES/MD5 and real message/domain fixtures, protocol success/malformed/failure/pending/cancel cases, license policy differences, missing capabilities, SMS retry/timeout, vibration, later-day gates, and exact authorization frames through `test_game_license.cpp`;
- door transition frames, randomized environment channels, listener selection, ending-specific day titles, and game-over/Ink/restart behavior;
- stream and file behavior;
- real font, UI, map, model, animation, camera-path, and audio resources;
- exact software-rendering and presentation pixels;
- input translation, deterministic 17 FPS timing, and lifecycle;
- menu navigation and configuration round trips;
- generic script opcodes/tasks/state and unit/physics/collision infrastructure;
- image decoders, error paths, and malformed inputs.

Variant builds should be tested independently:

```sh
ctest --test-dir build-core --output-on-failure
ctest --test-dir build-log --output-on-failure
ctest --test-dir build-math --output-on-failure
```

The English-layout option requires a matching English resource archive for real-archive tests; those tests cannot use the bundled Chinese fixture.

Stage-16 final validation passes 39/39 default, STDIO-logging, host-math, and WAR tests; 32/32 SDL-independent core and ASan/UBSan tests; and 18/18 applicable English-layout tests (17 engine tests plus `game_camera`). Fourteen Chinese-only font/UI/menu/audio/game entrypoints are excluded from that English applicable set, not reported as successful English-archive validation. The SOJ and S3DTEX Python suites also pass 6/6 and 8/8 tests. See `../Reverse_Docs/stage16_audit.md` for the exact inventory, commands, sanitizer fix, and unverified visual/live-platform limits.

Session-31 validation passes 41/41 default, STDIO, host-math, and WAR tests; 34/34 core and ASan/UBSan tests; 20/20 applicable English-layout tests; and 6/6 SOJ plus 8/8 S3DTEX Python tests. The same 14 Chinese-only English exclusions apply. See `../Reverse_Docs/soft3d_geometry.md` and `soft3d_sdk_inventory.md` for the recovered API ledger and safety differences.

Session-32 validation passes 42/42 default, STDIO, host-math, and WAR tests; 35/35 core and ASan/UBSan tests; 21/21 applicable English-layout tests; and 6/6 SOJ plus 8/8 S3DTEX Python tests. The same exclusions apply, with `test_sdk_resource.cpp` retaining its synthetic coverage and skipping only the real Chinese STX in the English build. See `../Reverse_Docs/resource_parsing_api.md`, `symbian3rd_raster.md`, `sbp_format.md`, and `soft3d_sdk_inventory.md` for the recovered APIs and evidence.

Session-33 validation passes 43/43 default, STDIO, host-math, and WAR tests; 36/36 core and ASan/UBSan tests; 22/22 applicable English-layout tests; and 6/6 SOJ plus 8/8 S3DTEX Python tests. The same 14 Chinese-only English exclusions apply. See `../Reverse_Docs/symbian3rd_input.md`, `symbian3rd_audio.md`, `sdt_format.md`, and `soft3d_sdk_inventory.md` for the recovered APIs, native corrections, and safety differences.

Session-34 validation passes 44/44 default, STDIO, host-math, and WAR tests; 37/37 core and ASan/UBSan tests; 23/23 applicable English-layout tests; and 6/6 SOJ plus 8/8 S3DTEX Python tests. The same 14 Chinese-only English exclusions apply. The standalone consumer links only `libsoft3d.a`; see `../Reverse_Docs/soft3d_sdk_inventory.md` for the second native audit, recovered APIs, and intentional safety differences.

Session-34A validation passes the same complete matrix: 44/44 default, STDIO, host-math, and WAR tests; 37/37 core and ASan/UBSan tests; 23/23 applicable English-layout tests; and 6/6 SOJ plus 8/8 S3DTEX Python tests. The English diagnostic reproduced only the same 14 Chinese-archive exclusions. Real engine frames cover ActionUp/QTE and distinct-binding gun cancellation, player orbit/bounds APIs, and existing map triggers. See `../Reverse_Docs/game_object_inventory.md` for all native ownership corrections, recovered APIs, reserved exclusions, and safety differences.

## Use as a library

The reusable engine target is `soft3d`; game data and content ownership are in `seven_days_game`, which links it publicly. Public headers are under `src/`. An engine-only consumer needs only:

```cmake
target_link_libraries(your_target PRIVATE soft3d)
target_include_directories(your_target PRIVATE path/to/this/directory/src)
```

Link `seven_days_game` instead only when the consumer also wants the 7 Days game rules. `test_sdk_consumer.cpp` is a working engine-only example that uses the recovered public APIs without SDL or a resource archive.

A host normally supplies platform backends through `EngineConfig`, sets the resource archive on `GameEngine`, initializes it, and drives `RunFrame`. The dummy backends are suitable for deterministic/headless use; the SDL backends show the interactive equivalents.

`GameplayHooks`, `SceneHost`, and `ScriptInterface` are intentional boundaries for game-specific behavior. They allow a host to supply episode startup/loading, scene processing, rendering, item actions, and script commands without embedding unfinished episode semantics in the generic engine.
