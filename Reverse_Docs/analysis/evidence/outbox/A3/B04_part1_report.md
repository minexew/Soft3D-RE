# B04 part 1 ARM/A320 raster/renderer validation report (25 rows)

## Scope and evidence

All 25 pairs were checked against cached ARM and A320 instructions, A1/A2 native evidence, and the
established worksheet with all twelve MIPS gates. Portable output was not used as native proof and no
A320 delta was adopted into the ARM baseline. No new decompile round trips were required (zero per
pair, limit three). The four inline identities remain comment-only; A3 created no functions.

No Ghidra program, active documentation, portable source, or shared-ledger edits were made. Every
verdict has `owner=A3`, `status=validated`, and `actions_applied=[]`.

## Counts

| Result | Count |
|---|---:|
| Validated rows | 25 |
| SAME | 20 |
| DELTA | 3 |
| REWRITE | 2 |
| UNRESOLVED | 0 |
| Correspondence CONFIRMED | 25 |
| Direction `n/a` / `unknown` | 20 / 5 |
| Portable impact `none` / `version-delta` | 20 / 5 |
| ARM-document claims CONFIRMED | 25 |

## Row verdicts

| ID | Class | Finding |
|---|---|---|
| XBB-373 | DELTA | The constructors install the renderer vtable and initialize identity matrices, perspective 0x400/0x10000/0x8c0000, cull mode 2, lighting/material defaults, viewport, Raster, frame texture and queue. ARM starts at 0x7f0, adds 0x0f, and terminates at -1: 2048 0x34-byte clip records. A320 uses countdown 0x1fff: 8192 records. |
| XBB-374 | SAME | Primitive types 4/5/6 select list/strip/fan. A320 PrepareDrawState runs before transformation; 3N list or N+2 strip/fan vertices become 0x34-byte records, ClipAndRasterizeTriangle follows each triangle setup, odd strips exchange second/third pointers, and fans retain the first vertex. |
| XBB-375 | SAME | Both transform the full vertex count from firstVertex, load unsigned 16-bit indices, use each index directly as a 0x34-record index without a range guard, and share list/strip/fan traversal and odd-strip swapping. |
| XBB-376 | SAME | Primary and optional secondary format words are ORed; color bit 0x08 clears normal bit 0x02 with 0xfffffffd. Independent stream reads feed TransformVertexStreams and the same direct 16-bit-index, 0x34-record triangle path. |
| XBB-377 | SAME | Texture enable requires UV bit 0x04 and nonnull texture. Lighting requires normal bit 0x02, no color bit 0x08 and the lighting flag; color also enables shading. Non-palette state composes model*viewProjection at +0x154. Ambient-only skips inverse-model work; otherwise direction is inverse-3x3 transformed, negated, normalized and scaled. Base intensity is object+animated+ambient. |
| XBB-378 | SAME | The A320 camera update copies the camera view to renderer +0x94, multiplies it with projection +0xd4 in native operand order, stores viewProjection +0x114, and calls BuildClipPlanes before later angle-update work. |
| XBB-379 | SAME | ProjectPoint uses viewProjection only: row-3 W at +0x120/+0x130/+0x140/+0x150, separate fixed products/adds for rows 0/1 and W, rejection only for W<0x10000, 0x1000000/W, adjusted viewport centers, and output depth reciprocal>>8. No model multiply or far rejection occurs. |
| XBB-380 | SAME | The inline projection cache tests bit 0 at record +0x00, sets it, and calls Viewport_ProjectVertex only if it was clear; already projected records are unchanged. The same pattern repeats for all three direct-path vertices. |
| XBB-381 | DELTA | ARM normalizes signed camera Z through the reciprocal table and sign restoration, stores reciprocal depth separately, computes integerHalf*(reciprocal>>8) followed by one SMULL with X/Y, adds unadjusted fixed halves and rounds +0xffff. A320 divides 0x40000000 by signed Z>>2 then shifts left 8, uses two fixed-product stages with fixed halves, adds adjusted centers +0x20/+0x24, and rounds +0xffff. |
| XBB-382 | SAME | The winding body rejects coincident first/second or first/third vertices and zero area, computes wrapped (x0-x2)*(y0-y1)-(x0-x1)*(y0-y2) from screen +0x14/+0x18, stores nonzero area at Raster +0x1f4, and returns rejection for mode 1 negative or mode 2 positive; mode 0 accepts both. |
| XBB-383 | REWRITE | Both cache lighting with bit 0x02, add only positive directional contribution, clamp the base to the minimum, and produce (0x10000-base)*0x1f00 below 1.0 or zero otherwise. ARM computes the normal dot in one SMULL/SMLAL chain and extracts once; A320 calls DotVec3 0x80a44204, which truncates each product before addition. |
| XBB-384 | SAME | The inlined non-ambient-only path transforms light direction through the inverse matrix, negates and normalizes it, then multiplies global scale by material scale and stores the effective directional multiplier. Ambient-only uses direct negation and the same scale path without inverse transformation. |
| XBB-385 | SAME | Sprite submission uses viewProjection without model state, rejects W<=0x10000 and W>=0x8c0000, computes 0x1000000/W and adjusted-center projection, uses full texture bounds for null sourceRect, forms integer destination edges without rounding, stores (reciprocal>>8)<<16 and color>>8, then calls Texture_PrepareScaledDraw. |
| XBB-386 | SAME | The triangle path rejects any 0x40 invalid palette, shared clip flags, or any far 0x20 before projection. Without near flags it projects/culls/lights the original triangle, applies texture/shading state, converts intensity and calls PrepareTriangle. Near clipping projects and recomputes screen flags, defers winding to the first three output vertices, then enters ClipPolygonAndRasterize; later fan triangles are not independently culled. |
| XBB-387 | DELTA | ARM ordinary transform uses raw palette indices without a count guard, signed 64-bit dot accumulation, and far flag only for Z>0xa00000. A320 rejects signed index>=paletteCount with cache=0/clip=0x40, truncates each fixed product before addition, and sets far for Z>0x8c0000. Side bits 1/2/8/4, near 0x10, row-3 palette/row-2 non-palette depth and mode-3 normal-half UV generation retain their respective forms. |
| XBB-388 | SAME | Two-stream transform uses separate fixed products/adds and far threshold 0x8c0000. A nonnull palette with unsigned index>=count sets cache=0/clip=0x40 and returns; valid palette depth uses full row 3. Position/normal/UV/color merging and mode-3 normal-half plus 0x8000 texture-dimension UV generation match. |
| XBB-389 | REWRITE | Both compute factor=(0x10000-previousZ)/(nextZ-previousZ), interpolate camera X/Y, U/V and intensity, force Z=0x10000, store inverse depth 0x1000000, and project with clipper scales +0x20/+0x24 and adjusted centers +0x28/+0x2c using +0xffff before arithmetic >>16. ARM calls its restoring FixedDivide; A320 uses the confirmed soft-float divide sequence. |
| XBB-390 | SAME | Seven arguments select plane mask, count, callback and descriptor flags. The loop traverses previous/current 0x34 records, emits crossings through direct/table callback selection, copies inside records, clears/recomputes screen bits 1/2/4/8 and returns the output count. Its support caller executes near,left,right,bottom,top (0x10,1,2,8,4). |
| XBB-391 | SAME | SetBounds stores left/top and right=left+width/bottom=top+height, unsigned integer halves at +0x10/+0x14, fixed halves at +0x18/+0x1c, and adjusted centers origin+half-0x8000 at +0x20/+0x24. |
| XBB-392 | SAME | Raster construction installs the vtable, initializes exactly eight 0x34-byte clip records, clears texture/detail/state fields, sets depth test/write bytes, explicitly clears independent texture-enable +0x364d, initializes edge functions, allocates BasicShader 0x14/FogShader 0x38, selects the initial shader and copies frame dimensions. |
| XBB-393 | SAME | SetTexture always stores the texture pointer and only for nonnull textures caches (width-1)<<16, (height-1)<<16 and widthShift. Null leaves all three cached fields untouched. Neither path writes the independent texture-enable byte. |
| XBB-394 | SAME | The inlined setter's sole semantic action is copying the renderer texture-enable byte to the Raster independent texture-enable byte, with no texture-pointer or UV checks. Both direct and near-preparation sites repeat the store. |
| XBB-395 | SAME | PrepareTriangle adds depth bias to reciprocal-depth +0x10/+0x28/+0x40, separately clamps integer palette intensity +0x1c/+0x34/+0x4c to at least 0x200, computes selector=50*depthWrite+25*depthTest plus texture/key/shading and detail/blend groups, loads the two-word descriptor, optionally recomputes original area, then calls SelectEdgeOrder and RasterizeTriangle. |
| XBB-396 | SAME | SelectEdgeOrder uses original signed area +0x1f4 to choose negative/positive edge-table bases, then Y ordering/equality and flat-top/flat-bottom cases select 0x20-stride entries, including special offsets 0x40/0xa0/0x100/0x120/0x140/0x160. |
| XBB-397 | SAME | PrepareClippedPolygon iterates 0x34 records, adding depth bias to record reciprocal-depth and enforcing fixed intensity floor 0x200 before conversion. It repeats PrepareTriangle's selector/detail-precedence/descriptor formula, then calls SelectPolygonExtrema and RasterizePolygon in that order. |

## Independent corrections and version-affected rows

XBB-373 is DELTA rather than A2's SAME proposal. ARM `0x000b0578..0x000b0584` derives countdown
`0x7ff` and initializes 2048 records; A320 `0x80a1b16c` starts `0x1fff` and initializes 8192.
The shared 0x34-byte layout and renderer defaults do not erase that capacity difference.

XBB-381 is DELTA. ARM uses reciprocal-table normalization, integer-half multiplication followed by
SMULL, and unadjusted fixed halves. A320 divides by `Z>>2`, performs two fixed-product stages, and
uses adjusted centers. A zero-coordinate/100-pixel viewport example distinguishes ARM screen 50 from
A320 screen 49. Both use `+0xffff` before arithmetic `>>16`.

XBB-383 is REWRITE. ARM's one SMULL/SMLAL normal-dot accumulation becomes A320 DotVec3 with
per-product truncation. The three-`0x94*0x94` fixture produces dot 1 on ARM and 0 on A320. Cache bit
0x02, positive-only addition, minimum clamp, and the `(1-base)*0x1f00`/zero paths match.

XBB-387 is DELTA with two findings beyond A2's far-threshold proposal: A320 also rejects signed
palette index>=count with clip 0x40 and truncates each product before addition. ARM has no palette
count guard and extracts once from its 64-bit sum. Far Z=0x900000 is flagged on A320 (0x8c0000)
but not ARM (0xa00000). The stream body XBB-388 independently remains SAME at 0x8c0000.

XBB-389 is REWRITE through the near-factor FixedDivide implementation. ARM uses its restoring
divider; A320 uses the validated soft-float helper chain. Both clippers retain the same interpolation
fields, constant inverse depth 0x1000000, adjusted centers and `+0xffff` conversion.

## SAME-path spot checks

The draw paths preserve 0x34-record indexing and odd-strip order. Winding uses the corrected wrapped
area formula and mode signs. ClipPolygonEdge's support caller executes near,left,right,bottom,top
(`0x10,1,2,8,4`) at `0x80a0c088/0x80a0c384/0x80a0c41c/0x80a0c4b4/0x80a0c548`. ProjectPoint and
RenderSprite use adjusted centers, while ARM Viewport_ProjectVertex's unadjusted behavior is kept
distinct in XBB-381. Sprite bounds are strictly W>0x10000 and W<0x8c0000.

PrepareTriangle clamps integer intensity +0x1c/+0x34/+0x4c to 0x200 after depth biasing; the clipped
polygon path clamps fixed intensity at record +0x30 (base+0x84 in the loop). Both use the same
100-two-word descriptor shape and detail-precedence formula. SelectEdgeOrder retains original-area
sign, Y-order swaps and specialized flat-edge entries.

All 25 scoped ARM-document claims are CONFIRMED against native instructions. Unverified boundaries
remain separate: malformed indices/null dereferences, allocation failures, zero divisor and extreme
reciprocal inputs, invalid rectangles/counts, and individual selector bodies outside this package.

## Package verification

The audit checks ordered manifest IDs and addresses, exact ordered 15-field rows, owner/status/empty
actions, all evidence paths, class/confidence/direction/impact/document counts, 25 worksheets, 300
passing MIPS gates, zero new decompile rounds, inline comment-only identities, corrected clip order,
and dual ARM/MIPS instruction evidence for all five DELTA/REWRITE rows. All checks pass.

Outputs:

- `.agent_work/outbox/A3/B04_part1_verdicts.jsonl`
- `.agent_work/outbox/A3/B04_part1_doc_verdicts.jsonl`
- `.agent_work/outbox/A3/B04_part1_worksheets/` (25 JSON files)
- `.agent_work/outbox/A3/B04_part1_report.md`
