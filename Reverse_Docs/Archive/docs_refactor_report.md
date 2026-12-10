# Reverse_Docs refactor verification report

Historical completion report for the docs-only refactor. Current navigation starts at `../README.md`.

## Result and relocation summary

- Active Markdown: **1,393,355 → 1,299,339 bytes** (-94,016 bytes).
- The 484,369-byte monolithic ledger became `status/parity/INDEX.md`, 18 P04–P21 scope files,
  and `replay.md`. All 508 original audit IDs are present; original behavior cells moved to their
  owning subsystem documents. The full pre-refactor ledger is archived under `sessions/`.
- Shared rules moved to `conventions.md`; current limits stayed in `status/validation_limits.md`.
- Roadmap status narratives moved into the existing archived roadmap snapshot. SDK verification
  prose was replaced by crosswalk links, with its original snapshot archived under `sessions/`.
- Human protocol/baseline/issues and the human-only walkthrough checklist are separate files.
  The latest recorded matrix, including English and strict-sanitizer failures, appears only in
  `status/human_validation.md` within the active tree.
- No TSV sidecar was added; Markdown parity rows are the single source of truth.

## Acceptance checks

- **PASS:** zero unresolved relative file links or missing anchors across active and archived Markdown.
- **PASS:** 508/508 row IDs; native addresses, portable owners, exact dispositions, tests/scenarios,
  hypotheses, and safety boundaries retained. Native behavior has one canonical subsystem owner.
- **PASS:** all 2,221 distinct ledger address spellings and all 4,657 distinct pre-refactor active-doc
  address spellings occur in the active tree or the literal relocation-map appendix.
- **PASS:** all 12 exact `unresolved` rows and the other UNVERIFIED rows retain their canonical parity
  entries. The index links 21 open rows plus the raster frame-181 and P16 dispatcher items. All five
  D2-Bxxx issues and all 18 human issues have exactly one explicit canonical human anchor.
- **PASS:** 20 deterministic random spot checks had identical addresses, dispositions, and tests:
  P15-L10, P11-B03, P07-A08, P10-A07, P09-B09, P06-B05, P13-F05, P05-A01, P09-A02, P07-A12, P06-D06, P04-M03, P15-D03, P08-A14, P11-A03, P13-D507, P04-G05, P12-E02, P16-A20, P12-J01.
- **PASS:** `44/44 default`, `No code change; plate saved/read back`, and `No human-observed issue`
  are absent from active files; historical instances remain only in Archive. All five disposition
  definitions occur only in `conventions.md` among active files. Current matrix counts occur only
  in `status/human_validation.md` among active files.
- **PASS:** every active file has Covers / Read when / Read instead scope lines. All tables have
  consistent schemas; the two continuous-run placeholder rows intentionally contain empty cells.
- **PASS:** parity INDEX ≤15 KiB, every scope ≤40 KiB, and every non-checklist active file ≤60 KiB.
- **PASS:** `git diff --check`; the refactor diff names only `Reverse_Docs/` files. No source code
  or test was changed. Build/test execution was not needed for this docs-only transformation.

## Organizational judgment calls

- Replay PA-RNG01/PA-AUDIO01 use `parity/replay.md` rather than being assigned to an unrelated
  numeric scope. They remain linked from the index.
- Full historical snapshots are retained for the ledger, SDK inventory, and compacted subsystem
  verification sections. Purely operational save tokens/failed-call details were not copied into
  active guidance; Git and the snapshots retain historical context.
- Thirty-two old address spellings absent from active text are listed literally in
  `docs_refactor_map.md`; this includes equivalent leading-zero variants and superseded `0x52948`.
- The latest recorded automated matrix is explicitly not fully green: English failed 20/46 and
  strict ASan/UBSan failed 12/46; non-halting UBSan subsequently passed 46/46 without erasing
  those findings. No new validation was claimed at the documentation-only revision.
- No technical disposition was promoted, merged, or reinterpreted. No maintainer technical review
  is required by the refactor itself; the listed organizational choices are visible for review.

## Per-file active sizes

Bytes before are measured at `d7bc5686f`; zero denotes a new or removed active file.

| File | Before | After | Delta |
|---|---:|---:|---:|
| `README.md` | 6,042 | 10,073 | +4,031 |
| `analysis/entry_point_analysis.md` | 3,654 | 3,911 | +257 |
| `analysis/s2dsdk_correlation.md` | 21,371 | 21,413 | +42 |
| `analysis/symbian3rd_relocations.md` | 5,077 | 5,316 | +239 |
| `analysis/symbian3rd_rtti.md` | 23,901 | 24,095 | +194 |
| `conventions.md` | 0 | 7,426 | +7,426 |
| `engine/gameengine_api.md` | 14,843 | 18,661 | +3,818 |
| `engine/replay_diagnostics.md` | 13,543 | 14,169 | +626 |
| `engine/resmanager_api.md` | 6,755 | 8,136 | +1,381 |
| `engine/resource_parsing_api.md` | 10,254 | 11,787 | +1,533 |
| `engine/soft3d_geometry.md` | 13,494 | 24,432 | +10,938 |
| `engine/soft3d_sdk_inventory.md` | 43,520 | 28,811 | -14,709 |
| `engine/symbian3rd_audio.md` | 25,016 | 26,106 | +1,090 |
| `engine/symbian3rd_debug.md` | 7,039 | 7,193 | +154 |
| `engine/symbian3rd_effects.md` | 12,385 | 12,524 | +139 |
| `engine/symbian3rd_image.md` | 3,174 | 3,894 | +720 |
| `engine/symbian3rd_input.md` | 12,097 | 14,235 | +2,138 |
| `engine/symbian3rd_io.md` | 11,409 | 13,417 | +2,008 |
| `engine/symbian3rd_logging.md` | 7,389 | 7,625 | +236 |
| `engine/symbian3rd_raster.md` | 19,277 | 17,531 | -1,746 |
| `engine/symbian3rd_shaders.md` | 14,085 | 13,776 | -309 |
| `engine/symbian3rd_streams.md` | 13,923 | 15,953 | +2,030 |
| `engine/symbian3rd_units.md` | 24,435 | 29,202 | +4,767 |
| `engine/symbian3rd_video.md` | 22,422 | 24,292 | +1,870 |
| `formats/filepak_api.md` | 14,431 | 14,937 | +506 |
| `formats/s3dsty_format.md` | 3,578 | 3,731 | +153 |
| `formats/s3dtex_format.md` | 5,632 | 5,663 | +31 |
| `formats/sbn_format.md` | 6,255 | 7,568 | +1,313 |
| `formats/sbp_format.md` | 32,134 | 32,328 | +194 |
| `formats/sdt_format.md` | 37,504 | 39,990 | +2,486 |
| `formats/soft3d_models_animations.md` | 20,433 | 20,803 | +370 |
| `formats/spl_format.md` | 17,476 | 18,060 | +584 |
| `formats/sst_format.md` | 18,413 | 22,024 | +3,611 |
| `game/game_data_tables.md` | 13,490 | 13,179 | -311 |
| `game/game_object_inventory.md` | 13,933 | 14,165 | +232 |
| `game/gamesi_matrix.md` | 28,052 | 29,706 | +1,654 |
| `game/symbian3rd_camera.md` | 25,672 | 29,527 | +3,855 |
| `game/symbian3rd_enemy.md` | 26,234 | 31,069 | +4,835 |
| `game/symbian3rd_game.md` | 27,765 | 35,393 | +7,628 |
| `game/symbian3rd_gameui.md` | 26,342 | 37,340 | +10,998 |
| `game/symbian3rd_license.md` | 16,278 | 15,299 | -979 |
| `game/symbian3rd_maidbully.md` | 16,001 | 23,246 | +7,245 |
| `game/symbian3rd_mapunits.md` | 17,229 | 19,255 | +2,026 |
| `game/symbian3rd_namedenemies.md` | 16,835 | 23,732 | +6,897 |
| `game/symbian3rd_player.md` | 33,353 | 40,992 | +7,639 |
| `game/symbian3rd_savegame.md` | 10,267 | 9,744 | -523 |
| `game/symbian3rd_specialenemies.md` | 12,028 | 17,541 | +5,513 |
| `game/symbian3rd_triggers.md` | 24,013 | 26,961 | +2,948 |
| `status/human_validation.md` | 60,869 | 18,496 | -42,373 |
| `status/parity/INDEX.md` | 0 | 12,241 | +12,241 |
| `status/parity/P04.md` | 0 | 32,455 | +32,455 |
| `status/parity/P05.md` | 0 | 23,745 | +23,745 |
| `status/parity/P06.md` | 0 | 23,579 | +23,579 |
| `status/parity/P07.md` | 0 | 13,410 | +13,410 |
| `status/parity/P08.md` | 0 | 22,685 | +22,685 |
| `status/parity/P09.md` | 0 | 17,090 | +17,090 |
| `status/parity/P10.md` | 0 | 22,713 | +22,713 |
| `status/parity/P11.md` | 0 | 24,506 | +24,506 |
| `status/parity/P12.md` | 0 | 15,981 | +15,981 |
| `status/parity/P13.md` | 0 | 14,508 | +14,508 |
| `status/parity/P14.md` | 0 | 12,539 | +12,539 |
| `status/parity/P15.md` | 0 | 19,145 | +19,145 |
| `status/parity/P16.md` | 0 | 37,700 | +37,700 |
| `status/parity/P17.md` | 0 | 903 | +903 |
| `status/parity/P18.md` | 0 | 898 | +898 |
| `status/parity/P19.md` | 0 | 2,787 | +2,787 |
| `status/parity/P20.md` | 0 | 1,972 | +1,972 |
| `status/parity/P21.md` | 0 | 1,303 | +1,303 |
| `status/parity/replay.md` | 0 | 2,075 | +2,075 |
| `status/portable_parity_ledger.md` | 484,369 | 0 | -484,369 |
| `status/refactoring_polish_roadmap.md` | 47,740 | 36,899 | -10,841 |
| `status/validation_limits.md` | 1,924 | 2,175 | +251 |
| `status/walkthrough_checklist.md` | 0 | 43,303 | +43,303 |

| **Total** | **1,393,355** | **1,299,339** | **-94,016** |
