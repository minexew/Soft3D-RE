# ARM/A320 cross-binary audit evidence snapshot

**Covers:** frozen evidence packages, disassembly/decompiler exports, validation worksheets, and historical audit records referenced by the ARM/A320 body-delta inventory and ledger snapshot.
**Read when:** following a package ID or `evidence_refs` entry from the curated inventory or ledger snapshot.
**Read instead:** `../arm_a320_body_delta_inventory.md` for the curated scope index and package-ID table.

These files are snapshots of the local `.agent_work/` artifacts so active documentation does not
depend on uncommitted paths. Embedded absolute paths from the original machine were rewritten to
repo-relative paths. The canonical 1006-row ledger snapshot is
[`../arm_a320_ledger.jsonl`](../arm_a320_ledger.jsonl) (SHA-256
`c0592109fa69b4648bbc93ebf7eb08c244e3da45d5f83f15756861e5cb902fd6`) and is declared the row source of
truth for inventory statistics. The Markdown inventory files are curated views and never override
the ledger snapshot for row membership or class counts.

## Provenance path mapping inside frozen records

Embedded strings in these records otherwise keep their original caller/provenance notes. Absolute
paths from the original checkout have been rewritten to repo-relative form: paths under the repo
`.agent_work/` directory were rewritten directly to their committed
`Reverse_Docs/analysis/evidence/` counterparts (except `ledger.jsonl`, which points to
`analysis/arm_a320_ledger.jsonl`). Remaining relative `.agent_work/` strings resolve with this
mapping:

- `.agent_work/ledger.jsonl` maps to
  [`../arm_a320_ledger.jsonl`](../arm_a320_ledger.jsonl) (`analysis/arm_a320_ledger.jsonl`).
  It is intentionally not duplicated at `evidence/ledger.jsonl`.
- Any other `.agent_work/<path>` string maps to `Reverse_Docs/analysis/evidence/<path>`, after
  normalizing `.` and `..` segments within `evidence/`. For links from files directly in `analysis/`,
  that relative target is `evidence/<path>`.

Relative `.agent_work/...` file paths embedded in these records resolve to files committed in this
directory by this rule, and direct `Reverse_Docs/analysis/evidence/...` references are already
repo-relative. Strings naming directories or illustrative placeholders (such as `A3_XBB-NNN_...`)
refer to paths inside this same tree. The `resume/manifest.json` script SHA-256 entries apply to the
unmodified script copies under `resume/scripts/`. Historical continuation prompts and logs under
`resume/` and `reports/` record past audit workflow; they are provenance records, not current
behavior specifications.

## Package index

Package IDs used by curated views resolve to these committed files.

| Package ID | Package file |
|---|---|
| ``A3/ABS`` | [ABS_report.md](outbox/A3/ABS_report.md) |
| ``A3/B01_001_025`` | [B01_001_025_report.md](outbox/A3/B01_001_025_report.md) |
| ``A3/B01_026_050`` | [B01_026_050_report.md](outbox/A3/B01_026_050_report.md) |
| ``A3/B02_part1`` | [B02_part1_report.md](outbox/A3/B02_part1_report.md) |
| ``A3/B02_part2`` | [B02_part2_report.md](outbox/A3/B02_part2_report.md) |
| ``A3/B03_part1`` | [B03_part1_report.md](outbox/A3/B03_part1_report.md) |
| ``A3/B03_part2`` | [B03_part2_report.md](outbox/A3/B03_part2_report.md) |
| ``A3/B03_part3`` | [B03_part3_report.md](outbox/A3/B03_part3_report.md) |
| ``A3/B04_part1`` | [B04_part1_report.md](outbox/A3/B04_part1_report.md) |
| ``A3/B04_part2`` | [B04_part2_report.md](outbox/A3/B04_part2_report.md) |
| ``A3/B05_part1`` | [B05_part1_report.md](outbox/A3/B05_part1_report.md) |
| ``A3/B05_part2`` | [B05_part2_report.md](outbox/A3/B05_part2_report.md) |
| ``A3/B05_supplement`` | [B05_supplement_report.md](outbox/A3/B05_supplement_report.md) |
| ``A3/B06_blitter`` | [B06_blitter_report.md](outbox/A3/B06_blitter_report.md) |
| ``A3/B06_part1`` | [B06_part1_report.md](outbox/A3/B06_part1_report.md) |
| ``A3/B06_part2`` | [B06_part2_report.md](outbox/A3/B06_part2_report.md) |
| ``A3/RASTER_BLEND01`` | [RASTER_BLEND01_report.md](outbox/A3/RASTER_BLEND01_report.md) |
| ``A3/SDT`` | [SDT_report.md](outbox/A3/SDT_report.md) |
| ``A1/RECIP_ZERO`` | [RECIP_ZERO_report.md](outbox/A1/RECIP_ZERO_report.md) |
| ``A3/DIALOG_WRAPPER_FINAL`` | [DIALOG_WRAPPER_FINAL_report.md](outbox/A3/DIALOG_WRAPPER_FINAL_report.md) |
| ``A3/STREAM_CTOR`` | [STREAM_CTOR_report.md](outbox/A3/STREAM_CTOR_report.md) |
| ``A3/STREAM_DTOR_TELL`` | [STREAM_DTOR_TELL_report.md](outbox/A3/STREAM_DTOR_TELL_report.md) |
| ``A3/STREAM_OUTPUT`` | [STREAM_OUTPUT_report.md](outbox/A3/STREAM_OUTPUT_report.md) |
| ``A320/stream_typeinfo_xrefs`` | [stream_typeinfo_xrefs.json](a320/round2/native/stream_typeinfo_xrefs.json) |
| ``ARM/00117298`` | [00117298.c](arm/00117298.c) |
| ``ARM/00117388`` | [00117388.c](arm/00117388.c) |
| ``ARM/00117984`` | [00117984.c](arm/00117984.c) |
| ``ARM/00117a94`` | [00117a94.c](arm/00117a94.c) |
| ``ARM/00117c08`` | [00117c08.c](arm/00117c08.c) |
| ``ARM/00118be4`` | [00118be4.c](arm/00118be4.c) |
| ``ARM/00118c18`` | [00118c18.c](arm/00118c18.c) |
| ``ARM/00118ccc`` | [00118ccc.c](arm/00118ccc.c) |
| ``A4/P1`` | [P1_report.md](outbox/A4/P1_report.md) |
| ``A4/P1B`` | [P1b_report.md](outbox/A4/P1b_report.md) |
| ``A3/P1_RUNTIME`` | [P1_RUNTIME_report.md](outbox/A3/P1_RUNTIME_report.md) |
| ``A3/P1B_RUNTIME`` | [P1B_RUNTIME_report.md](outbox/A3/P1B_RUNTIME_report.md) |
| ``A1/P1D`` | [P1d_report.md](outbox/A1/P1d_report.md) |
| ``A3/P1D_UNITS`` | [P1D_UNITS_report.md](outbox/A3/P1D_UNITS_report.md) |
| ``A5/P0_BASELINE`` | [P0_baseline.md](outbox/A5/P0_baseline.md) |
| ``A3/P3_resource_01`` | [P3_resource_01_report.md](outbox/A3/P3_resource_01_report.md) |
| ``A3/P3_resource_02`` | [P3_resource_02_report.md](outbox/A3/P3_resource_02_report.md) |
| ``A3/P3_resource_03`` | [P3_resource_03_report.md](outbox/A3/P3_resource_03_report.md) |
| ``A3/P3_units_01`` | [P3_units_01_report.md](outbox/A3/P3_units_01_report.md) |
| ``A3/P3_units_02`` | [P3_units_02_report.md](outbox/A3/P3_units_02_report.md) |
| ``A3/P3_units_03`` | [P3_units_03_report.md](outbox/A3/P3_units_03_report.md) |
| ``A3/P3_video_01`` | [P3_video_01_report.md](outbox/A3/P3_video_01_report.md) |
| ``A3/P3_video_02`` | [P3_video_02_report.md](outbox/A3/P3_video_02_report.md) |
| ``A3/P3_video_03`` | [P3_video_03_report.md](outbox/A3/P3_video_03_report.md) |
| ``A3/P3_geometry_01`` | [P3_geometry_01_report.md](outbox/A3/P3_geometry_01_report.md) |
| ``A1/N2`` | [N2_report.md](outbox/A1/N2_report.md) |
| ``A2/N2`` | [N2_report.md](outbox/A2/N2_report.md) |
| ``A3/N2_RESOURCE_STRING`` | [N2_RESOURCE_STRING_report.md](outbox/A3/N2_RESOURCE_STRING_report.md) |
| ``A3/N2_RESOURCE_SUPPLEMENT`` | [N2_RESOURCE_SUPPLEMENT_report.md](outbox/A3/N2_RESOURCE_SUPPLEMENT_report.md) |
| ``A3/N2_P3_01`` | [N2_P3_01_report.md](outbox/A3/N2_P3_01_report.md) |
| ``A3/N2_P3_02`` | [N2_P3_02_report.md](outbox/A3/N2_P3_02_report.md) |
| ``A5/N2_P5`` | [N2_P5_assessment.md](outbox/A5/N2_P5_assessment.md) |
| ``A1/N3`` | [N3_report.md](outbox/A1/N3_report.md) |
| ``A2/N3`` | [N3_report.md](outbox/A2/N3_report.md) |
| ``A3/N3_RESOURCE_STRUCTURE`` | [N3_RESOURCE_STRUCTURE_report.md](outbox/A3/N3_RESOURCE_STRUCTURE_report.md) |
| ``A3/N3_RESOURCE_SUPPLEMENT`` | [N3_RESOURCE_SUPPLEMENT_report.md](outbox/A3/N3_RESOURCE_SUPPLEMENT_report.md) |
| ``A3/N3_P3_01`` | [N3_P3_01_report.md](outbox/A3/N3_P3_01_report.md) |
| ``A3/N3_P3_02`` | [N3_P3_02_report.md](outbox/A3/N3_P3_02_report.md) |
| ``A5/N3_P5`` | [N3_P5_assessment.md](outbox/A5/N3_P5_assessment.md) |
| ``A1/N4`` | [N4_report.md](outbox/A1/N4_report.md) |
| ``A2/N4`` | [N4_report.md](outbox/A2/N4_report.md) |
| ``A3/N4_CONSTANT_SWITCH`` | [N4_CONSTANT_SWITCH_report.md](outbox/A3/N4_CONSTANT_SWITCH_report.md) |
| ``A3/N4_CONSTANT_SUPPLEMENT`` | [N4_CONSTANT_SUPPLEMENT_report.md](outbox/A3/N4_CONSTANT_SUPPLEMENT_report.md) |
| ``A3/N4_P3_01`` | [N4_P3_01_report.md](outbox/A3/N4_P3_01_report.md) |
| ``A3/N4_P3_02`` | [N4_P3_02_report.md](outbox/A3/N4_P3_02_report.md) |
| ``A5/N4_P5`` | [N4_P5_assessment.md](outbox/A5/N4_P5_assessment.md) |
| ``A5/XBB993`` | [XBB993_fix.md](outbox/A5/XBB993_fix.md) |
