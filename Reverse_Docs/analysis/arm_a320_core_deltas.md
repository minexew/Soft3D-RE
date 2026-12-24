# ARM/A320 core delta families and ARM errata

**Covers:** navigation to the 104 confirmed shared-core delta rows by subsystem family, and the canonical `DOC-WRONG` correction table.
**Read when:** choosing a core subsystem family or looking up the full verbatim ARM documentation claim/correction pairs.
**Read instead:** `arm_a320_body_delta_inventory.md` for the inventory index, open questions, and package index; subsystem docs for canonical current behavior.

## Core delta families

All 104 rows come from ledger classes `DELTA` (75) and `REWRITE` (29) with `match.confidence = CONFIRMED` and `status = validated` in the [arm_a320_ledger.jsonl](arm_a320_ledger.jsonl). Each family table states its own defaults for Direction (`unknown`) and portable impact (`version-delta` default, with `errata` kept verbatim on XBB-041).

| Family file | Rows | Scope |
|---|---:|---|
| [`arm_a320_core_resources_streams.md`](arm_a320_core_resources_streams.md) | 46 | FilePak/Resource/FilePak-cache and parser bodies, binary/byte-order streams, `str.sdt` string-table handling, sound resource-name tables, and engine init/resume |
| [`arm_a320_core_math_geometry.md`](arm_a320_core_math_geometry.md) | 16 | fixed-point scalar operations, `FixedVec3`, `Matrix4`, plane/projection geometry, and related transform arithmetic |
| [`arm_a320_core_render_game.md`](arm_a320_core_render_game.md) | 42 | renderer setup/transform/clipping/lighting, raster selectors and attribute deltas, material/blind/fog/gray/ink/twist/fade/motion-blur shaders, presentation state, unit serialization/visibility, and physics shadow update |

## ARM errata via MIPS (`DOC-WRONG`)

These are documentation/Ghidra corrections recorded during cross-binary review, not additional portable-behavior dispositions. Each Claim and Correction cell below is preserved verbatim from the pre-split inventory; the main index holds only one-line claim→correction→owner pointers. Owner documents linked in Correction were checked to contain the corrected fact.

| ID | Claim | Correction and owning document |
|---|---|---|
| <a id="err-01"></a>ERR-01 | English-labeled archives were assumed to use 32-byte SPK paths and no English original was available. | Both original archives use 64-byte paths/68-byte records; A320 Open/Select confirm the stride and CCDL base adaptation. [FilePak](../formats/filepak_api.md#64-byte-and-32-byte-entry-layouts), [P05-C07](../status/parity/P05.md#p05-c07), and [reconstruction README](../../Reversed_Game/README.md#build-options) corrected. |
| <a id="err-02"></a>ERR-02 | `ResourceCacheNode` stored a persistent hash at `+0x00` and key at `+0x04`. | Both architectures compare/copy the key at node `+0x00`; the bucket store is overwritten. Resource/next remain `+0x100/+0x104`, with capacity/tail unverified. [ResManager](../engine/resmanager_api.md#class-layout) and ARM Ghidra type/comments corrected. |
| <a id="err-03"></a>ERR-03 | Invalid resource types immediately returned null. | Both binaries construct an indeterminate key and search caches before the default-null miss path; no deterministic outcome is asserted. [ResManager](../engine/resmanager_api.md#cache-lookup-and-promotion) and ARM comment corrected. |
| <a id="err-04"></a>ERR-04 | Early Dingoo A320 SAU decoding was high-nibble-first. | Canonical A320 `0x80a4af20` and ARM `0x00114ce0` both consume low then high; older S2D high-first evidence is scoped separately. [S2D correlation](../analysis/s2dsdk_correlation.md#audio-shared-decoder-and-lifecycle-changed-format-and-scale) and P05-D03 corrected. |
| <a id="err-05"></a>ERR-05 | InputFileStream Tell failure left an initialized empty stream with `GetSize() == -1`. | Both constructors store Tell `-1`, producing `GetSize() == -2`; ARM buffer/cursor are indeterminate while A320 zeroes them. [Streams](../engine/symbian3rd_streams.md#input-methods), [P05-B05](../status/parity/P05.md#p05-b05), ARM comments, and XBB-041 portable regression corrected. |
| <a id="err-06"></a>ERR-06 | Failed-open OutputFileStream retained IO and Flush attempted a write. | Both constructors delete/null pFile, so failed-open Flush returns 3 without writing. [Streams](../engine/symbian3rd_streams.md#output-methods), [P05-B08](../status/parity/P05.md#p05-b08), and ARM comments corrected. |
| <a id="err-07"></a>ERR-07 | Sized Stream construction left cursor zero. | ARM writes no cursor and leaves buffer untouched for nonpositive sizes; ARM Ghidra plate corrected at `0x00117298`, consistent with [P05-B01](../status/parity/P05.md#p05-b01). |
| <a id="err-08"></a>ERR-08 | DrawFPS was at vtable `+0x44` and had no recovered caller. | DrawFPS is at `+0x3c`. ARM does not call it in the recovered frame path; A320 calls the empty override after presentation. [GameEngine](../engine/gameengine_api.md) and [debug](../engine/symbian3rd_debug.md) corrected. |
| <a id="err-09"></a>ERR-09 | Screen clipping ran left/right/top/bottom; `0x200` clamped reciprocal depth; edge-error branch and depth thresholds were generalized. | Native order is near/left/right/bottom/top. The clamp targets palette intensity, with direct integer and original fixed paths. Negative error uses base step; nonnegative uses step+1/subtract height. Selectors 27/29 use unmasked depth, while optimized 80/85 differ in signedness. [Raster](../engine/symbian3rd_raster.md), [P20-A02](../status/parity/P20.md#p20-a02), [P20-A05](../status/parity/P20.md#p20-a05), and [P20-A08](../status/parity/P20.md#p20-a08) corrected; A1 edge-sign text rejected by direct instructions. |
| <a id="err-10"></a>ERR-10 | Both nearest-node queries used absolute `±0x11999` bounds. | Absolute bounds apply only to the target-node query; start-node and later traces use Y-shrunk path bounds. [Units](../engine/symbian3rd_units.md#creature) and [P09-A17](../status/parity/P09.md#p09-a17) corrected and independently confirmed on A320. |
