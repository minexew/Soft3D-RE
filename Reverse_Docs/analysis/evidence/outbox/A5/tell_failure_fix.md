# XBB-041 Tell-failure fix and verification

Date: 2026-12-14 (UTC)  
Scope: minimal ARM-faithful `InputFileStream` Tell-failure correction and native-derived regression. Commands below ran from `/home/administrator/Repos/7Days/Soft3D-RE`. Logs are under `.agent_work/outbox/A5/tell_failure_fix/`.

## Patch and regression

- `Reversed_Game/src/soft3d/Stream.cpp:221`: in the existing `fileSize == -1` branch, assign `size = fileSize;` before `file.Close()` and `return`. Open failure still returns before size assignment; success still follows the original seek/allocation/read path. Deterministic null/zero buffer and cursor initialization remains portable safety behavior.
- `Reversed_Game/tests/test_stream.cpp:36-70`: add a Linux-only RAII `PipeReadEnd` fixture using `pipe()`/`close()` from `<unistd.h>`, with deleted copying and cleanup on normal return or exceptions. No dependency or production API was added.
- `Reversed_Game/tests/test_stream.cpp:193-200`: rename the missing-path stream to `openFailure` and explicitly label its size-zero/`GetSize()==-1` behavior as open failure. Its deterministic read result is labeled portable safety, not an ARM field oracle.
- `Reversed_Game/tests/test_stream.cpp:201-209`: add the XBB-041 Tell-failure regression with the native addresses in its comment and the exact assertion `CHECK(tellFailure.GetSize() == -2);`. No expectation is made for ARM's uninitialized buffer or cursor.
- `.agent_work/outbox/A5/resource_oracle_map.md`: correct rows 78/79/P11 and the wide-string payload-error rationale to reflect XBB-041 and XBB-049/050 native behavior and XBB-046's intentional portable allocation-error reporting.

The production diff is one inserted assignment. The test diff adds the fixture and labeled open/Tell cases. XBB-046 payload propagation and XBB-049/050 logic were not changed. `git diff --check` passes for both C++ files.

### Fixture mechanics

The test creates a pipe and keeps both descriptors open. It constructs `/proc/self/fd/<read-descriptor>`, widens that path, and passes it to the real `InputFileStream` constructor. Construction traverses `s3dIO::Open`, `platform::File::Seek`, and `platform::File::Tell`; `std::ftell` on the nonseekable pipe returns `-1`. The new assignment stores that value, so `GetSize()` evaluates `-1 - 1 == -2`. The duplicated file descriptor opened through `/proc` is closed by `InputFileStream`; the original pipe ends are closed by the RAII fixture. The `/proc` fixture is guarded by `#ifndef _WIN32`, matching the project's Linux/Windows platform split.

The focused test is a runtime regression through the production host-file path, not a compile-only or debugger-forced check.

## Default build and focused-first verification

| Command | Exit | Result | Log |
|---|---:|---|---|
| `cmake --build Reversed_Game/build --parallel` | 0 | Default build passed. | `tell_failure_fix/default/build.log` |
| `ctest --test-dir Reversed_Game/build --output-on-failure -R '^soft3d_stream$'` | 0 | **1/1 passed**, including the real Tell-failure fixture. | `tell_failure_fix/default/focused_stream.log` |
| `ctest --test-dir Reversed_Game/build --output-on-failure --parallel` | 0 | **46/46 passed, 0 failed, 0 skipped/not run**; 102.84 sec. | `tell_failure_fix/default/ctest.log` |

The fresh 46/46 result matches the previous baseline count and includes the new regression inside the existing `soft3d_stream` executable.

## Variant configurations and sequential builds

All selected variant directories already had configured caches, so no missing variant required a new configure command. Existing source fixtures were not replaced. Each build exited 0 and ran sequentially:

| Variant | Existing configuration | Exact build command | Log |
|---|---|---|---|
| Core | `Reversed_Game/build/core`: app OFF, log NULL, SAU, LUTs, 64/68 SPK | `cmake --build Reversed_Game/build/core --parallel` | `tell_failure_fix/core/build.log` |
| STDIO | `Reversed_Game/build/log`: app ON, log STDIO, SAU, LUTs, 64/68 SPK | `cmake --build Reversed_Game/build/log --parallel` | `tell_failure_fix/stdio/build.log` |
| Host math | `Reversed_Game/build/math`: app ON, log NULL, SAU, `SOFT3D_TRIG_USE_MATH=ON` | `cmake --build Reversed_Game/build/math --parallel` | `tell_failure_fix/math/build.log` |
| WAR | `Reversed_Game/build/war`: app ON, log NULL, `SOFT3D_AUDIO_REVERSE_NIBBLE_ORDER=ON`, LUTs, 64/68 SPK | `cmake --build Reversed_Game/build/war --parallel` | `tell_failure_fix/war/build.log` |
| ASan/UBSan | `Reversed_Game/build-asan`: Debug, app ON; CXX flags `-fsanitize=address,undefined -fno-omit-frame-pointer`; linker flags `-fsanitize=address,undefined` | `cmake --build Reversed_Game/build-asan --parallel` | `tell_failure_fix/sanitize/build.log` |
| Alternate 32/36 | `Reversed_Game/build/eng-spk`: app OFF, `SOFT3D_SPK_ENGLISH_LAYOUT=ON`, SAU, LUTs | `cmake --build Reversed_Game/build/eng-spk --parallel` | `tell_failure_fix/alternate/build.log` |

The alternate build emitted existing unused-function/parameter warnings from layout-conditional test code; it had no compile or link error.

## Independent variant test results

After the sequential builds, independent suites ran concurrently, each with isolated CTest working directories. The alternate run added `--verbose` solely to capture its explicit fixture skip messages.

| Suite and exact command | Exit | Total | Passed | Failed | Skips / exclusions | Time | Log |
|---|---:|---:|---:|---:|---|---:|---|
| Core: `ctest --test-dir Reversed_Game/build/core --output-on-failure --parallel` | 0 | 38 | 38 | 0 | 0 | 234.48 sec | `tell_failure_fix/core/ctest.log` |
| STDIO: `ctest --test-dir Reversed_Game/build/log --output-on-failure --parallel` | 0 | 46 | 46 | 0 | 0 | 235.63 sec | `tell_failure_fix/stdio/ctest.log` |
| Host math: `ctest --test-dir Reversed_Game/build/math --output-on-failure --parallel` | 0 | 46 | 46 | 0 | 0 | 233.84 sec | `tell_failure_fix/math/ctest.log` |
| WAR: `ctest --test-dir Reversed_Game/build/war --output-on-failure --parallel` | 0 | 46 | 46 | 0 | 0 | 236.24 sec | `tell_failure_fix/war/ctest.log` |
| ASan/UBSan: `ctest --test-dir Reversed_Game/build-asan --output-on-failure --parallel` | 0 | 46 | 46 | 0 | 0; no sanitizer diagnostics | 518.19 sec | `tell_failure_fix/sanitize/ctest.log` |
| Alternate: `ctest --test-dir Reversed_Game/build/eng-spk --output-on-failure --parallel --verbose` | 8 | 38 | 24 | 14 | 0 CTest-level skips; 6 printed real-fixture SKIP messages | 5.04 sec | `tell_failure_fix/alternate/ctest.log` |

`soft3d_stream` passed in all seven full-suite runs as well as the initial focused run.

## Existing alternate-suite fixture blocker

The alternate 32/36 configuration was built and its full suite was attempted. It is **not green**: 14 existing real-resource tests still try to use the bundled Chinese 64-byte-path/68-byte-record archive through the 32-byte-path/36-byte-record reader. Their checks fail during archive-backed font/engine initialization or direct real-resource selection/playback. No matching 32-byte archive is available, and the canonical A320 archive cannot fill that role because it is also 64/68.

Failed tests, preserved in `tell_failure_fix/alternate/ctest.log`:

- `soft3d_font`
- `soft3d_ui`
- `soft3d_menu`
- `game_data`
- `game_scene`
- `game_mapunits`
- `game_triggers`
- `game_player`
- `game_enemy`
- `game_ui`
- `game_integration`
- `game_save`
- `game_license`
- `seven_days_movie`

The six explicit skip messages occur in five passing executables: `soft3d_filepak` twice (streaming and memory-resident real archive), plus `soft3d_resmanager`, `soft3d_sdk_resource`, `soft3d_units`, and `soft3d_bsp` once each. These are conditional fixture skips inside passing tests, not CTest-level skipped tests and not successful real 32/36 archive validation.

The 14 failures are in pre-existing real-resource fixture paths outside the XBB-041 edit. They were left unchanged rather than hidden, filtered, or “fixed” by substituting an incompatible archive. Consequently, the requested full verification matrix is **not all green**, even though the new regression and every other suite pass. A0 should not treat the all-variant verification gate as satisfied until this existing alternate fixture blocker is accepted or resolved.

## Worktree and artifacts

The only C++ files edited for this task are `Reversed_Game/src/soft3d/Stream.cpp` and `Reversed_Game/tests/test_stream.cpp`. The other intentional edit is the A5 outbox oracle map. Fresh logs and this report are the only new task artifacts; all build/test output remains in the established build directories or `tell_failure_fix/`. No unneeded scratch artifact required removal. Pre-existing source documents, build directories, and A0 edits were left alone.
