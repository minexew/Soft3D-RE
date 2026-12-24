# A1 ARM errata writeback result

## Result

**ABORTED during B1. Applied concrete edits: 0 of 9. Saves: 0.**

The initial revision was exactly `1797165507590:5169d957:3` with no unsaved changes, and all nine preflight baselines matched. The final observed revision is `1797165507590:5169d957:38` with **`unsaved_changes=true`**. `save_program` was never called.

## Partial B1 mutation and abort

Only these two mutating operations completed:

1. Removed `ResourceCacheNode.dwHash`; observed token `1797165507590:5169d957:26`.
2. Removed `ResourceCacheNode.aKey`; observed token `1797165507590:5169d957:29`.

The additions and all subsequent edits were stopped. `remove_struct_field` shifted and shrank the structure instead of preserving later offsets. The post-removal layout is:

- size `0x84` rather than `0x108`;
- `pResource` at `+0x7c` rather than `+0x100`;
- `pNext` at `+0x80` rather than `+0x104`.

The tail addition dry-run then failed because the structure had only `0x84` bytes and 132 more bytes were required. This unexpected layout triggered the required abort. No key/tail addition, inverse edit, or further write was attempted.

The live behavior means the manifest's remove/add sequence must be amended before a retry. A0 must restore or explicitly adjudicate the partial unsaved `ResourceCacheNode` state.

## Dry-run record

- `dwHash` removal: passed.
- `aKey` removal: passed.
- `wchar16[1]` key-base marker at `+0x00`: passed against the baseline and again after removal.
- `undefined1[0xfe]` tail: rejected by the type parser.
- Equivalent `undefined1[254]` tail: valid syntax, but rejected against occupied baseline fields; after removal it was rejected because the structure had shrunk to `0x84`.
- ResourceCache_Insert plate comment: passed with only the pre-existing plate-section warnings; it was not applied.

## Entries not applied

- `A1-E-001`: aborted after two partial field removals; no completed edit.
- `A1-E-002`: dry-run only; original Insert comment remains.
- `A1-E-003`: not attempted; original GetResource comment remains.
- `A1-E-004`: not attempted; Resource remains size `0x118` with its original fields.
- `A1-E-005`: not attempted; AudioData remains size `0x120` with PCM fields at `+0x118/+0x11c`.
- `A1-E-006` through `A1-E-009`: not attempted; all four prototypes remain unchanged.
- `RTTI_Resource`: untouched at size `0x08`.
- `A1-E-010` through `A1-E-015` and every `A1-D-*` deferred item: untouched.
- Ledger, active docs, portable source, MIPS, and existing outbox packages: untouched.

## Readbacks and caches

Fresh forced decompilations were limited to `ResourceCache_Find` and `ResourceCache_Insert` for post-abort diagnostics. Cache files:

- `.agent_work/arm/errata_applied/post_abort_change_token.json`
- `.agent_work/arm/errata_applied/post_abort_layout_ResourceCacheNode.json`
- `.agent_work/arm/errata_applied/post_abort_layout_Resource.json`
- `.agent_work/arm/errata_applied/post_abort_layout_AudioData.json`
- `.agent_work/arm/errata_applied/post_abort_layout_RTTI_Resource.json`
- `.agent_work/arm/errata_applied/post_abort_cache_functions.json`
- `.agent_work/arm/errata_applied/post_abort_untouched_functions.json`

No batch reached its readback acceptance gate, so no batch was saved. Detailed operations, tokens, edit statuses, and evidence paths are recorded in `arm_errata_applied.json`.
