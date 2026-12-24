# A320 `str.sdt` mapping proposals

All 11 rows correspond to XBB-352..362 and carry temporary IDs A2-SDT-001..011. They are read-only A2 proposals with `owner=A2`, `status=proposed`, and `actions_applied=[]`. Classes remain triage pending A0/A3; directions are `unknown` except `n/a` for SAME. No native, ledger, documentation, earlier-proposal, or portable-source edits were made.

## Coverage

- **10/11 resolved correspondences**, **1 unresolved**; all 11 targets triaged.
- Confidence: {'CONFIRMED': 10, 'SPECULATIVE': 1}.
- Classes: {'DELTA': 4, 'REWRITE': 4, 'SAME': 2, 'UNRESOLVED': 1}.
- Portable impact is `version-delta`; compact parsing or zero sounds were not enabled by this analysis.

## Parser comparison

| Element | ARM 0x000f50a0 | A320 0x80a634c0 / inline 0x80a63590 |
|---|---|---|
| Texture count | LE32 at input+0 | LE32 at input+0, loaded at 0x80a63590 |
| Reserved word / first record | Reserved word skipped; records at input+8 | No reserved read; records at input+4 at 0x80a63598 |
| Record stride | 0x18 | 0x18: +2 at 0x80a635d4 and +0x16 at 0x80a6362c |
| Name length | u16be | u16be at 0x80a635c4..0x80a635d0 |
| Temporary name storage | `length*2+2`, ASCII-to-wide conversion | `length+1`, narrow copy and NUL termination |
| Texture interning | Convert/intern all | Same loop through 0x80a64b9c |
| Sound trailer | LE32 soundCount and 24-byte records, `soundCount<<7` allocation at +0x2c | No post-texture count read, allocation, or +0x2c store |
| End/status | Void, no bounds/status/trailing checks | Void, no bounds/status/trailing checks |

The 3,076-byte A320 payload is 4+128*24 with no reserved/sound trailer, while the Symbian payload is 3,348 bytes with 136 textures and three sounds. Those content facts support the compact-layout match but do not supply sound semantics. The standalone-file parser 0x80a636ac repeats the compact grammar; state-SDT +0x2c accesses are ordinary state fields.

## Sound-name findings

- The A320 parser does not read a sound count and does not explicitly store `soundCount=0`. There is no DialogManager sound-table initialization in the loader/parser body.
- DialogManager constructors 0x80a62148 and duplicate 0x80a62070 store the dimension structure at +0x28/+0x2c/+0x30. The startup +0x2c value is the screen height (240), not a sound pointer.
- AudioManager starts with a null table at 0x80a4b0f0. GameEngine then calls 0x80a7d3a0 and inlines the setter at 0x80a9efbc..0x80a9efc0, installing GameState+0x3d20 at manager+0.
- GameState names use 0x40 narrow slots: reserved slot 0, e_wind01 at slot 1, ui_select at slot 2, and the remaining UI/game names. This separate table replaces ordinary indexed UI sound playback; it does not prove an SDT `soundCount` value.
- The DialogManager-table wrapper in XBB-357 remains unresolved. The complete direct-call scan to 0x80a4b694 and the DialogManager +0x2c access scan found no such consumer. The GameState wrapper 0x80a4b5c0 is mapped only to XBB-362.

## Row inventory

| Temporary ID | Source | ARM | A320 | Class | Confidence |
|---|---|---:|---:|---|---|
| A2-SDT-001 | XBB-352 | `0x000f4ecc` | `0x80a634c0` | REWRITE | CONFIRMED |
| A2-SDT-002 | XBB-353 | `0x000f50a0` | `0x80a63590` | REWRITE | CONFIRMED |
| A2-SDT-003 | XBB-354 | `0x000f6838` | `0x80a64b9c` | REWRITE | CONFIRMED |
| A2-SDT-004 | XBB-355 | `0x000f3f40` | `0x80a62148` | DELTA | CONFIRMED |
| A2-SDT-005 | XBB-356 | `0x00112fe0` | `0x80a4b0dc` | SAME | CONFIRMED |
| A2-SDT-006 | XBB-357 | `0x000f5460` | `—` | UNRESOLVED | SPECULATIVE |
| A2-SDT-007 | XBB-358 | `0x00113950` | `0x80a4b694` | DELTA | CONFIRMED |
| A2-SDT-008 | XBB-359 | `0x0006ebc0` | `0x80a9eed4` | DELTA | CONFIRMED |
| A2-SDT-009 | XBB-360 | `0x00071ae4` | `0x80a9efbc` | SAME | CONFIRMED |
| A2-SDT-010 | XBB-361 | `0x00088594` | `0x80a7d3a0` | REWRITE | CONFIRMED |
| A2-SDT-011 | XBB-362 | `0x001137d4` | `0x80a4b5c0` | DELTA | CONFIRMED |

## Unresolved next step

### A2-SDT-006 / XBB-357 — DialogManager-table PlaySoundByIndex

source=XBB-357; No correspondence is assigned to GameState wrapper 0x80a4b5c0 because it consumes a different table and belongs to XBB-362. The SDT parser has no table initialization and no wrapper was found in direct callers, constructor/intern neighborhoods, state-SDT bodies, or inlined field uses. NEXT STEP: A3 should independently inspect undefined/moved bodies and thunk targets for a +0x2c/+0x28 wrapper before any ONLY classification; this package makes no ONLY claim.

Evidence: `.agent_work/arm/sdt/000f5460.c`, `.agent_work/arm/sdt/000f5460.asm`, `.agent_work/arm/sdt/symbian_ui_str_analysis.json`, `.agent_work/a320/sdt/disasm_80a4b5c0.json`, `.agent_work/a320/sdt/search_play_sound_by_name_calls.json`, `.agent_work/a320/sdt/field_2c_search.json`, `.agent_work/a320/sdt/state_and_direct_name_consumers.json`, `.agent_work/a320/sdt/core_candidates.json`

## MIPS review and artifacts

All 12 MIPS pitfalls were applied: delay slots (including the +0x16 stride slot), correct decompiler lifting, PC-anchor/bal recognition, sign-extended immediates and `lui` compensation, merged unaligned accesses before field inference, `mult/div` HI/LO and signedness, `slt/sltu` conditions, `$zero` and pseudo-ops, MIPS32 little-endian/no-FPU boundaries, inlining/thunks/moved-body searches, ignoring save/frame differences as deltas, and little-endian byte decoding. Offsets were re-derived from MIPS accesses rather than ARM layouts.

- `.agent_work/outbox/A2/mips_sdt_matches.jsonl`: exact shared-schema rows.
- `.agent_work/outbox/A2/mips_sdt_matches.md`: this report.
- `.agent_work/a320/sdt/`: decompilation, disassembly, call/field searches, and generator.

Validation checks sequential IDs, all 11 XBB sources, exact schema keys, ARM/A320 address forms, evidence-file existence, class/direction rules, and unresolved NEXT STEP text.
