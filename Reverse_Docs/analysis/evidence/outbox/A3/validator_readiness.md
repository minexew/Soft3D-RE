# A3 validator readiness

## Scope and result

P0 setup is ready for anchored ARM/A320 resource, FilePak/cache, and stream pairs. Native inspection was
bounded to the documented A320 startup functions and ARM `Scene_LoadSave`; no broad decompilation was
run. All MCP native calls used an explicit `program=`. MCP tool groups and callability were enumerated
before native queries.

## P0 verdicts

| Claim | Verdict | Native evidence |
|---|---|---|
| The scoped A320 entry bodies decode as ordinary little-endian MIPS32, with delay slots lifted by Ghidra. | **CONFIRMED** | Live language metadata selects `MIPS:LE:32:default` and loaded decoder `mips32le.sla`; cached bodies contain 45/30/72 sequential four-byte instructions with ordinary MIPS32 mnemonics and marked delay slots. Raw bytes match Ghidra memory. |
| `A320_RuntimeEntry` at `0x80ad6a20` performs selector-0 BSS/allocation initialization and selector-1 release as documented. | **CONFIRMED** | `.agent_work/a320/A3_80ad6a20_A320_RuntimeEntry.asm` and `.agent_work/a320/A3_entry_raw_mapping.txt`. |
| `AppMain` at `0x80ad6b1c` preserves its argument, makes at most ten preliminary attempts, spins after a zero final result, and forwards the preserved argument to `0x80a003e8`. | **CONFIRMED** | `.agent_work/a320/A3_80ad6b1c_AppMain.asm`; delay-slot details below. |
| ARM `Scene_LoadSave` resolves at corrected native offset `0x0002f864`; its raw-file index is `0x00027864`, without adding another `0x8000`. | **CONFIRMED** | Unique live non-thunk symbol resolution, body `0x0002f864..0x0002ff23`, 432-instruction cache, and a 32-byte Ghidra/raw-file match. See `.agent_work/arm/A3_0002f864_Scene_LoadSave.asm` and `.agent_work/arm/A3_0002f864_Scene_LoadSave_raw_mapping.txt`. |

## A320 instruction-flow audit

Program identity was independently checked against `Raw_Binaries/7days_a320.bin`:

- size `0x139ce0`;
- SHA-256 `040ef60443cf937f3bd73f403593251a25d91aeb0021df9be69faeaa86123234`;
- mapping `VA = 0x80a00000 + raw_file_offset`;
- raw offsets `0x000d6a20`, `0x000d6b1c`, and `0x000003e8` correspond to the three documented VAs.

### Runtime entry and delay slots

At `0x80ad6a24`, `bne a1,zero,0x80ad6aa8` has `_sw ra,0x10(sp)` at `0x80ad6a28` in its delay slot.
The save therefore executes for both initialization and non-initialization paths. This is the O32 frame
prologue, not a semantic difference.

The BSS bounds resolve with signed `addiu` semantics:

```text
0x80ad6a2c/30:  (0x80b4 << 16) - 0x6320 = 0x80b39ce0
0x80ad6a34/38:  (0x80b4 << 16) + 0x4270 = 0x80b44270
```

The loop at `0x80ad6a44..0x80ad6a50` stores one word and advances by four until the pointer equals the
exclusive end. It clears exactly `0x80b39ce0..0x80b4426f`.

At `0x80ad6a58`, `jal malloc` has `_ori a0,a0,0x5800` at `0x80ad6a5c`; with `lui a0,0x2`, the argument
presented to `malloc` is `0x25800`. The return link is PC+8, `0x80ad6a60`. At `0x80ad6a68`, the null-test
branch executes `_li v1,-0x1` at `0x80ad6a6c` on both outcomes, establishing the allocation-failure
return value before the branch target. The non-null loop clears the full `0x25800`-byte allocation.
Selector 1 reaches the imported `free` stub at `0x80ad6818`; the jump after that call executes
`_clear v1` in its delay slot, producing the normal zero result.

No `likely` branch occurs in this body, so none of these slots is nullified on a not-taken branch.

### AppMain and delay slots

The following slots are semantically required:

| Branch/call | Delay slot | Effect |
|---|---|---|
| `0x80ad6b34 beq a0,zero,0x80ad6b7c` | `0x80ad6b38 _clear v0` | Null incoming `a0` takes the epilogue with result zero. |
| `0x80ad6b48 jal 0x80ad6efc` | `0x80ad6b4c _addiu s0,s0,0x1` | Counts each preliminary attempt before its result is tested; return address is `0x80ad6b50`. |
| `0x80ad6b50 beq v0,s2,0x80ad6b60` | `0x80ad6b54 _sltiu v1,s0,0xa` | Computes `attempt < 10` even when success branches out of the loop. |
| `0x80ad6b58 bne v1,zero,0x80ad6b48` | `0x80ad6b5c _clear a0` | Supplies zero to every repeated preliminary call, including the call reached by this branch. |
| `0x80ad6b68 j 0x80ad6b68` | `0x80ad6b6c _nop` | Implements the documented terminal spin after ten failures/other zero final result. |
| `0x80ad6b70 jal 0x80a003e8` | `0x80ad6b74 _move a0,s1` | Forwards the original incoming argument; return address is `0x80ad6b78`. |
| `0x80ad6b8c jr ra` | `0x80ad6b90 _addiu sp,sp,0x20` | Restores the frame before returning. |

The retry sequence starts with `s0=0`, increments on every call, and repeats only while the result is not
1, the incremented count is below 10, and the later zero/nonzero gate has not exited. A non-1 nonzero
result does not bypass the retry test. After the retry loop exits on 1 or ten attempts, any nonzero result
reaches the game call and zero spins. This matches the documented “returns 1 or ten attempts” loop and
the subsequent zero-result spin.

`A320_GameMain` was also cached at `.agent_work/a320/A3_80a003e8_A320_GameMain.asm` as the downstream
startup boundary. Its `0x80a00410` call receives width `0x140` and, through the delay slot at
`0x80a00414`, height `0xf0`. No broader GameMain semantic verdict is issued in P0.

### Decoder and byte-order finding

`get_language_metadata(program=/7days_a320.bin)` reports `variant_ambiguous=true` because several MIPS
variants exist, but the loaded variant is `default`, decoder `mips32le.sla`. `16e` and `micro` are
available, unloaded variants. The three inspected bodies have four-byte-aligned entries, contiguous
four-byte instruction addresses, standard MIPS32 instructions, and Ghidra `_` delay-slot markers. No
MIPS16/microMIPS mode change was observed in these bodies. The raw-file bytes at both runtime entries
match `read_memory` exactly under little-endian storage.

This validates ordinary MIPS32 decoding for the cached startup flows; it is not a whole-image compressed
ISA exclusion. Ambiguous future bodies still need a local encoding/mode check.

## ARM offset audit

The canonical `7DaysGhidra/out.bin` has size `0x1b8b10` and SHA-256
`9d2f4701d43e3d107edae733d8a9a5a8ba091f42b98edd109a097aee38265d38`, matching the live mission
identity. `find_functions` resolves exactly one `Scene_LoadSave`, a non-thunk at `0x0002f864`.
`get_functions` reports body bounds `0x0002f864..0x0002ff23`, and the cached disassembly begins:

```text
0x0002f864  mov r12,sp
0x0002f868  stmdb sp!,{r4,r11,r12,lr,pc}
0x0002f86c  sub r11,r12,#0x4
```

For a corrected/rebased symbol, raw indexing subtracts the memory base once:

```text
0x0002f864 - 0x00008000 = 0x00027864
```

The 32 raw bytes at `0x00027864` and `read_memory(program=/7days.bin,address=0x0002f864)` both are:

```text
0dc0a0e110d82de904b04ce205dc4de204d04de218000be51c100be518101be5
```

This independently confirms the corrected-offset convention and rules out indexing this symbol at raw
`0x0002f864` through a second base addition.

## Worksheet readiness

`.agent_work/outbox/A3/comparison_worksheet.json` is valid JSON and is template-only. It contains:

- exact program/address conventions and the anchor-first matching order;
- fourteen normalization rules covering ABI registers/stack arguments, conditions, resolved constants,
  delay slots, thunks/PIC, unaligned accesses, HI/LO arithmetic, char signedness, decompiler artifacts,
  frames, absence, platform/runtime, and semantic order;
- per-side sorted-multiset fields for resolved constants, callees, and strings, plus load/store offset
  histograms and signedness-aware branch/switch-case records;
- normalized semantic fields for values, side effects, call/update order, loops, and early exits;
- ARM document verdicts (`CONFIRMED`, `CONTRADICTED`, `NOT-OBSERVABLE` with `inlined`/`absent`), the full
  pair taxonomy, ABI-rule citation, and dual instruction-evidence fields;
- all twelve mandatory MIPS checks as individually gated rows. Any `violation` or `unchecked` check
  invalidates a validated result;
- explicit gates requiring semantic proof for differences and exhaustive inlining/tail-merge/thunk/
  outlining/moved-body searches for absence claims. Fingerprint mismatches are corroboration only.

Validation performed: `python3 -m json.tool` passed; programmatic assertions confirmed twelve MIPS checks,
fourteen normalization rules, and the complete nine-value pair taxonomy.

## Tool and decoder notes

- No MCP call or decoder failure occurred. Disassembly was sufficient for these unambiguous P0 flows;
  decompilation and p-code were not needed, so the P0 decompile-round count is zero.
- Ghidra marks delay slots with a leading underscore in these listings. The audit treats those instructions
  as part of their branch sites and does not alter Ghidra's lifting.
- The A320 program-entry-point tool lists only `0x80a00000`, consistent with the documented incomplete
  startup listing. The CCDL runtime entry and named exports were queried directly instead.
- For ARM `Scene_LoadSave`, `get_functions.size` returned `1700`, while its own inclusive bounds and the
  432 contiguous four-byte instructions describe `0x6c0` (1728) bytes. The cache and validation use the
  explicit body bounds/instruction listing; the inconsistent `size` field should not be used as extent
  evidence for this function.
- Cache verification counted 45, 30, 72, and 432 instructions respectively, checked sequential four-byte
  addresses, and confirmed every non-final A320 branch/jump row is followed by a Ghidra delay-slot-marked
  row.

## Pilot status and first-batch inputs

A one-time check after setup found no files under `.agent_work/outbox/A1/` or `.agent_work/outbox/A2/`.
No pilot pair was audited; `comparison_worksheet.json` remains a template and no `pilot_verdict.jsonl`
was produced.

For the first full validation batch, A0 should supply a bounded manifest or proposal JSONL containing, for
each pair:

1. Exact ARM corrected offset and A320 VA, class/method role, proposed name, subsystem, and the source
   proposal path/row ID. Prefer one coherent function or identified inlined body per row.
2. At least one strong match anchor, with two independent anchors for any proposed `CONFIRMED` row. Include
   anchor addresses and cached evidence paths, not pasted native blobs.
3. Cached ARM/A320 disassembly paths and any already-generated decompilation, string/xref, memory, or
   call-graph dumps. Include resolved constant sites, callee identities, field accesses, and switch/case
   anchors when used for the match. A3 will reuse valid caches and independently check ambiguous flow.
4. The specific ARM document claims to validate, with document path and section/row anchor, plus any
   proposed semantic-delta direction and portable-impact hypothesis.
5. For `ARM-ONLY`, `MIPS-ONLY`, or `NOT-OBSERVABLE` proposals, the expected caller sites and cached search
   evidence covering inlining, tail merging/thunks, outlining, and moved bodies.
6. For requested writeback spot-checks, A0's completed-batch target list, exact program/address per target,
   owning writer's read-back/save evidence, and the batch cache paths.

The initial batch should prioritize clearly string/RTTI/constant-anchored resource parsers, FilePak/cache
helpers, and stream methods. Pair comparisons remain limited to three decompile round trips before a
classification or an `UNRESOLVED` row with a concrete next step.

## Output inventory

- `.agent_work/outbox/A3/validator_readiness.md`
- `.agent_work/outbox/A3/comparison_worksheet.json`
- `.agent_work/a320/A3_80ad6a20_A320_RuntimeEntry.asm`
- `.agent_work/a320/A3_80ad6b1c_AppMain.asm`
- `.agent_work/a320/A3_80a003e8_A320_GameMain.asm`
- `.agent_work/a320/A3_entry_raw_mapping.txt`
- `.agent_work/arm/A3_0002f864_Scene_LoadSave.asm`
- `.agent_work/arm/A3_0002f864_Scene_LoadSave_raw_mapping.txt`
