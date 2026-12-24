# B03 part 1 ARM/A320 geometry/math validation report (25 manifest rows)

## Scope and evidence

All 25 geometry/math correspondences in `B03_part1_manifest.jsonl` were checked against cached ARM and
MIPS instruction streams using the established semantic worksheet and all twelve MIPS gates. The scope
is XBB-285 through XBB-310 in manifest order; XBB-290 is outside this supplied manifest.

Existing A1/A2 evidence and the 25 A3 MIPS disassembly caches were reused. No new decompile round trips
were needed (zero per pair, limit three). Inline identities remain instruction sites inside their
containing bodies; A3 created no functions. Table hashes, call neighborhoods, and structural
fingerprints were used as correspondence anchors, with instruction-level semantic checks determining
the pair classes.

No Ghidra program, active documentation, portable source, or shared-ledger edits were made. Every ledger
row has `owner=A3` and `actions_applied=[]`.

## Counts

| Result | Count |
|---|---:|
| Manifest rows reviewed | 25 |
| Validated pair rows | 24 |
| `unresolved-with-next-step` | 1 |
| SAME | 21 |
| REWRITE | 1 (XBB-285) |
| DELTA | 2 (XBB-296, XBB-297) |
| ABI-COSMETIC / PLATFORM / RUNTIME | 0 |
| UNRESOLVED | 1 (XBB-295) |
| Correspondence CONFIRMED | 24 |
| Correspondence PROBABLE | 1 (XBB-295) |
| Direction `n/a` | 21 |
| Direction `unknown` | 4 |
| Portable impact `none` | 22 |
| Portable impact `version-delta` | 3 |
| ARM-document claims CONFIRMED | 24 |
| ARM-document claims NOT-OBSERVABLE | 1 (XBB-295 full quotient behavior) |
| ARM-document claims CONTRADICTED | 0 |

The four non-SAME dispositions account for four of the 25 rows, leaving 21 SAME rows. Every CONFIRMED
correspondence has at least two anchors plus a semantic check. XBB-285/296/297 additionally have a
pinpointed semantic change and cached dual-side instruction evidence. Their directions, and the
unresolved division direction, remain `unknown` because no chronology evidence was supplied.

SAME rows are XBB-286/287/288/289, XBB-291/292/293/294, XBB-298 through XBB-304, and
XBB-305/306/307/308/309/310.

## XBB-285 — FixedMultiply REWRITE

ARM directly extracts product bits 16..47:

```text
0x00011180  smull r6,r7,r2,r3
0x00011184  mov r6,r6,lsr #0x10
0x00011188  orr r6,r6,r7,lsl #0x10
```

The A320 Cross body instead forms absolute-value 16-bit limb products. Its first inline product starts
at `0x80a443c4` with `mult`/`madd`/`mflo`; after folding the limbs it executes:

```text
0x80a443f0  lui v1,0x7fff
0x80a443f4  ori v1,v1,0xffff
0x80a443f8  and a0,a0,v1
0x80a443fc  subu v1,zero,a0
0x80a44400  xor t2,t2,t3
0x80a44404  movn a0,v1,t2
```

The post-fold mask changes observable results; this is not an ABI-only rewrite. A decoded arithmetic
cross-check produced:

| Inputs | ARM result | A320 result |
|---|---:|---:|
| `INT32_MAX * INT32_MAX` | `0xffff0000` | `0x7fff0000` |
| `INT32_MIN * 0x10000` | `0x80000000` | `0x00000000` |

The initial `46341 * 46341 = 0x80001219` check confirms the raw product and mask arithmetic, but the
complete implementations both return `0x00008000` for that input because masking occurs after limb
folding. The two fixtures above exercise the actual post-fold difference. Classification is REWRITE,
`direction=unknown`, `portable_impact=version-delta`.

## XBB-296/297 — variable-shift DELTA rows

- **XBB-296 FixedShiftLeft:** ARM `0x000e7ab0 mov r3,r2,lsl r3` uses the low eight count bits. Counts
  32..255 return zero and count 256 wraps to zero count. MIPS `0x80a43d18 sllv v0,v0,s0` uses the
  hardware five-bit register-count mask. Counts 0..31 and 256 agree; counts 32..255 differ (for example,
  32 returns the unshifted value on MIPS).
- **XBB-297 FixedShiftRight:** ARM `0x00011258 mov r3,r2,asr r3` uses the low eight count bits and
  sign-fills for 32..255. MIPS `0x80a43c0c srav a0,a0,s0`, repeated for Y/Z at `0x80a43c60` and
  `0x80a43cb4`, masks the count to five bits. Counts 0..31 and 256 agree; counts 32..255 differ.

Both are DELTA with `direction=unknown` and `portable_impact=version-delta`. Exact dual-side excerpts
and the count-boundary reasoning are recorded in their worksheets.

## XBB-295 — FixedDivide remains unresolved

The containing reciprocal-`w` sequence is anchored. ARM calls `Fixed64_SetInt32` at `0x0001dedc` and
`0x0001df04`, `Fixed64_ShiftLeft` at `0x0001def0`, and `Fixed64_DivideSignedWithRemainder` at
`0x0001df18`. MIPS has the corresponding conversion/division/conversion helper sequence at
`0x80a43634`, `0x80a43644`, `0x80a43650`, `0x80a43660`, `0x80a4366c`, `0x80a4367c`, and
`0x80a43684`, targeting `0x80adbdc0`, `0x80adb9d0`, `0x80adbbc0`, and `0x80adbe80`.

That call-chain evidence does not establish full quotient folding or denominator-zero behavior. The row
therefore remains UNRESOLVED with correspondence PROBABLE, `direction=unknown`, and
`portable_impact=none`. The P04-S02 nonzero quotient-fold claim is NOT-OBSERVABLE from the reviewed
call-site evidence; no external zero-divisor or nonterminating-loop outcome is claimed.

Next step: disassemble and compare the four MIPS helpers with ARM `0x0009c608` and divider
`0x0009b908`, tracing equal-highest-set-bit handling, `index & 31` quotient-bit folding, sign wrapping,
and denominator zero before assigning a pair class.

## SAME behavior highlights

- XBB-286/287/288/289 preserve wrapped add/subtract/negate and sign-mask absolute value, including
  `INT32_MIN` behavior.
- XBB-291/292/293/294 preserve signed comparisons and the exact `0x28f` thresholds. MIPS `slti 0x290`
  is normalized to integer `<= 0x28f`.
- XBB-298 preserves sixteen trial stages, final root/remainder rounding, and left shift by eight.
  XBB-299 preserves the signed threshold/shift networks; strict `0x4001` tests encode integer
  `trial <= 0x4000`. Zero/negative inverse-root inputs return `0x1fffc`, and one returns `0x10000`.
- XBB-300/301/302 preserve signed-short sine/cosine wrappers and `(angle+0x800)&0x1fff` cosine lookup.
- XBB-303 preserves quarter-wave sine mirror/negate behavior and 2,049-entry indexing. The sine SHA-256
  is `0baa3c2552e8890f9bb369790d13b06b070da5e50e035dbe31b37413e05dc14a`.
- XBB-304 preserves tangent mirror/negate behavior. Angle `0x800` selects entry 2048 (`0x7fffffff`) and
  negates it to `0x80000001`. The tangent SHA-256 is
  `57b70bc252ea593be08d5538a7d3314c53bd2e723bded9cc127b41cf2f00d3c3`.
- XBB-305 preserves the duplicate wrapper's direct FixedTan call at `0x80a38bd8` after half-angle setup.
- XBB-306/307 preserve ordinary power-of-two, next-power, zero, and non-power behavior. Above
  `0x80000000`, the decoded probes wrap to zero; actual extreme-loop nontermination remains UNVERIFIED
  and is not promoted to a pair delta.
- XBB-308 stores the seed directly at object offset zero; its MIPS store is in the return delay slot.
  XBB-309 preserves `state = state*0x343fd + 0x269ec3 (mod 2^32)` and result
  `(state>>16)&0x7fff`.
- XBB-310 preserves `(red&0xf8)<<8 | (green&0xfc)<<3 | (blue&0xff)>>3`, with R/G/B in bits
  11..15/5..10/0..4 and little-endian output.

## Documentation and portable impact

The 24 scoped ARM-document claims other than full FixedDivide quotient behavior are CONFIRMED. The
XBB-295 NOT-OBSERVABLE verdict records the limits of the current call-site evidence; it is not a
contradiction of the ARM helper documentation.

No portable change is proposed for SAME behavior. XBB-285/296/297 are recorded as A320 version deltas;
instruction differences alone do not establish which implementation is newer. FixedDivide receives no
portable impact while unresolved.

## Package verification

The final audit checked ordered manifest IDs and addresses, exact 15-field ledger rows, class,
confidence, direction, impact, status, and document-verdict counts, owner and empty actions, all
referenced evidence paths, and each MIPS cache's coverage of its assigned address. It also checked 25
worksheet JSON files, twelve passing gates with evidence notes per pair (300 gates total), zero new
decompile rounds, dual-side DELTA/REWRITE evidence, the FixedDivide helper-comparison next step, and
absence of placeholder markers. The decoded multiply boundary assertions passed. All checks passed.

Outputs:

- `.agent_work/outbox/A3/B03_part1_verdicts.jsonl`
- `.agent_work/outbox/A3/B03_part1_doc_verdicts.jsonl`
- `.agent_work/outbox/A3/B03_part1_worksheets/` (25 JSON files)
- `.agent_work/outbox/A3/B03_part1_report.md`
