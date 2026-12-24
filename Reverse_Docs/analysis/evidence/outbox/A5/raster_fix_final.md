# Raster correction package — completed verification report

Date: 2026-12-14 (UTC)  
Status: **focused, default, core, STDIO, host-math, WAR, and ASan/UBSan suites passed. Alternate 32/36 retains 14 known unrelated fixture failures; `soft3d_raster` passes there as well.**

## Production fixes verified

- **XBB-390:** `Renderer::ClipScreenEdges` executes left, right, bottom, top (`1,2,8,4`); near remains handled first by `ClipAndRasterizeTriangle`. The small private helper avoids duplicating the production path and supplies the order log used by the regression.
- **XBB-395/397:** reciprocal-depth `0x200` clamp removed. Direct/fan callers convert intensity and clamp integer intensity to `0x200`. The original three-vertex path clamps fixed intensity to `0x200` before conversion and does not restore a later integer `0x200` clamp. Larger fans retain the direct integer clamp. The optional `originalClippedPolygon` flag defaults to direct behavior, and `Renderer::RasterizePolygon` selects it only when `polygon.size()==3`.
- **XBB-403:** restored the correct pre-existing `Edge::Advance` behavior: nonnegative error uses step+1 and subtracts height; negative error uses base step. The explicit base-step else branch documents the adjudicated behavior without changing it.
- **XBB-406:** selectors 27/29 use unsigned `oldPixel <= (reciprocalDepth << 8)` with 32-bit wrapping. Generic masked unsigned and optimized 80/85 signed masked comparisons are unchanged. The selector formula also adds `blendMode` when detail is absent; nonnull detail keeps priority with +4.
- Generic negative direct-selector fallback remains an intentional portable safety behavior. Selector 85 nonpositive remains native `0x00101001`, and optimized 80/85 logic is unchanged. No malformed native memory result is inferred.

No changes were made to P20-B08/B09/C08, frame-181 policy, LUTs, 320x240, platform presentation, or unrelated fixtures.

## Accepted expectation corrections

- Depth `0x0100` with zero bias and flat `0xf800` with depth write produces **`0x0001f800`**, demonstrating that reciprocal depth is not clamped to `0x200`.
- Direct producer intensity 0, negative, and `0x8000` follows integer `0x200`/level 2. Original three-vertex fixed-clamp input `0x8000` converts to level 0, while a larger near-clipped fan uses level 2.
- Four-advance edge regression uses the adjudicated sequence **`(7,-3), (9,-2), (11,-1), (14,-3)`**. The erroneous sign rule and the right/skinny expectation changes made for it were reverted.
- Depth `0x1001` with old pixel `0x00100080`: selectors 27 and 29 produce **`0x00107840`**; generic selector 77 preserves **`0x00100080`**.
- Generic selector 60 with negative intensity and texture index 1 produces **`0x00102104`** as the intentional portable safety fallback. The earlier index-0 expectation was inconsistent with the fixture, and no native malformed-memory result is claimed.
- Selector 85 nonpositive remains **`0x00101001`**.

ARM `ScreenBlitter_Blend50Rgb565` confirms the accepted 27/29 value: old RGB `0x0080` gives `0x0040`, flat `0xf800` gives `0x7800`, and the sum is `0x7840`, with old high half preserved. Selector 60's index-1 level-0 palette entry is `0x2104`, matching the direct fixture.

## Test access paths

`RasterTestAccess` is a narrow friend used only by `test_raster.cpp` for direct `DrawSpan` selectors and `Edge::Advance`. `RendererTestAccess` is a narrow friend used for the real clipping-stage helper and original/fan polygon paths. These seams keep producer clamps separate from direct-selector expectations and add no production rendering API.

## Focused and default results

Commands ran from `/home/administrator/Repos/7Days/Soft3D-RE`.

| Command | Exit | Result | Log |
|---|---:|---|---|
| `cmake --build Reversed_Game/build --target soft3d_raster_tests --parallel` | 0 | Focused target built. | `.agent_work/outbox/A5/raster_fix/final/default/focused_build_final.log` |
| `ctest --test-dir Reversed_Game/build --output-on-failure -R '^soft3d_raster$'` | 0 | **1/1 passed**, 0.11 sec. | `.agent_work/outbox/A5/raster_fix/final/default/focused_raster_final.log` |
| `cmake --build Reversed_Game/build --parallel` | 0 | Default build passed. | `.agent_work/outbox/A5/raster_fix/final/default/build.log` |
| `ctest --test-dir Reversed_Game/build --output-on-failure --parallel` | 0 | **46/46 passed, 0 failed, 0 skipped/not run**; 102.53 sec. | `.agent_work/outbox/A5/raster_fix/final/default/ctest.log` |

## Variant builds and suite results

All selected variant directories already had configured caches, so no additional configure command was required. Builds ran sequentially and all exited 0. Independent suites then ran concurrently with their existing isolated working directories.

| Variant / build command | Test command | Exit | Result | Log directory |
|---|---|---|---|---|
| `cmake --build Reversed_Game/build/core --parallel` | `ctest --test-dir Reversed_Game/build/core --output-on-failure --parallel` | 0 | **38/38 passed**, 0 failed/skipped; 238.17 sec | `.agent_work/outbox/A5/raster_fix/final/core/` |
| `cmake --build Reversed_Game/build/log --parallel` | `ctest --test-dir Reversed_Game/build/log --output-on-failure --parallel` | 0 | **46/46 passed**, 0 failed/skipped; 243.19 sec | `.agent_work/outbox/A5/raster_fix/final/stdio/` |
| `cmake --build Reversed_Game/build/math --parallel` | `ctest --test-dir Reversed_Game/build/math --output-on-failure --parallel` | 0 | **46/46 passed**, 0 failed/skipped; 236.25 sec | `.agent_work/outbox/A5/raster_fix/final/math/` |
| `cmake --build Reversed_Game/build/war --parallel` | `ctest --test-dir Reversed_Game/build/war --output-on-failure --parallel` | 0 | **46/46 passed**, 0 failed/skipped; 237.95 sec | `.agent_work/outbox/A5/raster_fix/final/war/` |
| `cmake --build Reversed_Game/build-asan --parallel` | `ctest --test-dir Reversed_Game/build-asan --output-on-failure --parallel` | 0 | **46/46 passed**, 0 failed/skipped; 528.35 sec; no sanitizer diagnostics | `.agent_work/outbox/A5/raster_fix/final/sanitize/` |
| `cmake --build Reversed_Game/build/eng-spk --parallel` | `ctest --test-dir Reversed_Game/build/eng-spk --output-on-failure --parallel --verbose` | 8 | **24/38 passed, 14 failed**, 0 CTest-level skips; 4.78 sec | `.agent_work/outbox/A5/raster_fix/final/alternate/` |

Each variant directory contains its complete `build.log` and `ctest.log`.

## Alternate 32/36 result and remaining issue

The alternate suite retains the known unrelated 64/68-through-32/36 fixture failures:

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

Those tests still try to use the bundled Chinese 64/68 archive through the alternate reader and were not changed. Six explicit fixture SKIP messages appear in five passing executables: `soft3d_filepak` twice plus `soft3d_resmanager`, `soft3d_sdk_resource`, `soft3d_units`, and `soft3d_bsp` once each. These are internal conditional skips, not CTest-level skipped tests and not successful real 32/36 archive validation.

**`soft3d_raster` itself passed in the alternate suite (0.70 sec).** Every non-alternate suite is green; the only remaining issue is the known alternate fixture incompatibility.

## Final diff and status

Production files changed:

- `Reversed_Game/src/soft3d/Raster.cpp`
- `Reversed_Game/src/soft3d/Raster.hpp`
- `Reversed_Game/src/soft3d/Renderer.cpp`
- `Reversed_Game/src/soft3d/Renderer.hpp`
- `Reversed_Game/tests/test_raster.cpp`

`git diff --check` passes for all five files. Final status also contains pre-existing source/document modifications and untracked artifacts. No unrelated source file was changed and no unneeded scratch artifact required removal. The completed report is `.agent_work/outbox/A5/raster_fix_final.md`; the stopped report and all addenda are in `.agent_work/outbox/A5/raster_fix.md`.
