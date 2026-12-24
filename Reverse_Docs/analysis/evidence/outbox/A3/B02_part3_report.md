# B02 part 3 ARM/A320 validation report (16 manifest rows)

## Scope and evidence

All 16 final resolved round-2 correspondences were checked against both instruction streams using the
established worksheet and all twelve MIPS gates. A3 added disassembly for every ARM target and every MIPS
target; the raw InputStream destructor at `0x80ae3510` uses A2's existing dry-run instruction range. No
functions were created and no new decompile round trips were needed (zero per pair, limit three).

No Ghidra program, documentation, portable source, or shared-ledger edits were made.

## Counts

| Result | Count |
|---|---:|
| Validated pair rows | 16 |
| SAME | 16 |
| DELTA / ABI-COSMETIC / REWRITE / PLATFORM / RUNTIME / UNRESOLVED | 0 |
| Direction `n/a` | 16 |
| Direction `unknown` | 0 |
| Portable impact `none` | 16 |
| ARM-document claims CONFIRMED | 16 |
| ARM-document claims CONTRADICTED / NOT-OBSERVABLE | 0 |

Every correspondence is **CONFIRMED** by at least two independent anchors plus semantic checks. No DELTA
was found, so no direction inference was needed.

## Confirmed behavior

- **XBB-260/261 AudioData:** ordinary and deleting destructors free/null PCM at ARM `+0x130` and MIPS
  `+0xb0`, then destroy Resource members; the deleting form additionally deletes the object.
- **XBB-262/263 Animation:** track/morph array cleanup precedes Resource teardown in both forms.
- **XBB-264/265 Stream:** ordinary and deleting destruction free/null the owned buffer at `+0x04`, with
  object deletion only in the deleting form.
- **XBB-266/267 InputStream:** raw ordinary destructor and deleting form perform buffer/Stream teardown
  in the same order. The raw ordinary site at `0x80ae3510` was used without creating a function.
- **XBB-268/269 InputDataStream and XBB-270/271 InputFileStream:** full hierarchy vtable restoration and
  owned-buffer cleanup match; deleting forms add operator delete.
- **XBB-272/273 OutputStream:** ordinary and deleting output-base teardown match.
- **XBB-274 OutputFileStream:** open-flag guarded file/base teardown and final deletion match, with no
  Flush call introduced.
- **XBB-277 Texture archive loading:** Reset, Select/Seek/Tell/Read, allocation and statuses 3/8/4,
  ParseStxTexture, and temporary-buffer cleanup all match. Shared parser behavior and the identical STX
  payload support the correspondence, while status branches and free order are independently confirmed.

All scoped ARM-document claims are **CONFIRMED**. No contradiction or NOT-OBSERVABLE claim was found.

## Proposed portable impact

All 16 rows have **`portable_impact=none`**. No portable change is proposed from these matching destructor
and archive-loading behaviors. Duplicate and raw instruction identities do not require new APIs or
standalone bodies.

## Next steps

No row requires `UNRESOLVED` or `unresolved-with-next-step`. A0 can use these rows when gating exact
name/comment writebacks, keeping inline/raw identities comment-only unless separately approved.

A3 stops here so A0 can plan the 18 unresolved reviews and the geometry validation batch. No further
semantic work was started after this package.

## Package verification

The final audit checked exact shared-ledger fields, ordered manifest IDs and addresses, owner/status,
empty `actions_applied`, every evidence path, all 16 worksheet JSON files, twelve completed MIPS gates per
pair, and ARM/MIPS cache identities and nonempty instruction counts. All checks passed.

Outputs:

- `.agent_work/outbox/A3/B02_part3_verdicts.jsonl`
- `.agent_work/outbox/A3/B02_part3_doc_verdicts.jsonl`
- `.agent_work/outbox/A3/B02_part3_worksheets/` (16 JSON files)
- `.agent_work/outbox/A3/B02_part3_report.md`
- `.agent_work/arm/A3_<arm_addr>.asm.json` for the 16 ARM targets
- `.agent_work/a320/A3_XBB-NNN_<mips_addr>.asm.json` for the 15 normally resolved MIPS targets
- `.agent_work/a320/round2/native/input_stream_dtor_80ae3510.asm.json` for XBB-266 raw evidence
