# A1 ARM recovery and restricted comment batch

## Recovery proof

Recovery succeeded. I called `close_program(name=/7days.bin, save=false)` followed by `open_program(path=/7days.bin, auto_analyze=false)`, discarding only the aborted unsaved transaction. No inverse structure edits were attempted.

The reopened program had token `1797165507590:f9cca9e6:3` and `unsaved_changes=false`. Readbacks confirmed:

- `ResourceCacheNode`: size `0x108`; `dwHash +0x00`, `aKey +0x04`, `pResource +0x100`, `pNext +0x104`.
- `Resource`: original size `0x118` and fields.
- `AudioData`: original size `0x120` and fields.
- `RTTI_Resource`: unchanged partial size `0x08`.
- ResourceCache_Insert, ResManager_GetResource, Resource_Ctor, LoadSauResource, and both AudioData accessors: original comments and prototypes.

Restored evidence is cached under `.agent_work/arm/errata_recovery/restored_*.json`.

## Applied comments and save

Exactly two plate comments were edited, with no structure, prototype, or other comment changes:

1. **A1-E-002 / ResourceCache_Insert** at `0x000e570c`: appended the node-base bucket overwrite and unverified key/tail qualification while preserving the existing duplicate-key note. Token after apply: `1797165507590:f9cca9e6:8`.
2. **A1-E-003 / ResManager_GetResource** at `0x000e4e78`: appended the invalid-type fall-through and explicitly avoided any deterministic result claim. Token after apply: `1797165507590:f9cca9e6:9`.

Both dry-runs passed with only the pre-existing plate-section warnings. Both signatures read back unchanged. Forced fresh ARM v5t decompilation confirmed the new comments and the restored ResourceCacheNode layout.

One save completed successfully:

- `save_program(program=/7days.bin)`
- Token after save: `1797236399949:f9cca9e6:10`
- `unsaved_changes=false`

Saved comment-batch evidence is cached in `.agent_work/arm/errata_recovery/comment_batch_*.json`.

## Struct retry dry-runs

No struct operation was applied. Results:

- `ResourceCacheNode.aKey` to `aUnverified04`, `undefined1[128]`: passed as a same-size retype.
- `ResourceCacheNode.dwHash` to `aKeyBase`, `wchar16[2]`: passed as a same-size retype. The array is only a key-base marker, not a capacity claim.
- `Resource.aBaseIoLog` to `undefined1[40]`: failed because `aFullPath` at `+0x14` blocks the required 20-byte growth.
- `Resource` resize to 300 with `preserve_fields=true`: passed, but preserves stale field offsets and is not a valid correction alone.
- `AudioData` resize to 308 with `preserve_fields=true`: passed, but preserves stale PCM offsets and is not a valid correction alone.

After dry-runs, the live layouts remained exactly at their recovered/saved baselines. The final token is `1797236399949:f9cca9e6:49` with `unsaved_changes=false`; no save was called after dry-runs. Final evidence is cached under `.agent_work/arm/errata_recovery/final_*.json`.

## Retry readiness

The plan is in `.agent_work/outbox/A1/arm_struct_retry_manifest.json`.

- **ResourceCacheNode independent subplan: ready for A0 review.** Two same-size `modify_struct_field` operations preserve total size and all later offsets while leaving key capacity/tail semantics unverified.
- **Resource and AudioData: not ready.** `modify_struct_field` cannot grow through defined following fields, and `resize_struct` cannot relocate those fields. Clipping or clearing fields is forbidden. A different reviewed field-relocation method is required before an A0 gate.

Therefore the **full struct retry is not ready for an A0 gate**. Only the independent ResourceCacheNode subplan is ready. No deferred item, docs, ledger, source, MIPS, or previous report was edited.
