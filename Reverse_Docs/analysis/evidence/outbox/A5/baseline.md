# A5 P0 default-suite baseline

Date: 2026-12-14 (UTC)  
Working directory: `/home/administrator/Repos/7Days/Soft3D-RE`  
Scope: unchanged default `Reversed_Game/build` configure, build, and full CTest suite. No source or test files were changed.

## Commands and results

The following commands were run sequentially from the repository root, with no additional CMake or CTest options:

| Command | Exit status | Complete log |
|---|---:|---|
| `cmake -S Reversed_Game -B Reversed_Game/build` | 0 | `.agent_work/outbox/A5/configure.log` |
| `cmake --build Reversed_Game/build --parallel` | 0 | `.agent_work/outbox/A5/build.log` |
| `ctest --test-dir Reversed_Game/build --output-on-failure --parallel` | 0 | `.agent_work/outbox/A5/ctest.log` |

Overall result: **PASS**. Configure and all compilation/link steps succeeded; the complete registered default suite passed. The build ran to the `seven_days` and `game_integration_tests` targets and reported 100% built. No failing subset was rerun and no tests were filtered or excluded.

Log integrity:

| Log | Lines | SHA-256 |
|---|---:|---|
| `configure.log` | 5 | `8475b78c8bbad8d5c9600d453f2aa198c98b1539ac5b28d61b3d4dd63fcc3cf1` |
| `build.log` | 214 | `c9c4681d178702b59a1e09b5465e3e4ffeea402b207f94fcecab5bda3ade732c` |
| `ctest.log` | 98 | `8f6d291ff0af3d2ae853b6fb518bc4c8dcacdafefe0db6a524ff40d1e2100ec9` |

## CTest summary

- Registered/executed: **46**
- Passed: **46**
- Failed: **0**
- Skipped or not run: **0**; every enumerated test reported `Passed`.
- CTest result: `100% tests passed, 0 tests failed out of 46`
- Total Test time (real): **103.17 sec**
- Failed test names: **none**
- Skipped test names: **none**
- Existing failures observed by this baseline: **none**

The focused tests used by the oracle map also passed in this run: `soft3d_filepak`, `soft3d_resmanager`, `soft3d_stream`, `soft3d_sdk_resource`, `soft3d_effects`, `soft3d_engine`, `soft3d_audio`, `soft3d_script`, `soft3d_io`, and `soft3d_log`. Their individual assertions are scenarios, not independent proof of native behavior.

## Environment and active configuration

- Host: Linux `6.12.118+deb13-amd64`, x86_64.
- CMake/CTest: 3.31.6.
- C++ compiler: `/usr/bin/c++`, Debian GCC 14.2.0 (`14.2.0-19`).
- Generator: `Unix Makefiles`.
- `CMAKE_BUILD_TYPE=Debug` (read from the existing cache; the baseline command did not set it).
- `CMAKE_CXX_FLAGS` is empty.
- Auto-detected Soft3D build identifier: `b5c485a1e` (`SOFT3D_BUILD_ID` cache entry is empty).
- `BUILD_TESTING=ON`.
- `SOFT3D_BUILD_APP=ON`; SDL application and all six SDL/application tests were included.
- `SOFT3D_SDL3_LINKAGE=AUTO`, resolved by configure to `SDL3::SDL3-shared`.
- `SDL3_DIR=/usr/lib/x86_64-linux-gnu/cmake/SDL3`.
- `SOFT3D_LOG_BACKEND=NULL`: release-like disabled logging.
- `SOFT3D_AUDIO_REVERSE_NIBBLE_ORDER=OFF`: default low-nibble-first SAU decoding.
- `SOFT3D_SPK_ENGLISH_LAYOUT=OFF`: default Chinese 64-byte-path/68-byte-record SPK layout; therefore no English-layout conditional skips were active.
- `SOFT3D_TRIG_USE_MATH=OFF`: original lookup-table configuration.
- The application retains its documented 320x240 internal rendering default; no presentation override was introduced.

## Worktree and generated artifacts

`git status --short` was recorded before any task work and again after the full suite. The output was identical both times:

```text
?? .agent_work/
?? .kimi-code/
?? 7DaysGhidra/
?? Ghidra_Project/.gitattributes
?? Reversed_Game/.vscode/
?? Reversed_Game/build-asan/
?? Reversed_Game/src/7Days.pro
?? SDK/
?? Tools/outdir/
```

Those entries were pre-existing and were left alone. `git diff --stat` and `git diff -- Reversed_Game` were empty after the suite. No new non-ignored source-tree entries appeared. Configure/build/test output remained in the pre-existing, conventionally ignored `Reversed_Game/build/` tree. The three logs above are intentional new task artifacts under the already-untracked `.agent_work/` tree; `baseline.md` and `resource_oracle_map.md` are the other intentional A5 artifacts.
