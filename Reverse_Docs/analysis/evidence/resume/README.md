# ARM/A320 resume kit

This directory is the cold-resume entry point for the cross-binary analysis. No new functionality analysis
has been scheduled since the freeze request.

## Start here

1. Read `RESUME_PROMPT.md` and follow its write ownership, evidence, and batching rules.
2. Read `../context.md`, `../mission_rules.md`, and `../ledger.jsonl`.
3. Inspect `manifest.json` for source inputs, current counts, modified files, open scopes, and script hashes.
4. Reuse `../arm/`, `../a320/`, `../outbox/`, and `../reports/` caches before issuing new Ghidra queries.
5. Use `scripts/` for copied collectors/validators/harnesses. Their source paths and hashes are in the manifest.

## Current snapshot

- 556 ledger rows: 286 SAME, 75 DELTA, 29 REWRITE,
  131 PLATFORM, 21 RUNTIME, 13 UNRESOLVED.
- 13 unresolved candidates with explicit next steps in `manifest.json`.
- Published inventory: `../../Reverse_Docs/analysis/arm_a320_body_delta_inventory.md`.

## Strategy for the next pass

Start with a cheap MIPS tagging pass for the remaining 2381 `FUN_*` functions: RTTI/typeinfo,
vtables, unique strings, resource constants, and call-graph neighborhoods. Do not begin another full-program
decompilation. Select a small batch, establish correspondences, then validate normalized semantics before
applying annotations. Keep the single-writer boundaries and all MIPS delay-slot rules from `../mission_rules.md`.

## Validation baseline

The latest verified default suite passed 46/46. The alternate 32/36 suite has 14 unrelated fixture failures
caused by using the 64/68 archive through the 32/36 reader; see `../outbox/A5/raster_fix_final.md`.
