# ABS ARM/A320 resolved-absence validation report (12 rows)

## Scope and evidence

All twelve newly resolved candidates were checked against A1's curated ARM identities/call windows,
A2's correspondence searches, and cached native instructions. Each row has a validated worksheet and
all twelve MIPS gates. No new decompile round trips were needed (zero per pair, limit three). Inline
and raw instruction identities remain comment-only; A3 created no functions.

The manifest leaves the six PointerVector ARM addresses null. The verdicts restore those exact A1
identities: Ctor `0x000e5868`, Dtor `0x000e5924`, GetCount `0x000e5a24`, GetOrExpand `0x000e5a4c`,
PushBack `0x000e5cac`, and Reserve `0x000e5d54`, while preserving A2's IDs and A320 addresses.

No Ghidra program, active documentation, portable source, or shared-ledger edits were made. Every
verdict has `owner=A3`, `status=validated`, and `actions_applied=[]`.

## Counts

| Result | Count |
|---|---:|
| Validated rows | 12 |
| SAME | 10 |
| DELTA | 2 |
| UNRESOLVED | 0 |
| Correspondence CONFIRMED | 12 |
| Direction `n/a` / `unknown` | 10 / 2 |
| Portable impact `none` / `version-delta` | 10 / 2 |
| ARM-document claims CONFIRMED | 12 |

## Validated findings

| ID | Class | Finding |
|---|---|---|
| XBB-224 | DELTA | ARM raw from-memory construction stores size and allocates/copies without cursor initialization. A320 `0x80a5dce0/0x80a5dce4` explicitly zeroes buffer and cursor before allocation/copy. Direction is unknown. |
| XBB-278 | SAME | Negative capacity/growth clamps, count/capacity/growth initialization and capacity*4 allocation match. |
| XBB-279 | SAME | Conditional free of +0x0c followed by null store matches. |
| XBB-280 | SAME | Count word at +0x00 is returned unchanged. |
| XBB-281 | SAME | Count becomes index+1; growth is at least the configured increment, preserve=1, and the selected slot is returned. |
| XBB-282 | SAME | Count/growth handling, new-last-slot insertion and prior-count return match. |
| XBB-283 | SAME | Capacity*4 allocation, preserve/reset/count clamp, old-storage free and zero-capacity behavior match. |
| XBB-290 | SAME | Exact +1/-1 comparisons repeat in X/Y/Z order. +1 selects -distance, -1 selects +distance, and other values interpolate. |
| XBB-312 | DELTA | ARM expands RGB565 to a 32-bit word with masks f800/07e0/001f and shifts 8/5/3. RTTI-linked A320 render code loads the source word and stores its low halfword unchanged. Direction is unknown. |
| XBB-313 | SAME | Separate X/Y fixed products are wrapped-added and passed to FixedSqrt. |
| XBB-314 | SAME | Separate direction-X/Y fixed products are wrapped-added; no 64-bit accumulator is inferred. |
| XBB-422 | SAME | A320 BlitUnscaled inlines integer clipping, source advancement and target/primary/secondary pointer setup before mode dispatch. |

## DELTA instruction proof

XBB-224: ARM `0x001174e4..0x0011751c` contains the size store, allocation and copy but no cursor store.
A320 `0x80a5dce0 sw zero,0x4(a0)` and `0x80a5dce4 sw zero,0xc(a0)` pinpoint the deterministic
initialization difference. The size store at `0x80a5dcf8` is a branch delay-slot store and executes
on both allocation paths. XBB-215's already validated raw-size behavior is outside this row.

XBB-312: ARM `0x000e49b4..0x000e49cc` performs the three masks, shifts, ORs and one word store. The
Twist typeinfo reference at `0x80ae5544` and vtable entry at `0x80ae5550` resolve the render body to
`0x80a719ac`; `0x80a71a18 lw` followed by `0x80a71a1c sh` preserves the low 16 bits, and destination
advance is two bytes at `0x80a71a30`. No newer-side chronology is available for either DELTA row.

## Separate unverified boundaries

PointerVector negative indices, allocation-failure behavior and malformed-memory accesses were not
established by the supplied evidence and remain unverified boundaries. They are not additional DELTA
or UNRESOLVED pair rows. Stream allocation failure, Twist downstream pixel consumption, shared fixed
helper internals, and individual raster mode loops are likewise outside the scoped identities.

## Package verification

The audit checks ordered manifest IDs, supplemented PointerVector ARM addresses, exact ordered
15-field rows, class/confidence/direction/impact counts, owner/status/empty actions, evidence-path
existence, twelve worksheets, 144 passing MIPS gates, zero new decompile rounds, inline comment-only
identities, and dual ARM/MIPS instruction evidence for both DELTA rows. All checks pass.

Outputs:

- `.agent_work/outbox/A3/ABS_verdicts.jsonl`
- `.agent_work/outbox/A3/ABS_doc_verdicts.jsonl`
- `.agent_work/outbox/A3/ABS_worksheets/` (12 JSON files)
- `.agent_work/outbox/A3/ABS_report.md`
