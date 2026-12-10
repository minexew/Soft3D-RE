# Symbian 3rd image loader

**Covers:** Symbian 3rd image loader.
**Read when:** working on this format, subsystem, analysis, or its native evidence.
**Read instead:** `../README.md` for navigation; `../conventions.md` for shared evidence and status rules.


## `s3dImageLoader` RTTI and lifecycle

`s3dImageLoader` is a real portable engine class, not an S3DTEX handler. Its RTTI record is at
`0x00146600`, its encoded name at `0x001465ec`, and its vtable starts at `0x001465d8`. It derives
from `s3dBase` and embeds `s3dIO` at `+0x08` and `s3dLog` at `+0x14`.

The recovered virtual methods are:

- `S3dImageLoader_SetEngine` (`0x0009f69c`): propagates the engine to the embedded IO and log
  objects, then to the base;
- `S3dImageLoader_DeletingDtor` (`0x0009f798`): destroys the log, IO, and base subobjects and
  conditionally frees the instance.

The class has no S3DTEX method or resource-extension string. Soft3D `TextureRes` continues to load
STX through `Texture_LoadStx`/`TextureRes_LoadStx`.

## TGA entry point

`ImageLoader_LoadTGA` (`0x0009ebac`) is present but has no caller in the
examined binary. It accepts a wide path and a 20-byte output record:

```c
struct ImageInfo {
    uint8_t *palette;   // +0x00, initialized to null; TGA does not populate it
    uint8_t *data;      // +0x04, allocated RGB(A) pixels
    int32_t width;      // +0x08
    int32_t height;     // +0x0c
    int32_t bitDepth;   // +0x10, actually bytes per pixel: 3 or 4
};
```

The loader supports only non-paletted true-color TGA:

- image type 2, uncompressed;
- image type 10, run-length encoded;
- 24-bit BGR and 32-bit BGRA input;
- color-map type zero;
- an optional ID field, skipped using header byte zero.

It reads the whole file, allocates `width * height * (bits / 8)`, converts BGR(A) to RGB(A), and
writes scanlines in reverse order. The descriptor's origin bits are not consulted. RLE packets may
cross scanline boundaries; packet length is `(control & 0x7f) + 1`, with bit `0x80` selecting a
repeated pixel rather than a raw run.

Return codes are `S3D_OK` (0), `S3D_FILE` (3), `S3D_UNKNOWN` (8) for a failed size query,
`S3D_MEMORY` (4), and `S3D_FORMAT` (6) for unsupported input. Diagnostic strings occupy
`0x001464d8..0x00146588`; release builds route them to `NullLog`.

## Portable implementation and safety

`Reversed_Game/src/soft3d/s3dImageLoader.*` implements the class, engine propagation, file entry point,
parser, and `ImageInfo::Free`. `ParseTga` exposes the memory parser; `LoadTGA` exercises real `s3dIO`.
Portable checks reject malformed headers, dimensions, overflow, packets, and source bounds and release
storage on errors. These are malformed-input safety differences; valid decoding is unchanged.
Palette/color-mapped, grayscale, 15/16-bit, and origin-aware variants remain unsupported.
## Verification

Verification: [`test_image.cpp`](../../Reversed_Game/tests/test_image.cpp); native evidence and dispositions: [P05](../../status/parity/P05.md); current matrix: [recorded baseline](../../status/human_validation.md#recorded-reproduction-baseline).

## Parity native behavior

These scoped native-behavior records belong to the parity rows in `../status/parity/P05.md`. Dispositions and tests are not repeated here.

| ID | Scoped native behavior and branches |
|---|---|
| <a id="p05-d04"></a>**P05-D04** | Native zeroes 20-byte output, opens rb, obtains whole size, allocates/reads/closes, parses and frees temporary input. Supports status 3/8/4/6 on scoped branches. Engine order IO/log/base. |
| <a id="p05-d05"></a>**P05-D05** | Types 2/10, colorMapType 0, 24/32 bits, ID skip, BGR(A)->RGB(A), bottom-up rows, raw/repeat RLE packets crossing rows; descriptor origin ignored. |
| <a id="p05-d06"></a>**P05-D06** | Actual order is FillMemory(destination,value,bytes). Second argument becomes memset's value and third becomes count; returns original destination. |
