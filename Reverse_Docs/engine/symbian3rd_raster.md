# Symbian 3rd renderer and rasterizer

**Covers:** Symbian 3rd renderer and rasterizer.
**Read when:** working on this format, subsystem, analysis, or its native evidence.
**Read instead:** `../README.md` for navigation; `../conventions.md` for shared evidence and status rules.


## Scope

This document records the portable object-rendering path recovered from `SymbianBin/out.bin`. It
covers `Renderer`, `Raster`, SOJ material state, projection/clipping, edge walking, and the 100-entry
scanline table. Native addressing follows `../conventions.md`. BSP lightmapped span rendering uses its
own perspective-correct path; see `../formats/sbp_format.md`.

The corresponding portable code is `Reversed_Game/src/soft3d/Renderer.*`, `Raster.*`, `Object.*`,
and `ObjectRes.*`. Exact directed tests are in `Reversed_Game/tests/test_raster.cpp`.

## Renderer entry points and vertex records

- `Renderer_DrawSequential` (`0x000b106c`) reads consecutive source vertices.
- `Renderer_DrawIndexed` (`0x000b1404`) reads 16-bit indices.
- `Renderer_DrawIndexedTextured` (`0x000b1c38`) combines a primary and optional secondary vertex
  stream. If color bit `0x08` is present, it clears normal bit `0x02`.
- Primitive types are 4 = list, 5 = strip, and 6 = fan. Strips swap the second and third vertex on
  odd triangles; fans retain the first vertex.
- `Renderer_PrepareDrawState` (`0x000b5144`) computes model-view state and lighting flags. Lighting
  requires a normal, no vertex color, and the object lighting flag. Texturing has a native enable
  flag independent of the texture pointer: it is set only with UVs and a nonnull texture. The Raster
  constructor initializes this flag to zero, and `Raster_SetTexture` (`0x000ca194`) does not change it.
- Matrix-indexed vertices select a 0x40-byte palette matrix. The normal `Renderer_TransformVertex`
  path uses the raw serialized index directly. The indexed-textured two-stream reader applies
  `>> 16` to both primary and secondary inputs; an out-of-range stream index marks clip flag `0x40`.

The renderer keeps view at `0x94`, projection at `0xd4`, combined view-projection at `0x114`, and
model-view-projection at `0x154`. `Renderer_UpdateViewProjection` (`0x00050e4c`) copies the camera view and recomputes the combined matrix.
`Object_UpdateMatrixPalette` and `Renderer_PrepareDrawState` consume the combined matrix;
`Object_GetCameraDepth` deliberately uses view only. For both palette and non-palette vertices, X/Y
use matrix rows 0/1 and camera Z uses the **entire row 3** `(m3,m7,m11,m15)`, which is homogeneous
depth after projection. This applies to the ordinary and indexed two-stream bodies.

ARM matrix multiplication and ordinary vertex transformation accumulate each dot product in signed
64-bit form and shift once by 16 where those helpers are called. Portable `Multiply` and `Transform`
use the same accumulation. The indexed two-stream transform instead uses separate fixed multiplies
and additions for each coordinate. `Renderer_ProjectPoint` and `Object_GetCameraDepth` are separate
native multiply/add sequences and retain per-product truncation.

`Renderer_ctor` (`0x000b0454`) establishes native initial state before Camera installation: identity
model/view, `PerspectiveTanMatrix(0x400, descriptorAspect, 0x10000, 0x8c0000)` projection, cull mode
2, lighting and ambient-only disabled, material directional scale `0x8000`, zero object/animated/
minimum intensities, and reset light parameters with global direction `(0,0,1)` and scale 1. Portable
construction now derives the same projection from width/height and applies those defaults. Synthetic
tests that intentionally use identity projection or another cull/lighting mode set it explicitly.

The transformed clip record is 0x34 bytes:

| Offset | Meaning |
|---:|---|
| `+0x00` | Projection/lighting cache flags. |
| `+0x02` | Clip flags. |
| `+0x04`, `+0x08`, `+0x10` | Camera-space X/Y/Z before projection. |
| `+0x0c` | Reciprocal depth written by projection; this is distinct from camera Z at `+0x10`. |
| `+0x14`, `+0x18` | Integer screen X/Y after projection. |
| `+0x1c`, `+0x20`, `+0x24` | Normal XYZ used by lighting. |
| `+0x28`, `+0x2c` | Fixed-point U/V. |
| `+0x30` | Fixed-point palette intensity. |

Ghidra's `RendererClipVertex` structure records this exact 0x34-byte layout. `RendererViewport` is a
separate 0x28-byte structure containing integer bounds, integer and fixed half sizes, and adjusted
centers.

## Projection and clipping

`Renderer_ClipAndRasterizeTriangle` (`0x000b2d54`) rejects triangles with a shared clip flag, any
invalid-stream-palette flag `0x40`, and any vertex beyond the far plane. The normal near plane is
Z=1.0. Ordinary sequential/indexed transformation (`0x000b20d4`) uses far limit `0xa00000` (160.0);
the indexed two-stream transform (`0x000b23e0`) uses `0x8c0000` (140.0). These limits are path-owned
and must not be unified.

Camera-space side tests are `x < -z`, `x > z`, `y < -z`, and `y > z`. Vertices are projected by
`Viewport_ProjectVertex` (`0x000d77a8`), called through `Renderer_ProjectVertex` (`0x000b5988`). It
uses the global reciprocal table at `0x00160080`:

```text
table[0] = 0x7fffffff
table[n] = floor(0x40000000 / n), n > 0
```

The normalization ladder and truncation are original behavior, including its overflow/wrap cases; it
must not be replaced with an ideal floating-point reciprocal. Its final step tests the shifted value
with `MOVS value << 1`: when the low 31 bits are zero, the value shifts to zero and selects table
entry zero. For example, camera depth 2.0 produces reciprocal `0xfffffc00`; this original overflow
is covered indirectly by the rendering fixtures and must not be sanitized away. Normal projection
multiplies by integer half-width/half-height at viewport `+0x10/+0x14` and adds the fixed half-size
fields at `+0x18/+0x1c` directly. It does **not** subtract `0x8000`. The viewport separately stores
adjusted centers `(halfSize << 16) - 0x8000` at `+0x20/+0x24` for other consumers; the near-edge
clipper has its own scale/center layout and does use adjusted centers. Projected X/Y add `0xffff` before an arithmetic `>> 16`.

The A320 implementation at `0x80a22ac4` is materially different: it computes reciprocal depth as
`(0x40000000 / (cameraZ >> 2)) << 8` with direct signed division. This retains finer depth steps than
ARM's normalized table and `<< 10`; the A320 BSP still uses its reciprocal16 path. Substituting the A320
formula is therefore a cross-platform behavior choice, not an ARM parity correction. Its experimental
effect on the Lord arena seal is recorded in `../status/human_validation.md#h-lord-arena-001`.

Near clipping (`Renderer_ClipNearEdge`, `0x000d5f2c`) interpolates camera positions, UVs, and
intensity at Z=1.0. Its reciprocal-depth output is the original constant `0x1000000`, not a
recomputed ideal value. The clipping pipeline executes near, left, right, **bottom, top** in that order;
`Renderer_ClipPolygonEdge` (`0x000d5504`) supplies the four screen-edge callbacks and uses
reciprocal-table interpolation. Clip bit 1 is left, bit 2 right, bit 4 top (`screenY < top`), and bit 8
bottom (`screenY > bottom`). Screen X/Y interpolation rounds with `0x8000`; reciprocal depth, UVs, and
intensity use fixed-point multiplication without that rounding.

`Renderer_CheckTriangleWinding` (`0x000b4a6c`) computes a signed 32-bit area, rejects zero area,
culls negative area in mode 1, and culls positive area in mode 2. Mode 0 renders both windings.
Arithmetic wraps as on ARM.

Culling is decided once per source triangle. Without near clipping, ARM tests the original projected
triangle before screen clipping. Near clipping defers the test to the first three vertices of the
near-clipped polygon. Later screen-clipped fan triangles are not culled independently. The lamp's separate animated insect cards are intentional and must not be removed as stray geometry.
`Viewport_SetBounds` (`0x000d75e0`) establishes viewport bounds, half sizes, and adjusted centers.

`Camera_SetViewport` (`0x000fd41c`) updates the camera and propagates the viewport to the renderer.
Right/bottom are `left + width` and `top + height`; integer halves use `>> 1`, fixed halves are
those integers shifted left 16, and centers are `origin + half - 0x8000`. Normal vertex projection
uses unadjusted halves, while point projection and near intersections use adjusted centers. Screen
clipping uses the configured left/right/top/bottom rather than assuming a zero-origin full-screen
viewport. Synthetic tests cover a negative origin and propagation from camera to renderer; all
original full-screen hashes remain unchanged.

## SOJ material state

The parsed material remains 0x34 bytes. The renderer-facing names are:

| Offset | Recovered meaning |
|---:|---|
| `+0x00` | `directionalScale`: scales positive directional-light contribution. |
| `+0x04` | `ambientIntensity`: base/ambient contribution. |
| `+0x08` | RGB565 flat color. |
| `+0x0c` | `cullMode`, not the RGB blend mode. |
| `+0x10` | `blendMode`: 0 copy, 1 = 75% destination/25% source, 2 = 50/50, 3 = 25% destination/75% source. Selector `0x00ff` requests detail alpha and is converted to zero. |
| `+0x14` | Texture-present flag. |
| `+0x16` | Detail-texture flag. |
| `+0x18` | Four packed texture-name words. |
| `+0x28`, `+0x2c` | Per-render U/V texture-scroll velocities. |
| `+0x30` | Coordinate mode: 3 generates UVs from transformed normals; 0/4 use stored UVs plus offsets. |

Only blend level zero writes depth by default. `ObjectMaterial_Update` (`0x000ed6d4`) advances and
bounces the runtime intensity between its limits, adds the U/V speeds once per rendered surface, and
wraps at positive/negative texture-size limits with one subtraction/addition. The runtime material
starts with intensity and minimum `0x1999`, maximum `0x10000`, and zero speed. Normal object rendering
passes the runtime blend field to the portable draw helper; reopening the serialized SOJ blend field
would ignore the 3 → 2 → 1 destruction/death transitions and leave models opaque until removal.

For lighting, `Renderer_PrepareDrawState` transforms the global direction through the model matrix's
inverse 3×3, then **negates and normalizes** it (`Plane_SetFromPointNormal`, `0x000b5490`). The
effective directional multiplier is `material[0] * globalDirectionalScale`; the helper at
`0x00031ac4` writes that global scale at
light-parameters `+0x1c`. The helper at `0x00031a94` writes the source direction at `+0x10`.
Portable exposes these as `SetGlobalLightDirection` and `SetDirectionalLightScale`. The portable
path uses the shared `Inverse3x3` and preserves the direction sign; omitting the negation reverses
directional lighting on characters. `Renderer_ComputeVertexLighting` (`0x000b4be8`) adds only a
positive directional term to `material[1] + objectIntensity + animatedMaterialIntensity`, clamps the
base to the renderer minimum, and computes:

```text
if base < 0x10000: intensity = (0x10000 - base) * 0x1f00
else:              intensity = 0
```

This inverted value is interpolated as a palette selector. The raster edge setup converts intensity
with `>> 16`. Generic lit loops then use an arithmetic `>> 8` without a signed guard. The ordinary
emitter first clamps negative scan-record intensity to zero; a malformed direct-selector call can
still compute an out-of-range palette address, whose memory behavior remains UNVERIFIED. Optimized
selector 85 (`0x000c4a18`) is different: at `0x000c4b28`–`0x000c4b30`, both the shift and OR are
conditional on intensity > 0. For zero or negative intensity it leaves the serialized texel byte
unchanged and uses that byte as the halfword palette index. For positive intensity it uses
`(index << 5) | (intensity >> 8)`, including a positive value whose shifted level is zero. Unshaded
textured paths use palette level 15.

Mode-3 coordinates use the model-transformed normal:

```text
u = fixedMultiply((normalX >> 1) + 0x8000, textureFixedWidth)
v = fixedMultiply((normalY >> 1) + 0x8000, textureFixedHeight)
```

## Fixed-point triangle and span walking

`Raster_PrepareTriangle` (`0x000ca29c`) adds the depth bias (`input bias >> 8`) to the reciprocal-depth
fields, then clamps the integer palette-intensity fields at `+0x1c/+0x34/+0x4c` to at least `0x200`.
The clipped-polygon path instead clamps fixed intensity at record `+0x30` before conversion.
`Raster_SelectEdgeOrder` (`0x000ca600`) chooses the edge ordering from signed area and Y ordering. The
clipped-polygon path uses `Raster_PrepareClippedPolygon` (`0x000cba40`),
`Raster_SelectPolygonExtrema` (`0x000cbd38`), and `Raster_RasterizePolygon` (`0x000cc24c`).

`Raster_ComputeAttributeDeltas` (`0x000cdcb8`) computes affine X/Y deltas for reciprocal depth, U,
V, and palette intensity. It uses the reciprocal table and fixed shifts/wrapping; there is no
perspective divide in the SOJ UV inner loops. BSP lightmapping is the separate perspective-correct
implementation.

`Raster_SetupEdge` (`0x000ce170`) and `Raster_ComputeEdgeStep` (`0x000c93ac`) calculate an integer X
step and a nonnegative remainder using floor division. Each emitted span starts at the current
integer edge positions. `Raster_EmitScanline` (`0x000ce27c`) advances X and all attributes after
emitting the row. After adding `errorStep`, a negative error uses the base X step; a nonnegative error
uses X step + 1 and subtracts the edge height from the error. The inner-loop pixel count is
`rightX - leftX`; zero and negative counts emit nothing, and the right edge is excluded. The ordinary
emitter clamps negative scan-record intensity to zero before selector calls.

ARM selects edge tables using both the original signed area and the Y-order swaps, including
dedicated flat-top/flat-bottom cases. The portable sorter must therefore determine left/right span
direction from the **post-sort** signed area. Using the pre-sort area reverses spans when sorting
swaps an odd number of vertices. The real lamp cable is a positive-area, flat-bottom triangle whose sorted winding is negative. Attribute
interpolation still uses the original vertex order and original area.

Each scan record is 0x18 bytes:

```text
s32 rightX
u32 *destination
s32 reciprocalDepth
s32 u
s32 v
s32 intensity
```

The destination word contains RGB565 in bits 0–15 and reciprocal-depth information in bits 16–31.
The depth value written by the object rasterizer is:

```text
depthWord = ((reciprocalDepth & 0x00ffffff) >> 8) << 16
```

## Scanline selector table

The table at `0x0015b650` has 100 two-word descriptors. `Raster_PrepareTriangle` computes:

```text
selector = 0
if depthWrite: selector += 50
if depthTest:  selector += 25

if textured:
    selector += 5
    if colorKey: selector += 10  // total texture/key group offset 15
    if shading:  selector += 5

if detailTexture: selector += 4
else if blendMode is 1..3: selector += blendMode
```

Thus each five-entry texture group consists of copy, blend 1, blend 2, blend 3, and detail-alpha.
Flat selector 4 in each depth group aliases the corresponding flat blend-2 body: selectors 4, 29, 54,
and 79 dispatch to `0x000b5d98`, `0x000ba10c`, `0x000beb58`, and `0x000c36f4`. A nonnull detail
pointer therefore makes untextured geometry blend 50/50 even though no detail sample occurs. The
portable implementation evaluates the same state combinations without reproducing function-pointer
dispatch overhead.

Depth behavior is independent:

- No test/no write: replace or blend RGB and preserve the old high halfword.
- Test only: compare the entire old 32-bit pixel with the new depth word, then alter only RGB. The
  old depth is preserved. Flat selectors 27/29 are a special threshold form: they compare unsigned
  `oldPixel <= reciprocalDepth << 8` without applying the usual 24-bit packed-depth mask.
- Write only: replace or blend RGB and write the new depth without a comparison.
- Test and write: compare, then replace/blend RGB and write depth.

Most comparisons are unsigned full-word `oldPixel <= depthWord`. Since the low RGB half
participates, equal-depth pixels with different colors need not compare equal. Generic write and
test/write paths construct the masked packed-depth word. The optimized textured-copy selectors 80
(`0x000c3b24`) and 85 (`0x000c4a18`) instead use a signed comparison against that masked word.
A near reciprocal such as `0x9bbc00` is negative under this comparison and does not replace a
positive older pixel; this native boundary is covered by the selector regressions.

Color-key paths compare the serialized texture index with STX's transparent index before palette
lookup. Detail paths sample the secondary texture at the same computed offset and use its byte as
0–32 alpha. Alpha 0/1 preserves destination RGB, 2–30 interpolate packed RGB565, and 31+ copy source
RGB. Detail alpha takes precedence over the ordinary blend field. Depth writes still occur when
detail alpha preserves RGB.

## Indexed-texture addressing

The ARM listing at `Raster_InnerLoop05_TextureCopy` (`0x000b60c8`) proves that the final right shift applies to the **whole sum**:

```text
maxU = (textureWidth - 1) << 16
maxV = (textureHeight - 1) << 16
sourceOffset = (((v & maxV) << textureWidthShift) + (u & maxU)) >> 16
```

V selects serialized rows directly; there is no vertical inversion.

`Texture_GetPaletteEntry` (`0x000c8024`) reads the extended palette at:

```text
paletteOffset = ((textureIndex << 5) | intensity) * 2
```

Texture `+0x54` is therefore the palette allocation, not an unidentified secondary allocation. STX
`+0x45` enables the color key and `+0x46` stores its index.

## Sprite and target-span APIs

`Renderer_RenderSprite` (`0x000b446c`) is a distinct uncalled sprite submission routine, not the
ordinary indexed-triangle entrypoint. A null source rectangle selects the full current texture. It
uses **view-projection only**, without the current model matrix. Depth is homogeneous W from row 3,
just as in `Renderer_ProjectPoint`; X/Y come from rows 0/1 with separate fixed multiplies/adds. It
rejects `W <= 0x10000` and `W >= 0x8c0000`, computes `0x1000000 / W`, and projects X/Y with the
viewport's adjusted centers. Consequently identity view-projection has W=1 and rejects every input,
regardless of its Z coordinate. Destination edges are the projected center plus/minus half the
source width and height, converted with arithmetic `>> 16` and no rounding. It stores
`(reciprocal >> 8) << 16` as packed depth and `color >> 8` as palette intensity before calling
`Texture_PrepareScaledDraw` (`0x000cec48`).

Scaled preparation computes 16.16 source/destination ratios, clips left/right/top/bottom, and
adjusts the corresponding source edges with fixed-point truncation. Portable
`Renderer::RenderSprite` preserves that setup and `Raster::DrawScaled` consumes the quad with
nearest-neighbor sampling, extended-palette intensity, color keys, existing blend/detail/depth
state, and four-byte RGB565/depth targets. Null textures, empty rectangles, and source-bound
violations are guarded as portable safety differences. Exact tests cover full/custom source
rectangles, palette intensity 0 and 15, `0x55550000`-based depth at Z=3 under a W=Z projection,
model independence, left clipping, both rejection boundaries, and identity-W rejection.

`Texture_FillColor16` (`0x000ce6b8`) writes only the RGB565 low halfword of each four-byte target
pixel, preserving depth/high data. `Texture_FillColor32` (`0x000ce804`) writes the complete word.
Both native functions use a do/while loop with no clipping, so a zero count still writes once and
invalid coordinates are unchecked. Public `Raster::FillColor16` and `FillColor32` retain the
valid-span arithmetic but intentionally add clipping and return immediately for nonpositive counts
or invalid target rows. Directed tests verify high-half preservation, complete-word replacement,
both horizontal clip edges, zero counts, and invalid rows. The uncalled `Texture_PrepareClippedDraw`
(`0x000ce8a4`) remains internal setup, not a separate public SDK entrypoint.

## Current raster regression boundaries

Fixed division uses multiplication by `0x10000` rather than an undefined negative left shift while
retaining the same quotient. Lamp regression hashes are `0xc6cfa92b` at time 0 and `0xe82e7658` at
time 1200. The lossy `SymbianMenuFrames` sequence was compared visually without hashing it; frame 181
still has a visible lamp-size/height mismatch. Full pixel parity is not established.
## Verification

Verification: [`test_raster.cpp`](../../Reversed_Game/tests/test_raster.cpp), [`test_sdk_resource.cpp`](../../Reversed_Game/tests/test_sdk_resource.cpp), [`test_effects.cpp`](../../Reversed_Game/tests/test_effects.cpp), [`test_spl.cpp`](../../Reversed_Game/tests/test_spl.cpp), [`test_bsprender.cpp`](../../Reversed_Game/tests/test_bsprender.cpp); native evidence and dispositions: [P20](../status/parity/P20.md); current matrix: [recorded baseline](../status/human_validation.md#recorded-reproduction-baseline).
