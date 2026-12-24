# ARM/A320 cross-validation context

## Authority and scope

Read root `AGENTS.md`, `Reverse_Docs/README.md`, and binding `Reverse_Docs/conventions.md` first.
Do not bulk-read `Reverse_Docs/status/` or `Reverse_Docs/Archive/`. Current initial subsystem batch is
resource parsing, FilePak/cache, and streams. Native disassembly outranks decompilation; portable code
and tests supply scenarios, not native semantic authority. ARM remains authoritative for original
behavior. Only A0 edits `Reverse_Docs` and merges `.agent_work/ledger.jsonl`.

## Resource evidence supplied for this mission

- Symbian Chinese archive is temporarily unpacked at `Tools/outdir/` (untracked preservation/analysis
  input). Use it for resource-path, magic, parser, and expected-value anchors; do not modify or clean it.
- A320 archive is `Reversed_Game/src/resources/a320_res_en.spk`. Use it as the Dingoo resource witness.
- The packed Symbian Chinese reference remains `Reversed_Game/src/resources/res.spk`.
- Asset agreement is supporting evidence only; native instructions remain authoritative for body semantics.
- A0 validated both packed layouts (64-byte paths, 68-byte records): A320 has 3216 entries, Symbian 3322.
  All 3322 unpacked Symbian files match packed bytes (zero missing/size/hash mismatches). The archives
  share 2795 normalized paths; 1999 shared payloads are byte-identical. Reusable evidence:
  `.agent_work/reports/resource_asset_anchors.json`, `a320_spk_manifest.tsv`, `symbian_spk_manifest.tsv`.
  A320 SHA-256 is `5266e08db5325151c1b5b8f06d727a90814ad2ac0e64302b35b2e1df0f1340f3`;
  Symbian SHA-256 is `37b0b7645b80c8b55ff8e9aebe7d7ff1069a82a3d5ee1d2d84ac3d27b4448b02`.

## Programs (always pass `program=`)

| Side | MCP project path | Display name | Language | Endian | Image base | Functions | Symbols |
|---|---|---|---|---|---:|---:|---:|
| ARM | `/7days.bin` | `out.bin` | `ARM:LE:32:v5t` | little | `0x00008000` | 3935 | 31204 |
| A320 | `/7days_a320.bin` | `7days_a320.bin` | `MIPS:LE:32:default` | little | `0x80a00000` | 2741 | 22492 |

Ghidra instance: project `7Days`, PID 9021, TCP `http://127.0.0.1:8089`, bridge 7.1.0. Two programs are
open. ARM was current at setup, but current context must never be inferred or relied upon. Both use the
single byte-addressed `ram` space. Both language queries report `variant_ambiguous=true` because the
processor has multiple possible variants; the loaded decoders are ARM v5t and ordinary MIPS32 LE with
MIPS16e support (`default`), respectively. Do not change variants. Inspect mode/encoding at ambiguous
bodies. A320 target is JZ4740 with no FPU; soft-float and other compiler helpers are RUNTIME.

Compiler option is `unknown` in both programs; no GCC/GNU compiler-identification strings were found in
the initial defined-string searches. A320 RTTI, vtables, imports, string xrefs, and code idioms must
supply further compiler hints.

## Address verification

ARM addresses are corrected native offsets. The loaded image base is `0x8000`, already accounted for;
never add it again. Verified live: `Scene_LoadSave` resolves at `0x0002f864`, body end `0x0002ff23`.
For raw-file indexing beneath a rebased symbol, subtract `0x8000`; relocation-dump offsets themselves
follow `symbian3rd_relocations.md` and are not rebased a second time.

A320 addresses are Ghidra virtual addresses as loaded: `VA = 0x80a00000 + raw_file_offset`. Raw size is
`0x139ce0`; BSS is `0x80b39ce0..0x80b4426f`, memory end exclusive `0x80b44270`. Live metadata reports
two blocks and total memory size 1327728 bytes. An uninitialized-BSS read has no byte data, as expected.
Named live functions: `A320_RuntimeEntry` `0x80ad6a20`, `AppMain` `0x80ad6b1c`, `A320_GameMain`
`0x80a003e8`. The program-entry-point listing only names `0x80a00000`; use the documented CCDL entry and
exports, not that incomplete listing, as the startup map. A3 independently validated raw-byte mapping,
BSS bounds, AppMain's ten-attempt flow, PC+8 call returns, and ordinary MIPS32 delay-slot lifting for
these cached startup bodies; see `.agent_work/outbox/A3/validator_readiness.md`. This is not a
whole-image MIPS16/microMIPS exclusion.

ARM SHA-256 in program metadata: `9d2f4701d43e3d107edae733d8a9a5a8ba091f42b98edd109a097aee38265d38`.
A320 SHA-256: `040ef60443cf937f3bd73f403593251a25d91aeb0021df9be69faeaa86123234`, matching the
canonical December 17 image in `analysis/a320_entry_point_analysis.md`.

## MCP map

The server exposes 215 grouped tools plus static bridge tools. Loaded default groups include `function`,
`listing`, and `program`. `get_functions` replaces the absent `decompile_function`; `force_decompile`
refreshes decompilation. `disassemble_function`, `find_functions`, `search_strings`, metadata, memory,
and save tools are callable. `comment`, `datatype`, `symbol`, `xref`, `analysis`, and `documentation`
groups can be loaded with `load_tool_group` when needed. Always use exact tool names and reload tool
definitions after a group load. Prefer bounded/bulk queries; do not request unlimited whole-program
decompilation.

## Artifact protocol and resume

- ARM cache: `.agent_work/arm/`; A320 cache: `.agent_work/a320/`.
- Role proposals: `.agent_work/outbox/A1` through `A5`; reports: `.agent_work/reports/`.
- Shared rules: `.agent_work/mission_rules.md`; A0-owned ledger: `.agent_work/ledger.jsonl`.
- Pass cache/proposal paths between roles, not native-output blobs. Every native assertion needs an
  evidence path plus both addresses when it concerns a pair.
- P0 portable baseline recorded: default Debug/SDL configuration, 46/46 CTest tests passed, zero failed
  or skipped, 103.17 s. Logs and configuration: `.agent_work/outbox/A5/baseline.md`, `configure.log`,
  `build.log`, `ctest.log`. Resource/test ownership: `.agent_work/outbox/A5/resource_oracle_map.md`.
  XBB-041 Tell-failure fix/regression is verified: fresh default 46/46 and focused stream pass in every
  variant; core/STDIO/math/WAR/ASan suites are green. Alternate 32/36 has 14 unrelated real-fixture
  failures (64/68 archive through 32/36 reader); details `.agent_work/outbox/A5/tell_failure_fix.md`.
  P1 starts with resource/FilePak/cache/stream correspondences; no bulk pairwise decompilation.
- Current ledger checkpoint: 200 rows. XBB-001..050 are A2 core mappings with A1 ARM evidence overlays,
  all UNRESOLVED pending A3 semantics; XBB-051..200 are A4 platform/runtime interface rows (128 PLATFORM,
  21 RUNTIME, one UNRESOLVED XBB-141). A2 round 2 covers the 49 unmatched ARM claims in
  `.agent_work/outbox/A2/arm_unmatched_after_A2_round1.jsonl`; A3 validates XBB-001..025.
- A3 validated XBB-001..025: 14 SAME, nine DELTA, two PLATFORM; all CONFIRMED with completed MIPS gates.
  Directions for all nine DELTA rows remain unknown. Owning-document corrections are applied for cache
  layout, invalid-type flow, SPK language/layout wording, and canonical A320 low-first SAU. A1 is gated
  ARM errata attempt aborted before save after two partial unsaved field removals; A1 is restoring the
  exact saved baseline, then applying only validated comments E002/E003. Struct edits await a revised
  modify/resize manifest. MIPS name/comment manifest for XBB-001..025 awaits A2.
- MIPS B01 XBB-001..025 names/provenance comments saved and independently A3-spotchecked 25/25. Second
  batch XBB-026..050 saved at revision 1797245716898:30aee2ce:765; A3 spotcheck is running.
  invalid-type/cache comments and ResourceCacheNode same-size type correction are saved. Resource/AudioData
  type relocation is blocked pending an explicit all-user migration; originals remain. Writeback evidence
  and revisions are in `.agent_work/reports/writeback.log`.
- B01 XBB-026..050 is also validated: 12 SAME, 13 DELTA. All first-round 50 pairs now have CONFIRMED
  correspondences and final semantic classes. Stream failure-state docs and parity rows are corrected;
  B01_026_050 writeback manifest awaits A2 after geometry mapping.
- B03 part 1 validated 24 pairs: 21 SAME, one REWRITE (FixedMultiply post-fold mask), two DELTA
  (variable-shift counts 32..255), and XBB-295 FixedDivide UNRESOLVED pending helper comparison. Portable
  impact is version-delta; A5 is checking ARM-derived test expectations. See
  `.agent_work/reports/B03_part1_validation_merge.md`. A5 added ARM-derived FixedMultiply tests for
  INT32_MIN*0x10000 and 46341^2; existing shift tests already cover the delta. soft3d_math and fresh
  default 46/46 pass; production arithmetic is unchanged.
- B03 geometry now has all 77 unique roots mapped. Through parts 1–4/divide, 73 have final classes and
  four ABS candidates are being validated. XBB-363 ReciprocalQuarter alone remains unresolved at the
  external ARM zero-divisor boundary. FixedDivide is a confirmed soft-float REWRITE; A320 arithmetic
  differences are documented in `engine/soft3d_geometry.md`. See `.agent_work/reports/B03_final_merge.md`.
  AxesMatrix and both negative-depth variants are mapped; FixedEqual/ExpandRgb565/Vec2Length/Vec2Dot
  remain open. SDT XBB-352..362 has ten resolved and one unresolved XBB-357; A320 compact parsing starts
  at input+4 and has no sound-table initialization, but no explicit soundCount=0 store. See
  `.agent_work/reports/SDT_gap_merge.md`.
  XBB-285..351 are A1-curated roots, XBB-363..372 are A2-only supplements; SDT is XBB-352..362.
  Exact sine/tangent/reciprocal tables match on ARM/A320/portable. See `.agent_work/reports/B03_geometry_merge.md`.
  A3 is validating B02 round-2 pairs in parts; A1 is curating the ten geometry supplements.
- ARM six stream failure-state comments are saved at revision 1797243878478:f9cca9e6:230 with clean state.
- B02 round 2 merged XBB-201..284 (84 rows). The 99-body curated initial resource scope now has 90
  resolved correspondences and nine explicit UNRESOLVED rows (90.91% resolved, 100% triaged); 66 new
  resolved pairs await A3 plus 18 absence/unresolved reviews. See `.agent_work/reports/B02_round2_merge.md`.
- SDT validated ten pairs: four REWRITE, four DELTA, two SAME; XBB-357 remains UNRESOLVED. A320 compact
  grammar and GameState content/index differences are documented in `formats/sdt_format.md`,
  `symbian3rd_audio.md`, and `gameengine_api.md`. B03 part 2 added three accumulation REWRITE rows;
  ReciprocalQuarter remains unresolved only at external zero division. See
  `.agent_work/reports/SDT_validation_merge.md` and `B03_part2_validation_merge.md`.
- B02 all 66 annotations are saved at final revision 1797257493085:30aee2ce:2348; A3 content checks pass
  66/66. Live revision 2552 is read/decompile token drift with clean state and identical bytes, not an edit;
  A3 is finalizing acceptance. ABS validated all 12 (ten SAME/two DELTA). B04 part 1 validated 25 (20
  SAME/three DELTA/two REWRITE); part 2 is also merged (22 SAME/two DELTA/one REWRITE), with XBB-403
  conflict independently resolved. A1/A2 presentation work resumed from checkpoints after tool failures.
  See `.agent_work/reports/ABS_B04_merge.md`.
- Raster portable fixes verified: clipping order, path-specific intensity clamps, unmasked selectors
  27/29 and blend selector formula. Edge behavior was confirmed already correct and pinned by regression.
  Focused/default/core/STDIO/math/WAR/ASan suites green; alternate retains 14 unrelated fixture failures,
  soft3d_raster passes. P20-A02/A05 are corrected; P20-A08 remains intentional safety. Evidence:
  `.agent_work/outbox/A5/raster_fix_final.md`.
- B06 added 49 new presentation pairs (XBB-474..522) and reuses XBB-312's existing Twist expansion
  verdict. All 50 are now validated: 23 SAME/17 DELTA/ten REWRITE. Linear RGB565 presenters, lifecycle/
  orientation differences, history changes, and DrawFPS slot +0x3c with A320 empty-call are documented in
  `symbian3rd_shaders.md` and `gameengine_api.md`. B06 writeback manifests are ready. A3 is validating the
  20 supplemental unit mappings plus XBB-549; A2 is mapping 13 blitter bodies.
- B05 added 50 generic-unit ARM claims as XBB-424..473, all validated (41 SAME/eight DELTA/one
  ABI-COSMETIC). Supplemental XBB-536..556 has 20 resolved mappings and XBB-549 StateMachine_Player_Ctor
  unresolved. Start/target navigation bounds interpretation is independently confirmed. Thirteen blitter
  rows XBB-523..535 await A2 mapping; B06 presentation validation is running.
  proposed 42 SAME/eight DELTA classes. Proposed deltas: persistence encoding, three-slot visual setters,
  shadow-trace start. A3 manifests B05_part1/2 are ready. B06 presentation mapping/curation has started
  with a 50-body target, excluding A4's completed platform lifecycle scope.
- B04 added 50 explicitly unpaired ARM raster/renderer claims as XBB-373..422. A1 confirmed five
  documentation errata now corrected in `symbian3rd_raster.md`: screen order, intensity clamp fields,
  edge-error step, test-only depth thresholds, and ordinary emitter negative-intensity clamp. A2 mapping
  and A5 portable review are running; descriptor table has 100 slots/96 targets/800 bytes.
- Merge reports: `.agent_work/reports/B01_merge.md` and `A1_A4_merge.md`. Native writeback status is
  tracked in `.agent_work/reports/writeback.log` and role applied reports.
- Cold resume: read this sheet, mission rules, ledger, latest role outbox files, and cached native dumps.
