# ARM (Symbian) ↔ A320 body-delta inventory

**Covers:** thin index for the curated ARM/A320 body-delta audit: scope links, snapshot stats, errata pointers, open questions, and package index. Not a whole-program census.
**Read when:** choosing which scope file or subsystem document to load for an ARM/A320 delta or interface mapping.
**Read instead:** `../conventions.md` for evidence and cross-binary audit rules; subsystem docs for canonical behavior; the linked scope files for row tables.

Remaining MIPS naming denominator: **1935 `FUN_*` auto-named functions** (plus **806 custom-named functions** out of 2741).

## Scope and method

Scope, addressing, correspondence/semantic-review, and `CONFIRMED`/DELTA/REWRITE/ONLY rules and direction/portable-impact principles: [Cross-binary ARM and A320 audit rules](../conventions.md#cross-binary-arm-and-a320-audit-rules).

[arm_a320_ledger.jsonl](arm_a320_ledger.jsonl) is the row source of truth. These Markdown files are curated views of the 179 certainly different rows, 12 unresolved candidates, and 292 platform/runtime interface rows. Stats are computed from that snapshot.

Stats: **1006 ledger rows** — 522 SAME, 134 DELTA, 45 REWRITE, 1 ABI-COSMETIC, 134 PLATFORM, 158 RUNTIME, 12 UNRESOLVED. **179 certainly different**, **0 missing in MIPS**, **0 introduced in MIPS**, **12 candidates**.

## Certainly different

**179 confirmed `DELTA`/`REWRITE` rows** (`CONFIRMED`, `validated`); defaults and schema are in each family file:

| Scope file | Rows |
|---|---:|
| [`arm_a320_core_resources_streams.md`](arm_a320_core_resources_streams.md) | 66 |
| [`arm_a320_core_math_geometry.md`](arm_a320_core_math_geometry.md) | 26 |
| [`arm_a320_core_render_game.md`](arm_a320_core_render_game.md) | 87 |

Core navigation and full errata: [`arm_a320_core_deltas.md`](arm_a320_core_deltas.md).

## Missing in MIPS

No `CONFIRMED ARM-ONLY` rows. Unresolved absence searches remain in Candidates.

## Introduced in MIPS

No `CONFIRMED MIPS-ONLY` rows. Compiler/CRT/soft-float helpers remain RUNTIME.

See [Runtime bodies](arm_a320_platform_system.md#runtime-bodies) and [Additional runtime bodies](arm_a320_runtime_additional.md).

## Platform bodies

**134 `PLATFORM` rows plus 158 `RUNTIME` rows**, all interface-level and excluded from core delta claims. Shared scope rules: [`arm_a320_platform_bodies.md`](arm_a320_platform_bodies.md). Family row tables:

| Scope file | Rows |
|---|---:|
| [`arm_a320_platform_io.md`](arm_a320_platform_io.md) | 37 |
| [`arm_a320_platform_av.md`](arm_a320_platform_av.md) | 54 |
| [`arm_a320_platform_system.md`](arm_a320_platform_system.md) | 43 |
| [`arm_a320_platform_system.md`](arm_a320_platform_system.md#runtime-bodies) | 21 |
| [`arm_a320_runtime_additional.md`](arm_a320_runtime_additional.md) | 137 |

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

**12 unresolved candidate rows** (`UNRESOLVED` in ledger; `SPECULATIVE` or `CONFIRMED` partial status kept verbatim): [`arm_a320_candidates.md`](arm_a320_candidates.md).

## Open questions

- `XBB-363 ReciprocalQuarter`: nonzero division is confirmed; the external ARM zero-divisor result remains UNVERIFIED. The exact Symbian runtime evidence in Candidates is still required.
- `XBB-357 DialogManager sound wrapper`: bounded alternate-arithmetic/indirect scans found no wrapper; see Candidates for the remaining interprocedural scope.
- Resource/stream constructors and helpers listed in Candidates still require their stated caller, inlining, thunk, outlining, and moved-body evidence. `Stream::Tell` roles remain separated.
- ARM `Resource` and `AudioData` production Ghidra layouts remain stale at `0x118/0x120`; corrected `0x12c/0x134` layouts require a user-preserving migration before writeback.
- Raster selector coverage remains 23 validated slots with 77 descriptor-only slots; no complete scanline claim is made.
- The P1d CameraSpot constructor mapping was rejected: `0x80a8b540` remains auto-named because its callers are Player destructor variants. Player-state bodies and `0x80abf51c` retain their concrete next-anchor queues in the census.
- Naming and semantic coverage are separate: 444 initial auto-named functions received saved, independently checked renames; 1935 remain. All 2379 initial census rows have dispositions, and all 300 newly matched ARM/A320 pairs have validated semantic rows.
- P5 reviewed all 39 new DELTA/REWRITE rows: XBB-582 requires no hook because every concrete notification target is empty; XBB-775 is corrected with a native-derived regression. Seven teardown ownership mappings and the after-62-frame event-flag value remain UNVERIFIED.
- N4 P5: 13 rows already follow ARM; XBB-993's mixed manager encoding is corrected with exact-offset,
  world-health-pack, migration and replay coverage. The maintainer confirmed the reported map-103 scenario
  on EKA2L1; broader Symbian coverage and the separate live-enemy native-reader incompatibility remain open.
- The alternate 32/36 suite retains 14 real-fixture failures caused by using the 64/68 archive through the 32/36 reader.
- Matrix state: see the [recorded baseline](../status/human_validation.md#recorded-reproduction-baseline).

## Evidence index

- Shared ledger: [arm_a320_ledger.jsonl](arm_a320_ledger.jsonl), SHA-256 `1744d1bf7969bfd58d35f47bd22db6d9eb377b10843dbb60640bbff0c81787c7`.
- Final naming census and live list: [a320_fun_census.jsonl](evidence/a320_fun_census.jsonl), [final_find_functions_1985.json](evidence/a320/final_find_functions_1985.json).
- Naming saturation and rejected-mapping arbitration: [P1d_report.md](evidence/outbox/A1/P1d_report.md), [P1D_UNITS_report.md](evidence/outbox/A3/P1D_UNITS_report.md), [P1_census_conflicts.jsonl](evidence/outbox/A0/P1_census_conflicts.jsonl).
- N2 correspondence and semantic closure: [N2_RESOURCE_SUPPLEMENT_report.md](evidence/outbox/A3/N2_RESOURCE_SUPPLEMENT_report.md), [N2_P3_01_report.md](evidence/outbox/A3/N2_P3_01_report.md), [N2_P3_02_report.md](evidence/outbox/A3/N2_P3_02_report.md).
- N2 portable review: [N2_P5_assessment.md](evidence/outbox/A5/N2_P5_assessment.md) — all nine DELTA/REWRITE rows already follow ARM; no portable changes.
- N3 correspondence and semantic closure: [N3_RESOURCE_SUPPLEMENT_report.md](evidence/outbox/A3/N3_RESOURCE_SUPPLEMENT_report.md), [N3_P3_01_report.md](evidence/outbox/A3/N3_P3_01_report.md), [N3_P3_02_report.md](evidence/outbox/A3/N3_P3_02_report.md).
- N3 portable review: [N3_P5_assessment.md](evidence/outbox/A5/N3_P5_assessment.md) — 10 ARM matches and three documentation-only mappings; no portable changes.
- N4 correspondence and semantic closure: [N4_CONSTANT_SUPPLEMENT_report.md](evidence/outbox/A3/N4_CONSTANT_SUPPLEMENT_report.md), [N4_P3_01_report.md](evidence/outbox/A3/N4_P3_01_report.md), [N4_P3_02_report.md](evidence/outbox/A3/N4_P3_02_report.md).
- N4 portable state: 13 ARM matches; XBB-993's mixed-endian correction is owned by
  [P18](../status/parity/P18.md#p18-s20) and the [current save schema](../game/symbian3rd_savegame.md#manager-content).
  Raw-copy instructions supersede the earlier A5 proposal to convert the raw regions to BE.
- Semantic completion: [P3_status.json](evidence/outbox/A0/P3_status.json) and the canonical package index.
- Writeback history: [writeback.log](evidence/reports/writeback.log); final checkpoints: [naming_coverage.json](evidence/outbox/A0/naming_coverage.json).
- Portable baseline and P5 resolution: [P0_baseline.md](evidence/outbox/A5/P0_baseline.md), [P5_assessment.md](evidence/outbox/A5/P5_assessment.md), [P5_XBB582_mapping.md](evidence/outbox/A3/P5_XBB582_mapping.md), [XBB775_fix.md](evidence/outbox/A5/XBB775_fix.md) (final default suite 46/46).
- Frozen evidence paths and the canonical package-ID table: [README.md](evidence/README.md#package-index).
