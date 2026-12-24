# B03 part 4 ARM/A320 gap validation report (3 manifest rows)

## Scope and evidence

All three newly mapped gap pairs were checked against cached ARM and MIPS instructions using the
established semantic worksheet and all twelve MIPS gates. A3 added disassembly for AxesMatrix and both
build-and-transpose callers, plus both negative-depth factories. No new decompile round trips were
required (zero per pair, limit three). Inline identities remain comment-only; no functions were created.

No Ghidra program, active documentation, portable source, or shared-ledger edits were made. Every
verdict has `owner=A3` and `actions_applied=[]`.

## Counts

| Result | Count |
|---|---:|
| Validated rows | 3 |
| SAME | 3 |
| REWRITE / DELTA / UNRESOLVED | 0 |
| Correspondence CONFIRMED | 3 |
| Direction `n/a` | 3 |
| Portable impact `none` | 3 |
| ARM-document claims CONFIRMED | 3 |
| ARM-document claims CONTRADICTED / NOT-OBSERVABLE | 0 |

## XBB-368 — AxesMatrix with mandatory single transpose

ARM Matrix4_BuildFromAxes interleaves three axis vectors without normalization: X maps to m0/m4/m8,
Y to m1/m5/m9, and Z to m2/m6/m10. Six other entries are zero and m15 is `0x10000`.

Both A320 build-and-transpose callers preserve that exact construction:

- `Object_UpdateTransform` stores axis X `+0x30/+0x34/+0x38`, axis Y `+0x3c/+0x40/+0x44`, and axis Z
  `+0x24/+0x28/+0x2c` at `0x80a6c9b0..0x80a6c9f4`. Six zero stores follow, then m15 at
  `0x80a6ca10..0x80a6ca14`. Exactly one full transpose call occurs at `0x80a6ca18`.
- `ObjectGroup_UpdateTransforms` repeats the same interleaved stack stores at
  `0x80a687d4..0x80a68838` and calls full transpose exactly once at `0x80a68840`.

The inline AxesMatrix identity remains comment-only. There is no normalization and no second transpose.
Classification is SAME, correspondence CONFIRMED, `direction=n/a`, `portable_impact=none`.

## XBB-344 — negative-depth orthographic

`0x80a381e4 subu s0,a3,s0` computes near-far, with its reciprocal stored at m10 by `0x80a38320`.
`0x80a38330..0x80a3839c` computes positive near*depth at m14, and `0x80a383a0..0x80a383a4` stores
`0x10000` at m15. XY matches the positive orthographic body.

The adjacent positive body at `0x80a37f80` instead computes far-near and -near*depth, confirming the
exact sign distinction. ARM `0x00121a08` has the same negative-depth form. Classification is SAME,
correspondence CONFIRMED, `direction=n/a`, `portable_impact=none`.

## XBB-346 — negative-depth perspective tangent

The half-angle tangent and aspect setup match ARM. `0x80a38ec8 subu s2,s0,s4` computes near-far, with
its reciprocal stored at m10 by `0x80a38f4c`. `0x80a38f50..0x80a38f54` stores m11 as `0xffff0000`, and
`0x80a38f60..0x80a38fd8` computes positive near*depth at m14. m15 is zero.

The positive body at `0x80a38b98` instead uses far-near, m11=+1 and -near*depth. ARM `0x00122674`
matches the negative-depth sign and store sequence. Classification is SAME, correspondence CONFIRMED,
`direction=n/a`, `portable_impact=none`.

## Helper dependency and documentation

The soft-float FixedDivide helper sequence is normalized to each factory's depth role. It does not add
a separate sign-convention delta to these rows, and XBB-295 is reviewed independently.

All three scoped ARM-document claims are **CONFIRMED**. No newer-side direction or portable change is
proposed.

## Package verification

The final audit checked ordered manifest IDs and addresses, exact 15-field rows, owner/status, empty
actions, all evidence paths, class/confidence/direction/impact/document counts, three worksheets, 36
passing MIPS gates, inline target coverage, and placeholder markers. It also confirmed exactly one
`jal 0x80a2a69c` full-transpose call per AxesMatrix caller. All checks passed.

Outputs:

- `.agent_work/outbox/A3/B03_part4_verdicts.jsonl`
- `.agent_work/outbox/A3/B03_part4_doc_verdicts.jsonl`
- `.agent_work/outbox/A3/B03_part4_worksheets/` (3 JSON files)
- `.agent_work/outbox/A3/B03_part4_report.md`
