# ARM/A320 platform and runtime bodies

**Covers:** interface-level A320 platform mappings (134 ledger `PLATFORM` rows), runtime/libc bodies (158 ledger `RUNTIME` rows), their shared scope rules, and links to interface-family files.
**Read when:** selecting a platform or runtime interface family or resolving shared `—`, `source=A4-…`, and `(N/A)` markers.
**Read instead:** core semantic differences live in `arm_a320_core_deltas.md` family links; portable behavior lives in subsystem docs.

## Scope rules and defaults

These are interface-level mappings, not core delta claims. CCDL imports are eight-byte loader
placeholders; local wrappers and implementations are distinguished in the evidence packages.

All 292 rows (134 `PLATFORM` + 158 `RUNTIME`) are excluded from core delta claims. Package IDs and
filename-labeled links resolve via the [Evidence index](arm_a320_body_delta_inventory.md#evidence-index).

- `—` in ARM offset (64 platform rows and all 158 runtime rows, 222 total) means no direct ARM counterpart is established; this is not an absence claim. The 70 non-null platform rows carry their ARM interface address verbatim.
- `source=A4-…` markers identify A4 interface-audit rows: 129 platform and all 158 runtime rows. New `A4-P1-*` and `A4-P1B-*` markers are preserved verbatim in row evidence.
- `(N/A)` is the contract-group marker for `N/A; no current portable consumer contract` (49 platform and all 158 runtime rows). Other platform rows retain their contract text.
- Tables use `ID | ARM offset | A320 addr | Body | Confidence | Contract mapping | Evidence`. Platform confidence is 89 `CONFIRMED` and 45 `PROBABLE`; runtime confidence is 152 `CONFIRMED` and 6 `PROBABLE`.

## Platform interface families

| File | Rows | Interface family |
|---|---:|---|
| [`arm_a320_platform_io.md`](arm_a320_platform_io.md) | 37 | Filesystem, archive, and path/encoding interfaces |
| [`arm_a320_platform_av.md`](arm_a320_platform_av.md) | 54 | Audio, media, LCD, and video interfaces |
| [`arm_a320_platform_system.md`](arm_a320_platform_system.md) | 43 | OS, input, USB, serial, timing, cache, launcher, and prelaunch lifecycle interfaces |

## Runtime families

| File | Rows | Scope |
|---|---:|---|
| [`arm_a320_platform_system.md`](arm_a320_platform_system.md#runtime-bodies) | 21 | Original import/allocation runtime interface rows |
| [`arm_a320_runtime_additional.md`](arm_a320_runtime_additional.md) | 137 | Local string/memory, soft-float, LZW, C++ exception, and DWARF runtime bodies |
