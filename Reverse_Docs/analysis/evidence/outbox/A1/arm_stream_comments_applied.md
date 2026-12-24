# A1 stream comment-only errata result

## Applied and saved

**Applied plate comments: 6 of 6. Saves: 1. Status: saved successfully.**

The initial token was `1797237795372:f9cca9e6:211` with `unsaved_changes=false`. All six current comments and signatures matched `arm_errata_writeback_manifest.json` and A3's `B01_026_050_report.md` before any edit. All six dry-runs passed with only the pre-existing plate-section warnings.

Applied exactly:

1. **A1-E-010 — Stream_CtorSize** at `0x00117298`: corrects the cursor initialization statement. The constructor writes no `nPosition`; nonpositive size also leaves `pBuffer` untouched. Token after apply: `1797237795372:f9cca9e6:224`.
2. **A1-E-011 — InputFileStream_Ctor** at `0x0011851c`: records open/tell state, retained `size=-1` on Tell failure and `GetSize=-2`, with buffer/cursor left unwritten. Token after apply: `1797237795372:f9cca9e6:225`.
3. **A1-E-012 — InputFileStream_CtorDuplicate** at `0x001183ac`: applies the same statically established failure-state qualification. Token after apply: `1797237795372:f9cca9e6:226`.
4. **A1-E-013 — OutputFileStream_Ctor** at `0x001197c8`: records deletion and nulling of `pFile` on open failure while preserving the complete ordinary-body boundary and false-interior-function notes. Token after apply: `1797237795372:f9cca9e6:227`.
5. **A1-E-014 — OutputFileStream_CtorDuplicate** at `0x00119654`: records the same failure cleanup as the primary. Token after apply: `1797237795372:f9cca9e6:228`.
6. **A1-E-015 — OutputFileStream_Flush** at `0x00119cc4`: preserves non-null sentinel-size writes and ignored write result, while correcting failed-open behavior to the null-IO status-3 path. Token after apply: `1797237795372:f9cca9e6:229`.

Every comment and signature read back exactly as proposed. Fresh ARM v5t decompilation was forced for all six functions before saving. No deterministic result was asserted for uninitialized fields, and descriptor ownership was not inferred beyond the proven no-close-call control flow.

`save_program(program=/7days.bin)` succeeded once. Final token is `1797243878478:f9cca9e6:230` with **`unsaved_changes=false`**.

No structs, prototypes, names, flow, Resource/AudioData types, other comments, docs, ledger, source, MIPS, or previous reports were edited. No aborted or partial state remains.

## Evidence caches

- `.agent_work/arm/stream_comments_applied/preflight_change_token.json`
- `.agent_work/arm/stream_comments_applied/preflight_functions.json`
- `.agent_work/arm/stream_comments_applied/saved_change_token.json`
- `.agent_work/arm/stream_comments_applied/saved_functions.json`

Detailed operation tokens and per-entry readbacks are in `arm_stream_comments_applied.json`.
