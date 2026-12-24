# B03 part 2 ARM/A320 geometry/math validation report (25 manifest rows)

## Scope and evidence

All 25 pairs in `B03_part2_manifest.jsonl` were checked against cached ARM and MIPS instructions using
the established semantic worksheet and all twelve MIPS gates. The manifest order is XBB-311,
XBB-363..367, and XBB-315..333. A3 added disassembly for every target and for the five reciprocal ARM
bodies plus the imported ARM division thunk. No new decompile round trips were required (zero per pair,
limit three). Inline and raw identities remain comment-only; no functions were created. The complete
212-byte Transpose3x3 raw body was read with `disassemble_bytes dry_run=true`.

No Ghidra program, active documentation, portable source, or shared-ledger edits were made. Every
verdict has `owner=A3` and `actions_applied=[]`.

**Manifest scope note:** the supplied part 2 file ends at XBB-333. Inverse, factories, LookAt,
TransformVec4, and TransformInverse are listed in `B03_part3_manifest.jsonl`, not in this 25-row file.
They were not included in this package.

## Counts

| Result | Count |
|---|---:|
| Manifest rows reviewed | 25 |
| Validated pair rows | 24 |
| `unresolved-with-next-step` | 1 (XBB-363) |
| SAME | 21 |
| REWRITE | 3 (XBB-320/326/327) |
| DELTA / ABI-COSMETIC / PLATFORM / RUNTIME | 0 |
| UNRESOLVED | 1 (XBB-363) |
| Correspondence CONFIRMED | 25 |
| Correspondence PROBABLE / SPECULATIVE | 0 |
| Direction `n/a` | 21 |
| Direction `unknown` | 4 |
| Portable impact `none` | 22 |
| Portable impact `version-delta` | 3 |
| ARM-document claims CONFIRMED | 25 |
| ARM-document claims CONTRADICTED / NOT-OBSERVABLE | 0 |

Every correspondence has at least two anchors and a semantic check. Each REWRITE has CONFIRMED
correspondence, a pinpointed truncation/order change, and cached dual-side instruction evidence.
Directions remain `unknown` for the three rewrites and ReciprocalQuarter because no chronology was
supplied.

## True accumulation/truncation rewrites

### XBB-320 — DotVec3

ARM performs one signed 64-bit accumulation and extracts once:

```text
0x00127ea4  smull r8,r9,r2,r5
0x00127ea8  smlal r8,r9,r3,r6
0x00127eac  smlal r8,r9,r4,r7
0x00127eb0  mov r8,r8,lsr #16
0x00127eb4  orr r0,r8,r9,lsl #16
```

A320 completes each limb product independently, applies the established `0x7fffffff` mask/sign
restoration, and only then adds the three results. The first mask is at `0x80a44268..0x80a44270`, the
second at `0x80a442e8`, and the third at `0x80a44368`; additions occur at `0x80a442fc` and
`0x80a4437c`.

A discriminating fixture uses all three products `0x94 * 0x94 = 0x5590`:

- ARM: `3 * 0x5590 = 0x100b0`; one extraction returns **1**.
- A320: each product extracts to zero, so the three results sum to **0**.

This is a true truncation/order REWRITE with `direction=unknown` and
`portable_impact=version-delta`.

### XBB-326 — affine TransformVec3

ARM uses SMULL plus two SMLAL operations and one extraction for X at
`0x00128998..0x001289a8`, repeats that form for Y/Z, and adds translation after each row. A320 instead
finishes and masks each of nine products before row addition. For the first row, product formation
starts at `0x80a45d24/28/2c`, masks at `0x80a45d50..0x80a45d58`, adds the second product at
`0x80a45ddc`, the third at `0x80a45e60`, and translation at `0x80a45e64`.

The native row indices `(0,4,8)+12`, `(1,5,9)+13`, and `(2,6,10)+14` are preserved. The three-product
fixture above demonstrates the changed intermediate truncation. Classification is REWRITE with
`direction=unknown` and `portable_impact=version-delta`.

### XBB-327 — Matrix4 Multiply

ARM output zero starts with SMULL at `0x0011ad48`, three SMLAL operations at
`0x0011ad4c/58/5c`, and one extraction at `0x0011ad64..0x0011ad68`. The same four-product/one-extraction
pattern repeats for all 16 outputs.

A320 has 64 independent `mult` sites, completes and masks each product, and forms the 16 four-term
sums afterward. Its first product begins at `0x80a273a8/ac`, reads LO at `0x80a273b0`, and masks at
`0x80a273dc`; additions combine later truncated products. The final 16-scalar store helper is called at
`0x80a292fc`, corresponding to ARM Matrix4_SetValues.

The output/left/right signature and final store order match, but per-output rounding differs.
Classification is REWRITE with `direction=unknown` and `portable_impact=version-delta`.

## SAME behavior confirmed

### Reciprocal helpers

- XBB-364 has the complete seven-range unsigned16 ladder, index shifts 0/2/4/6/8/10/12, result shifts
  +2/0/-2/-4/-6/-8/-10, and zero result `0xfffffffc`.
- XBB-366 has the complete five-range unsigned17 ladder, index shifts 1/3/5/7/9, result shifts
  +1/-1/-3/-5/-7, and zero result `0xfffffffe`. The extra-range sibling `0x80ae2d94` is separate.
- XBB-365/367 preserve positive/nonpositive branches, wrapped input/result negation, and zero results
  4 and 2 respectively. Input negation in the relevant jal delay slots is included.
- The reciprocal table hash is supporting identity evidence only; threshold branches and result shifts
  establish the semantics.

### Vec2 and Vec3 operations

- XBB-315/316 preserve separate X/Y products and wrapped sum before inverse root, then X-then-Y
  scaling/stores.
- XBB-317 preserves affine rows `(0,4)+12` and `(1,5)+13`; XBB-319 omits translation and uses rows
  `(0,4)` and `(1,5)`.
- XBB-318/324 preserve W-first perspective order and X/Y(/Z) scaling by reciprocal W. Their scoped
  operation sequence is SAME. Full FixedDivide quotient and zero-W behavior remains the separate
  XBB-295 unresolved dependency, so these rows do not make an independent quotient claim.
- XBB-321 preserves all six cross products and wrapped minor subtractions. XBB-322 preserves the
  `0xb50000` range loop, variable shifts, separate square/add, FixedSqrt, and final scaling. XBB-323
  preserves the `0x4000` small-norm branch and both inverse-root/input scaling paths. Threshold
  wraparound termination for Length/Normalize remains UNVERIFIED and is not promoted to a delta.
- XBB-325 preserves all three direction rows without translation.

### Matrix, determinant, and transpose operations

- XBB-328 writes all 16 identity entries with `0x10000` at 0/5/10/15.
- XBB-329 preserves the two separate 2x2 products and wrapped subtraction. XBB-330 preserves the
  three minors and native coefficient operation order. XBB-331 preserves all four cofactor expansions,
  signs, separate fixed arithmetic, and final wrapped sum. These rows use separate products on both
  sides and do not introduce a 64-bit accumulator.
- XBB-332 covers all 16 transpose outputs and six in-place swaps. XBB-333 preserves only the upper-left
  nine entries in separate-output mode and performs `(1,4),(2,8),(6,9)` plus the intentional `(7,13)`
  swap in place. Its complete 53-instruction raw body was reviewed without creating a function.
- XBB-311 preserves the two RGB565 output stores at the inline site. The ARM standalone void-return
  contract is not moved into a new containing-function return.

## XBB-363 — ReciprocalQuarter unresolved only at zero

The nonzero arithmetic is CONFIRMED: ARM computes `0x40000000/(value>>2)` with signed truncation, and
A320 performs the same signed division at `0x80a21d48` followed by `mflo` at `0x80a21d4c`.

ARM calls imported `__aeabi_idivmod` at `0x000afd10`. The helper at `0x00139ffc` is only
`ldr pc,[0x13a000]`, so its zero-divisor outcome is external. A320 explicitly reaches `break 0x7` at
`0x80a21d58` when the denominator is zero.

The row therefore remains **UNRESOLVED**, with correspondence CONFIRMED, `direction=unknown`, and
`portable_impact=none`. A2's proposed REWRITE is not established by the instructions. The next step is
to characterize `__aeabi_idivmod(0x40000000,0)` in the ARM runtime and compare its observable behavior
with the MIPS break path before assigning a full-domain class.

## Documentation and portable impact

All 25 scoped ARM-document claims are **CONFIRMED**. XBB-363's document verdict is limited to the
confirmed nonzero division contract; its zero-divisor behavior remains explicitly unverified.

The three accumulation rewrites have `portable_impact=version-delta`. All other rows, including the
unresolved ReciprocalQuarter, have `none`. No newer-side or bugfix direction is inferred without
chronology.

## Package verification

The final audit checked ordered manifest IDs and addresses, exact 15-field ledger rows, owner/status,
empty actions, class/confidence/direction/impact/document counts, all evidence paths, 25 worksheets,
300 passing MIPS gates, dual-side REWRITE evidence, inline/raw target coverage, the unresolved next
step, and placeholder markers. It also confirmed `mult` counts of 3 for XBB-320, 9 for XBB-326, and 64
for XBB-327, plus the arithmetic fixture ARM=1 versus A320=0. All checks passed.

Outputs:

- `.agent_work/outbox/A3/B03_part2_verdicts.jsonl`
- `.agent_work/outbox/A3/B03_part2_doc_verdicts.jsonl`
- `.agent_work/outbox/A3/B03_part2_worksheets/` (25 JSON files)
- `.agent_work/outbox/A3/B03_part2_report.md`
