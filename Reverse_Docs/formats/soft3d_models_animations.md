# Soft3D SOJ models and SAI animations

**Covers:** Soft3D SOJ models and SAI animations.
**Read when:** working on this format, subsystem, analysis, or its native evidence.
**Read instead:** `../README.md` for navigation; `../conventions.md` for shared evidence and status rules.


## Scope

This document describes the Symbian 3rd `out.bin` implementation and the matching portable code in
`Reversed_Game/src/soft3d/`. It covers `Object`, `Renderer`, and `Animation_SampleTransform`, not just resource loaders. Integer coordinates and transforms
are signed 16.16 fixed point unless stated otherwise.

## SOJ top-level layout

All serialized words are little-endian.

```text
u32 materialCount
SojMaterial materials[materialCount]       // 52 bytes each
u32 surfaceCount
u32 unknown138
u32 unknown13c
SojSurface surfaces[surfaceCount]
s32 boundsMin[3]
s32 boundsMax[3]
```

The six trailer values are the model bounding box. `Object_Load` copies them, computes its center
and extents, and uses them for visibility and depth work. They are not six unrelated values.

`ObjectRes` remains 0x15c bytes. Its material array is at `+0x130`, surface array at `+0x140`, and
bounds at `+0x144`. If surface count is zero, the parser frees both arrays but returns success. It
checks material parse errors and ignores surface parse return values. Serialized blocks advance by
`byteSize & ~3`; this is not conventional round-up alignment.

## Materials

A material record is 52 bytes serialized and 0x34 bytes internally. It describes render state, not a
scene node.

| Serialized offset | Internal offset | Meaning |
|---:|---:|---|
| `+0x00` | `+0x00` | Fixed-point directional-light scale. |
| `+0x04` | `+0x04` | Fixed-point ambient/base intensity. |
| `+0x08` | `+0x08` | RGB bytes packed to RGB565. |
| `+0x0b` | `+0x0c` | Triangle cull mode: 0 both windings, 1 rejects negative area, 2 rejects positive area. |
| `+0x0c` | `+0x10` | RGB blend selector; low 16 bits are retained. Selector `0x00ff` requests a detail texture and becomes zero. |
| `+0x10` | `+0x14` | Texture-present flag. |
| — | `+0x16` | Detail-texture flag derived from selector `0x00ff`. |
| `+0x14` | `+0x18` | Four packed 32-bit words containing the texture name. |
| `+0x24` | `+0x28` | Fixed-point U scroll velocity. |
| `+0x28` | `+0x2c` | Fixed-point V scroll velocity. |
| `+0x2c`, `+0x30` | `+0x30` | Texture-coordinate generation mode: first nonzero → 3; otherwise second nonzero → 4; both zero → 0. |

Topology belongs to the surface, not the material. The coordinate field selects texture-coordinate
mode; the blend field selects copy and three fixed RGB blend levels. Only level zero writes depth by default.
The two scroll velocities and lighting fields are consumed by `ObjectMaterial_Update` and the
renderer; see `../engine/symbian3rd_raster.md` for the exact formulas.

An archive scan found that 850 of 883 parsed materials satisfy `directionalScale = gray * 257`, and
many non-gray materials approximately satisfy `directionalScale = average(rgb) * 257`. Examples such
as 38550 for RGB(150,150,150) and 34781 for RGB(155,134,117) fit that authoring pattern. Other
values, including 20303 for RGB(45,16,16) and 38535 for RGB(149,149,149), show that it is authored
independently or transformed by an additional rule. The consumer establishes the lighting use
regardless of that correlation.

### Packed texture names

`DecodePacked5BitString` (`0x000dc31c`) reads at most 24 five-bit symbols from the four words. The
alphabet is:

```text
abcdefghijklmnopqrstuvwxyz_1234
```

Code `0x1f` terminates the string. `ObjectMaterial_LoadTexture` resolves that name through
`ResManager`. When the detail flag is set, it also resolves the name with `_alp` appended.

## Surfaces and primitive topology

Each surface starts with three 32-bit words:

| Field | Meaning |
|---|---|
| `materialIndex` | Signed index into the material array; `-1` skips material setup. |
| `primitiveType` | 4 = triangle list, 5 = triangle strip, 6 = triangle fan. |
| `primitiveCount` | Number of triangles. |

The derived index count is `primitiveCount * 3` for lists and `primitiveCount + 2` for strips/fans.
Strip rendering alternates winding on odd triangles. Fan rendering keeps the first index and
advances the other two.

### Vertex header

The four vertex-header words are:

```text
u32 format
u32 strideBytes
u32 vertexCount
u32 dataByteSize
u8 vertexData[dataByteSize]
```

The original parser internally changes `strideBytes` to `strideBytes / 4`, then multiplies it by
four when addressing a vertex. This does not change the serialized meaning.

`VertexBuffer_Ctor` (`0x0003e104`) clears only vertex count and the data pointer; format, stride, and
serialized byte size remain indeterminate until supplied by a parser or factory. Portable
`SojVertices` therefore initializes `vertexCount` to zero and uses an empty vector for the data
pointer, which keeps `FakeShadow::Initialize` deterministic without inventing initialized header
fields.

A real `cg_bully_tuomao_a.soj` surface confirms this directly: stride 36, vertex count 379, and data
size 13644 = 36 × 379.

The index header is:

```text
u32 format
u32 dataByteSize
u8 indexData[dataByteSize]
```

The rendering accessor reads 16-bit indices. The index format word has not been shown to select
another width in this binary.

### Vertex format bits

| Bit | Serialized stream, in order |
|---:|---|
| `0x01` | Position: three fixed-point words. |
| `0x02` | Normal: three fixed-point words. |
| `0x04` | UV: two fixed-point words. |
| `0x08` | Color: one 32-bit value; the raster path uses its RGB565 value. |
| `0x10` | Leading matrix-palette index, before all other streams. |

Bit `0x10` selects a 0x40-byte matrix for skinned transformation. The ordinary indexed path uses the
serialized index directly: `Renderer_TransformVertex` (`0x000b20d4`) multiplies it by `0x40` without
a shift. In the indexed-textured two-stream path, `VertexBuffer_ReadVertexStreams` (`0x000b5610`) is
called for **both** primary and secondary buffers and applies `>> 16` on both. Without a matrix index,
vertices use the object/world transform. Position is transformed as:

```text
x = m[0]*x + m[4]*y + m[8]*z + m[12]
y = m[1]*x + m[5]*y + m[9]*z + m[13]
z = m[2]*x + m[6]*y + m[10]*z + m[14]
```

### Bone-local geometry is not a default pose

A SOJ with matrix-indexed vertices is not necessarily in a meaningful global pose when viewed
without SAI. `Object_UpdateMatrixPalette` fills the palette from sampled SAI matrices, and
`Renderer_TransformVertex` directly transforms the raw vertex by `palette[matrixIndex]`. There is no
additional inverse-bind matrix, T-pose correction, or hidden default-pose transform in this path.

For example, `r_ken_a.soj` has 365 matrix-indexed vertices and `r_ken_run_a.sai` has 21 tracks. The
raw per-bone vertex centers are clustered near the origin, so a raw `soj-to-obj` export looks
collapsed or twisted. Sampling the SAI matrices distributes those vertices into a recognizable body.
This is expected bone-local source geometry, not evidence of an exporter defect. Static models
without matrix indices do not undergo this change.

Use `sai-to-obj` to obtain a meaningful posed mesh. Raw `soj-to-obj` output for a skinned model
should be treated as a local-space/debug view, not as an intended character posture.

## SAI top-level layout

```text
s32 startTime
s32 endTime
u32 flags
Bounds bounds[flags & 0xff]                // 24 bytes each
s16 trackCount
s16 padding
SaiTrack tracks[trackCount]
optional morph section                    // flags bit 8
```

Each bounds record is two fixed-point 3D vectors. If exactly one is present, the parser duplicates
it into the second internal bounds slot. These records are bounding volumes, not transform matrices.
`Object_SetAnimation` uses them to replace the model bounds.

`startTime` and `endTime` are established by `Object_AdvanceAnimation` and both samplers. Forward
playback completes at `endTime`; reverse playback completes at `startTime`. Loop mode wraps the
excess to the opposite endpoint. Non-loop mode clamps. `Object_SetAnimationTime(-1)` selects
`endTime`; a time above `endTime` selects `startTime`.

## Transform tracks and keyframes

Each track begins with a 32-bit keyframe count. A serialized keyframe is 36 bytes:

```text
s32 time
u16 signFlags
u16 rotationMagnitude[9]
s32 translation[3]
```

The nine magnitudes fill the 3×3 part of a 4×4 fixed-point matrix in this order:

```text
0, 1, 2, 4, 5, 6, 8, 9, 10
```

Sign bit N negates magnitude N. Matrix elements 3, 7, and 11 are zero; translation occupies 12, 13,
and 14; element 15 is `0x10000`. The internal keyframe is therefore a 32-bit time plus a 0x40-byte
matrix (0x44 bytes total).

`Animation_SampleTransform` (`0x00115f30`) returns an exact key on a time match. Otherwise it
linearly interpolates rotation, translation, and scale between surrounding keys. The constant matrix
elements 3, 7, and 11 come from the previous key. After the final key it interpolates from the final
key toward the first using `endTime` as the interval endpoint.

The original reciprocal table contains `0x40000000 / interval`, shifted right by 14 before
fixed-point interpolation. Its truncation is observable: a 100-unit interval uses reciprocal
`0x28f`, and time 50 produces factor `0x7fee`, not an ideal `0x8000`.

## Morph section

When flags bit 8 is set:

```text
s16 targetCount                    // only 2 is accepted
s16 morphCount                     // present only when targetCount == 2
SaiMorph morphs[morphCount]
```

Each morph record contains a 32-bit time followed by `targetCount` fixed-point 3D vectors. The
accepted runtime form has two targets. Any other target count is changed to zero and no records are
consumed.

`Animation_SampleMorph` (`0x001166b4`) selects one target and interpolates its vector between
time-keyed morph records using the same reciprocal-table rule and final-to-first interval
convention.

## Portable reconstruction

`ObjectRes.*` and `Animation.*` use the corrected names and layouts. `Object.*` implements material
loading, animation timing, matrix-palette construction, indexed surface submission, and SBP
map-model transforms. `Fixed.hpp` documents the matrix convention in code. For map models,
serialized vectors 0–3 supply position, Z axis, X axis, and Y axis; `Object::SetTransformVectors`
restores those fields and rebuilds the model matrix and world bounds during loading. ARM
`Object_UpdateTransform` passes the vectors at Object offsets `+0x30`, `+0x3c`, and `+0x24` to
`Matrix4_BuildFromAxes`, then transposes. Before that transpose, the builder writes elements 0–2 as
`X.x,Y.x,Z.x`, elements 4–6 as `X.y,Y.y,Z.y`, and elements 8–10 as `X.z,Y.z,Z.z`. The ARM result
therefore has direct axis columns: elements 0–2 are `X.x,X.y,X.z`, elements 4–6 are `Y.x,Y.y,Y.z`,
and elements 8–10 are `Z.x,Z.y,Z.z`. The portable builder directly writes this final layout and must
**not** transpose it again. Treating the serialized vectors as X/Y/Z also remains wrong: it rotates
the real lamps sideways and makes the vertical cable horizontal.

The real `oszp_diaodeng_a` resource has five surfaces. Track 2 supplies six open-cone lampshade
triangles and six uncapped triangular-prism cable triangles. Tracks 0 and 1 each supply four
triangles for the animated insect cards; these are intentional geometry, not stray-triangle defects.
Tracks 3 and 4 supply the two lightbulb quads. All three materials use cull mode 2, so the renderer
must retain the recovered single-sided winding rule rather than forcing every lamp surface
double-sided.

All five `menu.sbp` instances have non-uniform transforms: horizontal axis lengths are approximately
0.28247 and the vertical axis length is approximately 0.12160. Their yaws differ, and the fifth
position is two world units lower. These serialized scales are intentional and must not be
normalized. Sampling the SAI at time zero and applying the corrected direct-axis-column matrices
gives every instance a vertical extent of approximately 10.019739 world units.

`Renderer.*` and `Raster.*` implement the recovered fixed-point software path to `BasicShader` and
`VID_impl`, including sequential/indexed/secondary-stream entry points, clipping, winding, lighting,
blend/depth state, texture offsets, detail alpha, and specialized scanline behavior. SOJ UV
interpolation is affine, not perspective-correct. `test_raster.cpp` covers directed exact output;
see `../engine/symbian3rd_raster.md` for the recovered arithmetic and original quirks.

## Object runtime API

The original `Object` is 0x20c bytes. Important recovered fields are:

| Offset | Meaning |
|---:|---|
| `+0x18` | Object-space position. |
| `+0x24`, `+0x30`, `+0x3c` | Local Z, X, Y axis vectors respectively; independent lengths are at `+0x48`..`+0x50`. |
| `+0x54`, `+0x58` | Material count and 0x48-byte `ObjectMaterial` array. |
| `+0x5c`, `+0x60` | Object intensity and depth bias. |
| `+0x64` | Visibility/queue mode: nonzero bypasses frustum testing and Things' leaf rejection. This does not select the render callback. |
| `+0x68`..`+0x6a` | Frustum-culled, lighting-enabled, and ambient-only flags. |
| `+0x6b`, `+0x6c` | External-transform enable byte (also disables material culling) and external matrix pointer. There is no separate native culling byte. |
| `+0x70`, `+0x88` | Primary and secondary bounds, each minimum and maximum vectors. |
| `+0xa0` | Eight local bounding-box corners. |
| `+0x100` | Transformed world bounds. |
| `+0x118` | Secondary-transform mode. |
| `+0x124`, `+0x128` | `ObjectRes` and `Animation` pointers. |
| `+0x12c`..`+0x13c` | Pause, time, direction, loop flag, and speed. |
| `+0x140` | Optional secondary vertex stream. |
| `+0x144`, `+0x184` | Primary and secondary transforms. |
| `+0x1c4` | Matrix palette allocation. |
| `+0x1c8`, `+0x1cc` | Bone-override track and matrix. |

`Object_Load` (`0x000e964c`) stores the resolved `ObjectRes` pointer before checking it. A missing model
therefore clears the model pointer and returns 3, while retaining the previous animation, materials,
and bounds. On success it creates the material runtime array only when the material count changes.
Same-count reloads retain textures, texture offsets, and intensity state; binding each descriptor
resets only its runtime blend mode and packed name. Loading preserves pause and secondary bounds. It
copies the model trailer to primary and world bounds and computes center/extent corners in this order:

```text
---  --+  +-+  +--  -+-  -++  +++  ++-
```

Here each sign is X/Y/Z. It also initializes world bounds from primary bounds, clears animation, and
sets the bone track to -1. `Object_LoadMaterials` (`0x000e9fb8`) resolves every primary and optional
`_alp` texture and stops at the first error.

`Object_SetAnimation` grows the palette only when the new track count is larger, resets time to
start and speed to 300, and copies animation bounds when present. Clearing animation restores model
primary bounds and sets time zero, but leaves pause, direction, raw loop word, speed, secondary
bounds, and the native palette allocation untouched. `Object_AdvanceAnimation` uses wrapping 32-bit
multiplication/addition and checks pause. Direction +1 completes at end and -1 at start. Only raw
loop word 1 wraps; other nonzero values clamp. Both endpoint fixups execute in order, and wrapping
occurs once rather than by repeated modulo. `Object_SetAnimationPlayback` selects the corresponding
initial endpoint. `Object_GetAnimationTime` (`0x00011708`) returns zero without an animation, while
`VisUnit_SaveState` reads the raw time word directly. Bone override is applied before the model/view
matrix.

The three render entries are now named by behavior:

- `Object_RenderNormal` (`0x000eaf94`): ordinary indexed materials and optional animation palette.
  It restores intensity, texture, depth-bias, lighting, and ambient state, but deliberately leaves
  depth-write enabled or disabled according to the final rendered material;
- `Object_RenderSecondaryStreams` (`0x000eb4cc`): primary plus secondary vertex streams; if no
  secondary stream is installed, the portable fallback still submits the animation palette rather
  than drawing raw bone-local geometry.
- `Object_RenderWireframe` (`0x000ebad4`): black unlit indexed geometry with depth writes disabled.

`Object_GetSurface`, `GetVertexCount`, and `GetTriangleCount` are at `0x000ec158`, `0x000ec1dc`, and
`0x000ec290`. `Object_SetTransformMode` (`0x000220a8`) installs the native render callback as well
as the matrix mode: mode 0 selects normal rendering, mode 1 secondary streams, and mode 2 the shadow
transform plus `Object_RenderWireframe`. Other values leave the previous callback installed. This is
independent of `Object_SetRenderMode` (`0x00014650`), which truncates its argument to eight bits and
writes only visibility/queue mode `+0x64`. Portable `SetTransformMode` and `SetRenderMode` preserve
that separation. `Object_GetCameraDepth` (`0x000ebfc8`) transforms world-bounds center by the view
matrix. Its Z expression uses three separate fixed multiplies and additions, including per-product
truncation, rather than the single-accumulation `Transform` helper. `Object_HasTransparency` checks
runtime blend and detail texture state. Rotation and scaling
APIs are at `0x000ea240`..`0x000ea700`; their native angle parameters are signed 16-bit values, with
all 16-bit patterns producing the same table indices as the portable bit-preserving implementation.
`Object_ResetTransform` is `0x000ea7a0`, and `Object_UpdateTransform` is `0x000ea96c`. The reset
restores identity position/axes and unit axis lengths; portable `Object::ResetTransform` implements
it and Worm uses it before randomized X/Z scaling.

Each `ObjectMaterial` is 0x48 bytes with Ghidra-verified layout: `pDescriptor` at `+0x00`,
`aPackedTextureName[4]` at `+0x04`–`+0x13`, `pTexture`/`pTextureResource` at `+0x14/+0x18`,
`pDetailTexture`/`pDetailTextureResource` at `+0x1c/+0x20`, word `dwBlendMode` at `+0x24` (zeroed by
constructors), runtime render blend **`nRenderBlendMode` at `+0x28`** (initialized by
`ObjectMaterial_BindDescriptor` `0x000ec410` from SOJ descriptor word `+0x10` via `param_1[10]`, written
by `ObjectMaterial_SetBlendMode` `0x00014624`, and read by `Object_RenderNormal` for
`Renderer_SetBlendMode`/`depthWrite` and by `Object_GetMaterial0BlendMode` `0x00028ea4`), `nTextureU`/
`nTextureV` at `+0x2c/+0x30`, intensity minimum/maximum/current/speed at `+0x34/+0x38/+0x3c/+0x40`, and
resource manager `pResourceManager` at `+0x44`. In `Object_RenderNormal` (`0x000eaf94`), native calls
`Renderer_SetMaterialIntensity` (`0xeb23c`, `Fixed_Copy` into `Renderer+0x1a364`) and
`Renderer_SetTextureOffset` (`0xeb2e4`) **before** `ObjectMaterial_Update` (`0xeb2ec`) and draws
afterward via `Renderer_DrawIndexed` (`0xeb414` to `0x000b1404`, which transforms via single-accumulation
`Renderer_TransformVertex` `0xb20d4`): drawing therefore consumes the latched pre-update `nRenderBlendMode`, `nIntensity`, and `nTextureU/V` values, while `ObjectMaterial_Update` advances stored
state for subsequent use. `ObjectMaterial_SetIntensityBounce` (`0x000ed5bc`) resets current intensity
to `0x1999` and computes speed from `(maximum-minimum)/period`; zero period disables it. These
offsets also define the four material words serialized by `VisUnit_SaveState`; earlier Ghidra
layouts shifted those names and omitted the manager.

Portable `Object.*` implements these APIs with non-owning resources and adds direct model/texture
injection for tests and map loading. Per-object material state retains descriptor U/V scroll by
default; narrow setters allow native consumers such as Lord to override descriptor scroll and
runtime offsets without changing the shared resource parser. Matrix-palette composition uses the
original ARM call order and the renderer's combined view-projection matrix; queue-depth sorting
still uses view only. The native `Multiply` operand order is described in
`../engine/symbian3rd_effects.md`; with that order, an identity model and a
`0xffff` sampled transform preserve view translation `0x40000` rather than incorrectly scaling it to
`0x3fffc`. Ordinary and palette vertex transformation use the fourth matrix row for camera depth.
The ordinary transform retains ARM's signed 64-bit accumulation with one final shift; the indexed
two-stream body instead truncates each fixed multiply before adding. The matrix and vector
`Multiply`/`Transform` helpers retain ARM's signed 64-bit accumulation with one final shift where the
native helper does so; `Object_GetCameraDepth` and `Renderer_ProjectPoint` instead use their native
separate multiply/add sequence.

## Converter and animation-frame export

`Tools/sojconv.py` supports all documented materials, surfaces, vertex streams, primitive modes,
bounds, and packed texture names:

```sh
python3 Tools/sojconv.py soj-to-obj model.soj model.obj
python3 Tools/sojconv.py obj-to-soj model.obj model.soj
python3 Tools/sojconv.py sai-to-obj animation.sai model.soj frame \
    --start 0 --end 66000 --step 1000
```

SOJ export writes a sibling MTL by default; `--mtl` selects another path. Normalized OBJ UVs are now
the default: the converter reads each texture's PNG dimensions from the model directory, or from
`--texture-dir DIR`. Serialized UVs are fixed-point texel coordinates, so the normalized value is
`raw_uv / (texture_size * 0x10000)` in floating-point OBJ terms. Without normalization, Blender
interprets large texel values as repeated textures. `--raw-uv` explicitly selects the data-only raw
representation when no PNG is available. The MTL records texture dimensions, and `# s3d_uv_raw`
metadata preserves exact source coordinates for byte-exact reimport. `sai-to-obj` supports the same
`--texture-dir` and `--raw-uv` options.

The engine samples STX rows directly from top to bottom, while Blender uses a bottom-left UV origin.
Therefore normalized export also applies `v_obj = 1 - v_game` by default. `--no-flip-v` disables
this conversion. `# s3d_v_origin bottom|top` records the choice; reimport inverts it when needed,
then recovers fixed-point texel coordinates by multiplying normalized fixed-point values by texture
dimensions. The real archive test uses actual STX dimensions and verifies byte-exact reimport when
raw UV metadata is present.

In `sojconv.py`'s 52-byte serialized SOJ material record (`<iiBBBBiI4iiiII`), internal dataclass
fields use engine-accurate names `cull_mode` and `blend_selector`: `cull_mode` is file byte `11`
(`0x0b`, `cullMode` per `ObjectRes.cpp` `ParseObject` `input[3]`, with modes 0 both windings, 1 rejects
negative area, 2 rejects positive area), and `blend_selector` is the 32-bit word at file offset `12`
(`0x0c`) whose low halfword is runtime `blendMode` or `0x00ff` requesting a detail texture (then runtime
`blendMode` becomes 0 and `hasDetailTexture` is set). For MTL round-trip compatibility the emitted and
parsed directive strings keep their historical tokens: `s3d_blend` carries `cull_mode` and
`s3d_texture_selector` carries `blend_selector` (byte-identical reimport is unchanged).

OBJ and MTL custom comments/directives preserve unknown material fields, raw RGB8 colors, packed
names, detail-texture selection, texture-coordinate modes, vertex colors, matrix-palette indices,
per-vertex extra bytes, primitive types, index formats/tails, top-level unknown words, and bounds.
Per-surface source-vertex maps preserve original ordering and unused vertices. Other OBJ readers may
ignore these comments. New OBJ files without the metadata default to triangle lists, computed
bounds, and a vertex format inferred from their streams.

SAI export samples the matrix palette at each requested time, transforms vertices with a leading
matrix index, and writes numbered `prefix_00000000.obj` files. Sampling preserves exact-key handling
and reciprocal-table truncation. The inclusive end time is emitted even when it is not on a step
boundary. Morph-target vectors are written as `# s3d_morph` comments because their mapping to
arbitrary OBJ geometry is not established; they are not blindly applied to every vertex.

Run `python3 Tools/test_sojconv.py -v` from the repository root. The six-test suite covers synthetic
binary/OBJ round trips, all primitive modes and vertex fields, packed names, normalized UVs with
negative V coordinates, SAI interpolation, and real SOJ/SAI resources from
`Reversed_Game/src/resources/res.spk`. Real SOJ→OBJ/MTL→SOJ and direct binary serialization are
verified byte-for-byte.

## Parity native behavior

These scoped native-behavior records belong to the parity rows in `../status/parity/P19.md`. Dispositions and tests are not repeated here.

| ID | Scoped native behavior and branches |
|---|---|
| <a id="p19-a-f01"></a>**P19-A-F01** | Mode 0 installs normal, mode 1 secondary streams, and mode 2 black unlit wireframe/depth-write-disabled rendering with the secondary transform. |
