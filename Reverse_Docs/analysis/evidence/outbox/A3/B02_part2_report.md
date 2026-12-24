# B02 part 2 ARM/A320 validation report (25 manifest rows)

## Scope and evidence

All 25 resolved part-2 correspondences were checked against both instruction streams using the
established worksheet and all twelve MIPS gates. Existing A1/A2/A3 caches were reused; A3 added five
missing ARM destructor disassemblies and the required containing MIPS bodies. Raw uncalled sites use A2's
dry-run instruction ranges. No functions were created and no new decompile round trips were needed (zero
per pair, limit three).

No Ghidra program, documentation, portable source, or shared-ledger edits were made.

## Counts

| Result | Count |
|---|---:|
| Validated pair rows | 25 |
| SAME | 14 |
| DELTA | 11 |
| ABI-COSMETIC / REWRITE / PLATFORM / RUNTIME / UNRESOLVED | 0 |
| Direction `unknown` | 11 |
| Direction `n/a` | 14 |
| Portable impact `none` | 14 |
| Portable impact `version-delta` | 11 |
| ARM-document claims CONFIRMED | 25 |
| ARM-document claims CONTRADICTED / NOT-OBSERVABLE | 0 |

All correspondences are CONFIRMED by at least two anchors plus semantic checks. XBB-246 was upgraded from
PROBABLE after checking the base constructor call and final vtable. Every DELTA has a pinpointed change
and cached dual-side instruction evidence; all directions remain `unknown` absent chronology.

DELTA rows: XBB-232, 233, 234, 240, 241, 242, 243, 247, 248, 252, and 253.
All other rows are SAME.

## Confirmed delta groups

### Little-endian scalar/vector stream serialization

- **XBB-232 ReadVec2:** MIPS reads X then Y little-endian in two inlined bodies; ARM calls ReadFixedBE in
  the same order with the same first-error propagation. Raw body `0x80a5e100..0x80a5e1d0` versus ARM
  `0x0011812c/0x0011815c`.
- **XBB-233 ReadVec4:** four LE component bodies match BE order and early failure, not four standalone
  functions. Raw body `0x80a5e31c..0x80a5e4cc` versus ARM calls at
  `0x00118264/0x00118294/0x001182c4/0x001182f4`.
- **XBB-234 ReadBounds:** minimum and maximum remain ordered with first-error propagation; both are LE on
  MIPS and BE on ARM. MIPS calls `0x80a5e4e4/0x80a5e4f8`, ARM calls `0x00118348/0x00118378`.
- **XBB-240 WriteVec2:** ordered LE writes versus BE writes at MIPS `0x80a5ef38/0x80a5ef4c` and ARM
  `0x00119394/0x001193cc`.
- **XBB-241 WriteVec4:** four ordered LE writes versus BE writes at MIPS
  `0x80a5efec/0x80a5f000/0x80a5f014/0x80a5f028` and ARM
  `0x001194f4/0x0011952c/0x00119564/0x0011959c`.
- **XBB-242 WriteBounds:** six LE fixed writes in two groups preserve min/max order and first-error
  propagation. MIPS `0x80a5f06c..0x80a5f0e4` versus ARM `0x001195f0/0x00119620`.

These are versioned serialization differences. They do not imply that LE is a fix or a newer implementation.

### Deterministic initialization

- **XBB-243 InputDataStream_CtorFromMemory:** MIPS base `0x80a5dcc0` explicitly stores buffer=0 and
  cursor=0 at `0x80a5dce0/0x80a5dce4`; ARM raw base `0x001174b8` has no size-zero initialization. Final
  InputDataStream vtable installation and positive-size copy match.
- **XBB-247 duplicate InputFileStream_Ctor:** the duplicate independently uses a narrow path and the same
  zero-initializing base. ARM duplicate `0x001183ac` and primary `0x0011851c` leave raw base fields
  untouched; both sides store Tell `-1` before closing, so this is not a new Tell-status delta.
- **XBB-252 duplicate InputStream_CtorFromMemory:** duplicate `0x80a5dd30` repeats the explicit
  buffer/cursor zero stores at `0x80a5dd50/0x80a5dd54`; ARM `0x001174b8` leaves both untouched at size
  zero. Positive-size copy is unchanged.
- **XBB-253 duplicate InputDataStream_CtorFromMemory:** duplicate `0x80a5de3c` invokes the same
  zero-initializing base before the final vtable store; ARM `0x00117b34` invokes the raw base without
  size-zero initialization.

These initialization differences are implementation/version evidence with `direction=unknown`, not proof
of a newer fix.

### Narrow path only

**XBB-248 duplicate OutputFileStream_Ctor** uses a narrow path, but its open-failure behavior is unchanged:
MIPS `0x80a5f268..0x80a5f28c` clears the open flag, invokes the deleting destructor and nulls `pFile`;
ARM duplicate `0x00119654` does the same at `0x00119730..0x0011977c`. Failed-open Flush therefore returns
3 on both. The stale failed-open-write rationale is not a pair delta.

## SAME behavior highlights

- XBB-231/238/239 preserve raw byte reads and direct incoming-byte writes, sentinel bounds and cursor/size
  updates. WriteBool does not normalize its argument.
- XBB-245/251/254 preserve complete OutputStream default construction, including capacity zero. XBB-246
  is the fieldless OutputDataStream default sequence inlined into OutputFileStream construction, not a
  standalone constructor rename.
- XBB-249 closes/deletes an open IO owner and destroys the output base without calling Flush.
- XBB-250 independently repeats the complete inlined ResManager construction: `0x70`, four `0x100` cache
  constructors, and FilePak `+0x28` at `0x80a65850..0x80a65890`.
- XBB-255..259 preserve Resource/TextureRes/ObjectRes ordinary and deleting destruction order. Embedded
  Texture `+0x12c` maps to `+0xac`, and material/surface arrays are destroyed before Resource members.

## Documentation verdicts

All 25 scoped ARM-document claims are **CONFIRMED**. The corrected stream failure-state documentation is
consistent with the instructions. No new contradiction or NOT-OBSERVABLE claim was found.

## Proposed portable impact

- **`none` (14 rows):** no portable change is proposed from SAME behavior. Inline/raw identities do not
  require new standalone APIs or bodies.
- **`version-delta` (11 rows):** document LE stream serialization, deterministic initialization, and the
  narrow InputFileStream/OutputFileStream paths as A320 differences. Do not assign newer direction or
  promote them to ARM bugfixes.
- Preserve the distinction between narrow-path-only OutputFileStream construction and genuinely different
  initialization behavior. Failed-open cleanup and no-Flush destruction should remain SAME rather than
  being inferred from stale prose.

## Next steps

No row requires `UNRESOLVED` or `unresolved-with-next-step`. Follow-up is limited to:

1. A0 should gate any naming/comment writeback using these validated classes and `unknown` directions,
   keeping inline/raw identities comment-only unless separately approved.
2. Preserve the primary/duplicate evidence links for InputFileStream and OutputFileStream so later batches
   do not reintroduce the rejected failed-open-delta rationale.
3. Chronology remains open for all 11 DELTA rows; no newer direction is established by these instructions.

## Package verification

The final audit checked exact shared-ledger fields, ordered manifest IDs and addresses, owner/status,
empty `actions_applied`, every evidence path, all 25 worksheet JSON files, twelve completed MIPS gates per
pair, and required dual-side DELTA evidence. Raw bodies were checked without function creation. All checks
passed.

Outputs:

- `.agent_work/outbox/A3/B02_part2_verdicts.jsonl`
- `.agent_work/outbox/A3/B02_part2_doc_verdicts.jsonl`
- `.agent_work/outbox/A3/B02_part2_worksheets/` (25 JSON files)
- `.agent_work/outbox/A3/B02_part2_report.md`
- `.agent_work/arm/A3_0000f420.asm.json`
- `.agent_work/arm/A3_0000f8a8.asm.json`
- `.agent_work/arm/A3_0000f92c.asm.json`
- `.agent_work/arm/A3_000e7e28.asm.json`
- `.agent_work/arm/A3_000e7fe0.asm.json`
- Other target-specific `.agent_work/a320/A3_XBB-NNN_<mips_addr>.asm.json` and cited raw caches.
