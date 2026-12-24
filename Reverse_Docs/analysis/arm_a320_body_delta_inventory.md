# ARM (Symbian) ↔ A320 body-delta inventory

**Covers:** thin index for the curated ARM/A320 body-delta audit: scope links, snapshot stats, errata pointers, open questions, and package index. Not a whole-program census.
**Read when:** choosing which scope file or subsystem document to load for an ARM/A320 delta or interface mapping.
**Read instead:** `../conventions.md` for evidence and cross-binary audit rules; subsystem docs for canonical behavior; the linked scope files for row tables.

Remaining MIPS naming denominator: **2381 `FUN_*` auto-named functions** (plus **360 custom-named functions** out of 2741).

## Scope and method

ARM addresses are corrected `out.bin` offsets (image base `0x8000` already applied; never re-bias).
A320 addresses are Ghidra virtual addresses as loaded: `VA = 0x80a00000 + raw_file_offset`.
Correspondences use RTTI/vtables, strings/xrefs, resolved constants, call graphs, and switch shapes.
Semantic verdicts require normalized dual-instruction review with MIPS delay-slot and ABI handling.
`CONFIRMED` requires at least two independent anchors plus a semantic check. Certain DELTA/REWRITE
rows also require a pinpointed semantic delta and dual-side evidence. ONLY claims need absence proof.
PLATFORM and RUNTIME rows are excluded from core delta claims. Directions stay `unknown` without
independent chronology. Portable fixes use existing parity dispositions; version deltas are documented.

[arm_a320_ledger.jsonl](arm_a320_ledger.jsonl) is the row source of truth; these Markdown files are curated views (the 248 pre-split row IDs each once, plus 21 ledger `RUNTIME` rows). Stats below are computed from that snapshot.

Stats: **556 ledger rows** — 286 SAME, 75 DELTA, 29 REWRITE, 1 ABI-COSMETIC, 131 PLATFORM, 21 RUNTIME, 13 UNRESOLVED. **104 certainly different**, **0 missing in MIPS**, **0 introduced in MIPS**, **13 candidates**.

## Certainly different

**104 confirmed `DELTA`/`REWRITE` rows** (`CONFIRMED`, `validated`); defaults and schema are in each family file:

| Scope file | Rows |
|---|---:|
| [`arm_a320_core_resources_streams.md`](arm_a320_core_resources_streams.md) | 46 |
| [`arm_a320_core_math_geometry.md`](arm_a320_core_math_geometry.md) | 16 |
| [`arm_a320_core_render_game.md`](arm_a320_core_render_game.md) | 42 |

Core navigation and full errata: [`arm_a320_core_deltas.md`](arm_a320_core_deltas.md).

## Missing in MIPS

No `CONFIRMED ARM-ONLY` rows. Unresolved absence searches remain in Candidates.

## Introduced in MIPS

No `CONFIRMED MIPS-ONLY` rows. Compiler/CRT/soft-float helpers remain RUNTIME.

See the ledger `RUNTIME` rows in [Runtime bodies](arm_a320_platform_system.md#runtime-bodies).

## Platform bodies

**131 `PLATFORM` rows plus 21 `RUNTIME` rows**, all interface-level and excluded from core delta claims. Shared scope rules: [`arm_a320_platform_bodies.md`](arm_a320_platform_bodies.md). Family row tables:

| Scope file | Rows |
|---|---:|
| [`arm_a320_platform_io.md`](arm_a320_platform_io.md) | 37 |
| [`arm_a320_platform_av.md`](arm_a320_platform_av.md) | 54 |
| [`arm_a320_platform_system.md`](arm_a320_platform_system.md) | 40 |
| [`arm_a320_platform_system.md`](arm_a320_platform_system.md#runtime-bodies) | 21 |

## ARM errata via MIPS (`DOC-WRONG`)

Full verbatim claim/correction cells and verified owner links live once in [the canonical errata table](arm_a320_core_deltas.md#arm-errata-via-mips-doc-wrong). Pointers:

| Erratum | Claim → correction | Owner |
|---|---|---|
| [ERR-01](arm_a320_core_deltas.md#err-01) | 32-byte English paths assumed → 64-byte paths / 68-byte records on both archives. | [filepak_api.md](../formats/filepak_api.md) |
| [ERR-02](arm_a320_core_deltas.md#err-02) | Key at `+0x04` / hash at `+0x00` → key at `+0x00`; bucket overwritten; links `+0x100/+0x104`. | [resmanager_api.md](../engine/resmanager_api.md) |
| [ERR-03](arm_a320_core_deltas.md#err-03) | Invalid type returned null → indeterminate key searched before default-null miss; outcome indeterminate. | [resmanager_api.md](../engine/resmanager_api.md) |
| [ERR-04](arm_a320_core_deltas.md#err-04) | A320 SAU high-first → `0x80a4af20` and `0x00114ce0` consume low then high; S2D separate. | [s2dsdk_correlation.md](../analysis/s2dsdk_correlation.md) |
| [ERR-05](arm_a320_core_deltas.md#err-05) | Tell failure `GetSize() == -1` → Tell `-1`, `GetSize() == -2`; ARM cursor indeterminate vs A320 zero. | [symbian3rd_streams.md](../engine/symbian3rd_streams.md) |
| [ERR-06](arm_a320_core_deltas.md#err-06) | Failed-open OutputFileStream kept IO → pFile nulled; Flush returns 3 without writing. | [symbian3rd_streams.md](../engine/symbian3rd_streams.md) |
| [ERR-07](arm_a320_core_deltas.md#err-07) | Sized Stream cursor zero → ARM stores no cursor for nonpositive size at `0x00117298`. | [P05.md](../status/parity/P05.md) |
| [ERR-08](arm_a320_core_deltas.md#err-08) | DrawFPS at `+0x44` uncalled → `+0x3c`; ARM omits frame call, A320 calls empty override. | [gameengine_api.md](../engine/gameengine_api.md) |
| [ERR-09](arm_a320_core_deltas.md#err-09) | L/R/T/B clip and generalized depth → near/L/R/B/T, palette clamp, base vs step+1 error. | [symbian3rd_raster.md](../engine/symbian3rd_raster.md) |
| [ERR-10](arm_a320_core_deltas.md#err-10) | `±0x11999` on both queries → absolute bounds target-only; traces use Y-shrunk bounds. | [symbian3rd_units.md](../engine/symbian3rd_units.md) |

## Candidates

**13 unresolved candidate rows** (`UNRESOLVED` in ledger; `SPECULATIVE` or `CONFIRMED` partial status kept verbatim): [`arm_a320_candidates.md`](arm_a320_candidates.md).

## Open questions

- `XBB-363 ReciprocalQuarter`: nonzero division is confirmed; the external ARM zero-divisor result remains
  UNVERIFIED. Compare it with A320 `break 0x7` only after obtaining the ARM runtime behavior.
- `XBB-357 DialogManager sound wrapper`: raw scans found no wrapper, but alternate address arithmetic and
  register-indirect thunks remain unexhausted. It is not an ARM-ONLY claim.
- Resource/stream constructors and helpers listed in Candidates still need expected-caller, inlining, thunk,
  outlining, and moved-body searches. `Stream::Tell` was separated into whole-file `TellIoFile`,
  `S3dFilePak_Tell`, and `Stream_IsValid`; do not unify those roles.
- ARM `Resource` and `AudioData` production Ghidra layouts remain stale at `0x118/0x120`. Correct layouts
  `0x12c/0x134` are documented, but no user-preserving in-place migration was demonstrated. A future
  versioned-type import plus an explicitly inventoried migration of every user is required.
- The representative raster scope covers 13 selector slots; 87 other slots are descriptor-only. Complete
  their body mapping/validation in bounded batches before claiming complete scanline coverage.
- Additional unscoped geometry variants, game-specific classes, and the remaining 2381
  auto-named functions have not been assessed. Begin with cheap MIPS RTTI/vtable/string/call-graph
  tagging, then select small pairs.
- The alternate 32/36 suite retains 14 real-fixture failures caused by using the 64/68 archive through
  the 32/36 reader. This is separate from the verified Tell-failure and raster corrections.
- Matrix state: see the [recorded baseline](../status/human_validation.md#recorded-reproduction-baseline).

## Evidence index

- Shared ledger: [arm_a320_ledger.jsonl](arm_a320_ledger.jsonl)
- Context and rules: [context.md](evidence/context.md), [mission_rules.md](evidence/mission_rules.md)
- Writeback history: [writeback.log](evidence/reports/writeback.log)
- Baseline and portable verification: [baseline.md](evidence/outbox/A5/baseline.md),
  [tell_failure_fix.md](evidence/outbox/A5/tell_failure_fix.md), [raster_fix_final.md](evidence/outbox/A5/raster_fix_final.md)
- Resume prompt and artifact manifest: [RESUME_PROMPT.md](evidence/resume/RESUME_PROMPT.md),
  [manifest.json](evidence/resume/manifest.json)
- Frozen evidence packages and embedded provenance path mapping: [README.md](evidence/README.md); ledger snapshot SHA-256 `af7cb7db8382dd50ed6eb204b938eb1041c969a453b2d94436ec030fded37c0a`.

Package IDs resolve to these committed files (labels match basenames):

| Package ID | Package file |
|---|---|
| ``A3/ABS`` | [ABS_report.md](evidence/outbox/A3/ABS_report.md) |
| ``A3/B01_001_025`` | [B01_001_025_report.md](evidence/outbox/A3/B01_001_025_report.md) |
| ``A3/B01_026_050`` | [B01_026_050_report.md](evidence/outbox/A3/B01_026_050_report.md) |
| ``A3/B02_part1`` | [B02_part1_report.md](evidence/outbox/A3/B02_part1_report.md) |
| ``A3/B02_part2`` | [B02_part2_report.md](evidence/outbox/A3/B02_part2_report.md) |
| ``A3/B03_part1`` | [B03_part1_report.md](evidence/outbox/A3/B03_part1_report.md) |
| ``A3/B03_part2`` | [B03_part2_report.md](evidence/outbox/A3/B03_part2_report.md) |
| ``A3/B03_part3`` | [B03_part3_report.md](evidence/outbox/A3/B03_part3_report.md) |
| ``A3/B04_part1`` | [B04_part1_report.md](evidence/outbox/A3/B04_part1_report.md) |
| ``A3/B04_part2`` | [B04_part2_report.md](evidence/outbox/A3/B04_part2_report.md) |
| ``A3/B05_part1`` | [B05_part1_report.md](evidence/outbox/A3/B05_part1_report.md) |
| ``A3/B05_part2`` | [B05_part2_report.md](evidence/outbox/A3/B05_part2_report.md) |
| ``A3/B05_supplement`` | [B05_supplement_report.md](evidence/outbox/A3/B05_supplement_report.md) |
| ``A3/B06_blitter`` | [B06_blitter_report.md](evidence/outbox/A3/B06_blitter_report.md) |
| ``A3/B06_part1`` | [B06_part1_report.md](evidence/outbox/A3/B06_part1_report.md) |
| ``A3/B06_part2`` | [B06_part2_report.md](evidence/outbox/A3/B06_part2_report.md) |
| ``A3/SDT`` | [SDT_report.md](evidence/outbox/A3/SDT_report.md) |
| ``A320/stream_typeinfo_xrefs`` | [stream_typeinfo_xrefs.json](evidence/a320/round2/native/stream_typeinfo_xrefs.json) |
| ``ARM/00117298`` | [00117298.c](evidence/arm/00117298.c) |
| ``ARM/00117388`` | [00117388.c](evidence/arm/00117388.c) |
| ``ARM/00117984`` | [00117984.c](evidence/arm/00117984.c) |
| ``ARM/00117a94`` | [00117a94.c](evidence/arm/00117a94.c) |
| ``ARM/00117c08`` | [00117c08.c](evidence/arm/00117c08.c) |
| ``ARM/00118be4`` | [00118be4.c](evidence/arm/00118be4.c) |
| ``ARM/00118c18`` | [00118c18.c](evidence/arm/00118c18.c) |
| ``ARM/00118ccc`` | [00118ccc.c](evidence/arm/00118ccc.c) |
