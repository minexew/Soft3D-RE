# A1 ResourceCacheNode same-size errata result

## Applied and saved

**Applied edits: 2. Saves: 1. Status: saved successfully.**

Preflight matched token `1797236399949:f9cca9e6:49`, `unsaved_changes=false`, the original ResourceCacheNode layout, both function signatures, and the saved Insert plate comment.

Applied only these operations with `modify_struct_field`:

1. `aKey` at `+0x04` became `aUnverified04`, `undefined1[128]`, preserving its `0x80`-byte extent. Token after apply: `1797236399949:f9cca9e6:63`.
2. `dwHash` at `+0x00` became `aKeyBase`, `wchar16[2]`, preserving its four-byte extent. Token after apply: `1797236399949:f9cca9e6:77`.

`aKeyBase` is only a key-base marker, not a capacity claim. No tail purpose or persistent hash is asserted.

## Readback proof

The exact final layout is:

| Offset | Size | Type | Name |
|---:|---:|---|---|
| `+0x000` | `0x004` | `wchar16[2]` | `aKeyBase` |
| `+0x004` | `0x080` | `undefined1[128]` | `aUnverified04` |
| `+0x100` | `0x004` | `void *` | `pResource` |
| `+0x104` | `0x004` | `ResourceCacheNode *` | `pNext` |

Total size remains `0x108`. No resize, removal, clipping, addition, or structure recreation occurred.

Forced fresh ARM v5t decompilation confirmed:

- `ResourceCache_Find` still compares from the node base and accesses `pNext`/`pResource` through the unchanged fields.
- `ResourceCache_Insert` stores the bucket through `destination->aKeyBase` and copies the key to `destination->aKeyBase`, preserving the same node-base overwrite. Its resource/next accesses are unchanged.
- Both signatures and the saved E002 comment remain unchanged.

`save_program(program=/7days.bin)` succeeded once. Token after save: `1797237795372:f9cca9e6:78`, with `unsaved_changes=false`.

Fresh caches are in `.agent_work/arm/cache_node_applied/`:

- `saved_change_token.json`
- `saved_layout_ResourceCacheNode.json`
- `saved_functions.json`

The subsequent method review used read-only/dry-run operations only. Its final token is `1797237795372:f9cca9e6:211`, also with `unsaved_changes=false`; no additional save occurred. Resource and AudioData remain at their original baselines, and the approved ResourceCacheNode layout remains saved.
