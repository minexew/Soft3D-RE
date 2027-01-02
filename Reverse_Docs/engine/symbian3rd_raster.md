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
model/view, projection from `Matrix4_SetPerspectiveTanPositiveDepth` (`0x001223ac`, angle `0x400`,
descriptor aspect, near `0x10000`, far `0x8c0000`) stored at `Renderer+0xd4`, cull mode 2, lighting and
ambient-only disabled, material directional scale `0x8000`, zero object/animated/minimum intensities,
and reset light parameters with global direction `(0,0,1)` and scale 1. Executing `0x1223ac` in
Unicorn with `angle=0x400`, `aspect=87381` (`FixedDivide(320<<16,240<<16)`), near `0x10000`, far
`0x8c0000` produces `[118667,0,0,0, 0,158223,0,0, 0,0,66007,65536, 0,0,-66007,0]` (`PerspectiveTanMatrixPositiveDepth`
in portable `Fixed.cpp`), matching the runtime projection in battle captures. It is the positive-depth
builder, distinct from negative-depth `Matrix4_SetPerspectiveTanNegativeDepth` (`0x00122674`). Native `Camera` never pushes a different projection onto the renderer:
`Camera_UpdateProjectionEmpty` (`0x000fd510`) is a pure
thunk to the shared empty body `0x000fd544` (`BspUnit_UpdateEmpty`) called only from `Camera_Ctor`
(`0xfcf2c`) and `Camera_CtorDuplicate` (`0xfc8a4`), and `Camera_SetProjection` (`0x000fd138`, which
contains a call to `0x1223ac` at `0xfd410`) has **0 xrefs**. Portable `Renderer` construction also uses
`PerspectiveTanMatrixPositiveDepth(0x400, aspectRatio, fixedOne, 0x8c0000)` (`Renderer.cpp`), and
portable `Camera::ApplyProjection` pushes the equivalent positive-depth matrix to `Renderer`, giving
the same runtime `Renderer+0xd4` projection values. Synthetic tests that intentionally use identity
projection or another cull/lighting mode set it explicitly.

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

`Renderer_CheckTriangleWinding` (`0x000b4a6c`) computes signed 32-bit area
`(y0-y1)*(x0-x2) - (y0-y2)*(x0-x1)` from projected integer screen coordinates, rejects coincident
vertex pairs (`x0==x1 && y0==y1` or `x0==x2 && y0==y2`) and zero area, stores `area` at `raster+0x1f4`
(offset 500), culls negative area in mode 1 (keeps positive), and culls positive area in mode 2 (keeps
negative). Mode 0 renders both windings. Arithmetic wraps as on ARM; portable `TriangleArea` and
`ClipAndRasterizeTriangle` use the same formula and `cullMode` comparisons.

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

Exact center and reciprocal contrast between model and BSP projection (all native):
`Viewport_SetBounds` (`0x000d75e0`) writes integer `nHalfWidth`/`nHalfHeight` at `+0x10/+0x14`
(`width>>1`, `height>>1`), fixed `nHalfWidthFixed`/`nHalfHeightFixed` at `+0x18/+0x1c`
(`(width>>1)<<16`, `(height>>1)<<16` = `(160.0, 120.0)` fixed at 320×240), and adjusted
`nCenterXFixed`/`nCenterYFixed` at `+0x20/+0x24` (`(left<<16) + nHalfWidthFixed - 0x8000` and
likewise Y = `(159.5, 119.5)` fixed at 320×240 origin 0). Model `Viewport_ProjectVertex` (`0xd77a8`)
multiplies by integer `nHalfWidth`/`nHalfHeight` and adds/subtracts **`nHalfWidthFixed`/`nHalfHeightFixed`
at `+0x18/+0x1c` (`(160,120)`)**, with reciprocal ladder output scaled by `0x400` (`lsl #0xa` at
`0xd783c`, i.e. `<<10`, sign-corrected with `rsbne` at `0xd7844`), so vertex `inverseDepth` is a
multiple of `1024` and vertex `depth16` is a multiple of **4 LSBs**. Native `Viewport_ProjectVertex`
matched portable `ProjectVertex` on 2,000/2,000 random and extreme cases in Unicorn. By contrast, BSP
point projection `FixedMat4_ProjectPointNormalized` (`0x000b42c0`) loads four words from
`Renderer+0x1ac` = viewport `+0x18` (`nHalfWidthFixed` scale at `vp+0x18/+0x1c`, centers at `vp+0x20/+0x24`
= **`nCenterXFixed`/`nCenterYFixed` `(159.5,119.5)`**), uses reciprocal table value with `depth` clamped
`>= 0x10000` then `depth >> 5` ladder and `<<5` (`lsl #5` at `0xb43ac`), and stores `reciprocal >> 8` at
output `+8` (`0xb445c`). BSP plane depth rays likewise use adjusted centers copied from
`Renderer+0x1b4/+0x1b8` (`vp+0x20/+0x24`) and plane `ReciprocalSigned` (`0x001069a8`, magnitude ladder
thresholds `0x10000..0x4000000` and `<<8` depth scale) — a different reciprocal ladder/scale and a
0.5-pixel center offset from model `Viewport_ProjectVertex`. Both are original ARM arithmetic; on
identical captured inputs native BSP `depth16` matched portable `Bsp::RasterizeFace` depth on every
disputed rune and paper candidate pixel (see [SBP rendering](../formats/sbp_format.md#rendering-and-projection)).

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

`Raster_PrepareTriangle` (`0x000ca29c`) adds the stored depth bias (`input bias >> 8` from
`Raster_SetDepthBias` `0x000ec8ec`, held at `raster+0x1e58`) to the three reciprocal-depth fields, then
clamps the three **integer** palette-intensity fields at `raster+0x1c`, `+0x34`, `+0x4c` (stride `0x18`
bytes per vertex slot; field offsets `+0x1c/+0x34/+0x4c` from `Raster*`) to at least `0x200`
(`0xca324`–`0xca388`). For native direct triangles these slots were already converted from fixed
intensity by `FixedToInt` (`asr #16` via `0x000b58ec`) in `Renderer_ClipAndRasterizeTriangle` (`0xb2d54`,
unclipped branch) and in the fan loop of `Renderer_ClipPolygonAndRasterize` (`0xd6268`), so direct-path
intensity is `max(sourceFixed >> 16, 0x200)`. `Raster_PrepareTriangle` optionally recomputes `area`
when `param_2` (`recomputeArea`, `r1`) is nonzero (`0xd6268` fan calls pass `r1 = 1`; unclipped `0xb2d54`
passes `r1 = 0` reusing `raster+0x1f4` from `CheckTriangleWinding`), then calls
`Raster_SelectEdgeOrder` (`0x000ca600`) and `Raster_RasterizeTriangle` (`0x000ca800`).

`Raster_PrepareClippedPolygon` (`0x000cba40`) adds depth bias at `Raster* + i*0x34 + 0x60` and clamps
**fixed-point** intensity at **`Raster* + i*0x34 + 0x84`** to `0x200` (`0xcbaf4`–`0xcbb88`; polygon
record array base `raster+0x60`, stride `0x34` = 52 bytes, intensity field `+0x24` from record base).
`Raster_RasterizePolygon` (`0x000cc24c`, after `Raster_SelectPolygonExtrema` `0x000cbd38`) then converts
that Fixed intensity with `FixedToInt` (`bl 0xb58ec` at `0xcc4e8` and `0xcd208`), yielding
`max(sourceFixed, 0x200) >> 16` (minimum integer intensity `0`, palette shade level `0`, before the
ordinary emitter's separate negative clamp), and emits scanlines through the same `Raster_SetupEdge`
(`0x000ce170`) and `Raster_EmitScanline` (`0x000ce27c`) used by triangles. Both `Raster_PrepareTriangle`
and `Raster_PrepareClippedPolygon` select from the **same** 100-entry descriptor table at `0x0015b650`
(literal-pool globals at `0xca5fc` and `0xcbd34` both contain `0x0015b650`).

Which native intensity path runs is chosen in `Renderer_ClipPolygonAndRasterize` (`0x000d6268`) by
`sVar1`, the polygon vertex count **after near clipping and before screen clipping**, plus the unclipped
flag branch in `Renderer_ClipAndRasterizeTriangle` (`0xb2d54`):
- Original triangle with no clipping flags (`uVar` clip flags all zero in `0xb2d54`): direct unclipped
  `Raster_PrepareTriangle` path (`max(src>>16, 0x200)`).
- `flags != 0` and `sVar1 == 3` (screen-clipped original triangle, or near-clipped polygon still size 3):
  polygon-walker path via `Raster_PrepareClippedPolygon` (`max(src, 0x200) >> 16` intensity).
- `sVar1 > 3` (near clipping produced >3 vertices): native fans `(v0, v_i, v_{i+1})` for
  `i = 1..postScreenCount-2` with **no per-fan cull** (`CheckTriangleWinding` ran once before screen
  clipping on the first three near-clipped vertices) and calls `Raster_PrepareTriangle(raster, 1)` on
  each fan triangle -> direct integer `max(src>>16, 0x200)` path even for fan triangles.

Portable mapping (`src/soft3d/Renderer.cpp`, `src/soft3d/Raster.cpp`): `ClipAndRasterizeTriangle`
captures `preScreenSize = polygon.size()` immediately before `ClipScreenEdges` and calls
`RasterizePolygon(polygon, flags == 0 || preScreenSize > 3)`; `RasterizePolygon` passes
`!directTriangle` as `Raster::RasterizeTriangle`'s `originalClippedPolygon` parameter. Thus direct
triangles (`flags == 0` unclipped and `preScreenSize > 3` fans) use `max(source->intensity >> 16, 0x200)`
while native polygon-walker cases use `max(source->intensity, 0x200) >> 16`. Native Unicorn execution
of real paper `oi_xiaoshuo` selector-95 triangles confirmed the direct branch: at frame `2251`
(intensity 0 before clamp) native produces palette level `0x200>>8 = 2` and exact 32-bit words
(`max(src>>16, 0x200)` matched native Unicorn output with 0 word differences on both paper frames
`2251` and `2252`, whereas the former portable `polygon.size()==3` discriminator gave 115 RGB565-only
differences at `2251` and identical depth/coverage `123/125` and `17/124`).

Producer clamps also explain why lit selector 85 (`0x000c4a18`) retains an `intensity <= 0` raw-index branch
(P20-A04/P20-A08): native **polygon** path's Fixed `0x200` floor followed by `FixedToInt` (`>>16`) converts any clamped
fixed intensity in `[0x200, 0xffff]` to integer `0`, which `Raster_EmitScanline` (clamps only values `< 0`) forwards as
`0` to selector 85; native **direct** path's post-shift `0x200` integer clamp guarantees integer intensity `>=512`, so
selector 85 never receives nonpositive intensity from native direct producer calls. Direct `DrawSpan` tests that feed
scan-record intensity `0` exercise the inner loop directly and remain valid independent of producer clamps.

`Raster_ComputeAttributeDeltas` (`0x000cdcb8`) computes affine X/Y deltas for reciprocal depth, U, V,
and palette intensity from the original vertex order and signed `area` at `raster+0x1f4` (`param_1` is
`Raster*`). It uses the reciprocal table and fixed shifts/wrapping (`smull` 64-bit products with one
`>>16` and post-shifts on products; input `depth`/`u`/`v` differences use `asr #6` and intensity uses `asr #4`,
with result shifts `>>6` (depth/U/V) and `>>8` (intensity); `u20` and `v20` both compute
`WrapNegate(WrapSubtract(first, third) >> 6)` (`sub` `first - third`, `asr #6`, `rsb #0` at `0xcde08`–`0xcde18`
and `0xcde64`–`0xcde74`), while `depth20`/`i20` form `third - first` before shifting and `12` terms form
`second - third` before shifting); there is no perspective divide in the SOJ UV inner loops. BSP lightmapping is the separate
perspective-correct implementation. Native output struct at `raster+0x1dd8` stores the X gradient
group first then Y group: `depthX` `+0x00`, `uX` `+0x04`, `vX` `+0x08`, `intensityX` `+0x0c`, then
`depthY` `+0x10`, `uY` `+0x14`, `vY` `+0x18`, `intensityY` `+0x1c` (vertex slots at `raster+8` stride
`0x18` words: `x` int `+0`, `y` int `+4`, `invD` `+8`, `u` `+0xc`, `v` `+0x10`, integer intensity `+0x14`).

Native `ReciprocalArea` / reciprocal multiplier register `r0` has an original positive-area quirk at
`0xcdcd8`–`0xcdd44` (`XBB-400` REWRITE vs A320):
1. Sign mask `r2 = area asr #31` (`0xffffffff` if negative else `0`); magnitude `r0 = (area ^ r2) - r2`.
2. Ladder on magnitude (`0xffff0000` test then 8/4/2/1 shifts, final `lsr #0x10` only when initial
   magnitude had high halfword nonzero): when `magnitude < 0x10000`, `r0` stays `magnitude` itself and
   `normalization = 16`; otherwise `r0` becomes normalized table index `idx` and `normalization` is
   `0..15`. Shift for table value is `0x12 - normalization` (i.e. `18 - normalization`).
3. `r4 = table[idx] >> (0x12 - normalization)` (`0xcdd38`–`0xcdd3c`), then `teq r2, #0` and
   `rsbne r0, r4, #0` at `0xcdd40`/`0xcdd44` overwrite `r0` with `-r4` **only when `area < 0`**.
   When `area >= 0`, `rsbne` is skipped and **`r0` stays `idx` (the small ladder magnitude/index value
   itself, `0` for `area == 0`) rather than `r4`**. Using a small linear index such as `1007` as the
   multiplier in `smull` produces non-planar, near-random affine gradients on positive-area triangles.

A320 `0x80a1200c` instead computes `0x10000000 / area` with signed `div` (`0x80a12044`, `mflo $t3` at
`0x80a12048` immediately after — hardware interlock stalls `mflo`, not a branch delay slot — and `bnez`/`break 0,7`
zero-divisor trap at `0x80a1204c`–`0x80a12054`), applying sign via `negu`/`xor`/`movz`: proper signed reciprocal on
both area signs, trapping on `area == 0` where ARM returns `r0 = 0` (callers reject `area == 0` before calling).

Orchestrator Unicorn execution of native `0xcdcb8` over **1,011** raw uint32 `area` values confirmed
`r0 = (area < 0 ? -r4 : idx)` with **0 mismatches** (including `area == 0` -> all deltas 0). A separate
native-vs-portable 120-triangle differential (flat color, shading/texture off) differed on **47 cases
and 15,679 pixels** before the fix (every mismatch positive-area) and on **0 cases / 0 pixels** after
making portable `ReciprocalArea` return `static_cast<int32_t>(magnitude)` (ladder `magnitude` already
equals `idx`) when `area >= 0`. Exposure scope: `cullMode == 2` unclipped triangles always pass with
`area < 0`; `cullMode == 1` keeps positive area (0 shipped SOJ materials use `cullMode == 1`); shipped
`cullMode == 0` materials are **3** out of 883 across 742 `.soj` files (`cullMode` byte `+0x0b` in SOJ
material record: 880 materials mode 2, 3 mode 0 — `oi_hongbaoshi_aa` mat 0, `oi_huibaoshi_aa` mat 0, and
`oszm_shugui_ba` mat 0); `externalTransformEnabled` also forces runtime `cullMode = 0`; and
near-clipped `sVar1 > 3` fan triangles bypass re-culling so fan triangles with `area > 0` reach
`Raster_ComputeAttributeDeltas` from any material. Both reported target objects are outside positive
`area`: Thing 15's 248 captured raster triangles all have areas in `-564..-226`, and paper's two
triangles have areas `-134`/`-115` (or `-115`/`-134`), so this parity fix is target-inert for their
dropouts. Disposition tracked in `P20-A02` (`../status/parity/P20.md#p20-a02`).

Portable `ReciprocalArea` (`src/soft3d/Raster.cpp:63`) now returns the ladder `magnitude` (`idx`) for `area >= 0`
(and `-r4` wrapped for `area < 0`, `0` at `area == 0`), matching native `r0` on all 1,011 tested areas; `v20` in
`ComputeAttributeDeltas` (`Raster.cpp:261`) also uses `WrapNegate(WrapSubtract(first.v, third.v) >> 6)` like `u20`,
fixing a 1-LSB input-truncation difference when `first.v - third.v` is not a multiple of 64 (caught by exact 8-field
native Unicorn delta comparisons and also visible on negative-area triangles with non-64-multiple UVs). After these
fixes plus the direct/polygon intensity discriminator fix, production `Raster::RasterizeTriangle` executed directly
on native-projected captured inputs and real STX textures matches native Unicorn output words with **0** differences
across 33 cases: all 31 Thing 15 frames and both paper frames `2251`/`2252` (`2,534,400` framebuffer words).

`Raster_SetupEdge` (`0x000ce170`) and `Raster_ComputeEdgeStep` (`0x000c93ac`) calculate an integer X
step and a nonnegative remainder using floor division. Each emitted span starts at the current
integer edge positions. `Raster_EmitScanline` (`0x000ce27c`) advances X and all attributes after
emitting the row. After adding `errorStep`, a negative error uses the base X step; a nonnegative error
uses X step + 1 and subtracts the edge height from the error. The positive inner-loop pixel count is `rightX - leftX`; zero and negative counts emit nothing, and
the right edge is excluded. The emitter stores **`leftX - rightX`** (signed negative span width) in
scan-record field `+0` (`rsb r3, r3, r1` at `0xca8fc` storing `[leftEdge]` minus `[rightEdge]` at
`0xca900`), with left destination pixel pointer at record `+4`; selectors read field `+0` and `+4`
(e.g. selector 90 at `0xc5a1c`–`0xc5a2c`) and derive the positive iteration count from them. The
ordinary emitter (`Raster_EmitScanline` `0x000ce27c`) clamps negative scan-record intensity to zero
(writing `0` when value `< 0`) while storing scan-record field `+0x14`.

ARM selects edge tables using both the original signed area and the Y-order swaps, including
dedicated flat-top/flat-bottom cases. The portable sorter must therefore determine left/right span
direction from the **post-sort** signed area. Using the pre-sort area reverses spans when sorting
swaps an odd number of vertices. The real lamp cable is a positive-area, flat-bottom triangle whose sorted winding is negative. Attribute
interpolation still uses the original vertex order and original area.

Each scan record is 0x18 bytes:

```text
s32 leftMinusRightX    // leftX - rightX, signed negative span width (stored at record +0)
u32 *destination       // left destination pixel (record +4)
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

Selectors **90** (`0x000c59cc`, textured, color key, depth test+write, no detail/shading blend offset:
Thing 15) and **95** (`0x000c6b14`, selector 90 group plus shading 5: lit paper `oi_xiaoshuo`) build
`depthWord = ((reciprocalDepth & 0xffffff) >> 8) << 16` so the low 16 bits are zero, then compare
unsigned full words: selector 90 executes `cmp r2, r3` / `blo` skip at `0xc5b74`/`0xc5b78` (pass iff
`oldPixel <=u depthWord`), and selector 95 executes `cmp r2, r3` / `blo` skip at `0xc6cc8`/`0xc6ccc`.
Selector 90 then compares the sampled serialized texel byte against the transparent key byte
(`0xc5bec`–`0xc5bf0` skip to advance); a key texel writes neither color nor depth. Consequently any
exact `depth16` tie (`oldD16 == newD16`) passes **if and only if** the pre-buffer RGB565 `oldRGB` is
`0x0000`, while every `oldD16 > newD16` pixel fails regardless of RGB and every `oldD16 < newD16` pixel
passes regardless of RGB. Near-floor rune and paper artifacts therefore decompose exactly into strict
`depth16` deficits, zero-RGB tie passes, and nonzero-RGB tie failures; measured decompositions and
native Unicorn confirmation are tabulated in
[SBP near-floor reciprocal margins](../formats/sbp_format.md#near-floor-model-vs-bsp-reciprocal-margins).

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
