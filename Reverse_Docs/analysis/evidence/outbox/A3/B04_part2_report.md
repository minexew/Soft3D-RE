# B04 part 2 ARM/A320 raster validation report (25 new rows)

## Scope and evidence

All 25 manifest rows were checked against native ARM/A320 instructions and the established worksheet
with all twelve MIPS gates. No new decompile round trips were needed. Existing A2 dry-run evidence was
used for selectors 2/5/10/27/52/77/80/85 after a concurrent Ghidra transaction prevented another dry-run.
Defined bodies and the supplemental Camera/Edge support instructions were checked directly.

No Ghidra program, active documentation, portable source, or shared-ledger edits were made. Every verdict
has `owner=A3`, `status=validated`, and `actions_applied=[]`. Inline/raw identities remain comment-only.

## Counts

| Result | Count |
|---|---:|
| Validated rows | 25 |
| SAME | 22 |
| DELTA | 2 |
| REWRITE | 1 |
| UNRESOLVED | 0 |
| Correspondence CONFIRMED | 25 |
| Direction `n/a` / `unknown` | 22 / 3 |
| Portable impact `none` / `version-delta` | 22 / 3 |
| ARM-document claims CONFIRMED | 25 |

## XBB-403 conflict resolution

A1's sign correction was wrong. A0's restored Edge::Advance rule is independently confirmed:

- ARM `0x000ce400/0x000ce404` branches to negative handling. Nonnegative `0x000ce408..0x000ce420` uses
  `+0x1dd4` step+1 and `0x000ce55c..0x000ce564` subtracts height; negative `0x000ce56c..0x000ce584` uses
  `+0x1dd0` base. ARM `0x000cb950..0x000cb958` explicitly forms step+1 in RasterizeTriangle.
- A320 `0x80a12aa8..0x80a12aac` makes the same test. Nonnegative uses `+0x35d4` and subtracts height;
  negative uses `+0x35d0`. Both emitters clamp negative intensity to zero before selector calls.

With base=2, step+1=3, height=3, errorStep=1 and initial `(x=5,error=-4)`, the resulting sequence is
`(7,-3),(9,-2),(11,-1),(14,-3)`. XBB-403 is SAME. The conflict and support evidence are recorded in
`B04_part2_worksheets/XBB-403.json` and `.agent_work/outbox/A3/XBB-403_conflict.md`.

## Arithmetic and selector verdicts

XBB-400 is REWRITE: ARM reciprocal-table/64-bit area normalization becomes A320 direct `0x10000000/area`
and 32-bit determinant/limb arithmetic. All eight gradient stores and their roles were checked.

Selectors 27/29 remain SAME with unsigned `oldPixel<=reciprocalDepth<<8` and no packed-depth mask.
Generic 52/54 and 77/79 use masked packed-depth words, with 77/79 adding unsigned test+conditional write.
Optimized selector 80 is DELTA because ARM signed masked comparison becomes A320 unsigned `sltu`.
Optimized selector 85 is DELTA for that sign change and loss of ARM's positive-intensity guard: intensity
zero uses palette index=texel on ARM but texel<<5 on A320. Positive intensity behavior matches, including
a shifted level of zero. Generic selector 10 retains its local unguarded shift while both ordinary emitters
clamp negative intensity before invocation.

Positive-height edge setup/division remains SAME; zero-height and zero-area behavior stays a separate helper
boundary. Scaled draw preserves fixed ratios and four clipping/source-adjustment paths. FillColor16/32 each
store once at count zero; negative-count termination and invalid addresses remain UNVERIFIED.

FakeShadow's ARM setter input is 0x12c0000 and the stored precomputed bias is 0x12c00 on both targets.
Camera_SetViewport stores camera bounds and updates only the embedded viewport; renderer propagation belongs
to a separate wrapper.

## Reused XBB-422 verdict

XBB-422 is absent from this 25-row manifest and was not reanalyzed. The completed ABS verdict is reused:
SAME, CONFIRMED, `direction=n/a`, `portable_impact=none`, `owner=A3`, `actions_applied=[]`. A320 BlitUnscaled
inlines integer source/destination clipping, source advancement and target/primary/secondary pointer setup.
Evidence: `.agent_work/outbox/A3/ABS_verdicts.jsonl`, `.agent_work/outbox/A3/ABS_worksheets/XBB-422.json`,
`.agent_work/arm/absence/000ce8a4.asm`, `.agent_work/a320/A3_XBB-422_80a0d058.asm.json`, and the clipped-blit
candidate/xref caches cited there.

## Row verdicts

| ID | Class | Finding |
|---|---|---|
| XBB-398 | SAME | Both scan 0x34-byte polygon records for minimum/maximum screen Y, retain first/last equal extrema, then use original signed area and screen-X tie ordering to assign four circular edge endpoint indices. |
| XBB-399 | SAME | Both polygon walkers traverse circular edges in area-dependent directions with wraparound, build 0x18-byte scan records, seed unfinished right-X links with -99999, form four-byte targets, call SetupEdge/EmitScanline, and dispatch descriptors directly or through callback tables. |
| XBB-400 | REWRITE | Both compute affine X/Y deltas for reciprocal depth, U, V and intensity, with depth/UV >>6 and intensity-specific shifts, and store eight gradients. ARM normalizes signed area through the reciprocal table and uses 64-bit products with shift 18-normalization; A320 divides 0x10000000 directly by area and uses 32-bit determinant/multiply-plus-limb networks. |
| XBB-401 | SAME | Five-argument setup initializes error=-1, converts X/Y deltas to 16.16, calls ComputeEdgeStep for integer step and nonnegative error step, and stores integer height. Valid triangle/polygon callers supply positive height. |
| XBB-402 | SAME | For positive valid heights, both compute floor division and a nonnegative remainder. Negative X delta divides the negated numerator, negates the quotient, decrements step for nonzero remainder and replaces remainder with height-remainder; positive delta uses quotient/remainder directly. |
| XBB-403 | SAME | The restored Edge::Advance rule is confirmed: after error+=errorStep, negative error uses the base X step; nonnegative error uses step+1 and subtracts height. A1's sign correction was wrong. Both emit six-word/0x18 scan records, advance all attributes, and clamp negative intensity to zero before selector calls. |
| XBB-404 | SAME | Selector 5 computes sourceOffset=(((V&maxV)<<widthShift)+(U&maxU))>>16 as one whole sum, reads the serialized texel, uses palette level 15 through (index<<6)|0x1e, writes only RGB565, and preserves depth with right-exclusive positive counts. |
| XBB-405 | SAME | Selectors 2 and 4 alias the same flat 50/50 RGB565 blend. No depth test/write occurs; packed high halfwords are preserved, and slot 4's detail state does not sample a detail texture. |
| XBB-406 | SAME | Selectors 27 and 29 alias depth-test-only flat blending. Both compare unsigned oldPixel<=reciprocalDepth<<8 without the generic packed-depth mask, blend only RGB on success, and preserve old depth. |
| XBB-407 | SAME | Selectors 52 and 54 alias write-only flat blending. They blend old RGB with flat color and write the full pixel as ((depth&0x00ffffff)>>8)<<16|blendedRGB, with no depth comparison. |
| XBB-408 | SAME | Selectors 77 and 79 alias generic test+write flat blending. Both use unsigned oldPixel<=maskedDepthWord; success blends RGB and writes the full depth/color word, failure leaves the entire old pixel unchanged. |
| XBB-409 | DELTA | Selector 80 retains whole-sum unlit texture copy and full depth/color writes, but depth-test signedness differs. ARM uses signed oldPixel<=maskedDepthWord; A320 uses unsigned sltu. The mask, palette level 15 and update arithmetic otherwise match. |
| XBB-410 | DELTA | Selector 85 retains lit whole-sum texture copy and full depth/color writes but has two A320 differences: unsigned rather than ARM signed masked-depth testing, and unconditional intensity>>8/OR rather than ARM's intensity>0 guard. For positive intensity both use (index<<5)|(intensity>>8), including shifted level zero. |
| XBB-411 | SAME | Selector 10 uses whole-sum addressing and arithmetic intensity>>8 directly in the lit palette lookup without a local sign guard, then writes only RGB. The ordinary emitter clamps negative scan intensity to zero before selector invocation; malformed direct-call negative addressing remains unverified. |
| XBB-412 | SAME | Selector 14 samples primary and detail bytes at the same whole-sum offset, performs the lit palette lookup first, then applies ScreenBlitter_BlendSecondaryAlpha to destination RGB. Detail alpha takes precedence over ordinary blending and high depth is preserved. |
| XBB-413 | SAME | The inlined palette helper computes ((index<<5)|intensity)*2 and reads a little-endian halfword from texture palette +0x54, without an intensity mask, clamp or allocation bounds check. |
| XBB-414 | SAME | The inlined secondary-alpha helper leaves destination unchanged for alpha<=1, copies source for alpha>=31, and otherwise computes oldColor*32+(newColor-oldColor)*alpha with packed RGB565 expansion and masks. It does not touch depth; outer write-enabled paths may update depth independently. |
| XBB-415 | SAME | Both compute 16.16 source/destination X/Y ratios, clip left/right/top/bottom in order, adjust source edges with fixed multiplication and arithmetic >>16, and form the four-byte target from pixels+(width*Y+X)*4. |
| XBB-416 | SAME | FillColor16 writes the supplied RGB565 low halfword at four-byte targets computed as (y*width+x)*4+pixelBase+2, preserving high/depth data with no clipping. Its do/while performs one store even at count zero. |
| XBB-417 | SAME | FillColor32 writes the complete packed 32-bit depth/color word at four-byte targets with no clipping. Its do/while performs one store even at count zero. |
| XBB-418 | SAME | Lensflare requires ProjectPoint success, integer screen coordinates inside the target and storedDepth<=projectedDepth+100, then draws up to five enabled elements toward the unadjusted integer screen center with additive blit mode 1 before restoring mode 0. |
| XBB-419 | SAME | The inlined Raster_GetDepth indexes current packed pixels at (y*width+x)*4 and returns the high 16-bit halfword at +2, without coordinate or allocation bounds checks. |
| XBB-420 | SAME | BillboardGroup accepts XZ facing dot>=0, copies the camera roll matrix and replaces translation with billboard position, emits (-w,-h),(-w,+h),(+w,-h),(+w,+h) as a two-triangle textured strip, then restores blend 0, cull 2 and lighting 1. |
| XBB-421 | SAME | FakeShadow multiplies primary/secondary matrices and draws a 12-vertex fan as ten unlit triangles with no texture, cull 0 and depth writes off. ARM passes fixed depth bias 0x12c0000 to the setter, which stores bias>>8=0x12c00; A320 directly stores the same precomputed 0x12c00. Cull 2, zero bias, depth writes and lighting are restored. |
| XBB-423 | SAME | Both Camera_SetViewport bodies store left/top/width/height in camera viewport-bound fields and call Viewport_SetBounds on the embedded viewport. Renderer application is separate wrapper behavior and is not part of either body. |

## Package verification

The audit checks ordered manifest IDs/addresses, exact ordered 15-field rows, owner/status/empty actions, all
evidence paths, class/confidence/direction/impact/document counts, 25 worksheets, 300 passing MIPS gates, zero
new decompile rounds, inline/raw comment-only identities, all 25 native-anchor checks, the Edge::Advance fixture,
selector masks/signs/intensity paths, and dual instruction evidence for XBB-400/409/410. All checks pass.

Outputs:

- `.agent_work/outbox/A3/B04_part2_verdicts.jsonl`
- `.agent_work/outbox/A3/B04_part2_doc_verdicts.jsonl`
- `.agent_work/outbox/A3/B04_part2_worksheets/` (25 JSON files)
- `.agent_work/outbox/A3/B04_part2_report.md`
