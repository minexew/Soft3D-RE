# A1 follow-up evidence requests

## A0 adjudication required before any ARM writeback or document edit

1. **ResourceCacheNode layout / persistent hash.** `resmanager_api.md` and the current Ghidra type say hash `+0x00`, key `+0x04`. Native Find compares from node base, Insert copies the key to node base after storing the bucket there, and CopyWideString writes at the exact destination. Review `.agent_work/arm/000e5584.asm`, `.agent_work/arm/000e570c.asm`, and `.agent_work/arm/00098bd4.asm`. Proposed correction: key starts `+0x00`, resource `+0x100`, next `+0x104`; the bucket store at `+0x00` is overwritten. The `+0x80..+0xff` tail is UNVERIFIED and a 128-code-unit key capacity is only PROBABLE.

2. **Ghidra Resource and AudioData types.** The active resource document agrees with native instructions, but the current Ghidra `Resource` type has a 0x14-byte-short prefix and also underlays `AudioData`. Review `.agent_work/arm/0000f0c0.asm`, `.agent_work/arm/00114b30.asm`, `.agent_work/arm/001145c8.asm`, `.agent_work/arm/001145f0.asm`, and `.agent_work/arm/struct_layouts.txt`. Proposed native extents: Resource `0x12c`, AudioData `0x134`, AudioData fields `+0x12c/+0x130`.

3. **Invalid resource type wording.** `ResManager_GetResource` does not immediately reject type>3: it builds a key using an uninitialized extension buffer and searches the caches before reaching the default-null construction path. Review `.agent_work/arm/000e4e78.asm` at `0x000e4ed0..0x000e4edc` and `0x000e4ff4..0x000e5054`. The resulting behavior is stack/input dependent; only the control-flow omission is CONFIRMED.

4. **Sized-stream constructor comment.** `Stream_CtorSize` has no cursor store, and nonpositive size has no buffer store. Review `.agent_work/arm/00117298.asm`. Correct the cached Ghidra statement that the cursor remains zero. The same raw-constructor rule is independently visible in `.agent_work/arm/001174b8.asm`.

5. **InputFileStream open/tell states.** Both file constructors store Tell's `-1` into size and return without restoring zero; their base chain does not initialize buffer/cursor at size zero. Review `.agent_work/arm/0011851c.asm`, `.agent_work/arm/001183ac.asm`, `.agent_work/arm/00117b34.asm`, `.agent_work/arm/001178ec.asm`, and `.agent_work/arm/001174b8.asm`. Tell failure therefore yields `GetSize()==-2`; open failure yields size zero/GetSize -1/IsValid true but leaves buffer/cursor indeterminate. Current `symbian3rd_streams.md` failure prose is a DOC-WRONG candidate.

6. **Failed-open OutputFileStream Flush.** Both constructors delete and null `pFile` on `wb` open failure. Flush's null check then returns 3; the documented failed-open write attempt does not occur. Review `.agent_work/arm/001197c8.asm`, `.agent_work/arm/00119654.asm`, and `.agent_work/arm/00119cc4.asm`. The non-null Flush path still writes stored size including the sentinel and ignores the write result.

## A2/A3 cross-binary checks

- Pair the six correction areas above first, using the ARM caches rather than fresh broad decompilation. In particular, derive MIPS cache-node key/resource/next offsets from loads/stores and check whether the MIPS insertion has the same overwritten bucket store.
- Check the MIPS `ResManager_GetResource` first type switch for an early default and any initialized extension buffer. Classify the ARM invalid-type path by actual corresponding control flow, not by the current document.
- Compare InputFileStream Tell failure and OutputFileStream open-failure cleanup as constructor/consumer pairs. A single Flush comparison cannot establish the failed-open result without its constructor.
- Compare OutputStream_WriteWideString payload-error suppression, OutputStream_Assign/Append discarded write statuses, and FilePak Seek's invalid-origin success/clamp behavior. These are confirmed ARM quirks with cached rows `A1-R-085`, `A1-R-079`, `A1-R-080`, and `A1-R-009`.
- Derive whether a 128-code-unit cache key is justified on MIPS. If the same tail is unused or differently sized, leave ARM capacity PROBABLE instead of promoting it.

## A5 portable review only after A0 disposition

- Native failed-open OutputFileStream Flush returns 3 through the null-IO branch. Check the portable test/comment rationale so it no longer cites a native write attempt; no native-driven return-code change is indicated by this evidence.
- Native InputFileStream failure states contain uninitialized fields. Keep any deterministic portable guards explicitly classified as safety behavior, and correct native documentation/tests that currently assume tell failure is an initialized empty stream.
- Portable cache containers do not need a native-style node layout patch. Review only documentation and any tests that assert hash persistence or key offset; the native bucket/hash store does not survive key insertion.
- `Texture_LoadStxFile` evidence proves only that early paths omit `CloseIoFile`. If exact open-failure descriptor ownership matters, inspect `OpenIoFile` before retaining or changing the current leak wording; this subtask did not curate that platform helper.

## Remaining UNVERIFIED boundaries

- The concrete result of invalid resource types and of reads/seeks on streams with uninitialized cursor/buffer is stack-state dependent. A targeted native runtime harness is required for deterministic outcomes; static ARM evidence already establishes the missing initialization.
- Cache-node bytes `+0x80..+0xff` have no established field purpose in this batch. Do not invent a persistent hash or claim exact key capacity without the requested cross-binary or additional native-layout evidence.
- No whole-core coverage, MIPS match, or portable-parity disposition is asserted by these 99 ARM-side rows.
