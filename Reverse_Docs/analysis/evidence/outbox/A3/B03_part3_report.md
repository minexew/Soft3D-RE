# B03 part 3 ARM/A320 geometry validation report (20 manifest rows)

## Scope and evidence

All 20 pairs in `B03_part3_manifest.jsonl` were checked against cached ARM and MIPS instructions using
the established semantic worksheet and all twelve MIPS gates. A3 added disassembly for every target and
for the Matrix4_SetValues, QuaternionToMatrix, Project, and Unproject ARM bodies. No new decompile
round trips were required (zero per pair, limit three). Raw TranslationMatrix and ScaleMatrix bodies
were each read for all 76 bytes with `disassemble_bytes dry_run=true`; no functions were created.

No Ghidra program, active documentation, portable source, or shared-ledger edits were made. Every
verdict has `owner=A3` and `actions_applied=[]`.

## Counts

| Result | Count |
|---|---:|
| Validated rows | 20 |
| SAME | 13 |
| REWRITE | 7 (XBB-339/340/348/349/350/371/372) |
| DELTA / ABI-COSMETIC / RUNTIME / UNRESOLVED | 0 |
| Correspondence CONFIRMED | 20 |
| Direction `n/a` | 13 |
| Direction `unknown` | 7 |
| Portable impact `none` | 13 |
| Portable impact `version-delta` | 7 |
| ARM-document claims CONFIRMED | 20 |
| ARM-document claims CONTRADICTED / NOT-OBSERVABLE | 0 |

Each REWRITE has two or more correspondence anchors, a semantic check, and cached dual-side
instruction evidence. The actual change is per-product truncation before addition instead of one
64-bit extraction, not an ABI accumulator idiom. Directions remain `unknown` without chronology.

## REWRITE rows

### XBB-339/340 — LookAt and LookAtNegativeZ

Forward construction and cross/normalize order match. Positive LookAt uses target-position and the raw
signed `<=0x4000` fallback with three left-by-eight updates; negative LookAt uses position-target and
has no fallback.

Their three translation dot products differ. ARM calls one-64-bit DotVec3 at
`0x001213fc/0x0012142c/0x0012145c` for LookAt and `0x0012167c/0x001216ac/0x001216dc` for
LookAtNegativeZ. A320 calls the per-product DotVec3 at `0x80a37d74/0x80a37d90/0x80a37dac` and
`0x80a37f04/0x80a37f20/0x80a37f3c`. The resulting translation truncates each product before addition
instead of extracting once from a 64-bit sum. Both are REWRITE with `portable_impact=version-delta`.

### XBB-348/349 — Plane construction and distance

PlaneFromPointNormal copies the normal and negates the distance result in matching order. ARM calls
one-64-bit DotVec3 at `0x0012ac7c`; A320 calls per-product DotVec3 at `0x80a421b8`, then negates and
stores at `0x80a421c4`.

PlaneDistanceToPoint adds the plane offset with wrapping on both sides. ARM uses the one-64-bit dot at
`0x000812b8`; A320 uses per-product DotVec3 at `0x80a41ef4`, followed by the offset addition at
`0x80a41f04`. Both distance calculations therefore change rounding/overflow behavior and are REWRITE.

### XBB-350 — Slide

The exact `0x1028f` factor and three component multiply/subtract stores match. ARM obtains the
projection dot through one-64-bit DotVec3 at `0x0012ab38`; A320 calls per-product DotVec3 at
`0x80a42f4c`. The changed dot truncation makes Slide a REWRITE despite preserving the literal factor
and component order.

### XBB-371/372 — Project and Unproject

Project's local `(x,y,z,0)` initialization and all three TransformVec4 stages match, as do its
reciprocal-w helper order and final affine viewport call. The final viewport differs: ARM uses
FixedVec3_TransformMatrix with one-64-bit row sums, while A320 calls per-product TransformVec3 at
`0x80a46fc4`. This is a final-output arithmetic REWRITE.

Unproject preserves all four inverse viewport/projection/view/world stages and has no final homogeneous
divide. Every stage repeats zero+full-inverse+affine-transform in matching order. Each TransformVec3
call at `0x80a4702c/50/74/98` uses per-product truncation rather than ARM's one-64-bit affine row sums.
All four stages therefore share the same REWRITE mechanism.

## SAME rows

- **XBB-334:** full determinant followed by all 16 cofactor/inverse-determinant products in native
  order.
- **XBB-335:** inline Matrix4_Zero followed by full Inverse at every Unproject stage. The scoped
  wrapper is SAME; the containing Unproject is separately REWRITE for its affine arithmetic.
- **XBB-336:** `abs(det)<0x28f` copies all 16 entries; the other path writes only upper-left nine.
- **XBB-337/338:** complete translation and scale factories with identity/scale diagonal and
  `0x10000` at entry 15 in the return delay slot.
- **XBB-341:** all 16 separate products for four strided homogeneous rows. **XBB-342:** full inverse
  first, then contiguous inverse entries 0..3/4..7/8..11/12..15 with separate products.
- **XBB-369:** all 16 scalar stores at offsets `0..0x3c`. O32 stack arguments at `16(sp)` and above
  map to the same positions as ARM's stack loads.
- **XBB-370:** unit-oriented doubled quaternion products, opposite skew signs, zero homogeneous
  row/column, and `m15=0x10000`, distinct from the general squared-norm factory.
- **XBB-343:** orthographic `2/width`, `2/height`, `1/(far-near)`, `-near*depth`, and `m15=1`.
- **XBB-345:** reciprocal tangent half-angle, aspect division, `far/(far-near)`, `m11=+1`, and
  `-near*depth`.
- **XBB-347:** integer half-width/height before fixed conversion, raw `far-near` at m10, negated Y
  scale, and truncated-origin addition.
- **XBB-351:** six direct stores with minima `+0x270f0000` and maxima `-0x270f0000` without sorting.

Full FixedDivide quotient and denominator-zero behavior remains a separate XBB-295 dependency for
inverse/projection rows and Project/Unproject. Those SAME classifications cover the containing matrix
operation and call order and do not independently promote a quotient result.

## Documentation and portable impact

All 20 scoped ARM-document claims are **CONFIRMED**. The seven REWRITE rows have
`portable_impact=version-delta`; the other 13 have `none`. No newer-side or bugfix direction is
assigned without chronology.

## Package verification

The final audit checked ordered manifest IDs and addresses, exact 15-field rows, owner/status, empty
actions, all evidence paths, class/confidence/direction/impact/document counts, 20 worksheets, 240
passing MIPS gates, dual-side REWRITE evidence, raw-body byte counts, inline/raw target coverage, and
placeholder markers. All checks passed.

Outputs:

- `.agent_work/outbox/A3/B03_part3_verdicts.jsonl`
- `.agent_work/outbox/A3/B03_part3_doc_verdicts.jsonl`
- `.agent_work/outbox/A3/B03_part3_worksheets/` (20 JSON files)
- `.agent_work/outbox/A3/B03_part3_report.md`
