# Persistent portable parity ledger

**Covers:** resumable session pointer and latest verified parity state.
**Read when:** resuming a correctness pass; canonical findings remain in `parity/` scope files.

## Current position

- **Phase B / Session 18 (P18): complete at scoped save/load and deterministic-continuation granularity.**
- Canonical entries, native instruction evidence, dispositions, sweeps and residual actions:
  [`parity/P18.md`](parity/P18.md).
- All-scope routing and open items: [`parity/INDEX.md`](parity/INDEX.md).
- Fresh validation matrix: [`human_validation.md`](human_validation.md#recorded-reproduction-baseline).

## Session 18 verified corrections

- [P18-S23](parity/P18.md#p18-s23): live health-pack count is serialized item runtime word 1;
  portable fresh-process quantity persistence corrected and regression-tested.
- [P18-S32](parity/P18.md#p18-s32): `Scene_UnloadLevel` is one native body at `0x2c700–0x2c87b`;
  the former `0x2c808` duplicate fragment was merged in Ghidra and read back.
- [P18-S17](parity/P18.md#p18-s17): Talk camera/line vector helpers renamed and documented from
  native element strides and growth branches.

No P18 semantic row is UNVERIFIED. Human original-save interchange and continuous completion remain
open validation activities, as listed in the canonical P18 residual-risk section.

Next roadmap scope: **P19 — objects, models, animation, effects, and render-state ownership**.
