# SDT ARM/A320 validation report (11 rows)

## Scope and evidence

All ten correspondences in `SDT_resolved_manifest.jsonl` and the independent XBB-357 row in
`SDT_unresolved_manifest.jsonl` were reviewed using A1/A2 evidence, direct ARM/MIPS instructions, the
established semantic worksheet, and all twelve MIPS gates. The report covers XBB-352 through XBB-362.

No new decompile round trips were required (zero per pair, limit three). Inline identities are confined
to instruction sites. A3 added read-only search caches for raw call/thunk signatures, code gaps,
constructor callers, initializer sequences, and instruction excerpts. No Ghidra program, active
documentation, portable source, or shared-ledger edits were made. Every verdict has `owner=A3` and
`actions_applied=[]`.

## Counts

| Result | Count |
|---|---:|
| Rows reviewed | 11 |
| Validated correspondences | 10 |
| `unresolved-with-next-step` | 1 (XBB-357) |
| REWRITE | 4 (XBB-352/353/354/361) |
| DELTA | 4 (XBB-355/358/359/362) |
| SAME | 2 (XBB-356/360) |
| UNRESOLVED | 1 (XBB-357) |
| Confidence CONFIRMED | 10 |
| Confidence SPECULATIVE | 1 (XBB-357) |
| Direction `unknown` | 8 |
| Direction `n/a` | 3 |
| Portable impact `version-delta` | 8 |
| Portable impact `none` | 3 |
| ARM-document claims CONFIRMED | 11 |
| ARM-document claims CONTRADICTED / NOT-OBSERVABLE | 0 |

Every REWRITE/DELTA has at least two correspondence anchors, a semantic check, and cached dual-side
instruction evidence. Directions remain `unknown` for those rows because no chronology was supplied.
SAME rows and the unresolved row have no proposed portable change.

## Per-row dispositions

| ID | Class | Confidence | Portable impact | Scoped result |
|---|---|---|---|---|
| XBB-352 | REWRITE | CONFIRMED | version-delta | Compact parser folded into loader; selection-failure fall-through differs. |
| XBB-353 | REWRITE | CONFIRMED | version-delta | Compact texture-only grammar and narrow names; no parsed sound trailer. |
| XBB-354 | REWRITE | CONFIRMED | version-delta | Narrow 0x24 intern record; length and null-resource guards differ. |
| XBB-355 | DELTA | CONFIRMED | version-delta | A320 `+0x2c` is initialized screen height rather than ARM's later-written sound pointer. |
| XBB-356 | SAME | CONFIRMED | none | Null manager table pointer and matching constructor initialization. |
| XBB-357 | UNRESOLVED | SPECULATIVE | none | No DialogManager wrapper found; exhaustive absence proof remains open. |
| XBB-358 | DELTA | CONFIRMED | version-delta | A320 omits ARM's pre-load effects-volume guard. |
| XBB-359 | DELTA | CONFIRMED | version-delta | A320 Init has normal status zero without ARM's message-file status 3. |
| XBB-360 | SAME | CONFIRMED | none | Same caller-supplied table-base store at manager+0. |
| XBB-361 | REWRITE | CONFIRMED | version-delta | GameState narrow slots plus measured content/index replacement. |
| XBB-362 | DELTA | CONFIRMED | version-delta | GameState name index scales by 0x40 instead of 0x80. |

## Exact compact `str.sdt` grammar and representation

XBB-352/353 establish the A320 grammar directly from `0x80a634c0`:

```text
u32le textureNameCount
TextureName textureNames[textureNameCount]   // first record starts at input+4
// no sound-count or sound-record trailer is consumed by this parser

TextureName (exactly 0x18 bytes):
    u16be textLength
    char  text[textLength]
    u8    padding[22 - textLength]
```

The count load is at `0x80a63590`, cursor `input+4` at `0x80a63598`, and big-endian length assembly at
`0x80a635c4..0x80a635d0`. The cursor takes `+2` at `0x80a635d4` and `+0x16` in the backward-branch
delay slot at `0x80a6362c`, giving exactly 0x18 bytes per record. Each temporary name receives
`length+1` bytes, a narrow copy, and a trailing NUL. The standalone-file parser at `0x80a636ac` repeats
the compact form.

ARM instead starts at `input+8` after its reserved word, allocates `length*2+2` for wide conversion,
then reads `soundCount` after all texture records. It allocates `soundCount<<7` bytes at
DialogManager`+0x2c` and fills 0x80-byte wide-name slots (`0x000f5288..0x000f529c` and
`0x000f53a8..0x000f53b0`).

After A320 texture interning, `0x80a63630..0x80a636a8` only performs the remaining calls, cleanup, and
return. There is no post-texture count read, sound-table allocation, or DialogManager sound-table
store. There is also **no `soundCount=0` store**. The validated fact is absence of the parsed trailer
and table initialization; a numeric zero count is not inferred.

XBB-352 also has a distinct failure-path difference. ARM selection failure logs and returns at
`0x000f4f04..0x000f4f08`. A320 logs at `0x80a6350c` and falls through to seek/read/parse at
`0x80a63514`. Tell/allocation failures continue on both sides, and both loaders are void.

## Intern and constructor semantics

XBB-354 preserves the backward duplicate scan, last-matching index, type-3/cache-1 resource load, and
language-dependent `ui`/`uien` directory. A320 replaces ARM's 0x44 wide record with a 0x24 narrow
record at `0x80a64c04..0x80a64c3c`. It has no ARM-style length-30 guard and pushes after the resource
store without ARM's null-resource branch (`0x80a64c80..0x80a64c90`).

XBB-355 required distinguishing field reuse from initialization:

- ARM `DialogManager_Ctor` has no `+0x2c` store. Its parser later writes the sound pointer there. The
  constructor supplies no zero value for that field.
- A320 `DialogManager_Ctor` stores descriptor words 0/1/2 at `+0x28/+0x2c/+0x30`
  (`0x80a621d0..0x80a621e4`).
- `A320_GameMain` initializes the descriptor with `0x140` and `0xf0` at `0x80a0040c/0x80a00414`,
  passes `sp+0x10` at `0x80a00450`, the engine constructor preserves `a2` in `s2` at `0x80a9ecd4`,
  and the DialogManager constructor receives that pointer at `0x80a9ed74`.

Thus the A320 `+0x2c` value is screen height 240 in the established startup path. It is not a sound
pointer or a sound count.

XBB-356 independently confirms the actual AudioManager table pointer starts null at `0x80a4b0f0`, as
on ARM at `0x00112ffc..0x00113000`. XBB-360 confirms the later setter stores the supplied base at
manager+0; A320 supplies GameState`+0x3d20` inline at `0x80a9efbc..0x80a9efc0`.

## Ordinary GameState sound-table replacement

XBB-361/362 concern the ordinary GameState table, separate from the `str.sdt` trailer.

Both native initializers continue through the larger game sound set. Instruction/literal comparison
found **142 ARM copies and 145 A320 copies**. The ordered differences are:

1. A320 inserts `e_wind01` before `ui_select`.
2. A320 inserts `c_ken_heart01`, `c_ken_heart02`, and `c_ken_heart03` after `ui_paper`.
3. A320 omits ARM's empty slot 109 immediately after `c_sam_fade`.

Consequences include `ui_select` moving from ARM index 1 to A320 index 2 and `t_lock_open` moving from
index 8 to index 12. Slot zero remains reserved. The initializer uses 0x40-byte narrow slots on A320
and 0x80-byte wide slots on ARM. The measured sequences are cached in
`.agent_work/a320/A3_SDT_instruction_review.json`.

This evidence replaces A2's proposed “ARM eight-name UI-only initializer” rationale: ARM also fills
the larger game table. The validated REWRITE is the literal content/index replacement and narrow
representation, with `direction=unknown`.

XBB-362 confirms the corresponding consumer at `0x80a4b5c0`: `sll a1,a1,0x6` and `lw v0,0(a0)` feed
`jal 0x80a4b694`, with `_addu a1,a1,v0` in the call delay slot. ARM uses index<<7. The A320 wrapper is
assigned only to the GameState pair XBB-362.

## Effects-volume guard delta — XBB-358

ARM reads effects volume at `0x00113974`, tests it at `0x00113978`, and returns -1 at
`0x00113980..0x00113988` before resource loading when it is zero.

The complete 50-instruction A320 body starts the type-0/cache-3 resource load at
`0x80a4b6c8..0x80a4b6d4` without a volume test. It reads manager`+0x0c` only at `0x80a4b6f4` to
supply the playback volume argument. The voice scan and first-free playback otherwise match, and
missing resources or exhausted voices still return -1.

Therefore zero effects volume produces a confirmed caller-visible DELTA: A320 still loads and may
invoke playback and return a voice with zero volume, while ARM returns -1 without loading. This is a
guard removal, not a claim that the volume field itself is unused.

## XBB-357 unresolved absence review

ARM `0x000f5460` reads table`+0x2c`, AudioManager`+0x28`, scales the index by 0x80, and directly calls
`0x00113950`; A1 confirms zero ARM callers.

The A320 review covered:

- all seven direct `jal 0x80a4b694` sites and their contexts: the GameState wrapper or direct named
  resource playback, with no DialogManager-table wrapper;
- raw `j` target opcodes, pointer words, and LUI/ADDIU/ORI constant formation followed by JALR/JR:
  no candidates;
- every aligned raw program word, including orphaned/undefined bytes: seven direct calls, zero tail or
  indirect targets, and zero `+0x28/+0x2c` field pairs near `sll 6` or `sll 7`;
- 394 reported code gaps, constructor/parser/state-SDT neighborhoods, and the nine defined `sll 7`
  sites, without a matching wrapper.

The evidence is cached in `.agent_work/a320/A3_SDT_xbb357_raw_scan.json` and the related search files.
No correspondence is assigned, and `0x80a4b5c0` is not repurposed for this row.

XBB-357 remains **UNRESOLVED**, confidence SPECULATIVE, `direction=n/a`, and `portable_impact=none`.
ARM-ONLY would require exhaustive absence proof. The next step is to enumerate executable/orphaned
gap bodies with either field access and review alternate non-SLL scaling, different layout offsets,
and register-indirect thunks. Current searches do not exhaust those alternate address computations.

## Other startup result — XBB-359

Language 2 selects `uien`, otherwise `ui`, before the compact loader on A320. The initializer at
`0x80a9efb0` precedes the inline table store at `0x80a9efbc..0x80a9efc0`, matching ARM's order.

A320's 223-instruction body has one return, `clear v0` at `0x80a9f234`, and no assignment of ARM's
common message-file error status 3. ARM stores status 3 at `0x0006f2c4` on that failure and normal
zero at `0x0006f35c`. XBB-359 is DELTA with `portable_impact=version-delta`.

## Documentation verdicts and portable impact

All eleven scoped ARM-document claims are **CONFIRMED** from ARM instructions. XBB-357's unresolved
A320 correspondence does not change the independently confirmed ARM wrapper claim. A0 can use the
validated grammar, constructor, ordinary-table, and volume-guard evidence above for the SDT document.

Portable impact is `version-delta` for the eight validated REWRITE/DELTA rows and `none` for
XBB-356/360/357. No newer-side or bugfix direction is assigned without chronology.

## Package verification

The final audit checked ordered XBB-352..362 IDs and addresses, exact 15-field rows, owner/status,
empty actions, class/confidence/direction/impact/document counts, all evidence paths, 11 worksheets,
132 passing MIPS gates, dual-side REWRITE/DELTA evidence, inline-cache coverage, and XBB-357's complete
absence-review fields and next step. It also rechecked the 142/145 initializer counts and the raw
XBB-357 scan totals. All checks passed.

Outputs:

- `.agent_work/outbox/A3/SDT_verdicts.jsonl`
- `.agent_work/outbox/A3/SDT_doc_verdicts.jsonl`
- `.agent_work/outbox/A3/SDT_worksheets/` (11 JSON files)
- `.agent_work/outbox/A3/SDT_report.md`
