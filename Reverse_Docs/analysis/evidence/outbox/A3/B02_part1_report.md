# B02 part 1 ARM/A320 validation report (25 manifest rows)

## Scope and evidence

All 25 resolved round-2 correspondences were checked against both instruction streams using the
established worksheet and all twelve MIPS gates. Existing A1/A2 caches were reused; A3 added containing
body disassembly for ordinary and inlined targets plus role-prefixed raw-body caches for five uncalled
accessors outside Ghidra's function map. No new decompile round trips were needed (zero per pair, limit
three). No functions were created, and `_Inlined` identities are recorded as instruction sites rather than
standalone bodies.

ARM production Resource/AudioData types were not used as native layout authority. No Ghidra program,
documentation, portable source, or shared-ledger edits were made.

## Counts

| Result | Count |
|---|---:|
| Validated pair rows | 25 |
| SAME | 22 |
| DELTA | 3 |
| ABI-COSMETIC / REWRITE / PLATFORM / RUNTIME / UNRESOLVED | 0 |
| Direction `unknown` | 3 |
| Direction `n/a` | 22 |
| Portable impact `none` | 22 |
| Portable impact `version-delta` | 3 |
| ARM-document claims CONFIRMED | 25 |
| ARM-document claims CONTRADICTED / NOT-OBSERVABLE | 0 |

Every correspondence is **CONFIRMED** by at least two independent anchors plus semantic checks. Each DELTA
has a pinpointed change and cached dual-side instruction evidence. Directions remain `unknown` because no
chronology evidence was supplied.

DELTA rows are XBB-210, XBB-215, and XBB-227. All other manifest rows are SAME.

## Manifest mapping note

The assignment text associates `A2-R-065`/`Stream_GetSize` with “XBB-206,” but the supplied manifest maps
that source proposal to **XBB-215**. **XBB-206 is `ResManager_Ctor_Inlined`.** Both were independently
validated according to the manifest IDs: XBB-206 is SAME, and the raw-size DELTA is XBB-215.

## Confirmed deltas

### XBB-210 — Resource construction layout and trailing-word initialization

ARM `Resource_Ctor` clears 128/64/64 bytes at path/name/directory `+0x28/+0xa8/+0xe8` and stores zero to
the trailing word at `+0x128` (`0x0000f104..0x0000f144`). The inlined MIPS constructor instead clears
`0x40/0x20/0x20` at `+0x28/+0x68/+0x88` (`0x80a4abd8..0x80a4ac04`), matching the established narrow
Resource layout.

The full `0x80a4ab90` listing contains **no store to trailing `+0xa8`**. Its later `+0xac/+0xb0` writes
are AudioData sample-count/PCM fields. The independently fetched sibling constructor `0x80a4ac2c` has the
same stores and omission. A2's proposed note that `+0xa8` is cleared is therefore not supported by the
instruction evidence. The pair is DELTA with `direction=unknown`; no value for the unwritten field is
inferred.

### XBB-215 — Stream_GetSize returns raw stored size on MIPS

ARM `Stream_GetSize` loads `size` and subtracts one at `0x00117754..0x00117758`. The complete MIPS
accessor is only:

```text
0x80a5dc04  jr ra
0x80a5dc08  _lw v0,+0x08(a0)   // delay slot; no subtraction
```

MIPS therefore returns raw stored size, not `size-1`. This is an observed caller-visible DELTA with
`direction=unknown`. The instruction body is uncalled and outside the current Ghidra function map, so the
raw dry-run cache is used without creating a function.

### XBB-227 — deterministic InputStream initialization

ARM `Stream_CtorFromMemory` (`0x001174b8`) stores sentinel-inclusive size and performs positive-only
allocation/copy, but has no buffer/cursor initialization on the nonpositive path. `InputStream` delegates
to it at `0x00117914`.

MIPS `0x80a5dcc0` explicitly executes:

```text
0x80a5dce0  sw zero,+0x04(a0)   // buffer = 0
0x80a5dce4  sw zero,+0x0c(a0)   // cursor = 0
```

Those stores precede the size guard. Positive-size allocation/copy and stored-size semantics match, but
size-zero initialization is a confirmed DELTA with `direction=unknown`.

## SAME behavior highlights

- XBB-201/202 confirm manager+0x28 and streaming Open inline call sites, including `a2=0` in the delay
  slot. They are not containing-function renames.
- XBB-203/204/207 preserve ordinary and deleting FilePak/manager destruction order. XBB-205 returns the
  signed16 entry count through a raw two-instruction body.
- XBB-206 contains the complete manager construction inline: allocation `0x70`, four `0x100`-bucket cache
  constructors and FilePak at `+0x28`. It is SAME.
- XBB-208 collects resource pointers from node+0x100, while XBB-209 inlines Resource path+0x28 into
  ReleaseResource. The corrected cache-node layout does not change resource/next offsets.
- XBB-211/212 review duplicate ordinary Resource destructor forms separately; neither is promoted to a new
  standalone inline function.
- XBB-213/214 map ARM PCM fields `+0x12c/+0x130` to MIPS `+0xac/+0xb0` as inline mixer argument loads.
  Identical SAU data was supporting input evidence only.
- XBB-216 preserves `buffer != null || size == 0` validity. XBB-217/218 map Resource directory/name
  getters to narrow serialization fields `+0x88/+0x68`.
- XBB-219 confirms Reset, depth-only `newType`, retained STX type, size+4 allocation, aligned pixels and
  `GetPow2(width)`. XBB-220 confirms exact Reset stores and retained aligned-pixel, size, type, palette
  and transparency fields.
- XBB-221/225/226 preserve default initialization, owned-buffer teardown and raw buffer access.
  XBB-230 preserves byte-to-boolean normalization and sentinel/cursor behavior.

## Documentation verdicts

All 25 scoped ARM-document claims are **CONFIRMED**. No active-document contradiction or NOT-OBSERVABLE
claim was found. The XBB-210 correction concerns A2's proposed note, not the ARM document: the ARM
zero-initialization statement itself is confirmed by ARM instructions.

## Proposed portable impact

- **`none` (22 rows):** no portable change is proposed from SAME behavior. Texture Reset/Resize retain
  their existing native semantics, and inline identities do not require new APIs or function bodies.
- **`version-delta` (3 rows):** document the narrow Resource layout and missing trailing-word store,
  raw-size accessor, and deterministic size-zero initialization as A320 differences. Do not assign newer
  direction or promote them to ARM bugfixes.
- XBB-210 needs ownership/release-path review before any portable change to the trailing word is
  considered. Its concrete initial value and runtime consequences remain unestablished by constructor
  instructions alone.
- XBB-227's deterministic initialization should be described as an A320 implementation difference; any
  equivalent portable determinism on the ARM side is a host choice rather than proof of native behavior.

## Next steps

No manifest row requires `UNRESOLVED` or `unresolved-with-next-step`. Follow-up is bounded:

1. A0 should preserve the manifest mapping `A2-R-065 -> XBB-215` in merged outputs and correct A2's XBB-210
   trailing-word note before using it for writeback comments.
2. Inspect release/refcount ownership paths if the effect of unwritten `+0xa8` must be determined; do not
   infer a zero value or deterministic first-release result from the constructor alone.
3. Keep inline writebacks comment-only. Any raw-body function creation or naming remains a separate A0
   gate and should use the exact raw addresses without relabeling containing functions.
4. Chronology remains open for all three DELTA rows; instruction-level differences do not provide it.

## Package verification

The final audit checked exact shared-ledger fields, ordered manifest IDs and addresses, owner/status,
empty `actions_applied`, every evidence path, all 25 worksheet JSON files, twelve passing MIPS gates per
pair, and required dual-side DELTA evidence. Inline sites were verified inside their containing bodies;
raw bodies were verified without function creation. All checks passed.

Outputs:

- `.agent_work/outbox/A3/B02_part1_verdicts.jsonl`
- `.agent_work/outbox/A3/B02_part1_doc_verdicts.jsonl`
- `.agent_work/outbox/A3/B02_part1_worksheets/` (25 JSON files)
- `.agent_work/outbox/A3/B02_part1_report.md`
- `.agent_work/a320/A3_XBB-205_raw_80a00b90.asm.json`
- `.agent_work/a320/A3_XBB-215_216_226_raw_stream_accessors.asm.json`
- `.agent_work/a320/A3_XBB-221_raw_stream_default_ctors.asm.json`
- `.agent_work/a320/A3_XBB-210_sibling_80a4ac2c.asm.json`
- Other target-specific `.agent_work/a320/A3_XBB-NNN_<mips_addr>.asm.json` caches.
