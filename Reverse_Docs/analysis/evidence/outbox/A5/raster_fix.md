# Raster correction package — STOPPED on XBB-403 native-evidence conflict

Date: 2026-12-14 (UTC)  
Status: **incomplete / blocked before full-suite verification**. The focused `soft3d_raster` test is currently red. No claim of completed ARM parity or P20 readiness is made.

## Stop condition

The approved XBB-403 correction and exact regression conflict with the raw ARM instructions in the mission's matching native image.

Verified image:

- `7DaysGhidra/out.bin`
- SHA-256 `9d2f4701d43e3d107edae733d8a9a5a8ba091f42b98edd109a097aee38265d38`
- This matches the ARM image identified in the mission context and `Raw_Binaries/7days_Symbian3rd.bin`.

The approved sequence is:

```text
initial x=4,error=-1,step=2,errorStep=1,height=3
(x=6,error=-3), (x=9,error=-2), (x=12,error=-1), (x=14,error=-3)
```

The raw instructions instead establish:

- `0x000ce400`: compare the updated error with zero.
- `0x000ce404`: `blt 0x000ce56c` for negative error.
- Nonnegative path at `0x000ce408..0x000ce568`: uses `0x1dd4` (`step+1` at `0x000ce420`) and subtracts height at `0x000ce55c..0x000ce564`.
- Negative path at `0x000ce56c`: uses `0x1dd0` (base step at `0x000ce584`).

`Raster_SetupEdge` passes `0x1dd0` as the integer-step output of `Raster_ComputeEdgeStep`; `0x1dd4` is explicitly formed as that step plus one in `Raster_RasterizeTriangle`.

Therefore the sequence derived from these raw instructions is:

```text
(x=7,error=-3), (x=9,error=-2), (x=11,error=-1), (x=14,error=-3)
```

This differs after advances 1 and 3. The pre-task portable `if (error >= 0) { stepX=step+1; error-=height; }` structure matches the raw instruction path; the approved edit reverses it. Continuing to change old pixel expectations until the suite passes would not constitute native verification. I stopped rather than claiming that the A1 text and raw ARM evidence agree.

A2's `mips_raster_matches` labels this body SAME but does not resolve the sign conflict in its short notes. The raw ARM instructions above are the direct evidence for this stop.

## Current worktree changes

The following production edits are present and are **not fully verified**:

1. XBB-390: `Renderer::ClipScreenEdges` executes flags `1,2,8,4`; near remains in the caller first. The private helper also supplies an order log for the regression.
2. XBB-395/397: reciprocal-depth `0x200` clamp removed. `RasterizeTriangle` has an optional `originalClippedPolygon` flag: direct/fan callers clamp integer intensity after conversion, while the original three-vertex path clamps fixed intensity before conversion. `Renderer::RasterizePolygon` selects the original path when `polygon.size()==3`.
3. XBB-403: `Edge::Advance` was changed to the approved sign rule, which is the conflict described above and remains unverified.
4. XBB-406: selectors 27/29 use unsigned `depth<<8`; generic masked unsigned and optimized 80/85 signed masked comparisons remain separate.
5. Generic negative direct-selector fallback remains in place. Selector 85 nonpositive behavior remains `0x00101001` and optimized 80/85 logic is unchanged.

Modified production files:

- `Reversed_Game/src/soft3d/Raster.cpp`
- `Reversed_Game/src/soft3d/Raster.hpp`
- `Reversed_Game/src/soft3d/Renderer.cpp`
- `Reversed_Game/src/soft3d/Renderer.hpp`

`Reversed_Game/tests/test_raster.cpp` contains direct-selector access through `RasterTestAccess`, clipping/polygon access through `RendererTestAccess`, and the new regression scenarios. The shared right-triangle and skinny-triangle expected coordinates were changed while following the approved sign rule. Those changes are now **unverified candidates for A0 rollback or reinterpretation**, not accepted native-derived expectations.

## Focused commands and results

All commands ran from `/home/administrator/Repos/7Days/Soft3D-RE`.

Initial build:

```sh
cmake --build Reversed_Game/build --target soft3d_raster_tests --parallel
```

Result: exit 0. Log: `.agent_work/outbox/A5/raster_fix/default/focused_build.log`.

First focused run:

```sh
ctest --test-dir Reversed_Game/build --output-on-failure -R '^soft3d_raster$'
```

Result: exit 8, `check failed at line 188`. Log: `.agent_work/outbox/A5/raster_fix/default/focused_raster.log`.

After changing the shared right-triangle coordinates:

- Build exit 0: `.agent_work/outbox/A5/raster_fix/default/focused_build_second.log`
- Focused test exit 8, `check failed at line 818`: `.agent_work/outbox/A5/raster_fix/default/focused_raster_second.log`

After changing the skinny-triangle expectation to background:

- Build exit 0: `.agent_work/outbox/A5/raster_fix/default/focused_build_third.log`
- Focused test exit 8, `check failed at line 538`: `.agent_work/outbox/A5/raster_fix/default/focused_raster_third.log`

The last failure is in `TestVerticalScreenClipping`. The full default suite and the core/STDIO/math/WAR/ASan/alternate-layout suites were **not run**, because the required focused regression could not be validated against the raw ARM evidence. There are no hidden full-suite results and no alternate-suite result to report for this package.

## Scratch native-execution artifacts

A bounded harness was created under `.agent_work/outbox/A5/raster_fix/native_arm/` while investigating the old pixel fixtures. It executes the original `Raster_InitializeEdgeFunctions` and `Raster_PrepareTriangle` instructions with a freestanding flat-output stub. The harness source, stub, and logs are retained for A0 review:

- `stubs.c`, `stubs.o`, `selector.bin`, `pixels.bin`
- `run_triangle.py`, `run_triangle.log`, `native_triangle_case.json`
- `inspect_triangle.cpp`, `inspect_triangle`, `inspect_triangle.log`

The harness also exposed setup details that must not be mistaken for independent semantic proof: custom pixel-output stubs and explicitly initialized edge tables are required. The stop decision above rests on the direct ARM instruction sequence, not on treating harness output as a new expected-value generator.

## Required A0 adjudication

A0 must resolve the contradiction between the A1 correction text and raw `0x000ce400..0x000ce568` instructions before this package can proceed. If the raw instructions prevail, the `Edge::Advance` sign edit and the affected old-pixel expectation edits should be rolled back, and only then should the focused and full matrices be run. If A0 has alternate field-layout evidence that changes the meaning of `0x1dd0` versus `0x1dd4`, that evidence needs to be recorded explicitly before using the approved regression sequence.

Until then:

- XBB-403 is unresolved.
- The current diff is incomplete and unverified.
- P20 should not be updated as corrected from this package.
- No full-suite success is claimed.

`git diff --check` passes for the modified C++ files. Final `git status` contains these edits alongside pre-existing source/document changes and untracked artifacts. No pre-existing file was intentionally removed or overwritten outside the files listed above and the scratch `raster_fix` directory.


## Addendum — A0 adjudication and second stop

A0's `.agent_work/outbox/A3/XBB-403_conflict.md` confirms that the pre-task `Edge::Advance` branch was correct: nonnegative error uses step+1 and subtracts height, while negative error uses base step. The A1 correction and initial approval were wrong. I restored that exact structure and reverted the shared right-triangle and skinny-triangle expectation changes made only to fit the erroneous rule. The four-advance regression now uses the adjudicated sequence `(7,-3), (9,-2), (11,-1), (14,-3)`. XBB-390, XBB-395/397, XBB-406, and the direct-selector seams were retained.

The restored package passed the older geometry cases and reached the new selector-27 threshold check. Focused testing then stopped again at `test_raster.cpp:651`, with `RenderSelector(27, 0x00100080, ..., depth=0x1001)` returning `0x00107840` while the approved expectation was `0x00109a22`.

Debugger logs established two independent facts:

1. The initial selector computation omitted `blendMode` when no detail texture was present, computing selector 25 instead of 27. I corrected this ARM-backed formula to add blend levels 1–3 when detail is absent. The depth-`0x1001` comparison then became visible as required.
2. The approved RGB expectation was computed with the wrong old-color value. The actual old pixel `0x00100080` has low RGB `0x0080`, not `0x4444`. ARM `ScreenBlitter_Blend50Rgb565` at `0x000c7e44` computes `((dst&0xf7de)>>1)+((src&0xf7de)>>1)`. Therefore:

   ```text
   (0x0080 & 0xf7de) >> 1 = 0x0040
   (0xf800 & 0xf7de) >> 1 = 0x7800
   sum = 0x7840
   ```

The native result for the specified old pixel is consequently `0x00107840`, not `0x00109a22`. I did not substitute that corrected expectation without A0 approval and did not alter the old pixel again to force green.

Evidence logs are under `.agent_work/outbox/A5/raster_fix/final/`:

- `default/focused_raster.log`: first restored-package failure at line 651.
- `default/focused_raster_after_selector_fix.log`: continuing failure at line 651 after the native blend-selector correction.
- `debug_depth1001.log` and `debug_depth1001_after_selector_fix.log`: selector 25 before correction and selector 27 with `visible=1` afterward.
- `debug_selector27_after_selector_fix.log`: returned value `0x00107840`.
- `debug_blend27_after.log`: final blended color `0x7840`.
- Ghidra `get_functions` evidence for `ScreenBlitter_Blend50Rgb565` at `0x000c7e44` confirms the mask and shift formula.

The full default and variant matrices remain **not run** because the focused test is still red. The current production and test diff is incomplete and unverified as a package. No P20 update is justified from this work.


## Addendum — accepted 27/29 result and remaining selector-60 stop

A0 accepted the native-derived selector-27/29 result `0x00107840` in `.agent_work/outbox/A3/XBB-406_expectation.md`. I changed only those two assertions and retained old pixel `0x00100080` and generic selector 77 at `0x00100080`. Those checks now pass.

The next focused failure is a different test-setup expectation at `test_raster.cpp:655`: generic selector 60 with negative intensity returns `0x00102104`, not the earlier `0x001007e0`. The direct helper uses texture index 1 by default. Its level-0 palette entry is `0x2104`; index 0's level-0 entry is `0x07e0`. The portable safety fallback therefore returns `0x00102104`. This is a portable fallback value, not a native malformed-memory expectation, which remains UNVERIFIED.

Evidence: `.agent_work/outbox/A5/raster_fix/final/debug_selector60.log` records `selector=60 index=1 intensity=-256 paletteIndex=32` and result `0x00102104`. The palette construction in `test_raster.cpp` assigns index 1, intensity 0, color `0x2104`.

The focused suite remains red at line 655, so the full default and variant matrices were not run. I did not change the selector-60 expectation to force green. No production package is fully verified and P20 should not be updated from this result.


## Final addendum — selector-60 adjudication and completed verification

A0 accepted the fixture-derived selector-60 expectation `0x00102104`: `RenderSelector` defaults to texture index 1, whose level-0 palette entry is `0x2104`. Only the generic negative direct-selector assertion was changed. It remains an intentional portable safety fallback, not a native malformed-memory expectation. No production logic was changed for this mismatch and the index-1 input was preserved.

With that correction, focused `soft3d_raster` passed **1/1** in 0.11 sec. The full default suite passed **46/46** in 102.53 sec. Independent verification then passed:

- Core: **38/38**, 238.17 sec, exit 0.
- STDIO: **46/46**, 243.19 sec, exit 0.
- Host math: **46/46**, 236.25 sec, exit 0.
- WAR: **46/46**, 237.95 sec, exit 0.
- ASan/UBSan: **46/46**, 528.35 sec, exit 0, with no sanitizer diagnostics.
- Alternate 32/36: **24/38 passed, 14 failed**, exit 8, 4.78 sec. The 14 failures are the known unrelated 64/68-through-32/36 fixture failures. `soft3d_raster` itself passed there in 0.70 sec. No CTest-level skips; six internal real-fixture SKIP messages remain.

The surviving production fixes are XBB-390 clipping order, XBB-395/397 path-specific intensity clamps, the restored correct XBB-403 edge behavior, XBB-406 unmasked 27/29 threshold plus the blendMode selector-formula correction, and the existing generic negative safety fallback. Accepted expectation corrections are `0x0001f800`, direct level-2 versus original level-0 intensity behavior, the adjudicated four-advance sequence, `0x00107840` for 27/29, `0x00100080` for generic 77, and `0x00102104` for selector 60. Selector 85 nonpositive remains `0x00101001`.

Complete build/test logs are under `.agent_work/outbox/A5/raster_fix/final/`, with each variant's `build.log` and `ctest.log` in its named subdirectory. The clean completed report is `.agent_work/outbox/A5/raster_fix_final.md`. Final `git diff --check` passes, and final status contains the production/test edits plus pre-existing source/document modifications and untracked artifacts. No unneeded scratch artifact required removal.
