# ARM/A320 platform and runtime bodies

**Covers:** interface-level A320 platform mappings (131 ledger `PLATFORM` rows), runtime/libc bodies (21 ledger `RUNTIME` rows), their shared scope rules, and links to interface-family files.
**Read when:** selecting a platform or runtime interface family or resolving shared `—`, `source=A4-P-…`, and `(N/A)` markers.
**Read instead:** core semantic differences live in `arm_a320_core_deltas.md` family links; portable behavior lives in subsystem docs.

## Scope rules and defaults

These are interface-level mappings, not core delta claims. CCDL imports are eight-byte loader
placeholders; local wrappers and implementations are distinguished in the evidence packages.

All 152 rows (131 `PLATFORM` + 21 `RUNTIME`) are excluded from core delta claims and have ledger class `PLATFORM` or `RUNTIME` respectively. Package IDs and filename-labeled links in Evidence resolve via the [Evidence index](arm_a320_body_delta_inventory.md#evidence-index) or their inline target.

- `—` in ARM offset (61 platform rows and 21 runtime rows, 82 rows total) means: ARM offset is null because no direct ARM counterpart is established; this is not an absence claim. The 70 non-null platform rows carry their ARM interface address verbatim in ARM offset.
- Rows carrying `source=A4-P-…` in Evidence (exactly 126 platform rows and 21 runtime rows, each keeping its exact `source=A4-P-NNN` identifier in Evidence) belong to the interface-level A4 audit, excluded from core delta counts.
- `(N/A)` in Contract mapping is the contract-group marker for `N/A; no current portable consumer contract` and applies to every row carrying `(N/A)` (46 platform rows and 21 runtime rows); all other platform rows keep their contract mapping text verbatim apart from moving the ARM interface address into ARM offset.
- All platform and runtime tables use `ID | ARM offset | A320 addr | Body | Confidence | Contract mapping | Evidence`. `Confidence` is verbatim ledger `match.confidence` on every row (`CONFIRMED` on 86 platform and 15 runtime rows; `PROBABLE` on 45 platform and 6 runtime rows). Platform `Contract mapping` is verbatim apart from moving `ARM interface` addresses into ARM offset and folding `(N/A)`; platform Evidence text before `source=` is verbatim non-echo Evidence from the pre-split row with the repeated `Contract:` echo, null-offset sentence, and A4 sentence removed.

## Platform interface families

| File | PLATFORM rows | Interface family |
|---|---:|---|
| [`arm_a320_platform_io.md`](arm_a320_platform_io.md) | 37 | Filesystem, archive, and path/encoding interfaces |
| [`arm_a320_platform_av.md`](arm_a320_platform_av.md) | 54 | Audio, media, LCD, and video interfaces |
| [`arm_a320_platform_system.md`](arm_a320_platform_system.md) | 40 | OS, input, USB, serial, timing, cache, and launcher interfaces |

Runtime bodies (`RUNTIME`, 21 rows) are a separate `## Runtime bodies` table in [`arm_a320_platform_system.md`](arm_a320_platform_system.md#runtime-bodies) with explicit `CONFIRMED`/`PROBABLE` confidence per row.
