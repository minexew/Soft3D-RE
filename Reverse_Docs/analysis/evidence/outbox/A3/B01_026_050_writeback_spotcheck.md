# B01 XBB-026..050 saved-writeback spot-check

## Verdict

**PASS: 25/25 targets. FAIL: 0/25 targets. Discrepancies: none.**

A3 independently refreshed and re-read every target in `/7days_a320.bin` using the asserted `default`
MIPS variant. All live names and complete provenance plates match the manifest, signatures and bodies are
preserved, fresh decompilation displays the provenance, and the final saved state matches A2's report.
No Ghidra program, documentation, portable source, or shared-ledger edits were made.

## Independent saved-state verification

- Final change token: **`1797245716898:30aee2ce:765`**, exact match.
- `unsaved_changes`: **`false`** in the final token and every target revision.
- Function count: **2741**, confirmed independently by both `get_function_count` and program metadata.
- Program identity: `MIPS:LE:32:default`, little-endian, image base `0x80a00000`, two memory blocks.
- A2's save response reports `success=true`, `saved=true`; A3 did not call save again.

Evidence:

- `.agent_work/a320/writeback_B01_026_050/A3_final_change_token.json`
- `.agent_work/a320/writeback_B01_026_050/A3_final_function_count.json`
- `.agent_work/a320/writeback_B01_026_050/A3_final_metadata.json`
- `.agent_work/a320/writeback_B01_026_050/save_program.json`

## Per-target results

Every target passed all ten checks: exact name; exact full plate; signature preservation except the
intended identifier rename; entry/body bounds; byte-for-byte body preservation; force-decompiled name;
force-decompiled plate visibility; subsequent live decompiled plate visibility; exact final revision; and
clean saved state. C comment markers and line wrapping were normalized only for decompilation visibility;
exact plate equality was separately required without normalization.

| ID | Address | Live name | Result |
|---|---:|---|---|
| XBB-026 | `0x80a6e5f8` | `LoadSojResource` | PASS |
| XBB-027 | `0x80a6e6dc` | `ParseSojModel` | PASS |
| XBB-028 | `0x80a497ec` | `LoadSaiResource` | PASS |
| XBB-029 | `0x80a49904` | `ParseSaiAnimation` | PASS |
| XBB-030 | `0x80ae1328` | `TextureRes_LoadStxResource` | PASS |
| XBB-031 | `0x80a222d4` | `ParseStxTexture` | PASS |
| XBB-032 | `0x80a22594` | `Texture_LoadStxFile` | PASS |
| XBB-033 | `0x80a5dc30` | `Stream_IsEnd` | PASS |
| XBB-034 | `0x80a5dc48` | `Stream_Seek` | PASS |
| XBB-035 | `0x80a5dda0` | `InputStream_Read` | PASS |
| XBB-036 | `0x80a5def8` | `InputStream_ReadInt16LE` | PASS |
| XBB-037 | `0x80a5df48` | `InputStream_ReadInt32LE` | PASS |
| XBB-038 | `0x80a5dfb4` | `InputStream_ReadNarrowStringLE` | PASS |
| XBB-039 | `0x80a5e094` | `InputStream_ReadFixedLE` | PASS |
| XBB-040 | `0x80a5e1d4` | `InputStream_ReadVec3LE` | PASS |
| XBB-041 | `0x80a5e51c` | `InputFileStream_Ctor` | PASS |
| XBB-042 | `0x80a5e894` | `OutputStream_Write` | PASS |
| XBB-043 | `0x80a5e94c` | `OutputStream_Reserve` | PASS |
| XBB-044 | `0x80a5eb24` | `OutputStream_WriteInt16LE` | PASS |
| XBB-045 | `0x80a5ebe0` | `OutputStream_WriteInt32LE` | PASS |
| XBB-046 | `0x80a5ecc0` | `OutputStream_WriteNarrowStringLE` | PASS |
| XBB-047 | `0x80a5ee40` | `OutputStream_WriteFixedLE` | PASS |
| XBB-048 | `0x80a5ef70` | `OutputStream_WriteVec3LE` | PASS |
| XBB-049 | `0x80a5f104` | `OutputFileStream_Ctor` | PASS |
| XBB-050 | `0x80a5f4ec` | `OutputFileStream_Flush` | PASS |

## Evidence inventory

- Per-target rows and complete expected/actual values:
  `.agent_work/outbox/A3/B01_026_050_writeback_spotcheck.jsonl`
- Live functions:
  `.agent_work/a320/writeback_B01_026_050/A3_live_functions_001_020.json` and
  `.agent_work/a320/writeback_B01_026_050/A3_live_functions_021_025.json`
- Fresh decompilation:
  `.agent_work/a320/writeback_B01_026_050/A3_force_decompile_XBB-026.json` through
  `A3_force_decompile_XBB-050.json`
- Independent body bytes:
  `.agent_work/a320/writeback_B01_026_050/A3_live_bytes_XBB-026.json` through
  `A3_live_bytes_XBB-050.json`
- Comparison inputs:
  `.agent_work/outbox/A2/B01_026_050_writeback_manifest.jsonl`,
  `.agent_work/outbox/A2/mips_B01_026_050_writeback.json`, and
  `.agent_work/outbox/A2/mips_B01_026_050_writeback.md`

The final audit parsed all 25 JSONL rows and confirmed every check is true, every discrepancy list is
empty, all cited evidence files exist, and the report contains 25 PASS rows.
