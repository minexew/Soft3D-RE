# Geometry gap mapping proposals

These three rows close XBB-368, XBB-344, and XBB-346 with temporary IDs A2-GAP-001..003. All are read-only A2 proposals with `status=proposed` and `actions_applied=[]`. No native, ledger, documentation, earlier-proposal, or portable-source edits were made.

- Resolved: **3/3**. Confidence: {'CONFIRMED': 3}. Classes: {'SAME': 3}.
- Directions are `n/a` for SAME. Inline addresses are comment-only candidates, not standalone rename targets.

## AxesMatrix / XBB-368

`Object_UpdateTransform` at 0x80a6c8cc contains the ARM build at inline start 0x80a6c9b0:

```text
destination: m0 m4 m8 m1 m5 m9 m2 m6 m10
source:      X  X  X  Y  Y  Y  Z  Z  Z   (component order x,y,z within each axis)
object:      +0x30/+0x34/+0x38, +0x3c/+0x40/+0x44, +0x24/+0x28/+0x2c
```

It then stores m3/m7/m11/m12/m13/m14=0 and m15=0x10000, calls full transpose at 0x80a6ca18, and adds position +0x18/+0x1c/+0x20. `ObjectGroup_UpdateTransforms` repeats the same stores at 0x80a687d4..0x80a68838 on stack storage, transposes at 0x80a68840, and copies the result to every object. Both paths match ARM's build-plus-one-transpose sequence.

## Negative-depth projections

| Source / temporary ID | A320 | Exact convention |
|---|---:|---|
| XBB-344 / A2-GAP-002 | `0x80a381ac` | `1/(near-far)` at m10, `near*depth` at m14, m15=0x10000 |
| XBB-346 / A2-GAP-003 | `0x80a38dd0` | `far/(near-far)` at m10, m11=0xffff0000, `near*depth` at m14 |

The adjacent positive bodies provide independent sign checks: 0x80a37f80 computes far-near and -near*depth; 0x80a38b98 additionally uses m11=0x10000. Division and wrapper differences were normalized before assigning SAME.

## Row inventory

| Temporary ID | Source | ARM | A320 | Class | Confidence |
|---|---|---:|---:|---|---|
| A2-GAP-001 | XBB-368 | `0x000ec4a4` | `0x80a6c9b0` | SAME | CONFIRMED |
| A2-GAP-002 | XBB-344 | `0x00121a08` | `0x80a381ac` | SAME | CONFIRMED |
| A2-GAP-003 | XBB-346 | `0x00122674` | `0x80a38dd0` | SAME | CONFIRMED |

## MIPS review and validation

All 12 MIPS pitfalls were applied: delay slots were assigned to their branch sites; Ghidra's lifting was checked against disassembly; PC-anchor/bal idioms were not turned into phantom functions; sign-extended immediates and `lui` compensation were normalized; unaligned pairs would be merged before deriving offsets; `mult/div` HI/LO and signedness were checked; `slt/sltu` plus branches were used instead of ARM flag intuition; `$zero` and pseudo-ops were normalized; MIPS32 little-endian/no-FPU boundaries were preserved; expected callers, inlining, thunks, and moved bodies were searched without ONLY claims; frame/save patterns were ignored as deltas; and instruction/data bytes were treated as little-endian. Axis and matrix offsets were re-derived from MIPS loads/stores.

- `.agent_work/outbox/A2/mips_geometry_gap_matches.jsonl`: exact shared-schema proposals.
- `.agent_work/outbox/A2/mips_geometry_gap_matches.md`: this report.
- `.agent_work/a320/geometry/gaps/`: fresh object/projection disassembly and generator.

Validation checks sequential IDs, source order XBB-368/344/346, exact schema keys, address forms, evidence-file existence, SAME/direction rules, and all 3 resolved correspondences.
