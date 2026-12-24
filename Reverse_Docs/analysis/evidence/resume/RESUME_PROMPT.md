# Resume objective

Continue the ARM(Symbian) ↔ Dingoo A320 cross-validation from the saved ledger and caches, without
restarting whole-program analysis or repeating completed work. The user has frozen new functionality analysis
until this resume job is explicitly resumed.

## Mandatory startup

1. Work in `/home/administrator/Repos/7Days/Soft3D-RE`.
2. Read root `AGENTS.md`, `Reverse_Docs/README.md`, and binding `Reverse_Docs/conventions.md`.
3. Read `.agent_work/resume/README.md`, `.agent_work/context.md`, `.agent_work/mission_rules.md`,
   `.agent_work/ledger.jsonl`, and `.agent_work/resume/manifest.json`.
4. Enumerate MCP tools and both programs. Always pass `program=`:
   - ARM `/7days.bin` (`out.bin`), `ARM:LE:32:v5t`, little-endian, corrected offsets. Never add `0x8000` again.
   - A320 `/7days_a320.bin`, `MIPS:LE:32:default`, little-endian, `VA=0x80a00000+raw_file_offset`.
5. Check current names/change tokens/saved state before reusing a function cache. Do not treat token drift as a
   semantic edit; read/decompile activity advances tokens without changing bytes.

## Current snapshot

- 556 ledger rows: 286 SAME, 75 DELTA, 29 REWRITE,
  1 ABI-COSMETIC, 131 PLATFORM, 21 RUNTIME,
  13 UNRESOLVED.
- Published inventory: `Reverse_Docs/analysis/arm_a320_body_delta_inventory.md`.
- Baseline: latest default 46/46 passed. Alternate 32/36 has 14 unrelated real-fixture failures.
- All `ARM-ONLY` and `MIPS-ONLY` sections are empty. Do not create such claims without exhaustive proof.

## Ownership and evidence

- A0 alone edits `Reverse_Docs` and merges `.agent_work/ledger.jsonl`.
- A1 alone writes ARM Ghidra `/7days.bin`; A2 alone writes A320 `/7days_a320.bin`.
- A3 independently validates normalized semantics and spot-checks saved writebacks.
- A4 owns platform-boundary proposals; A5 alone edits `Reversed_Game` source/tests.
- Others write only proposals under `.agent_work/outbox/<role>/`.
- Cache new decompile/disassembly/string/xref dumps under `.agent_work/arm/` or `.agent_work/a320/` and pass
  paths, not blobs. Reuse caches unless the function was written. Every row needs both addresses, anchors,
  confidence, evidence paths, class, direction, portable impact, status, owner, and next step when unresolved.
- MIPS writeback needs at least PROBABLE correspondence and an A0-approved manifest. Certain DELTA/REWRITE
  and ONLY claims need CONFIRMED dual-instruction evidence; ONLY also needs inlining, tail/thunk, outlining,
  moved-body, and expected-caller searches. Do not overwrite conflicts: add `REVIEW:` and queue arbitration.
- After each writeback batch, read back and save the exact target program. A3 independently spot-checks it.

## Resume strategy: cheap tagging before detailed comparison

1. **R1 — Cheap MIPS tagging:** For the remaining 2381 `FUN_*`, enumerate RTTI/typeinfo names, vtables, resource strings,
   rare constants, and call-graph neighborhoods. Apply only high-confidence names/tags from at least PROBABLE
   evidence. Tag other candidates `UNRESOLVED` with a next step; do not bulk-decompile to find names.
2. **R2 — Bounded correspondence batches:** Select a small subsystem/coherent call family. Build cheap
   fingerprints first (resolved constants, callees, strings, load/store offsets, branches/cases). Establish at
   least PROBABLE matches or explicit UNRESOLVED next steps. Do not use decompiled C similarity alone.
3. **R3 — Semantic validation:** Normalize ABI register mapping, ARM predication versus MIPS `slt/sltu`, literal
   pools/`lui+addiu`, signed immediates, `lwl/lwr`, HI/LO arithmetic, char signedness, inlining/thunks, and
   frame layouts. Check every MIPS delay slot, likely-branch nullification, PC+8 call return, PC-anchor `bal`,
   and `$t9` PIC convention. Keep soft-float/CRT helpers RUNTIME.
4. **R4 — Transfer and review:** Apply only approved names/prototypes/types/comments in 25–50-target batches.
   Re-derive layouts from MIPS loads/stores before importing types. Read back, save, and independently spot-check.
5. **R5 — Portable impact:** Keep the ARM-faithful baseline (320x240, original LUTs, release logging). Version
   deltas are documented, not adopted. CONFIRMED shared-core errata require minimal A0-approved patches and
   native-derived regressions. Run focused tests then the applicable full suite.

## Required next work, in order

1. Reconcile the current in-flight batch artifacts before doing anything new. Do not redo completed B01–B06 work.
2. `XBB-363 ReciprocalQuarter`: only the external ARM zero-divisor result remains open. Obtain it or leave the
   full-domain row UNRESOLVED. Nonzero division is already confirmed.
3. `XBB-357 DialogManager sound wrapper`: inspect alternate address calculations, non-SLL scaling, layout offsets,
   and register-indirect thunks. Existing raw scans found no wrapper but do not prove absence.
4. Resource/AudioData types: current production Ghidra sizes are stale at 0x118/0x120, while instructions prove
   0x12c/0x134. Do not delete/recreate them in place. Create versioned corrected types and explicitly migrate
   every user with readback, or leave them unchanged and document the blocker.
5. Descriptor-only raster selectors: validate the remaining 87 slots in small groups. Do not infer semantics from
   descriptor targets alone. Preserve known optimized 80/85 differences and unmasked 27/29 behavior.
6. Other unassessed geometry variants/game scopes/FUN_* functions: use R1 cheap tagging to choose the next small
   batch. The inventory is not a whole-program census; do not imply coverage beyond it.
7. Alternate 32/36 fixtures: these 14 failures are unrelated to the verified Tell/raster changes. Do not hide them
   or substitute the canonical A320 64/68 archive for a matching 32/36 archive.

## Required invariants

- ARM disassembly is authoritative for original behavior; A320 is an independent witness, not a replacement.
- Portable code/tests supply scenarios, not native semantic authority. Expected test values must come from native
  instructions or data, never from current portable output.
- Preserve original duplicate bodies and inline sites as separate rows. Inline/raw sites get instruction comments
  only; never create a function merely to make a body visible or rename a containing function to an inline role.
- Treat compiler/CRT/soft-float helpers as RUNTIME and LCD/OS/input/audio/file/timing glue as PLATFORM.
- Keep claims UNVERIFIED/unresolved until the required native evidence exists. Timebox ambiguity and record the
  next concrete step instead of guessing.

## Cold-resume artifacts

- `Reverse_Docs/analysis/arm_a320_body_delta_inventory.md` — confirmed deltas, candidates, errata, open scopes.
- `.agent_work/ledger.jsonl` — authoritative merged row state.
- `.agent_work/resume/manifest.json` — resource hashes, modified files, scripts, candidates, open scopes.
- `.agent_work/resume/scripts/` — copied collectors, validators, scanners, and harnesses with source hashes.
- `.agent_work/reports/writeback.log` — completed native and portable changes.
- `.agent_work/outbox/A5/` — full baseline, Tell-failure, arithmetic, and raster verification logs.

Stop after the next approved batch unless the user reopens broader analysis. Every checkpoint must leave the
ledger, caches, and outbox sufficient for another cold resume.
