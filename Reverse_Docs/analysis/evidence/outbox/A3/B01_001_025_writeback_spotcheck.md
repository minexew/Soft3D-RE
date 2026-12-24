# B01 MIPS saved-writeback spot-check

## Verdict

**PASS: 25/25 targets. FAIL: 0/25 targets. Discrepancies: none.**

A3 independently refreshed and re-read every target in `/7days_a320.bin` using the asserted `default`
MIPS variant. The completed A2 writeback is accepted: all names and provenance plates match the manifest,
signatures and function bodies are preserved, fresh decompilation displays the provenance, and the saved
program state matches A2's report.

No Ghidra program, documentation, portable source, or shared-ledger edits were made during this check.

## Independent saved-state verification

- Final change token: **`1797236933471:30aee2ce:520`**, exact match.
- `unsaved_changes`: **`false`** in the independent final token and every target's function revision.
- Function count: **2741**, unchanged and confirmed independently by both `get_function_count` and program
  metadata.
- Program identity: `MIPS:LE:32:default`, little-endian, image base `0x80a00000`, two memory blocks.
- A2's save response also reports `success=true`, `saved=true`; A3 did not call save again.

Evidence:

- `.agent_work/a320/writeback_B01_001_025/A3_final_change_token.json`
- `.agent_work/a320/writeback_B01_001_025/A3_final_function_count.json`
- `.agent_work/a320/writeback_B01_001_025/A3_final_metadata.json`
- `.agent_work/a320/writeback_B01_001_025/save_program.json`

## Per-target results

Every target passed all of these checks:

1. Live function name exactly equals `proposed_name`.
2. Live `plate_comment` exactly equals the complete manifest `comment`, including ARM address, confidence,
   anchors, A3 classification, and XBB ID.
3. Signature equals the preflight signature with only the function identifier changed to the proposed name;
   return type, calling convention, parameter types, and parameter order are preserved.
4. Entry point, body start, and body end equal the preflight values.
5. Independently read body bytes equal the complete preflight byte sequence.
6. A fresh `force_decompile` resolved the expected name and displayed the provenance comment.
7. A subsequent live `get_functions` response contained the exact plate and displayed it in decompiled code.
8. Function revision equals the final saved token with no unsaved changes.

For visibility checks only, C comment markers and line wrapping were normalized before substring
comparison. Exact plate equality was separately required without normalization.

| ID | Address | Live name | Result |
|---|---:|---|---|
| XBB-001 | `0x80a0059c` | `S3dFilePak_Ctor` | PASS |
| XBB-002 | `0x80a006c8` | `S3dFilePak_Open` | PASS |
| XBB-003 | `0x80a00844` | `S3dFilePak_Close` | PASS |
| XBB-004 | `0x80a00890` | `S3dFilePak_Select` | PASS |
| XBB-005 | `0x80a00a04` | `S3dFilePak_Seek` | PASS |
| XBB-006 | `0x80a00a90` | `S3dFilePak_Tell` | PASS |
| XBB-007 | `0x80a00ab4` | `S3dFilePak_Read` | PASS |
| XBB-008 | `0x80a00b98` | `S3dFilePak_SetEngine` | PASS |
| XBB-009 | `0x80a70770` | `ResManager_GetResource` | PASS |
| XBB-010 | `0x80a70c30` | `ResManager_ReleaseResource` | PASS |
| XBB-011 | `0x80a70b7c` | `ResManager_ClearCache` | PASS |
| XBB-012 | `0x80a70cc0` | `Resource_Initialize` | PASS |
| XBB-013 | `0x80ae124c` | `Resource_SetEngine` | PASS |
| XBB-014 | `0x80ae1344` | `TextureRes_SetEngine` | PASS |
| XBB-015 | `0x80ae41c8` | `ResourceCache_Ctor` | PASS |
| XBB-016 | `0x80ae19bc` | `ResourceCache_Dtor` | PASS |
| XBB-017 | `0x80ae4fa0` | `ResourceCache_Find` | PASS |
| XBB-018 | `0x80ae5034` | `ResourceCache_Remove` | PASS |
| XBB-019 | `0x80ae50d4` | `ResourceCache_Insert` | PASS |
| XBB-020 | `0x80ae19f8` | `ResourceCache_ClearNodes` | PASS |
| XBB-021 | `0x80ae1a88` | `ResourceCache_DeleteNode` | PASS |
| XBB-022 | `0x80ae5374` | `ResourceCache_Hash` | PASS |
| XBB-023 | `0x80ae13a0` | `ResManager_Dtor` | PASS |
| XBB-024 | `0x80a4ade4` | `LoadSauResource` | PASS |
| XBB-025 | `0x80a4af20` | `DecodeSauAdpcm` | PASS |

## Evidence inventory

Per-target machine-readable rows and complete expected/actual values:

- `.agent_work/outbox/A3/B01_001_025_writeback_spotcheck.jsonl`

Independent live responses:

- `.agent_work/a320/writeback_B01_001_025/A3_live_functions_001_020.json`
- `.agent_work/a320/writeback_B01_001_025/A3_live_functions_021_025.json`
- `.agent_work/a320/writeback_B01_001_025/A3_force_decompile_XBB-001.json` through
  `A3_force_decompile_XBB-025.json`
- `.agent_work/a320/writeback_B01_001_025/A3_live_bytes_XBB-001.json` through
  `A3_live_bytes_XBB-025.json`

Comparison inputs:

- `.agent_work/outbox/A2/B01_001_025_writeback_manifest.jsonl`
- `.agent_work/outbox/A2/mips_B01_001_025_writeback.json`
- `.agent_work/outbox/A2/mips_B01_001_025_writeback.md`

The final audit parsed all 25 JSONL rows and confirmed every check is true, every discrepancy list is
empty, all cited evidence files exist, and the report contains 25 PASS rows.
