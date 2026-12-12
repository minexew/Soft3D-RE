# Soft3D resource objects and SAU/SOJ/SAI/STX parsing

**Covers:** Soft3D resource objects and SAU/SOJ/SAI/STX parsing.
**Read when:** working on this format, subsystem, analysis, or its native evidence.
**Read instead:** `../README.md` for navigation; `../conventions.md` for shared evidence and status rules.


## Shared `Resource` base

RTTI identifies `Resource` as a direct `s3dBase` base class. Constructor analysis establishes a size
of **0x12c bytes**:

| Offset | Size | Meaning |
|---:|---:|---|
| `+0x00` | 8 | `s3dBase`. |
| `+0x08` | 12 | Embedded `s3dIO`. |
| `+0x14` | 20 | Embedded `s3dLog`. |
| `+0x28` | 128 | Full path/cache key, 64 UTF-16 units. |
| `+0xa8` | 64 | Filename, 32 UTF-16 units. |
| `+0xe8` | 64 | Directory, 32 UTF-16 units. |
| `+0x128` | 4 | Unknown zero-initialized word. |

The vtable contains destructors, `Resource_SetEngine`, and a pure virtual loader slot.
`Resource_SetEngine` (`0x0000f3d4`) propagates to the IO and log members before the base.

`Resource_Initialize` (`0x000e4db8`) copies directory and filename, builds the full path, removes
the filename's four-character extension, and calls the virtual loader with the full path and
FilePak:

```c
fileName[StringLength(fileName) - 4] = 0;
return Load(fullPath, filePak);
```

The store is addressed as `resource + 0xa0 + 2 * length`, which is exactly `fileName[length - 4]`.
`Resource_GetPath` (`0x000e555c`) returns the full-path member at `+0x28` and is used by manager
release.

The original uses unbounded wide-string copies and no serialized-data bounds checks. The
reconstruction retains the format logic; valid inputs are assumed, as in the original.

## Common loader pattern and status codes

SOJ, SAI, and STX select the entry, seek to its end to obtain its size, allocate a temporary buffer,
seek back, read the complete entry, invoke a parser, and free the temporary buffer. Common statuses
are:

| Status | Meaning |
|---:|---|
| 0 | Success. |
| 3 | Entry selection/opening the resource failed in SOJ and STX. |
| 4 | Allocation failed. |
| 6 | Object/subrecord parse failure. |
| 8 | Size/tell failure. |

SAU and SAI propagate FilePak's selection status directly (normally 5). SOJ and STX translate it to
3. These values match the S2D SDK's `s2d::result` enum: 3 is `S2D_FILE`, 4 is `S2D_MEMORY`, 5 is
`S2D_ACCESS`, 6 is `S2D_FORMAT`, and 8 is `S2D_UNKNOWN`. The original debug calls target an empty
`NullLog` in this release; the reconstruction preserves those calls through `S3D_LOG`, with an
optional stdio backend. See `symbian3rd_logging.md` and `../analysis/s2dsdk_correlation.md`.

## SAU/WAR: `AudioData`

`AudioData` adds two words to `Resource`, giving a total size of 0x134:

| Offset | Type | Correct meaning |
|---:|---|---|
| `+0x12c` | `uint32_t` | Decoded PCM **sample count**, `compressedBytes * 2`. |
| `+0x130` | `int16_t *` | Mono signed-16-bit PCM allocation. |

`LoadSauResource` (`0x00114b30`) allocates `pcmSampleCount * 2` bytes. That is exactly two bytes for
every sample produced by `DecodeSauAdpcm`; there is no additional decoded-data tail.

`GetAudioDataPcmSampleCount` (`0x001145c8`) and `GetAudioDataPcmBuffer` (`0x001145f0`) expose these
fields. The mixer compares its sample position against the sample count, so its indexing is
consistent.

`DecodeSauAdpcm` (`0x00114ce0`) is headerless mono ADPCM. SAU consumes low nibbles before high
nibbles in the little-endian input stream; WAR is the same format with the opposite nibble order.
The decoder starts predictor and step index at zero, clamps the index to `0..88`, saturates output
to signed 16-bit range, and produces two samples per compressed byte. Since each original runtime
has a fixed order without runtime conversion, this was probably a compile-time engine option. The
reconstruction defaults to SAU and provides `SOFT3D_AUDIO_REVERSE_NIBBLE_ORDER=ON` for WAR.

## STX: `TextureRes` and `Texture`

`TextureRes` embeds a 0x58-byte `Texture` at `+0x12c`, giving 0x184 bytes total. Its loader at
`0x0000f500` forwards to the Texture loader at `0x000d84a0`. `TextureRes_SetEngine` (`0x0000f538`)
updates both the texture and resource base.

Recovered Texture fields:

| Offset | Type | Meaning |
|---:|---|---|
| `+0x28`, `+0x2c` | `uint32_t` | Width and height. |
| `+0x30`, `+0x34` | fixed `int32_t` | Width and height shifted left by 16; native getters `0x000b57ac` and `0x000b577c`. |
| `+0x38` | `int32_t` | Exact base-2 logarithm of width, or `-1` if width is not a power of two. |
| `+0x3c` | `uint16_t` | STX type byte. |
| `+0x40` | `uint32_t` | Pixel byte count: width × height × bytes per pixel. |
| `+0x44` | `uint8_t` | Bytes per pixel: type bits 4–5, with zero mapped to 4. |
| `+0x45` | `uint8_t` | Transparency-present flag. |
| `+0x46` | `uint8_t` | Transparent palette index/color. |
| `+0x48` | pointer | Pixel allocation base. |
| `+0x4c` | pointer | Four-byte-aligned pixel pointer within that allocation. |
| `+0x50` | `uint32_t` | Palette entry count; zero becomes 256 when palette data is present. |
| `+0x54` | pointer | Palette allocation. |

`ParseStxTexture` (`0x000d818c`) reads three little-endian 32-bit header words. The first packs
palette size, type, transparent color, and an unused high byte. Transparency is disabled when the
signed 16-bit combined transparency/unused field is negative; otherwise the low byte is the
transparent color.

If type bits 6–7 are nonzero, palette data precedes pixels. Bits equal to `0x40` select 64 bytes per
palette entry; other nonzero values select 2 bytes per entry. The palette input pointer advances to
a four-byte boundary. Palette presence does **not** force one-byte pixels: bits 4–5 independently
select 1/2/3 bytes, and zero still selects 4. Pixel storage is copied directly and remains
palette/index data, not converted RGBA.

`Texture_Reset` (`0x000d8744`) frees the pixel-allocation base and palette, nulls those two base
pointers, and clears width, height, bytes per pixel, and fixed width/height. Native retains the
aligned pixel pointer, pixel byte count, width logarithm, type, palette count, and transparency
fields. Portable reset additionally clears the aligned pointer and pixel byte count to prevent stale
host access. Both native constructors leave the width logarithm, type, and transparency fields
uninitialized until parsing; portable zero-initialization makes fresh-object queries deterministic.
These are intentional safety differences.

`Texture_Resize` (`0x000d7ff8`) calls reset, then uses `newType` only to select bytes per pixel. It
preserves the existing STX type byte and computes the width logarithm with `GetPow2`. Portable and
native retain the original nonterminating power-of-two search above `0x80000000`; valid resource
sizes match exactly.

### Standalone STX and `TextureTarget`

`Texture_LoadStxFile` (`0x000d85d4`) is the standalone-file counterpart of the archive loader. It
resets the texture, opens a wide path in binary-read mode, reads the complete file, and shares
`ParseStxTexture`. Native closes the file only on the success path before parsing; its open/tell/
allocation early returns leave the file open. Portable `Texture::LoadStxFile` closes every return
path to avoid leaking host descriptors.

The uncalled RTTI-less `TextureTarget` is 0x74 bytes. Its duplicate constructors at `0x000e1a00` and
`0x000e1aa0` establish:

| Offset | Type | Meaning |
|---:|---|---|
| `+0x00`, `+0x04` | `int32_t` | Target width and height. |
| `+0x08` | `int32_t` | Destination stride in bytes, `width * 4`. |
| `+0x0c` | `int32_t` | Tiled row count, `height + (height >> 1)`. |
| `+0x10` | `Vec2` | Zero-initialized target offset. |
| `+0x18` | `Texture` | Embedded 0x58-byte source texture. |
| `+0x70` | pointer | Optional owned tiling buffer. |

`TextureTarget_LoadStx` (`0x000e1b40`) first loads the embedded texture. A failed load returns
immediately and leaves any previous tiled allocation intact. Success releases that allocation. If
`strideBytes == texture.width`, the source remains the visible pixel store. Otherwise the target
allocates `strideBytes * tiledHeight` bytes, copies from the source, and resets the embedded
texture. The source-height getter is called but its value is unused.

Tiling compares the **four-byte stride directly with the source width**, not with source row bytes
or target width. Source X persists across output rows and wraps only when it becomes greater than
source width, so width itself is read once before wrapping. This is intentional native behavior, not
a conventional independent-row modulo. `TextureTarget::GetPixels` selects the tiled allocation when
present and the embedded texture otherwise.

Portable `TextureTarget` uses value ownership for the embedded texture and a `std::vector<uint8_t>`
for the tiled store. Null/invalid dimensions, allocation failure, and source exhaustion return
errors rather than reproducing native null dereferences or out-of-bounds reads. `Texture::Reset`
additionally clears the aligned pixel pointer and pixel size, avoiding stale native pointers. These
are intentional portable safety differences. `test_sdk_resource.cpp` covers exact synthetic
sequences, matching/different stride, repeated success, failure preserving the old tiled store,
insufficient source data, teardown, and real `aj_zhiwu_a.stx` pixels. That real file is 20,492 bytes:
header `0x00005240`, width/height 128, 4,096 palette bytes (64 entries × 64), and 16,384 one-byte
pixels. Persistent checks cover fixed dimensions `0x800000`, width log2 7, transparency color zero,
palette/pixel sizes, and both direct and paletted 1/2/3/4-byte pixel variants.

## SOJ: `ObjectRes`

`ObjectRes` is 0x15c bytes. `LoadSojResource` is `0x000e8198`; `ParseSojModel` is `0x000e829c`. The
parser allocates 0x34-byte material records and 0x30-byte surfaces, checks material errors, ignores
surface parser return values, and frees both arrays when surface count is zero.

The material records, bounding-box trailer, surface material/primitive fields, and vertex header
`format`, `strideBytes`, `vertexCount`, `dataByteSize` have the following current meanings.
The material texture name is packed into four words using 24 five-bit symbols. See
`../formats/soft3d_models_animations.md` for the complete layout and vertex flags.

## SAI: `Animation`

`Animation` is 0x178 bytes. `LoadSaiResource` is `0x00115184`; `ParseSaiAnimation` is `0x001152b0`.

The first two words are animation start/end times. Flags byte zero counts 24-byte bounding-volume
records, not transforms. Each keyframe is a time followed by nine sign/magnitude rotation terms and
three translation words, expanded into a 16.16 fixed-point 4×4 matrix. The optional morph section
contains time-keyed pairs of 3D vectors. `Animation_SampleTransform` (`0x00115f30`) and
`Animation_SampleMorph` (`0x001166b4`) establish interpolation and reciprocal-table truncation
behavior. See `../formats/soft3d_models_animations.md` for the complete layout and timing
semantics.

## Verification

Verification: [`test_s3dresmanager.cpp`](../../Reversed_Game/tests/test_s3dresmanager.cpp); native evidence and dispositions: [P05](../status/parity/P05.md); current matrix: [recorded baseline](../status/human_validation.md#recorded-reproduction-baseline).

## Parity native behavior

These scoped native-behavior records belong to the parity rows in `../status/parity/P05.md`. Dispositions and tests are not repeated here.

| ID | Scoped native behavior and branches |
|---|---|
| <a id="p05-e01"></a>**P05-E01** | Whole-entry read/status mapping; material count/records, surface count/two unknown words, six bounds words. Frees prior arrays; zero surfaces frees both arrays after bounds but returns success and retains counts. |
| <a id="p05-e02"></a>**P05-E02** | 52 serialized bytes to 0x34 internal material; RGB565, cull offset, 0xff detail/blend behavior, low16 flags, four packed words, U/V and coordinate modes. 24 five-bit symbols with alphabet code 31 terminator. |
| <a id="p05-e03"></a>**P05-E03** | List index count=count*3, other topology=count+2. Copies dataByteSize then advances dataByteSize&~3 for both streams. Native stores stride/4; portable keeps byte stride and consumers index by bytes directly. Top level ignores surface statuses. |
| <a id="p05-e04"></a>**P05-E04** | Start/end/flags, bounds count and one-bounds duplication, signed track count+padding, 0x44 keyframes with nine signed magnitudes/translations/constants, optional two-target morph records. Reset frees arrays only, not counts. |
| <a id="p05-e05"></a>**P05-E05** | 12-byte header, signed16 transparency, independent depth bits 4–5 (zero=4), palette bits 6–7, zero palette count->256, 64/2-byte entries and round-up cursor, wrapped pixel size/alignment/copy/GetPow2. |
| <a id="p05-e06"></a>**P05-E06** | Both Texture constructors have identical ordinary initialization. Reset frees allocations and clears width/height/depth/fixed dimensions only. TextureRes SetEngine targets embedded Texture +0x12c then Resource, not a duplicate Resource-only body. |
