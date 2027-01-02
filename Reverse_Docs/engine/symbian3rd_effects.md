# Symbian 3rd renderable effects and fixed-point support

**Covers:** Symbian 3rd renderable effects and fixed-point support.
**Read when:** working on this format, subsystem, analysis, or its native evidence.
**Read instead:** `../README.md` for navigation; `../conventions.md` for shared evidence and status rules.


## Scope

This document covers the four engine `Renderable` implementations implemented by the engine:
`Lensflare`, `BillboardGroup`, `FakeShadow`, and `GunFire`. These are scene effects, not
`BasicShader` presentation effects; the latter are documented in `symbian3rd_shaders.md`.
Object/model runtime details are in `../formats/soft3d_models_animations.md`.

The portable implementations are `Reversed_Game/src/soft3d/Effects.*`, with support in `Fixed.*`,
`Camera.*`, `Renderer.*`, and `Object.*`. Tests are in `Reversed_Game/tests/test_effects.cpp`.

## Shared rendering model

All four classes inherit `Renderable` and use the ordinary renderer/raster path. The original
`Renderer_PrepareDrawState` calls the matrix helper as `Multiply(model, viewProjection)`. Object
animation uses the same composition. The portable renderer separates view transformation from its
existing viewport projection, so its ARM-shaped palette call chain is:

```text
palette = Multiply(sampledAnimation, Multiply(model, view))
```

As detailed below, this helper returns `right × left` under the portable column-vector convention.
Thus the camera-space result applies sampled animation, then model, then view.

The camera roll matrix is not a second view matrix. `Camera_UpdateRoll` (`0x000fcf48`) computes it
from target-minus-position X/Z and `Camera_ArcTangent`; BillboardGroup and GunFire use that roll as
the model transform before the renderer applies the current view-projection state.

Resource and renderer pointers are non-owning. The original objects retain both `TextureRes` and
embedded `Texture` pointers where applicable. Portable setters also accept direct texture pointers
for isolated tests and host-managed resources.

## Lensflare

### Layout and API

`Lensflare` is 0x74 bytes. Its source vector is at `+0x18`, followed by five 16-byte elements at
`+0x24`. Each element contains enabled, fixed-point offset, `Texture *`, and `TextureRes *` fields.

| Function | Address |
|---|---:|
| `Lensflare_Ctor` / duplicate | `0x000ee634` / `0x000ee580` |
| `Lensflare_LoadElement` | `0x000ee6e8` |
| `Lensflare_ClearElements` | `0x000ee798` |
| `Lensflare_Render` | `0x000ee7f8` |
| `Lensflare_Dtor` / deleting destructor | `0x000eebd8` / `0x000eeb80` |

`LoadElement` accepts indices 0–4, resolves a level-3 texture from the UI directory, and enables the
element. Clearing only resets enabled flags; it does not release resources.

### Projection and depth

`Renderer_ProjectPoint` (`0x000b3bb4`) uses the view-projection matrix at renderer `+0x114`
**without multiplying by the current model matrix**. X/Y come from rows 0/1, while depth is
homogeneous W from row 3 (`m3*x + m7*y + m11*z + m15`), not row-2 Z. Each dot product uses three
separate fixed multiplies and additions, including per-product truncation. It rejects W below 1.0,
computes reciprocal depth with numerator `0x1000000` (256.0), applies viewport X/Y scales, and
shifts reciprocal depth right by eight. Viewport centers include the original `-0x8000` half-pixel
adjustment.

`Lensflare_Render` requires integer screen X/Y inside the target and:

```c
storedDepth <= low32(projectedDepth + 100);
```

`Raster_GetDepth` (`0x000eeb08`) returns the high 16-bit half of the packed framebuffer word. When
visible, every enabled element is drawn with additive blit mode 1:

```text
elementX = projectedX + (centerX - projectedX) * element.offset
elementY = projectedY + (centerY - projectedY) * element.offset
```

The flare interpolation center is exactly `(width >> 1) << 16` and `(height >> 1) << 16`, with no
half-pixel subtraction; the adjusted center belongs only to projection. Each texture is centered by
subtracting half its integer width and height. The portable blitter receives mode 1 explicitly
instead of mutating and restoring blitter field `+0x1c`; output is identical. A real map-2009
regression evaluates the production scene queues before UI: the flare changes the frame at player
position `(-3195786,-606950,10534562)` and is off-screen with no frame change at
`(-2372128,-606963,8467798)`.

## BillboardGroup

### Layout and lifetime

The constructor at `0x001120d0` allocates a pointer array for the requested capacity and one
four-vertex position+UV stream. Records are 20 bytes:

```text
Fixed halfWidth
Fixed halfHeight
Vec3 position
```

`BillboardGroup_Clear` (`0x00112c7c`) deletes each owned record **and the pointer array itself**,
then sets count zero. Its only native callers are destructors; using the group for subsequent adds
would access the released array. Portable code stores equivalent records in a vector, enforces the
original fixed capacity, and treats `ClearBillboards` as terminal storage teardown: later adds fail
safely instead of dereferencing native null storage. Use a new group for a new batch.

### Visibility and geometry

`BillboardGroup_Render` (`0x001127c8`) computes camera forward as `target - position` and accepts a
billboard when:

```text
(billboard.x - camera.x) * forward.x +
(billboard.z - camera.z) * forward.z >= 0
```

For each accepted record, the model matrix is the camera roll matrix with translation set to the
billboard position. Four vertices form a strip:

```text
(-halfWidth, -halfHeight, 0)
(-halfWidth, +halfHeight, 0)
(+halfWidth, -halfHeight, 0)
(+halfWidth, +halfHeight, 0)
```

The original UV words remain zero. Rendering uses the selected texture and blend mode, no lighting,
cull mode 0, and two triangles. It restores blend 0, cull 2, and lighting 1.

## FakeShadow

### Geometry

`FakeShadow_Ctor` (`0x000f0624`) starts with empty geometry, identity matrices, and black.
`FakeShadow_Initialize` (`0x000f06e8`) creates twelve position-only vertices once, in the XZ ground
plane. The ring constants, scaled by radius, are:

```text
(-0x14000, 0)       (-0x11999, +0xa666)  (-0xa666, +0x11999)
(0, +0x14000)       (+0xa666, +0x11999)  (+0x11999, +0xa666)
(+0x14000, 0)       (+0x11999, -0xa666)  (+0xa666, -0x11999)
(0, -0x14000)       (-0xa666, -0x11999)  (-0x11999, -0xa666)
```

Each pair is X/Z. `FakeShadow_ScaleXZ` (`0x000f11d4`) multiplies X and Z without changing Y.
`SetColor` packs RGB888 into RGB565.

### Rendering

`FakeShadow_Render` (`0x000f1328`) multiplies primary and secondary matrices, then draws a triangle
fan with ten triangles using:

- lighting off and flat shadow color;
- no texture and cull mode 0;
- depth writes off;
- depth bias `0x12c0000`.

It restores cull 2, zero depth bias, depth writes on, and lighting on. A test rotates the XZ plane
into view; an unrotated ground plane is correctly edge-on to the default camera.

`FakeShadow` is submitted in queue 2 by `VisUnit_SubmitRenderables` (`0x000d9e78`–`0x000d9ed4`) only when
shadow is enabled (`+0x5c`) and transform dirty (`+0x5d`), clearing `+0x5d` after submission. Queue 2
draws before queue-3 units, so `FakeShadow` never Z-blocks a later model through its own depth writes.
In the render state, `depthTest` and `blendMode` are inherited; in battle they are `depthTest=1` and
`blendMode=0` with flat black RGB565 color `0x0000`. Under that untextured state (`depthWrite=0`,
`depthTest=1`, no texture/detail, blend 0) selector index is **25** (`0x000b9d28`): each pixel builds
`depthWord = ((reciprocalDepth & 0xffffff) >> 8) << 16`, skips the write only when
`depthWord <u oldPixel` (`0xb9ea0 cmp` / `0xb9ea4 blo`, so full-word unsigned `oldPixel <=u depthWord`),
and on pass calls `memcpy(dst, flatColorPtr, 2)` (`0xb9ec8`, byte count 2). Only the low RGB565 halfword
is overwritten; the destination `depth16` halfword is preserved.

`Raster_SetDepthBias` (`0x000ec8ec`) stores `bias >> 8` (`0x12c00` for `0x12c0000`) added to vertex
`inverseDepth` in `Raster_PrepareTriangle` (`0x000ca29c`), shifting `depthWord` by `0x12c0000`
(`+0x12c` = `+300` `depth16` LSBs) relative to unbiased geometry. Two effects follow where the shadow
overlaps a floor-adjacent rune such as Thing 15: on exact `depth16` ties between rune and pre-buffer,
`oldPixel <=u depthWord` passes if and only if `oldRGB == 0`, so pixels already painted black by the
shadow (or other black pre-buffer pixels) pass ties that non-black floor lightmap pixels fail; and where
the shadow itself passes or fails its biased depth test against floor spans as the camera/Lord pose
changes, the underlying RGB visible through the rune's key-transparent texels and the tie `oldRGB`
values both change frame to frame without the shadow modifying `depth16`.

## GunFire

`GunFire` is embedded in the game player in the original, but its renderable behavior is reusable
and does not depend on player state. Its four position+UV vertices are:

```text
position (-1,-1,0), UV ( 0,32)
position (-1,+1,0), UV ( 0, 0)
position (+1,-1,0), UV (32,32)
position (+1,+1,0), UV (32, 0)
```

Positions and UVs are signed 16.16 fixed point.

| Function | Address |
|---|---:|
| `GunFire_Ctor` / duplicate | `0x000377a0` / `0x000371c0` |
| `GunFire_LoadTextures` | `0x00037d80` |
| `GunFire_Render` | `0x00037df4` |
| `GunFire_Dtor` / deleting destructor | `0x0003e510` / `0x0003ebd0` |

The loader resolves `zp_huoguang_a` and `zp_huoguang_a_alp` at cache level 2. Rendering occurs only
while the frame counter is positive. It uses camera roll plus trigger position, primary/detail
textures, no lighting, coordinate mode 0, zero texture offset, blend 0, cull 0, and a two-triangle
strip. Cull 2 and lighting 1 are restored, then the counter decrements once per rendered frame. The
portable `Trigger` defaults to two frames and direct texture injection is available for hosts that
do not use the hardcoded resource names.

## Fixed-point trigonometry

`FixedSin` (`0x00061b38`) uses the 2049-entry quarter-wave table at `0x001a0080`. Angles use 0x2000
units per revolution. The table's peak is 65535, not 65536. Quadrants select direct or mirrored
indices and optional negation. `FixedCos` (`0x00061ac4`) is sine at `angle + 0x800`.

`FixedTan` (`0x00124fb0`) similarly uses the 2049-entry table at `0x001a2084`. Entry 1024 is exactly
`0x10000`; entry 2048 is `0x7fffffff`. Bit `0x800` selects the mirrored index `0x800 - (angle &
0x7ff)` and negates the result, so angle `0x800` returns `0x80000001`. `FixedTanTable.inc` now
preserves every original entry. The default build uses both recovered tables;
`SOFT3D_TRIG_USE_MATH=ON` explicitly selects host trigonometry instead, with special handling for 45
degrees and the singular endpoint. See `../formats/spl_format.md` for the tangent-table hash and
camera consumers.

`FixedArcTangent` (`0x00125488`) folds values outside [-1,1] through reciprocal and evaluates an odd
polynomial through x^21. Coefficients are:

```text
5555, 3333, 2492, 1c71, 1745, 13b1, 1111, 0f0f, 0d79, 0c30
```

The final multiplier is `0x0517cc18`. In particular, `FixedArcTangent(0x10000)` is `0x41d`, not an
idealized `0x400`. The native function takes a fixed pointer and returns signed short. Within [-1,1],
the 13-bit mask produces positive modulo-`0x2000` angles even for negative inputs; the separate branch
below -1 returns a negative signed angle. Portable `int16_t` preserves both cases. `Fixed.cpp` and
`FixedSinTable.inc` preserve the polynomial and table values directly rather than relying on host
floating-point trigonometry.

`FixedVec3_RotateX/Y/Z` (`0x001281b4`, `0x001282cc`, `0x001283e4`) and `FixedVec3_RotateEuler`
(`0x001284fc`) preserve original multiplication order and intermediate truncation. `Matrix4_RotateY`
(`0x0011e1bc`) constructs camera roll.

## Matrix and raster behavior

Portable `Multiply` uses the native operand order for this layout. Matching ARM `0x0011ac98`, it
computes, for each column and row:

```text
sum(left[column][index] * right[index][row], index = 0..3)
```

Thus `Multiply(left, right)` returns `right × left` under the portable column-vector convention. A
directed test verifies that `Transform(Multiply(model, view), point)` matches applying model and
then view. ARM accumulates all four signed 64-bit products and shifts once; portable `Multiply` and
`Transform` now preserve that rule instead of truncating each product before addition. Directed
fixtures cover the single-shift rounding boundary. Correcting this order restored real menu-lamp
pixels and changed the first two real-menu hashes. ARM `Object_UpdateTransform` does transpose the
result of `Matrix4_BuildFromAxes`, but the builder's pre-transpose stores are interleaved: elements
0–2 are `X.x,Y.x,Z.x`, 4–6 are `X.y,Y.y,Z.y`, and 8–10 are `X.z,Y.z,Z.z`. The portable builder
directly constructs ARM's final direct-axis-column layout and must not apply another transpose. The
final lamp deformation came from shifting normal-path SOJ palette indices by 16; ARM uses those
serialized indices directly, so the portable normal path now does the same.

`Texture_Resize` (`0x000d7ff8`) uses its `newType` argument only to select bytes per pixel; it does
not store that argument in texture field `+0x3c`. The existing type byte is preserved while
palette/pixel allocations are reset. The palette at `+0x54` is the extended intensity palette, not
an unknown secondary allocation. No additional consumer-backed STX/SOJ/SAI field requires a
format-layout change.

`Raster::DrawSpan` now clips negative and oversized X ranges and rejects out-of-range Y before
framebuffer access. Attribute values advance by the number of clipped pixels. This is defensive
portable memory safety: visible arithmetic is unchanged, but invalid transformed geometry can no
longer read or write past the allocation. An optimized-build crash in the real menu was traced to
the former one-past-end access with Valgrind.

## Verification

Verification: [`test_effects.cpp`](../../Reversed_Game/tests/test_effects.cpp), [`test_raster.cpp`](../../Reversed_Game/tests/test_raster.cpp); native evidence and dispositions: [P19](../status/parity/P19.md); current matrix: [recorded baseline](../status/human_validation.md#recorded-reproduction-baseline).

## Parity native behavior

These scoped native-behavior records belong to the parity rows in `../status/parity/P19.md`. Dispositions and tests are not repeated here.

| ID | Scoped native behavior and branches |
|---|---|
| <a id="p19-c-f01"></a>**P19-C-F01** | Native destruction/death writes runtime blend 3→2→1; drawing must consume that runtime field rather than reopening the serialized SOJ descriptor. |
