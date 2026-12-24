# B02 saved-annotation independent spot-check (66 targets)

## Final verdict

**Final acceptance: 66/66 PASS. Content checks: 66/66 PASS. No content discrepancy beyond modification-token drift was found.**

The correct saved-state criteria are content identity, clean unsaved state, canonical bytes, and zero function creations. All 66 rows now pass those criteria. Exact equality with A2's saved modification token was an overly strict acceptance criterion and has been superseded by the drift analysis below.

Names and complete provenance comments match the manifests/reports. Signatures and body bounds are preserved, with only intended identifier renames. All 66 memory reads match saved bytes and the canonical image. Inline/raw sites remain comment-only, and no functions were created. Fresh decompilation covers all 54 unique function bodies mapped to 56 function-containing targets; 10 raw no-function sites have comments only. No force-decompilation or memory reads were repeated for this final acceptance.

No Ghidra program, documentation, portable source, or shared-ledger edits were made, and no save operation was called.

## Modification-token drift analysis

- A2 saved report: **`1797257493085:30aee2ce:2348`**.
- Initial independent spot-check: **`1797257493085:30aee2ce:2552`**.
- Final live confirmation: **`1797257493085:30aee2ce:2569`**, with **`unsaved_changes=false`**.
- Function count: **2741**, independently confirmed at final acceptance and matching A2.
- Canonical image SHA-256: **`040ef60443cf937f3bd73f403593251a25d91aeb0021df9be69faeaa86123234`**, unchanged and matching A2 and `Raw_Binaries/7days_a320.bin`.
- A2 generic-units validation independently records the same read/analysis advancement from **2348** to **2552**, with **`native_mutation_endpoints_called=0`**, function count 2741, and clean state.

The modification number advances during shared-session read/decompile activity while saved time and content remain unchanged. Requiring exact equality with the historical saved token therefore rejects valid annotations without detecting an edit. The final verdict records the actual live token rather than treating that drift as a content discrepancy.

Evidence: `.agent_work/a320/units/final_validation.json`, `.agent_work/a320/units/end_change_token.json`, `.agent_work/a320/writeback_B02_spotcheck/A3_change_token_acceptance.json`, and `.agent_work/a320/writeback_B02_spotcheck/A3_function_count_acceptance.json`.

## Independent saved-state verification

- Content identity: **66/66 PASS**.
- Clean unsaved state: **PASS** (`unsaved_changes=false` in the live token and every function record).
- Canonical body bytes and image hash: **PASS**.
- Zero function creations: **PASS** (function count 2741; all 23 inline/raw targets retain comments without renames).
- Historical exact-token check: **not applicable**, superseded by the documented read/decompile drift.

## Per-part results

| Part | Targets | Content PASS | Final acceptance |
|---|---:|---:|---:|
| B02 part 1 | 25 | 25 | 25 |
| B02 part 2 | 25 | 25 | 25 |
| B02 part 3 | 16 | 16 | 16 |

All applicable checks were evaluated independently: original-manifest/report consistency; exact live name; exact complete comment and kind; signature and intended-rename scope; body bounds; body bytes and canonical bytes; fresh-decompiled name, successful completion and plate visibility; exact live EOL comments; inline/raw comment-only status; zero function creation; canonical image hash; and clean saved state. Raw no-function rows have no decompilation checks, and EOL visibility is verified from live comment records.

## Per-target results

| ID | Address | Live name | Content | Saved-state criteria | Verdict |
|---|---|---|---|---|---|
| XBB-201 | `0x80a9ef14` | `FUN_80a9eed4` | PASS | PASS | PASS |
| XBB-202 | `0x80a9ef20` | `FUN_80a9eed4` | PASS | PASS | PASS |
| XBB-203 | `0x80a00630` | `S3dFilePak_Dtor` | PASS | PASS | PASS |
| XBB-204 | `0x80a00678` | `S3dFilePak_DeletingDtor` | PASS | PASS | PASS |
| XBB-205 | `0x80a00b90` | `raw-no-function` | PASS | PASS | PASS |
| XBB-206 | `0x80a65350` | `FUN_80a65350` | PASS | PASS | PASS |
| XBB-207 | `0x80ae1440` | `ResManager_DeletingDtor` | PASS | PASS | PASS |
| XBB-208 | `0x80ae5260` | `CollectCacheResourcePointers` | PASS | PASS | PASS |
| XBB-209 | `0x80a70c74` | `ResManager_ReleaseResource` | PASS | PASS | PASS |
| XBB-210 | `0x80a4ab90` | `FUN_80a4ab90` | PASS | PASS | PASS |
| XBB-211 | `0x80a4acc8` | `FUN_80a4acc8` | PASS | PASS | PASS |
| XBB-212 | `0x80ae11f8` | `Resource_VtableDtor` | PASS | PASS | PASS |
| XBB-213 | `0x80a4b6f0` | `FUN_80a4b694` | PASS | PASS | PASS |
| XBB-214 | `0x80a4b6ec` | `FUN_80a4b694` | PASS | PASS | PASS |
| XBB-215 | `0x80a5dc04` | `raw-no-function` | PASS | PASS | PASS |
| XBB-216 | `0x80a5dc0c` | `raw-no-function` | PASS | PASS | PASS |
| XBB-217 | `0x80ae5bc8` | `FUN_80ae5b34` | PASS | PASS | PASS |
| XBB-218 | `0x80a834f4` | `FUN_80a834c0` | PASS | PASS | PASS |
| XBB-219 | `0x80a221f4` | `Texture_Resize` | PASS | PASS | PASS |
| XBB-220 | `0x80a226d8` | `Texture_Reset` | PASS | PASS | PASS |
| XBB-221 | `0x80a5dad0` | `raw-no-function` | PASS | PASS | PASS |
| XBB-225 | `0x80a5db28` | `Stream_DtorHelper` | PASS | PASS | PASS |
| XBB-226 | `0x80a5dbfc` | `raw-no-function` | PASS | PASS | PASS |
| XBB-227 | `0x80a5dcc0` | `InputStream_CtorFromMemory` | PASS | PASS | PASS |
| XBB-230 | `0x80a5de6c` | `InputStream_ReadBool` | PASS | PASS | PASS |
| XBB-231 | `0x80a5deb4` | `InputStream_ReadByte` | PASS | PASS | PASS |
| XBB-232 | `0x80a5e100` | `raw-no-function` | PASS | PASS | PASS |
| XBB-233 | `0x80a5e31c` | `raw-no-function` | PASS | PASS | PASS |
| XBB-234 | `0x80a5e4d0` | `InputStream_ReadBoundsLE` | PASS | PASS | PASS |
| XBB-238 | `0x80a5e9d8` | `OutputStream_WriteBool` | PASS | PASS | PASS |
| XBB-239 | `0x80a5ea7c` | `OutputStream_WriteByte` | PASS | PASS | PASS |
| XBB-240 | `0x80a5ef20` | `OutputStream_WriteVec2LE` | PASS | PASS | PASS |
| XBB-241 | `0x80a5efd4` | `OutputStream_WriteVec4LE` | PASS | PASS | PASS |
| XBB-242 | `0x80a5f04c` | `OutputStream_WriteBoundsLE` | PASS | PASS | PASS |
| XBB-243 | `0x80a5de0c` | `InputDataStream_CtorFromMemory` | PASS | PASS | PASS |
| XBB-245 | `0x80a5e854` | `FUN_80a5e854` | PASS | PASS | PASS |
| XBB-246 | `0x80a5f2ac` | `FUN_80a5f2ac` | PASS | PASS | PASS |
| XBB-247 | `0x80a5e624` | `InputFileStream_CtorDuplicate` | PASS | PASS | PASS |
| XBB-248 | `0x80a5f1d8` | `OutputFileStream_CtorDuplicate` | PASS | PASS | PASS |
| XBB-249 | `0x80a5f3c4` | `OutputFileStream_Dtor` | PASS | PASS | PASS |
| XBB-250 | `0x80a65728` | `FUN_80a65728` | PASS | PASS | PASS |
| XBB-251 | `0x80a5daec` | `raw-no-function` | PASS | PASS | PASS |
| XBB-252 | `0x80a5dd30` | `InputStream_CtorFromMemoryDuplicate` | PASS | PASS | PASS |
| XBB-253 | `0x80a5de3c` | `InputDataStream_CtorFromMemoryDuplicate` | PASS | PASS | PASS |
| XBB-254 | `0x80a5e874` | `raw-no-function` | PASS | PASS | PASS |
| XBB-255 | `0x80ae121c` | `Resource_DeletingDtor` | PASS | PASS | PASS |
| XBB-256 | `0x80ae1288` | `TextureRes_Dtor` | PASS | PASS | PASS |
| XBB-257 | `0x80ae12d4` | `TextureRes_DeletingDtor` | PASS | PASS | PASS |
| XBB-258 | `0x80a6e3a0` | `ObjectRes_Dtor` | PASS | PASS | PASS |
| XBB-259 | `0x80a6e4c8` | `ObjectRes_DeletingDtor` | PASS | PASS | PASS |
| XBB-260 | `0x80a4ad24` | `AudioData_Dtor` | PASS | PASS | PASS |
| XBB-261 | `0x80a4ad80` | `AudioData_DeletingDtor` | PASS | PASS | PASS |
| XBB-262 | `0x80a495ec` | `Animation_Dtor` | PASS | PASS | PASS |
| XBB-263 | `0x80a496e8` | `Animation_DeletingDtor` | PASS | PASS | PASS |
| XBB-264 | `0x80a5db6c` | `Stream_VtableDtor` | PASS | PASS | PASS |
| XBB-265 | `0x80a5dbb0` | `Stream_DeletingDtor` | PASS | PASS | PASS |
| XBB-266 | `0x80ae3510` | `raw-no-function` | PASS | PASS | PASS |
| XBB-267 | `0x80ae3578` | `InputStream_DeletingDtor` | PASS | PASS | PASS |
| XBB-268 | `0x80ae35e8` | `InputDataStream_Dtor` | PASS | PASS | PASS |
| XBB-269 | `0x80ae367c` | `InputDataStream_DeletingDtor` | PASS | PASS | PASS |
| XBB-270 | `0x80ae3718` | `InputFileStream_Dtor` | PASS | PASS | PASS |
| XBB-271 | `0x80ae37d0` | `InputFileStream_DeletingDtor` | PASS | PASS | PASS |
| XBB-272 | `0x80ae3898` | `OutputStream_Dtor` | PASS | PASS | PASS |
| XBB-273 | `0x80ae38dc` | `OutputStream_DeletingDtor` | PASS | PASS | PASS |
| XBB-274 | `0x80a5f454` | `OutputFileStream_DeletingDtor` | PASS | PASS | PASS |
| XBB-277 | `0x80a22478` | `Texture_LoadStxResource` | PASS | PASS | PASS |

## Evidence inventory

- Per-target expected/actual values, checks and drift records: `.agent_work/outbox/A3/B02_writeback_spotcheck.jsonl`
- Final summary: `.agent_work/outbox/A3/B02_writeback_verdict.json`
- Fresh comments: `.agent_work/a320/writeback_B02_spotcheck/A3_comments.json`
- Fresh function metadata: `.agent_work/a320/writeback_B02_spotcheck/A3_functions_001_020.json`, `A3_functions_021_040.json`, `A3_functions_041_060.json`, `A3_functions_061_066.json`
- Fresh decompilation: `.agent_work/a320/writeback_B02_spotcheck/A3_force_decompile_*.json` (54 unique bodies)
- Fresh memory reads: `.agent_work/a320/writeback_B02_spotcheck/A3_bytes_XBB-*.json` (66 targets)
- Live token/count: `.agent_work/a320/writeback_B02_spotcheck/A3_change_token_acceptance.json`, `A3_function_count_acceptance.json`
- Token-drift corroboration: `.agent_work/a320/units/final_validation.json`, `.agent_work/a320/units/end_change_token.json`
- Comparison inputs: `.agent_work/outbox/A2/B02_part{1,2,3}_writeback_manifest.jsonl`, `.agent_work/outbox/A2/mips_B02_part{1,2,3}_writeback.json`, `.agent_work/outbox/A2/mips_B02_part{1,2,3}_writeback.md`, `.agent_work/a320/writeback_B02_final/validation.json`

The final audit confirms 66 PASS rows, no discrepancies, all applicable content checks, per-part totals, existing evidence, 54 decompilation files, 66 memory reads, the current clean token, canonical hash, and B04 part 2 finalization.
