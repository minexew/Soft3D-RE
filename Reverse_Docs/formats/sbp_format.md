# SBP maps and the `Bsp` engine object

**Covers:** SBP maps and the `Bsp` engine object.
**Read when:** working on this format, subsystem, analysis, or its native evidence.
**Read instead:** `../README.md` for navigation; `../conventions.md` for shared evidence and status rules.


## Scope and reference data

SBP is the Soft3D map format. It derives from Quake 2 BSP ideas but has its own chunk directory,
serialized records, lightstyles, entity links, and runtime objects. The Symbian 3rd implementation
is the RTTI class `Bsp`, with `Renderable` at object offset zero and `s3dBase` at `+0x18`.

Use `Reversed_Game/src/resources/res.spk` or the intact extraction under `Tools/outdir/` as
reference data. `Tools/outdir/common/menu.sbp` is 75,548 bytes and begins with the expected
signature. The copy at `Extractor/extracted_spkres/common/menu.sbp` has a different first byte and
must not be treated as canonical.

`Reversed_Game/src/soft3d/Bsp.*` implements the container, all active chunk readers, incremental
loading, map models, entity-factory ownership, link resolution, cleanup, rendering/PVS, collision,
and lightstyle playback. `game::Scene` supplies the concrete application factory and
camera/light-trigger consumer path. `Tools/sbp.py` and BspViewer use the corrected chunk names
below.

## Header and directory

```c
struct SbpChunkDescriptor {
    uint32_t offset;
    uint32_t length;
};

struct SbpHeader {
    char magic[4];                  // normally "S3D\0"
    float version;                  // 0x40f33333 = 7.6f
    float values[6];
    SbpChunkDescriptor chunks[27];
};                                  // 0xf8 bytes
```

The six header floats are converted to 16.16 fixed point using float multiplication by 65536
followed by truncation. Their precise world/fog meaning remains unestablished; they should not be
assigned invented names. `LoadSbpMapHeader` (`0x0009639c`) reads only the `0xf8`-byte header for one
map-preview path. The full loader is `LoadSbpMapChunks` (`0x0010c174`).

The loader selects the FilePak entry, reads the complete map into memory, checks `version` with a
floating-point equality test, converts the six floats, and retains the allocation as the source for
subsequent chunk loads. The full ARM loader does not validate the four-byte magic. Errors use the
established result codes: selection failure, 4 for allocation, 6 for format, and 8 for size/tell
failure. The portable loader additionally rejects short files and directory ranges outside the
source allocation instead of permitting out-of-bounds reads.

## Actual chunk order

| Index | ARM loader | Serialized record | Runtime behavior |
|---:|---|---:|---|
| 0 | `Bsp_LoadVertices` `0x0010e1e8` | 12 bytes | Three floats per vertex, converted to three fixed-point coordinates. |
| 1 | `Bsp_LoadEdges` `0x0010e3e8` | 4 bytes | Two 16-bit vertex indices. |
| 2 | `Bsp_LoadFaceEdges` `0x0010e514` | 4 bytes | Signed edge index. A negative value selects the edge's second vertex; a nonnegative value selects its first. |
| 3 | `Bsp_LoadPlanes` `0x0010e630` | 20 bytes | Four floats plus a word; expands to 24 bytes with bits 0–2 marking negative normal components. |
| 4 | `Bsp_LoadTexInfo` `0x0010e948` | 48 bytes | Eight floats and a packed 5-bit texture name; links a type-3 `TextureRes`. |
| 5 | `Bsp_LoadFaces` `0x0010ee30` | 24 bytes | Links plane, texinfo, face edges, lightmap data, and four style bytes; runtime record is 72 bytes. |
| 6 | `Bsp_LoadBrushes` `0x0010f160` | 4 bytes | Two 16-bit first-side/count values; runtime record is 8 bytes. |
| 7 | `Bsp_LoadBrushSides` `0x0010f298` | 4 bytes | Copied 32-bit entries. Values can contain flags such as `0x00400000`; the whole word is not a plane index. |
| 8 | `Bsp_LoadVisBrushes` `0x0010f378` | 4 bytes | First-face/count pair, expanded to 12 bytes and range-checked against faces. |
| 9 | `Bsp_LoadVisFaces` `0x0010f4f4` | 4 bytes | Face index, converted to a runtime-face pointer in ARM and retained as an index in the portable code. |
| 10 | `Bsp_LoadVertexLights` `0x0010f664` | 1 byte | Expands each byte to a fixed-point light value. |
| 11 | `Bsp_LoadModels` `0x0010f838` | 88 bytes | Creates an `Object`, loads SOJ/SAI resources, transform fields, and optional vertex lights. |
| 12 | `Bsp_LoadEntityPairs` `0x0011008c` | 32 bytes | Two 16-byte character fields, retained as key/value pairs. |
| 13 | `Bsp_LoadEntityBrushes` `0x001101a4` | 12 bytes | Six 16-bit entries. |
| 14 | `Bsp_LoadEntities` `0x00110344` | 16 bytes | Resolves model, pair, link, and brush fields, creates host entities, then releases temporary records. |
| 15 | `Bsp_LoadEntityLinks` `0x00110760` | 4 bytes | Copied 32-bit entries. This reader runs immediately before the entity reader despite its directory index being one higher. |
| 16 | `Bsp_LoadVisibleEntityIndices` `0x00110884` | 4 bytes | Resolves indices through the entity-pointer array. |
| 17 | none | unused | Empty in `menu.sbp`; no reader exists in the current state machine. |
| 18 | `Bsp_LoadEntityDictionaryIndices` `0x001109ec` | 4 bytes | Resolves dictionary indices through the entity-pointer array. |
| 19 | `Bsp_LoadLeafBrushes` `0x00110b54` | 4 bytes | Resolves entries to brushes. |
| 20 | `Bsp_LoadLeafVisibleBrushes` `0x00110cb8` | 4 bytes | Resolves entries to visible brushes. |
| 21 | `Bsp_LoadPathPairs` `0x00110e28` | 4 bytes | Two 16-bit entries. |
| 22 | `Bsp_LoadPathNodes` `0x00110f54` | 16 bytes | Three floats plus links; expands to 20 bytes. |
| 23 | `Bsp_LoadLeaves` `0x00111190` | 32 bytes | Expands to 56 bytes and resolves face/entity/brush references. |
| 24 | `Bsp_LoadNodes` `0x001115ac` | 24 bytes | Expands to 40 bytes and links child nodes or leaves. |
| 25 | `Bsp_LoadPVS` `0x0011192c` | bytes | Copies the potentially visible-set data. The 378-byte block in `menu.sbp` belongs here. |
| 26 | `Bsp_LoadLightmapData` `0x0010ed7c` | bytes | Copies raw lightmap data used by face loading. |

Descriptor addresses at ARM call sites, BspViewer's `LumpTypes`, and real-map loading establish
these assignments.

## Important serialized records

### Face (24 bytes)

| Offset | Type | Meaning |
|---:|---|---|
| `+0x00` | `uint16_t` | Plane index. |
| `+0x02` | `uint16_t` | First face-edge index. |
| `+0x04` | `uint16_t` | Unused by the ARM face reader. |
| `+0x06` | `uint16_t` | Face-edge count. |
| `+0x08` | `int16_t` | Texinfo index; `-1` means no texinfo. |
| `+0x0a` | `int16_t` | Copied to the low 16 bits at runtime offset `+0x08`; its precise semantic name is not yet established. |
| `+0x0c` | `int16_t[2]` | Two values shifted left by four into runtime offsets `+0x2c` and `+0x30`. |
| `+0x10` | `int32_t` | Byte offset into lightmap chunk 26; `-1` means no lightmap. |
| `+0x14` | `uint8_t[4]` | Lightstyle indices. |

ARM and `Tools/sbp.py` use the first endpoint for positive face edges.

`Bsp_BuildFaceLightmapInfo` (`0x00111a4c`) runs for faces with texinfo. For
every selected face vertex it evaluates:

```text
u = fixed_dot(vertex, texinfo[0..2]) + texinfo[3]
v = fixed_dot(vertex, texinfo[4..6]) + texinfo[7]
```

The three products are summed in 64 bits before the single 16-bit shift. For each axis, minimum and
maximum are divided by fixed-point 16 (`0x100000`), then rounded down and up respectively. Runtime
face fields are:

- `+0x18/+0x1a`: minimum coordinates, multiplied by 16 and narrowed to 16 bits;
- `+0x1c/+0x1e`: `(maximum - minimum) * 16`, clamped to at least 16;
- `+0x20`: width rounded up to a power of two;
- `+0x22`: base-2 shift of that rounded width;
- `+0x24`: `(width / 16 + 1) * (height / 16 + 1)` lightmap sample count.

For example, real face 0 in `menu.sbp` produces minima `(-448, 112)`, size `(16, 64)`, rounded width
16, shift 4, and 10 samples.

### Vertex lights

For serialized byte `b`, the ARM conversion is exactly:

```text
light = (256 - b) * 0x1f0000
```

Thus 0 becomes `0x1f000000`, 128 becomes `0x0f800000`, and 255 becomes `0x001f0000`. This is not a
conventional `b << 16` conversion. The global converted array is temporary and is released after
successful loading; models that need it receive their own copied vertex buffer.

### Map model (88 bytes)

| Offset | Type | Meaning |
|---:|---|---|
| `+0x00` | packed 5-bit name[16] | SOJ resource basename. |
| `+0x10` | packed 5-bit name[16] | SAI resource basename; a first word of `0x1f` means no animation. |
| `+0x20` | `float[12]` | Position, Z axis, X axis, Y axis; converted to 16.16 fixed point and copied into `Object + 0x18` through `+0x44`. |
| `+0x50` | `uint32_t` | First global vertex-light index. |
| `+0x54` | `uint16_t` | Vertex-light count. |
| `+0x56` | `uint8_t` | Mode controlling optional vertex-light creation and object flags. |
| `+0x57` | `uint8_t` | Copied to `Object + 0x6b`. |

When mode is 1, count is nonzero, and global lights exist, the model receives a format-8,
four-byte-stride vertex buffer containing the selected fixed-point values. Missing animation
resources are nonfatal in the ARM reader. Model and texture resources use cache level 3.

### Entity (16 bytes)

```text
s16 type
s16 modelIndex                 // -1 means none
u16 firstLink
s16 linkCount
u16 firstPair
s16 pairCount
s32 entityBrushIndex           // -1 means none
```

If a target array is absent, the ARM reader clears the corresponding runtime link instead of
resolving it. Otherwise it forms native pointers into link, pair, brush, and model arrays. It then
invokes the callback at `Bsp + 0x2aae0` with the runtime record, callback context at `+0x2aae4`, and
the record-array base. `Bsp_SetEntityFactory` (`0x00031708`) stores that callback; `Scene_BindEngineServices` installs
`Bsp_CreateGameEntity`. Portable `Bsp::SetEntityFactory` stores both callback and context.

The native runtime `SbpEntityRecord` is 0x1c bytes: type at 0, link count at 6, resolved links at 8,
pairs at 12, brush at 16, model at 20, and pair count at 24. `Bsp_CreateGameEntity` (`0x000528ec`,
relocation cell `0x0002bd68`) creates/loads a 0x68-byte `BspUnit` for types -1 and 0; other types
dispatch to `MyGameUnitMgr` virtual slot 5. That game factory handles camera triggers (10), light
triggers (11), six fog/header words (102), and lensflares (202) without returning a renderable
entity.

A null factory result is valid for these game-owned/non-renderable records, not an out-of-memory
error. The portable loader therefore retains null slots and skips them during visibility
marking/submission. A missing factory for a nonempty map and malformed references remain errors. The
game layer implements type-10 camera and type-11 light consumers, stores the six type-102
fixed-point words, and provides `BspUnit` map-model submission and type-202 lensflare
construction/submission; see `../game/symbian3rd_mapunits.md`. Type-10 uses eight 32-byte fields
(`mode,position,direction,time,snap,SPL,path speed,target mode`), while type-11 uses three
(`player-direction flag,position,light direction`). Across the 151 day maps there are 802 camera
triggers, 29 light triggers, 124 type-102 records, and four lensflares. `common/menu.sbp` adds one
camera trigger and is the 152nd shipped SBP. The type-102 words have no proven higher-level semantic
name and are not assigned a fog plane or AABB by this consumer. See `../game/symbian3rd_camera.md`.

The lamp pair records duplicate model/animation names, axes, position, and a second position-like
vector. That second vector is the animated model's world-bounds center, not another render position.
For model 0 it is `(-59.7589,-18.0604,14.5371)`, matching the native transform's bounds. It must
not be used to shift the lamp geometry.

### Path nodes and edges

A path node is 16 bytes: three float coordinates, a `uint16` first-edge index, and a signed `int16`
edge count. Its runtime index is the zero-based node ordinal. Each edge is four bytes `{uint16
nextNode,uint16 weight}`. `nextNode=0xffff` is the native null sentinel; navigation resolves other
values with `Bsp_GetPathNode`. The second word is accumulated as a weight and is not a node index.
Native loading validates record alignment but does not reject edge indices or sentinels eagerly.
These rules allow shipped maps 1002 and 3004 and preserve the original navigation consumer in
`Creature::NavigateTo`.

### Leaves and nodes

A serialized leaf is 32 bytes: three signed 16-bit minima, three maxima, a signed PVS cluster at
`+0x0c`, signed solid contents at `+0x0e`, then four 16-bit first/count pairs for visible faces,
visible entities, brushes, and visible brushes. The runtime form resolves those arrays and writes
the owning leaf into every referenced visible brush. Rendering and PVS lookup consume `+0x0c`;
point/swept collision tests bit zero of `+0x0e`.

A serialized node is 24 bytes: a 32-bit plane index, two signed 16-bit child indices, three minima,
three maxima, and a 16-bit first-face/count pair. A negative child `-n` encodes leaf `n`, not `-n -
1`; a nonnegative child is another node. In `menu.sbp`, negative children `-1` through `-177` each
occur exactly once and leaf 0 is an unreferenced sentinel. `Bsp_LinkNodeParents` (`0x001119e0`)
recursively initializes parent links for both nodes and leaves from node zero.

## Incremental loading and ownership

`LoadSbpMapChunks(bsp, directory, fileName, &progress)` supports incremental loading. A null
progress pointer runs the whole sequence. The externally observed sequence is:

```text
0, 4, 8, ..., 92, 96, 98, 100
```

The header and vertices are loaded at the initial zero stage. Lightmap chunk 26 is read at progress
20 before faces at 24. Entity links are read at 60 and entities at 64. Nodes and PVS add two rather
than four. Successful completion takes 26 calls with a nonnull progress pointer.

Completion releases the complete-file allocation, global vertex lights, entity links, and the ARM
model-record array. It also sets the enabled byte to 1 for lightstyles 1 through 254.
`Bsp_FreeLastLevel` (`0x0010d6a8`) releases chunk-owned data and sets each style to frame count 8,
current frame 0, enabled 1. `Bsp_FreeAll` (`0x0010ba60`) additionally calls `Bsp_ResetLightStyles`
(`0x0010d568`) and releases persistent allocations.

The ARM completion path frees the model-record array without deleting every `Object`; host entities
normally retain model objects. The portable code instead keeps explicit `BspModel`/`Object` owners
until `FreeLastLevel`, which also covers maps with no entities and avoids leaks. Serialized/runtime
links use checked indices rather than unstable native pointers. Missing host factories and invalid
references produce explicit errors instead of null calls or out-of-bounds accesses.

The menu path `Scene_LoadMenuBackdrop` (`0x0002c268`) repeatedly calls:

```c
LoadSbpMapChunks(scene->bsp, L".\\common\\", L"menu.sbp", &progress);
```

until progress is 100. No episode-specific scene behavior is required to test the `Bsp` object
itself.

## Texture-directory behavior

`Bsp_LoadTexInfo` optionally tries the resource directory at `Bsp + 0x2acec` when the flag at
`+0x2ace8` is set, then tries the default common directory. In ARM, the returned `TextureRes *` has
`0x12c` added before the null comparison. A null resource therefore becomes nonnull address `0x12c`,
so the fallback and error check are defective. The portable reader uses a real null check and safe
fallback rather than fabricating that invalid pointer.

## Visibility and PVS

Chunk 25 is definitively PVS, not an unknown block. Its first word is the cluster count, followed by
32-bit offsets to zero-run-compressed visibility streams. The decompressed size is `(clusterCount +
7) >> 3` bytes. A zero byte introduces a count of zero bits; a nonzero byte is copied literally.
`Bsp_DecompressPVS` (`0x000feb4c`) implements this scheme, and `Bsp_IsClusterVisible` (`0x00106958`)
tests bit `cluster & 7` of byte `cluster >> 3`.

`Bsp_FindLeaf` (`0x001070c8`) follows the splitting planes from node zero. Plane distance greater
than zero selects serialized child 0; otherwise it selects child 1. Negative child values encode
leaf `-child` directly. Point lookup can terminate at either leaf field; rendering subsequently
reads the signed PVS cluster at leaf offset `+0x0c`, where `-1` marks outside/empty space. Collision
separately uses solid contents at `+0x0e`. In `menu.sbp` there are 39 PVS clusters and five
decompressed visibility bytes when a cluster is selected, while many leaves have cluster `-1`.

The portable implementation includes swept-bounds and point-solid traces, brush-plane clipping,
nearest-path-node visibility, and lightmap intensity queries. See `../engine/symbian3rd_units.md`
for the 48-byte trace layout, fixed-point formulas, and update behavior.

`Bsp_MarkLeaves` (`0x000fe524`) advances a separate leaf-mark counter only when the current cluster
changes. It marks every PVS-visible leaf and its unmarked ancestors. `Things_IsCachedLeafVisible`
(`0x00032a20`) compares runtime leaf `+4` with BSP `+0x74`, the mark/counter field; it does not
compare cluster IDs. Portable `Bsp::IsLeafVisible` exposes that predicate for Things submission,
allowing visible leaves from different clusters. `Bsp_TraverseVisibleNodes` (`0x000ff15c`) rejects
nodes whose mark differs, tests both frustum-facing bounding-box corners, and clears a plane-mask
bit when the entire node is inside that plane. The default renderer state tests the four side planes
extracted from the view-projection matrix by `Renderer_BuildClipPlanes` (`0x000cf310`). Native
`Bsp_PrepareRender` selects five planes when `Renderer_IsFogEnabled` (`0x00031c34`) is nonzero;
portable fog traversal still tests four, and the fifth plane's exact integration remains unresolved
in P20-B09. Nonnegative node-plane distance traverses child 0 first, then node-owned faces, then child 1.

Leaf visible-face lists only set face frame marks. After the near child, a node-owned face is
constructed only when its mark equals the current frame, using the node splitting plane for backface
selection. Marked visible brushes submit their separate face ranges using each face's own plane.
This two-phase rule prevents unmarked node faces from appearing and prevents leaf-listed faces from
bypassing their owners. `Bsp_SubmitVisibleEntities` (`0x000fdf5c`) iterates the visible entity pointer array (`Bsp+0x2aea0`,
count `+0x2ae9c`) and for each entry checks entity render mark `+0x54` against `Bsp+0x70`
(`frameCounter`); on a match it calls **virtual slot `+0x1c`** (`SubmitRenderables`/`Submit`) with
`(entity, queues)` and then sets entity `+0x54` to `frameCounter - 1`. The `BspUnit` vtable at
`0x0015e018` has `BspUnit_Submit` (`0x000fd790`) in slot `+0x1c` (data reference `0x0015e034`): it runs
`Object_HasTransparency` (any material runtime blend or detail texture) to pick queue 4 with positive
`Object_GetCameraDepth` or queue 3 with negated depth, after external-transform/frustum-cull gating,
optional map animation advance, and secondary-vertex installation. Portable `BspUnit`
(`src/game/MapUnits.cpp`, derived from `BspEntity` and created by `Scene` entity factory) overrides
`Submit` with this exact rule.

## Rendering and projection

The live rendering path is `Scene_PrepareRender` → `Bsp_PrepareRender` (`0x000fdd70`) →
visibility/face construction and surface rendering. `Bsp::Render` is now implemented in the portable
code; the invalid vtable target is not used.

The primary Bsp vtable still contains `0x000f0e20` in the apparent render slot. Direct disassembly
shows this is the middle of `FakeShadow_Initialize` (`0x000f06e8`), which builds the twelve-vertex
XZ shadow ring: there is no function prologue at `0x000f0e20` and the instructions use the enclosing
function's frame. It must not be created or named as `Bsp::Render`.

`Bsp_RenderFace` (`0x000ff964`) is the face-to-`0x30`-byte render-surface builder called from both the
node traversal and the visible-brush pass; it first rejects faces with `(face->planeSide & 3) != 0`
(`ldrh [face,#8]` at `0xff980`–`0xff994`; runtime `face+8` halfword comes from SBP face offset `+0xa`,
verified at `0x10ef58`–`0x10ef5c`, and is `planeSide`). Face edges greater than zero use the first
vertex; zero and negative edges use the second. The `iVar3 < 1` branch is specific to rendering:
`Bsp_BuildFaceLightmapInfo` still treats only negative values as reversed when computing lightmap
bounds. Eight faces in `menu.sbp` have no texinfo and use the constant `0x00010000` black/depth-1 path
rather than a lightmap lookup.

Backface/plane-side rejection is performed by both callers before `Bsp_RenderFace`, with identical
thresholds in node traversal (`0x000ff7f0`–`0x000ff8ec`) and the brush pass (`0x000ff098`–`0x000ff11c`):
a face is submitted only when `(distance < -0x28f && (planeSide & 0x800) != 0)` or
`(distance > 0x28f && (planeSide & 0x800) == 0)`. The **closed middle band**
`-0x28f <= distance <= +0x28f` is skipped for both flag senses (`distance == ±0x28f` is skipped;
rendering requires strict `< -0x28f` or `> +0x28f`). For node-owned faces `distance` is measured on
the **node splitting plane** (matching `DifferentNodePlaneChunks` and P20-B02), and for brush faces on
the face's own plane. Portable `Bsp::SubmitFace` applies this exact predicate to both the
`facingPlane != nullptr` (node) and `facingPlane == nullptr` (brush) paths.

`Bsp_ClipEdge` (`0x00100ba4`) clips polygons against **side frustum planes `0`–`3` only** (plane loop counter exits at index > 3:
`0x00100bfc cmp #3` / `0x00100c00 bgt`), never against plane 4; portable `ProjectFace`'s
`planeIndex < 4` loop matches this native range. Plane 4 is used elsewhere: under fog (`[bsp+0x58]`
fog flag nonzero), `Bsp_RenderFace` (`0x000ffa14`–`0x000ffa6c`) clears bit `0x10` of the incoming
`planeMask` if `[face+0x14] == 0`, and otherwise, when bit `0x10` is set, calls `0x0010097c`
(`Bsp_IsFaceOutsidePlane4`) and skips the face when that helper returns nonzero (all edge endpoints
have frustum plane-4 distance `< 0`; helper returns 0 on the first endpoint with distance `>= 0`).
Also `Bsp_PrepareRender` stores `Renderer_IsFogEnabled` (`0x00031c34`) result at `bsp+0x58` and sets
traversal `planeCount` at `bsp+0x5c` to **5 when fog is enabled, 4 otherwise** (`0x000fde88`–`0x000fdea0`),
while `Bsp_PrepareVisibleNodes` calls `Bsp_TraverseVisibleNodes` with initial `planeMask = 0x1f`
(`0x000fee74`). Portable `TraverseVisibleNode` still loops `< 4` and does not implement the fog bit-`0x10`
plane-4 rejection; that fog-scoped integration gap stays open in P20-B09.

Projection uses 16.16 fixed point and the global reciprocal table at `0x00160080`, whose entries are
`0x40000000 / index` (index zero is `0x7fffffff`). Normalization varies by input range. The
plane-derived depth gradient is not barycentric SOJ interpolation:

```text
reciprocal = ReciprocalSigned(-PlaneDistance(camera, facePlane)) << 8
depthX = fixed_mul(fixed_mul(rotatedNormal.x, reciprocal), inverseScreenScaleX)
depthY = -fixed_mul(fixed_mul(rotatedNormal.y, reciprocal), inverseScreenScaleY)
if depthX == 0: depthX = 1
depthBase = fixed_mul(rotatedNormal.z, reciprocal)
depth = depthBase + dx * depthX + dy * depthY
```

BSP depth is reciprocal: larger values are nearer, and the untextured constant `depth16 = 1`
(`0x00010000`) is consequently far away. `Bsp_RenderSurfaces` (`0x00102c14`) iterates `0x30`-byte
`BspRenderSurfaceRec` records from `[Bsp+0x80b0]+0x30` to `[Bsp+0x80b8]`, skipping records with null
`spanList` (`+0x24`). Dispatch on `flags` (u16 at surface `+0`, verified in `0x102c14`–`0x102dc0` raw instructions): bit 7
calls `0x00102ddc` (`Bsp_FillSpanDepth16One` in Ghidra, which calls `Renderer_WriteDepth16` with value 1
and writes only the high `depth16=1` halfword, preserving RGB; identical-body sibling `Bsp_FillSpan16`
at `0x102e50` has 0 xrefs in this binary); bit 6 calls `Bsp_FillSpan32`. Bit 12, or neither bit 12 nor
bit 6 with missing lightmap source (`pSource` at `+0x20` null or `[pSource+0x14]` null), takes the
shared fill fallback: `Bsp_EmptyHook` (`0x00102fbc`, genuine no-op) when `[ctx+0x2aac0] != 0`
(`0x102cbc`–`0x102cd8`), else `Bsp_FillSpan32Fog` (`0x00102f38`, `ctx[0x2a2a8] | 0x10000`) when fog flag
`[ctx+0x58] != 0` (`0x102ce0`–`0x102cf8`), else `Bsp_FillSpan32` (`0x00102ec4`, full word `0x00010000` via
`Renderer_WriteColor32`). Remaining records with nonnull lightmap source go to
`Bsp_RenderLightmappedSurface` (`0x00103188`), which runs
`Bsp_PrepareLightmap` and `Bsp_BuildLightmapMapping` once for the surface and calls
`Bsp_RasterizeLightmappedSpans` once for the whole linked span list. Normal frames do not call
`Renderer_Clear`: native covers unowned pixels through a sentinel surface (flags `0x1000`, key
`0x7fffffff`) filled with `0x00010000`.

`Bsp_BuildSurfaceSpans` (`0x001019e4`, called from `Bsp_PrepareRender` at `0x000fdf50`) constructs and
links surface span lists and calls `Bsp_RenderSurfaces` at `0x00101e88`. Active-edge ordering uses
`Bsp_SortSpans` (`0x00101e94`, called at `0x00101d04`), which inserts an edge record into the linked list
at `ctx+0x281a8` ordered by the fixed-point key at node `+0x04` (`FixedGreaterEqual`, next links at
`+0x18`, prev links at `+0x14`), ordering active edges by current X key rather than by depth. Span
nodes are 16-byte `{int x; int y; int width; next}` records covering half-open `[x, x+width)`. Native
span visibility is decided upstream by linked-span clipping, sequential surface keys (`surface+4`,
smaller key primary-ordered frontmost from `Bsp_RenderFace` emission order), and same-key tolerance and
`depthX` gradient tests — not by a per-pixel larger-`depth16`-wins comparison.

Inside `Bsp_RasterizeLightmappedSpans` (`0x00104e14`, `void (Bsp *ctx, BspRenderSurfaceRec *surface)`),
there is no framebuffer read, no depth compare, no `depth <= 0` skip, and no color-key test. Per node,
`dx = (x<<16) - centerX`, `dy = (y<<16) - centerY` (adjusted centers from `ctx+0x2a254/+0x2a258`), initial
`depth = depthBase + low32(((int64)dx*depthX + (int64)dy*depthY) >> 16)` using `SMULL/SMLAL` single shift,
then running 32-bit wrapping `depth += depthX` per pixel. It stores unconditionally
`uint16_t(lightmapPixels[index]) | ((uint32_t(depth) >> 8) << 16)` into framebuffer words, with lightmap
index `((0xffffffff << S) & (v ASR (16-S))) + (u ASR 16)` into a `uint16` RGB565 array at `ctx+0x2a28c`
using the single width shift `S` at `ctx+0x2a2a0` (indices in `uint16` elements into this array). The `ctx` ray-coefficient slots `+0x2a264`–`+0x2a278` are ordered `rayUX, rayUY, rayVX, rayVY,
rayUZ, rayVZ` (six consecutive words; U and V X/Y pairs first, then U and V Z), with `baseU`/`baseV` at `+0x2a27c/+0x2a280` and `maxU`/`maxV` at `+0x2a284/+0x2a288`.

UVs in native `0x00104e14` are interpolated piecewise linearly over 16-pixel chunks rather than
recomputed exactly per pixel. Current U/V starts clamped to `[0, max]`; the next endpoint computed
16 pixels ahead uses reciprocal perspective `reciprocalTable[(depth >> 7) & 0xffff] << 3` and is clamped
to **`[0x10, max]`** (nonzero minimum, distinct from initial clamp), then `stepU = (nextU - curU) ASR 4`
(and likewise `stepV`). For a tail of `W` pixels (`1 <= W <= 16`), the endpoint is computed `N = W - 1`
pixels ahead, `invN = reciprocalTable[N << 12] ASR 2` (table byte offset `N << 14`), and
`stepU = FixedMultiply(endU - U, invN)` (likewise `V`). Native running depth is algebraically identical
to portable's per-pixel `AccumulateProducts2(dx, depthX, dy, depthY) + depthBase` (`BspRender.cpp:835-837`)
for valid spans because advancing `dx` by `0x10000` adds exactly `depthX` inside the pre-shift sum.

The portable polygon renderer instead walks each projected convex face and rejects a pixel when
`depth <= 0` or `depth16 <= oldDepth` (independent per-face passes without native linked-span
occlusion), computes fresh exact perspective UV per pixel clamped `[0, max]`, and initializes all
76,800 words to `0x00010000` at render start (matching unowned native sentinel output on unowned pixels).
Direct native Unicorn execution of the ARM span pipeline (`Bsp_BuildSurfaceSpans` through
`Bsp_RenderLightmappedSurface`/`0x104e14`, with only lightmap mapping/preparation data injected from
capture and with exact context ray-slot order above) on current captures measured: whole-frame `depth16`
identical to portable `bsp_only` on all 76,800 pixels for Lord frames `2462`, `2464`, `2465`, `2468`,
`2470` (`movieFrameZeroBased` values); on Lord floor-loss pixels (`139` at `2462`, `144` at `2468`) native
and portable full 32-bit pre-Thing BSP words are bit-identical (0 full-word diffs, 0 selector-90 rescues
by native `oldPixel`); on paper `oi_xiaoshuo` frames `2251`/`2252`, `0` `depth16` differences on paper
candidate pixels (8 `depth16` boundary-tie pixels elsewhere on map) and identical candidate pass counts
(`123` and `17`) using native full `oldPixel` words. Native UV chunk interpolation changes roughly
1,000 RGB565 words per frame elsewhere versus per-pixel UV but changed 0 of those disputed floor-loss
words on `2462`/`2468`. Removing portable's `oldDepth` guard is still not native parity (without linked
span clipping, later faces would overwrite nearer floors), while native linked-span construction and
16-pixel UV chunking remain structural differences tracked in `P20-B07` and `P20-B10` (`../status/parity/P20.md`).

`FixedMat4_ProjectPointNormalized` (`0x000b42c0`) projects world coordinates through the combined
view-projection matrix with one signed 64-bit accumulation per output row, then applies the viewport's
fixed half size and center. Portable `ProjectFace` uses the same matrix and operation order; splitting
this into a world-to-camera transform followed by a separate screen-scale step shifts span boundaries.
Its centers come from Camera viewport fields `+0x1b4/+0x1b8`, the embedded viewport's `+0x20/+0x24`.
`Viewport_SetBounds` (`0x000d75e0`) defines them as `origin + halfSize - 0x8000`: at 320×240 the native
centers are `(159.5,119.5)`, not `(160,120)`. The same adjusted centers apply to projected X/Y and to
depth/lightmap ray evaluation. Using unadjusted ray centers changes depth ordering and lightmap output.

`Bsp_ProjectPolygon` (`0x00100f60`) clamps projected X/Y independently to `-0x8000` and `(width or
height << 16) - 0x8000`. Side-plane clipping precedes near-plane clipping, and edge intersections use
the restoring `FixedDivide` implementation rather than host division. Edge Y bounds use fixed-point
ceil, with the upper scanline excluded; initial edge X is the intersection at the first integer
scanline plus `0xffff`, then advances by the native fixed-point slope. `Bsp_OpenSpan` (`0x0010254c`)
obtains integer X from that fixed value, and emitted spans exclude the right edge. Portable coverage
follows these edge-walking rules over the complete convex polygon rather than sampling triangle-fan
areas. Directed full-screen coverage and real replayed plant/camera frames use the native black span
for uncovered outer-row and outer-column pixels.

`Renderer_BuildClipPlanes` (`0x000cf310`) constructs six `0x10`-byte `{x,y,z,d}` planes at holder
offsets `+0x00`–`+0x50` directly from `renderer+0x114` combined view-projection (`Multiply(view,
projection)` computed in `Renderer_UpdateViewProjection` `0x00050e4c` and stored at `Renderer+0x114`),
without substituting `screenScaleX/Y` ratios into projection matrix entries. Plane combinations in
order are `m3+m0`, `m3-m0`, `m3-m1`, `m3+m1`, `m3-m2` (all four components multiplied by `0x4000000`
= `1024.0` fixed before normalization, a positive common scale that leaves direction unchanged up to
fixed rounding), and `m3+m2`, each normalized by `FixedVec4_NormalizeRobust` (`0x001300cc` — matching
portable `NormalizePlane` including its `0xb50000` L1 threshold loop shifting `threshold << 1` and
`shift += 2`). Native `Renderer_ctor` (`0x000b0454`) and positive-depth projection matrix builder
`Matrix4_SetPerspectiveTanPositiveDepth` (`0x001223ac`) establish `projection` at `Renderer+0xd4` with
`values[0] = 118667` and `values[5] = 158223` at default 320×240 (`PerspectiveTanMatrixPositiveDepth`).

Portable `BuildClipPlanes` (`src/soft3d/BspRender.cpp`) now builds `Multiply(state.worldToCamera,
state.projection)` directly with no `projection.values[0]`/`[5]` overwrites. Executing native `0xcf310`
in Unicorn on captured view-projection matrices confirmed exact 24-word agreement on six planes for
both Lord frame `2462` and a synthetic state where `projection.values[0]`/`[5]` differ from
`FixedDivide(screenScaleX/Y, screenCenterX/Y)` ratios; before the fix, the overwrite changed planes 0/1
normals and shifted plane `distance` by roughly 6 world units (`~0.39M` fixed units on frame `2462`),
skewing side-plane culling/clipping relative to native (planes 2–5 already matched bit-for-bit).
Polygon side-plane clipping in both native `Bsp_ClipEdge` and portable `ProjectFace` uses planes `0`–`3`
only (independent of the traversal/fog plane count described above). Portable `ProjectFace` and
`RasterizeFace` do not use the invalid vtable target or the generic SOJ forward-Z model comparison.

### Near-floor model-vs-BSP reciprocal margins

Model depth and BSP floor depth are computed by two different original ARM fixed-point paths, and
both run identically in native code and in portable (verified below by executing native ARM
instructions in Unicorn on captured inputs, not by assuming they differ):

- Model vertex projection `Viewport_ProjectVertex` (`0x000d77a8`) uses unadjusted viewport centers
  `(nHalfWidthFixed, nHalfHeightFixed)` = `(160.0, 120.0)` fixed at 320×240, reciprocal ladder scaled
  `<<10` (vertex `inverseDepth` is a multiple of 1024, so vertex `depth16` is a multiple of **4 LSBs**),
  then `ComputeAttributeDeltas` (`0x000cdcb8`, `depth20`/`depth12` `>>6` pre-shifts of `third-first` and
  `second-third` inverse depth, cross-multiplied with screen deltas and scaled by reciprocal `r0`, then
  `>>6` into `depthX`/`depthY`) and linear `Raster_RasterizeTriangle` edge stepping between those
  quantized vertices. Model selector 90
  (`Thing 15`) and selector 95 (`oi_xiaoshuo` paper) compare full 32-bit words as described in
  [Raster selector table](../engine/symbian3rd_raster.md#scanline-selector-table).
- BSP lightmapped plane depth (`Bsp_RasterizeLightmappedSpans` `0x00104e14` and portable
  `Bsp::RasterizeFace` depth formula) evaluates analytic plane depth at adjusted centers `(159.5, 119.5)`
  (`Renderer+0x1b4/+0x1b8`, `vp+0x20/+0x24`) using `ReciprocalSigned(-PlaneDistance) << 8`
  (`0x001069a8` magnitude ladder) and two-product `>>16` accumulation plus running `depth += depthX`
  (`depth16 = depth >> 8`). Native BSP vertex projection `FixedMat4_ProjectPointNormalized`
  (`0x000b42c0`) also uses the adjusted centers and its own `depth >> 5` ladder (`<<5`).

Physical scene geometry places both target quads close above horizontal floors with zero geometric
intersection:

- **Thing 15** (`oszm_fu_aa`, script-placed at `(356.2338, -31.7678, 143.5657)` on map `1051`, flat
  Y-spinning quad) lies at world Y ≈ `-31.7679` above BSP floor face **9** (`zm_fengyin_a`, plane
  `y = -32.0`) — clearance about **`0.232` world units**. Lighting is off (`shading` 0), color key index 0
  active (`zm_fu_a` ~26.8% opaque gold texels, ~73.2% key-0 transparent texels that write nothing).
  In battle `depthBias = 0` (native `Object_Ctor` default 0; command 245 `SetThingZBias` `0x6d06c` is never
  called for Thing 15 — across all 217 `.sst` scripts it runs only on day1/ep1011 thing 2 and day5/ep1062
  thing 3 with value `100.0`), queue **3** (`sortKey = -groupDepth`), material-0 blend 0, cull mode 2,
  selector **90**.
- **Paper** (`Pickable` `uid=9999`, type `0x1e`, item `1030`, model `oi_xiaoshuo`, texture `zm_shu_a`
  128×128 key index 0) on map **1063** sits at `position` `(-1184340, -2086083, 20852388)` (Y = `-31.8311`),
  `0x2b3d` = `11069` fixed units = **`0.1689` world units** above BSP floor face **170** (`bv_diban_am`,
  plane index 38 `normal=(0,65536,0)`, `distance=0x200000` -> plane `y = -32.0`). Single 4-vertex flat
  local-Y=0 quad, identity axes, `modelMatrix` constant across Angle 1 and Angle 2, `cullMode=2`,
  `blendMode=0`, `depthBias=0`, LOD `objectCount=1` (`curObj=0`), queue **3**, selector **95**. Camera
  position is `(-818098, -1020402, 18100571)` on both Angle frames (16.43 units above floor, ~40.8° view
  elevation above the paper plane — not a grazing angle).

On current HEAD with `cantkilllord-native-le.s3m` and `day5_flickerpaper.s3m`, zero-based movie frame
labels (`movieFrameZeroBased`) below are valid visual reproduction frames (Lord movie diverges from the
original timeline only when Lord damage begins around frame 2608, after these battle frames). Below,
`oldD16` is the pre-existing floor `depth16` (high halfword of the BSP pixel word) and `newD16` is the
model rune/paper `depth16` (both are unsigned fixed-point inverse-depth values, so larger means closer).
The per-pixel decomposition is an exact identity on the real selector-90/95 buffers: every `oldD16 < newD16`
candidate passes and replaces `oldD16` with higher `newD16`, every `oldD16 > newD16` fails, and each
`oldD16 == newD16` tie passes iff `oldRGB == 0` (writing RGB without changing `depth16`). Candidates are
split into BSP-occluded losses (`bspLoss`, all attributed to floor face 9 on these Lord frames) and
losses to an already-drawn model object (`objectLoss`, never reaching a floor contest):

| Pose (zero-based movie frame) | Floor-face-attributed non-key candidates | Strict `depth16` loss (`oldD16 > newD16`) | `depth16` ties (pass count with `oldRGB==0`) | Strict pass (`oldD16 < newD16`) | Full-word pass / floor loss (candidate and object-loss totals) |
|---|---:|---:|---:|---:|---:|
| Lord rune `2462` (face 9) | 295 | 62 (58 at model−floor = −1 LSB, 4 at −2 LSB) | 81 (4 pass) | 152 | 156 pass, 139 floor loss (295 candidates, 0 object loss) |
| Lord rune `2468` (face 9) | 290 | 36 (all 1 LSB) | 116 (8 pass) | 138 | 146 pass, 144 floor loss (326 candidates incl. 36 object-occluded) |
| Lord rune `2464` (face 9, clean control) | 314 | 0 | 0 (0 pass) | 314 | 314 pass, 0 floor loss (319 candidates incl. 5 object-occluded) |
| Paper `2251` (Angle 1, face 170) | 125 | 1 | 2 (1 pass) | 122 | 123 pass, 2 floor loss (125 candidates, 0 object loss) |
| Paper `2252` (Angle 2, face 170) | 124 | 96 (20/22/30/24 at 1/2/3/4 LSB) | 11 (0 pass) | 17 | 17 pass, 107 floor loss (124 candidates, 0 object loss) |

`target_after != target_before` full-word changed counts equal `156`, `146`, `314`, `123`, `17` and
`depth16`-changed counts equal `152`, `138`, `314`, `122`, `17` respectively — their differences are
exactly the 4, 8, 0, 1, 0 same-depth tie passes, confirming every row independently of any simulation.
Row arithmetic checks out directly: on `2462` drawn `152 + 4 = 156` and floor losses `62 + (81 - 4) = 139`
(`156 + 139 = 295`); on `2468` drawn `138 + 8 = 146` and floor losses `36 + (116 - 8) = 144`, plus `36`
object losses giving `146 + 144 + 36 = 326` total non-key candidates; on `2251` and `2252` object losses
are `0`. Margin decomposition is native: `Viewport_ProjectVertex`'s internal `<<10` reciprocal ladder and
the BSP plane `ReciprocalSigned` ladder (`<<8` scale, `0x001069a8`) differ in scale and quantization,
model vertex `depth16` steps in multiples of 4 LSBs, and the 0.5-pixel center offset (`160,120` model
centers vs `159.5,119.5` BSP centers) plus coarse span deltas shift the effective clearance margin into
`0..4` LSBs around contour lines. For paper Angle 2 the failed deficits span 1–4 LSBs (96 pixels) plus 11 ties — so comparing
`depth16` only would rescue only ties (ablation gives 124 and 28 pass on `2251`/`2252`, not full
coverage), whereas `SetDepthBias` raw `0x80000` (`bias>>8` shift adding `+8` `depth16` LSBs to model
`inverseDepth`) restores 124/124 on `2252`. Depth bias, cull, shading, and LOD ablations leave baseline
geometry margins unchanged (`cullMode=0` 123/17, LOD 0 pinned 123/17, shading 0 keeps coverage and
changes palette brightness only). Native `depthBias` is 0 on both objects, so bias or height changes
are visual policy choices, not ARM parity.

**Direct native ARM Unicorn confirmation on identical inputs.** Running real ARM code from `out.bin`
in Unicorn on captured current-HEAD inputs and pre-buffers:

- Native model setup/projection/raster (`Raster_Ctor`, setters, `Viewport_ProjectVertex`,
  `Raster_PrepareTriangle` `0xca29c`, inner loop `0xc59cc` for Thing 15; selector 95 `0xc6b14` for paper)
  across 31 Thing 15 frames (`248` triangles, `2,380,800` words) matches portable model output with
  **0 full-word differences** on every frame, including movie `2462` and `2468` (248/248 deltas match;
  3,204 scan records match in X/depth/U/V, differing only in unshaded intensity slot 512 vs 0). For paper
  `2252` native draws **17** with **0** word differences; at `2251` native draws **123** with
  identical depths (`0` `d16` diffs) and differed from pre-fix portable only in 115 RGB shade words caused
  by the intensity-clamp discriminator now fixed in `P20-A02`. Production C++ `Raster::RasterizeTriangle`
  after all raster parity fixes matches all 33 native Unicorn model buffers (31 Thing 15 frames plus
  paper `2251` and `2252`) with **0 full-word differences** across 2,534,400 words.
- Native BSP span/lightmap pipeline (`Bsp_BuildSurfaceSpans` through `Bsp_RenderLightmappedSurface`)
  produces `depth16` with **0** differences from portable `bsp_only` on all 76,800 pixels on all five
  tested Lord frames (`2462, 2464, 2465, 2468, 2470`), and on all `139` and `144` rune floor-loss pixels
  native and portable full 32-bit `oldPixel` BSP words are bit-identical with **0** native selector-90
  rescues. On paper candidates native BSP `depth16` and full-word pass counts match portable exactly
  (`123` and `17`). All plausible 320×240 Symbian executables checked (S60v3 full Chinese 320px and
  English/demo 320×240 builds alongside the 240px `out.bin` reference) also have instruction-identical
  `Bsp_RenderFace` (surface builder), span builders, `Bsp_RasterizeLightmappedSpans` UV path, selector
  90/95 loops, `ComputeAttributeDeltas`, and `Viewport_ProjectVertex` modulo relocations/struct base
  offsets — so no 320×240 Symbian binary variant changes these arithmetic outcomes.

#### Angular band structure and Symbian emulator comparison

Camera-perturbation sweeps around these poses explain both the hair-trigger angle changes on portable and
the clean battle angles observed manually on Symbian. Method: an exact integer forward model of
`ProjectVertex`, `ComputeAttributeDeltas`, `RasterizeTriangle` edge walking and selector depth tests was
validated first at zero offset to reproduce `target_after` Thing 15 buffers with **0** word differences
and `paper_d16` arrays with **0** differences (and pre-fix paper `2251` portable palette words with 0
differences under portable's pre-fix intensity rule). For each camera-space pitch or yaw rotation about the unchanged camera
position, model `newD16` is recomputed by that exact walker and floor `oldD16` by the exact analytic BSP
plane equation above. Because floor RGB is not resampled at shifted poses, no
assumption is made about `oldRGB`: per-pose full-word loss count is bounded by
`[strict_loss, strict_loss + tie]`, and poses with `strict_loss == 0` and `tie == 0` have **guaranteed 0
full-word losses regardless of RGB**. Lord metrics use the baseline face-9 floor-attribution mask; paper
has no object/shadow losses at either baseline so all non-key paper candidates are used. Pitch/yaw offsets below are degrees in this rotation sweep's
parameterization; angular widths and separations are convention-independent.

| Pose | Guaranteed `strict_loss >= 40` pitch-offset band (Lord) or `>= 60` (paper) | Guaranteed 0-loss (`strict_loss == 0` and `tie == 0`) pitch-offset band | Local transition separation from pose |
|---|---|---|---|
| Lord `2462` (baseline 139 floor loss) | `-2.00°` to `+0.01°` | `+0.12°` to `+2.00°` | `0.12°` to guaranteed 0 loss (0.61 px at focal 289.7 px); `strict_loss == 0` from `+0.06°` |
| Lord `2468` (baseline 144 floor loss) | `-2.00°` to `-0.01°` | `+0.13°` to `+2.00°` | `0.13°` to guaranteed 0 loss (0.66 px); `strict_loss == 0` from `+0.10°` (≤14 ties at `+0.10°`) |
| Lord `2464` (baseline 0 floor loss) | `-2.00°` to `-0.24°` | `0.00°` to `+2.00°` | Clean pose inside wide 2.0° clean plateau; heavy band ≥0.24° away on negative side |
| Paper `2252` Angle 2 (baseline 107 loss, 17 pass) | `-1.50°` to `-0.13°` and `-0.01°` to `+0.02°` (local band `0.03°` wide) | `+0.08°` to `+1.50°` | `0.08°` to guaranteed 100% depth pass (0.40 px); worst-case loss ≤15 from `+0.07°` |
| Paper `2251` Angle 1 (baseline 2 loss, 123 pass) | `-1.50°` to `-0.07°` (paper `>= 60` band) | `+0.02°` to `+0.05°` and `+0.13°` to `+1.50°` | Angle 1 sits in near-clean band `-0.01°` to `+0.05°` (`0.06°` wide ≈ 0.30 px, worst loss ≤15) |

Pixel equivalents use focal length `screenScaleY / 65536 = 18986777 / 65536 ≈ 289.715` pixels (`0.01°`
≈ `0.05` screen pixels of aim). Yaw-only perturbation is far less decisive at the rune poses: at `2462`
pure yaw offsets of `-1°`, `-0.5°`, `0°`, `+0.5°` still have `43`, `72`, `62`, `83` strict `depth16` losses
respectively, whereas a `0.12°` pitch shift reaches a guaranteed zero-loss plateau. Even within portable's
own recorded movie timeline, only **2** of the 31 consecutive frames `2450`–`2480` (`2462` and `2468`) have
pure BSP-floor losses; neighboring frames such as `2464`, `2465`, `2470` have **0** floor losses (their
5, 17, 85 losses are closer queue-3 model occlusion by Ken/Lord gear, including `r_ken_a` and `ow_qiang_a`).

For **paper Angle 1 → Angle 2** (`2251` → `2252`), camera position changes by `0` and view forward rotates
by `0.55342°` (~2.80 px aim equivalent). Angle 1 sits on a narrow local near-clean pitch band bounded by
heavy-loss regimes; a `0.553°` pitch step crosses intervening narrow bands onto the Angle-2 local heavy
band — explaining why a visually small angle change collapses paper from 123/125 to 17/124 (and other
Angle-2 runs drop as low as 10/124 on movie frames such as `1906`/`1916`/`1921`).

For **Thing 15 on Symbian emulator**, two points resolve the apparent contradiction with original ARM
code having the same depth math: (1) `.s3m` movies are a portable diagnostic format and cannot be played
by the original Symbian executable, so manual angle matching on EKA2L1 compares approximate viewpoints
rather than identical camera matrices. At ~`0.6` px vertical aim equivalent (`0.12°` pitch) separating
dropout from guaranteed-clean poses, a manual observer matching the general angle on a 320×240 screen can
readily be `0.1°`–`0.3°` off the exact movie pitch on the clean side; clean plateaus themselves span
degrees. Live manual play also differs in camera smoothing/targeting, Lord and Ken positions, rune spin
phase, and samples poses continuously rather than stopping on exact movie frames. (2) The small flicker
actually observed on Symbian **at the start while `FakeShadow` overlaps the rune** has a direct ARM-native
mechanism independent of rune `depth` writes: `FakeShadow` draws black RGB (`0x0000`) in queue 2 without
writing depth (selector 25, 2-byte store), converting `depth16` tie outcomes through `oldRGB` (ties pass on
black `0x0000` pixels, fail on non-black floor lightmap) and changing colors visible through the rune's
73% transparent holes where the shadow itself flickers against the floor. Measured whole-run fake-shadow
depth-test losses of Thing 15 candidates are tiny (`118` pixels total across 447 Thing-15 render frames),
consistent with a localized overlap effect rather than the battle floor-margin mechanism.

Cross-binary A320 context: A320 `Viewport_ProjectVertex` (`0x80a22ac4`) uses direct signed division
`(0x40000000 / (cameraZ >> 2)) << 8` instead of ARM's table ladder `<<10`, shifting A320 model `depth16`
roughly +1.3–1.5 LSB relative to ARM and moving part of the model margin off 0–2 LSB ties/deficits in an
experimental renderer. That is an original A320-vs-ARM version difference, not ARM parity; adopting A320
model projection or adding visual depth bias / raising flat pickups would be an explicit visual-quality
policy change. Default portable rendering retains faithful ARM behavior (which includes these native
margins). Remaining native hardware confirmation at an exact controlled pose (Symbian hardware rendered
frame capture, not playable `.s3m`) and human visual sign-off stay open per
`../status/human_validation.md` and `../conventions.md`.

## Lightmap generation and sampling

`Bsp_PrepareLightmap` (`0x001031e4`) selects the three current style values and rebuilds a face
cache when texture, style, visibility, or scrolling state requires it.
`Bsp_GenerateLightmapIntensities` (`0x001039f0`) computes `(width / 16 + 1) * (height / 16 + 1)`
samples:

```text
value = baseLightmapByte * 0x100
for each additional style before the first zero style:
    value += additionalLightmapByte << currentStyleLight
intensity = value < 0xff00 ? max((0xff00 - value) >> 3, 0x20) : 0x20
```

The additional-style loop terminates at the first zero entry rather than skipping it and processing
later nonzero entries. If the global lightmap allocation is absent, native generation leaves zeroed
intensities and emits palette level zero. If global data exists but a face has no lightmap pointer, it
skips base/additional reads but still remaps zero to `0x1fe0`, emitting the brightest palette level.
Portable now generates both caches instead of dropping the textured face.

`Bsp_GenerateLightmapTexture` (`0x00104364`) and its block routine (`0x001046e4`) emit only complete
16×16 blocks. Power-of-two width padding remains zero; generating that padding would read beyond the
sample grid. Bilinear interpolation uses independently truncated `(delta >> 4) * fraction` terms.
Texture coordinates wrap with the texture dimensions, and `face.textureMin` adds frame-counter
scrolling.

The palette **byte** offset is `texel * 64 + ((intensity & 0xff00) >> 7)`, used directly as `palette
+ offset` without another factor of two. Final intensities are in `[0x20, 0x1fe0]`, so the
intensity-derived byte offset is at most 62 and fits the 32 two-byte variants in each 64-byte real
STX palette group. portable implementation still clamps to `paletteBytes - 2` as a defensive malformed-resource guard
rather than reproducing an out-of-range read.

`Bsp_GetLightIntensity` (`0x000fe2cc`) promotes the selected lightmap byte with `sample << 16`
before its final `>> 8`; omitting that promotion made model/player lighting nearly black. The
directed test constructs a floor sample of 128 and expects intensity `0x8000`.

`Bsp_BuildLightmapMapping` (`0x00104b08`) rotates the texinfo axes, computes reciprocal-screen-scale
terms, and derives lightmap UV bases from the camera position and face minima.
`FixedMat4_TransformVector` (`0x000b3778`) rotates normals/axes with `SMULL` plus two `SMLAL`
operations and one final shift per component. `Bsp_RasterizeLightmappedSpans` (`0x00104e14`) likewise
uses one signed 64-bit accumulation for the two X/Y depth products and each lightmap ray before adding
its base term. Portable BSP rotation, depth and ray expressions retain this single-shift order.
`Bsp_RasterizeLightmappedSpans` stores packed words with `lightmap16` (from a `uint16` RGB565 lightmap
array indexed by `((0xffffffff << S) & (v ASR (16-S))) + (u ASR 16)` using the single width shift `S` at
`ctx+0x2a2a0`) in the low 16 bits and `depth >> 8` in the high 16 bits, with piecewise-linear UV steps
over 16-pixel chunks and a fractional tail (`[0,max]` initial clamp, `[0x10,max]` endpoint clamp; see
[Rendering and projection](#rendering-and-projection)). Its depth initial product uses single-shift
64-bit accumulation and its running depth is a per-pixel wrapping add of `depthX`; RGB565 values can
differ from portable's per-pixel UV evaluation while `depth16` stays unchanged.

### Enemy blood splats

Native common-enemy damage mutates lightmaps through this path. `Bsp_SetLightmapSplatTexture`
(`0x00054684`) stores texture and U/V flip state, and `Bsp_BlendLightmapSplat` (`0x00054640`) calls
the recursive `Bsp_TraverseLightmapSplat` (`0x00105f5c`). The traversal follows the near child,
tests node-owned faces at a crossing, then follows the far child. Projected texinfo coordinates
select the splat center; clipping uses the power-of-two lightmap width and actual face height.

Each nontransparent source index selects extended-palette intensity 15, at byte offset `(index * 32
+ 15) * 2`. Destination and source are averaged with `((dst & 0xf7de) >> 1) + ((src & 0xf7de) >>
1)`, not rounded per-channel arithmetic. Axis-plane crossing writes `Y=-distance`; general-plane
crossing interpolates only Y. These native quirks are preserved in `BspEffects.cpp` and covered by
exact directed pixels in `test_bsprender.cpp`. The enemy-side resources, random choices, and
trajectory are in `../game/symbian3rd_enemy.md`.

## Dynamic point lights

`Bsp_AddDynamicLight` (`0x000fe03c`) allocates a 0x18-byte record containing a zeroed 16-byte
`Plane`, a previous pointer, and a next pointer. The plane's vector is the light position and its
distance is the radius. The new record's previous pointer is null, next points to the old head, and
the old head's previous pointer is updated to the new record. There is **no numeric ID field**; a
numeric ID must not be inferred. Allocation fails by returning null when the current count is
already 32. `Bsp_UpdateDynamicLights` derives a visibility bit from the current zero-based traversal
index instead.

`Bsp_ClearDynamicLights` (`0x000fe248`) deletes records through next and resets head/count.
`Bsp_FreeLastLevel` calls it. `Bsp_GetLightIntensity` (`0x000fe2cc`) returns 1.0 immediately when
there is no lightmap. Otherwise a missing light-face sample starts at zero, every positive `radius -
distance(position, lightPosition)` is added in newest-first list order, and the result returns 1.0
above the `0xff0000` threshold or `intensity >> 8` below it.

Portable `BspDynamicLight` records use stable `std::unique_ptr` ownership and expose the native
previous/next topology through `AddDynamicLight`, `ClearDynamicLights`, `GetDynamicLights`, and
`GetDynamicLightCount`. The 32-record cap and cleanup are unchanged. `test_sdk_resource.cpp`
verifies zero initialization, all links and traversal values at 0/1/32/33 records, repeated
clear/free/reuse, and the `0x20000` radius producing `0x200` through an actually loaded synthetic
BSP.

Native `Bsp_PrepareRender` also calls `Bsp_UpdateDynamicLights` (`0x000fe68c`). Its recursive
`Bsp_TestDynamicLightVisibility` (`0x000fe714`) assigns a zero-based light bit to node-owned faces;
`Bsp_LightmapFace` (`0x00103d34`) then adds or subtracts per-sample light contributions for masked
faces during cache generation. This is separate from `GetLightIntensity`. Portable currently lacks
these per-face masks and cache contributions, and no portable production `AddDynamicLight` caller
was found. P20-B08 keeps this uncalled rendering integration unresolved with a one-face/one-light
native-harness plan.

## Collision trace entry points

Native has two separate BSP trace entry points. Physics/movement box traces call `Bsp_Trace`
(`0x00011378`, equal-endpoint `0x00107d10`, line `Bsp_TraceBox` `0x00107db4` — 29 direct `bl` call sites
in `7days_Symbian3rd.bin`), which portable `Bsp::Trace` (`BspCollision.cpp`) reproduces per `P09-B01`–`P09-B05`.
Perception, target, and line-of-sight traces call **`Bsp_TracePerceptionLine` (`0x0001eb60`)** — 11 direct
`bl` call sites across eight functions (`Kate_Update` `0x1e9b8`/`0x1ea64`, `DarkKen_SelectAttack` `0x211f0`,
`DarkKen_TestAttackHit` `0x2172c`, `Player_SelectAttackTarget` `0x3bc18`, `Player_GetAttackDamage` weapon-4
clipped trace `0x3bf44`, `Player_IsGunTarget` `0x3dae8`, `Enemy_UpdatePerception` `0x74544`/`0x74608`,
`Enemy_SelectAttack` `0x74ca0`, `FatMaid_CanThrowProjectile` `0x92f1c`). Portable
`Bsp::TracePerceptionLine` (`Bsp.hpp`, `BspCollision.cpp`) implements this native entry point and is called
at all 11 sites (`P15-K03` corrected). Physics/camera/navigation/ground traces still call `Bsp::Trace`.

Instruction-verified `Bsp_TracePerceptionLine` behavior:
- Returns the result struct pointer (`r0 = out`, 48 bytes); the 11 call sites read the 32-bit word at
  `result + 0xc` (`startSolid`) as a hit/no-hit boolean (`0`/`1`).
- Dispatch uses `FixedVec3_Equal` (`0x00011454`, exact per-component `FixedEqual` `0x000114dc` `cmp`):
  nonzero when all three coordinates are equal.
- Equal-endpoint point branch `Bsp_TracePerceptionPoint` (`0x0001ebdc`) -> `Bsp_TracePointSolid`
  (`0x00107210`): zeroes all 48 result bytes (`fraction = 0`, `sideIndex = 0`, flags 0), calls
  `Bsp_FindLeaf` (`0x001070c8`) on the point itself, sets word `result+0xc` to `1` iff
  `(leaf->contents & 1) != 0`, and copies `point` into `endPosition`. No plane-normal nudge is applied on
  the point branch.
- Line branch calls `Bsp_TraceBounds` (`0x001072b0`) with root node pointer loaded from `[bsp + 0x2aecc]`
  (`0x1eba8`–`0x1ebb8`). It zeroes the result (`fraction = 0`, `sideIndex = 0`), sets initial
  `endPosition = end` and best squared distance `0x40000000`, and recurses
  `Bsp_TraceNodeRecursive` (`0x001074c0`) over BSP split planes:
  - Internal node (`*node == -1`): plane at `node+0x18`, children `+0x1c` and `+0x20`. Same-side segments
    (`first >= 0 && last >= 0`, or `first < 0 && last < 0`) recurse only child 0 (`+0x1c`) or child 1
    (`+0x20`) respectively. Crossing segments compute `inv = TraceReciprocal(first - last)` (`0x00109e28`)
    and `±0x800` (0.125-unit) margin fractions clamped to `[0, 1.0]` and interpolated points. They record
    a crossing entry holding the plane pointer and near split point, visit the near side's child
    (`children[0]` when `first >= 0`, else `children[1]`) on `(start, nearPoint)`, **overwrite the crossing
    point with the far split point** (`first ∓ 0x800`) before recursing the second child's half
    (`(farPoint, end)`), and return without setting a flag directly.
  - Leaf: if `(contents & 1) == 0` returns without setting any flag. If `(contents & 1) != 0`, it sets
    `startSolid` (`result + 0xc`) to `1` **unconditionally**, updates `endPosition` to the current
    subsegment start only when `FixedVec3_DistanceSquared` (`0x001296f4`) from the original segment start
    is nonnegative and strictly improves best squared distance, and never calls `ClipBrush`.
  - After recursion, if `startSolid == 0`, `endPosition` is restored to requested `end`. If `startSolid`
    is nonzero, `Bsp_TraceBounds` copies `planeNormal`/`planeDistance` from crossings whose stored point
    equals the selected `endPosition` (later matches in traversal order overwrite earlier ones) and adds
    `planeNormal * 0x8000` to `endPosition`.

Portable `Bsp::TracePerceptionLine` maps this traversal onto `BspNode` (`planeIndex`, signed `children`
indices with node 0 as root and `-nodeIndex` as leaf index), `BspPlane`, and `BspLeaf.contents`, reusing
the same fixed `PlaneDistance`/`TraceReciprocal`/clamp/interpolation helpers and initializing
`BspTraceResult.fraction = 0` and `sideIndex = 0` (where `Bsp::Trace` defaults are `fixedOne` and `-1`).
Null/invalid node, plane, or leaf bounds are guarded as portable safety boundaries. Unlike physics
`Bsp::Trace` (`0x11378` semantics, `Bsp_Trace`), which sweeps bounds and clips individual brushes with
`±0x50000` non-axial split handling, `TracePerceptionLine` tests **solid-leaf plane volumes (`contents & 1`)**
and never clips brushes. The 11 portable call expressions are `Kate::AlertLinkedBully` (2),
`DarkKen::SelectAttack`, `DarkKen::TestAttackHit`, `Player::SelectAttackTarget`, `Player::SelectGunTarget`
(native `Player_IsGunTarget`), `Player::GetAttackDamage` (weapon-4 branch), `Enemy::UpdatePerception` (2),
`Enemy::SelectAttack`, and `FatMaid::CanThrowProjectile` (all read `.startSolid` only, keeping their
null-`bsp` guards). Disposition and native-differential regression coverage:
[P15-K03](../status/parity/P15.md#p15-k03).

## Map-model transforms

The four serialized model vectors map to position, Z axis, X axis, and Y axis respectively. This
order follows the ARM call `Matrix4_BuildFromAxes(Object + 0x144, Object + 0x30, Object + 0x3c,
Object + 0x24)`: the runtime Object stores axes as Z/X/Y at those offsets.
`Object::SetTransformVectors` performs the corresponding Z/X/Y assignment and calls
`Object_UpdateTransform`. Before ARM's transpose, the builder writes elements 0–2 as `X.x,Y.x,Z.x`,
4–6 as `X.y,Y.y,Z.y`, and 8–10 as `X.z,Y.z,Z.z`. After the transpose, the matrix has direct axis
columns: 0–2 are `X.x,X.y,X.z`, 4–6 are `Y.x,Y.y,Y.z`, and 8–10 are `Z.x,Z.y,Z.z`; vector 0 supplies
translation elements 12–14. The portable builder writes this final layout directly, so an additional
portable transpose is incorrect. Mode 0 disables lighting. Mode 1 with a nonempty vertex-light range
selects `Object_SetTransformMode(1)`, which installs the secondary-stream renderer; merely attaching
the vertex buffer while leaving normal rendering active ignores the baked light values. Mode 3
selects ambient-only lighting. The serialized flags byte at `+0x57` is also applied to the Object's
external-transform state (`Object + 0x6b`), rather than merely retained in `BspModel`; all 1,854
shipped model records currently have zero flags. Visible map entities submit their non-owning model
pointers through the normal Object/Renderer path and advance animation once per submission. The five
real lamps retain their serialized non-uniform scales and different yaws; the fifth is two world units lower.

## Current BSP regression baselines

The real menu view uses camera `(-66,-22,-43)`, cluster 18, PVS bytes `{1, 248, 47, 254, 31}`, 68
visible faces, and three queue-3 map models. Exact raw/dummy-presented hashes are `0xdf133232` and
`0x3dbc5b0d` (updated from `0x5374e20c`/`0xdb50b98d` solely by `Renderer_BuildClipPlanes` `0x000cf310`
side planes computed from unmodified `worldToCamera * projection`; single-revert A/B item 5 restores
the old pair and no other change affects it — [P20-B09](../status/parity/P20.md#p20-b09)).
`TestLightmapAndPVS` one-face pixels (`0x8000001f` at indices 20, 21, 28, 29 and `0x00010000` elsewhere)
match native Unicorn `0xff964` + `0x1019e4` + `0x104e14` across all 64 full 32-bit words. Its
`OneFaceChunks` edge table `{(3,0),(3,2),(2,1),(1,0)}` with `faceEdges` `{0,1,2,3}` forms the closed
cycle `0->3->2->1->0` in both native `0xff964` and portable `ProjectFace` because a `faceEdges` value
`0` takes the reversed `faceEdge <= 0` branch (native `ble` at `0x000ffb8c`). The loader reaches 100 in exactly 26 calls and accepts arbitrary magic with valid version.
## Verification

Verification: [`test_bsp.cpp`](../../Reversed_Game/tests/test_bsp.cpp), [`test_game_scene.cpp`](../../Reversed_Game/tests/test_game_scene.cpp), [`test_bsprender.cpp`](../../Reversed_Game/tests/test_bsprender.cpp); native evidence and dispositions: [P20](../status/parity/P20.md); current matrix: [recorded baseline](../status/human_validation.md#recorded-reproduction-baseline).

## Parity native behavior

These scoped native-behavior records belong to the parity rows in the linked scope files in `../status/parity/INDEX.md`. Dispositions and tests are not repeated here.

| ID | Scoped native behavior and branches |
|---|---|
| <a id="p09-b01"></a>**P09-B01** | Exact vector equality dispatches to point traversal; native classifies start+minimum, returns start as end, and sets all three solid flags on a solid leaf. Split classification/near-then-far behavior matches. |
| <a id="p09-b02"></a>**P09-B02** | Result zero/default fraction 1; extents=max(-min,max) with wrapping; allSolid forces fraction 0; fraction<1 sets startSolid and adds plane normal*0x51e to interpolated endpoint. |
| <a id="p09-b03"></a>**P09-B03** | Low16 plane index and signed high16 side index; nonstandard early-out `(first>0 && (last>=0 || last>=first))`; start inside does not itself force fraction zero; allSolid requires no endpoint outside; enter/leave/current-fraction bounds match. Brush once-per-trace and fraction-zero exit match. |
| <a id="p09-b04"></a>**P09-B04** | Initial result.fraction<=firstFraction prune; signed plane comparisons; nonaxis offset adds 0x50000; difference branches <-0xff, parallel, >0xff; parallel near uses 1 and far starts at 0; native enter/leave order and interpolation match. |
| <a id="p09-b05"></a>**P09-B05** | Signed <=0 uses wrapped negation around magnitude; unsigned thresholds 0x20000/0x80000/... select shifts; each table index truncates to 16 bits. Native zero produces wrapped 2 through this path. |
| <a id="p09-b06"></a>**P09-B06** | Raw little-endian records and native strides match. Path pair is nextNode+weight; path node count raw halfword/first-pair link/zero-based index; leaf contents and cluster remain distinct; negative child -n resolves leaf n. |
| <a id="p09-b07"></a>**P09-B07** | Nearest starts best=0x7fff0000, excludes pointer, requires nonnegative nearer squared distance and startSolid==0. FindLeaf distance>0 selects child 0. 0xffff returns null; other native path indices are unchecked. |
| <a id="p09-b08"></a>**P09-B08** | 32-record cap, zero Plane, previous/next insertion and clear; no numeric ID. No lightmap returns 1.0 before lights; otherwise sample<<16, positive radius-distance additions newest first, threshold 0xff0000 and arithmetic >>8. |
| <a id="p09-b09"></a>**P09-B09** | Nonaxis split calls Fixed_ReciprocalSigned17, not TraceReciprocal; axis split always writes middle.y=-distance. UV/lightmap bounds/style shift order matches. Successful face returns constant 1, not index. |
| <a id="p20-b-f01"></a>**P20-B-F01** | Camera viewport centers at `+0x1b4/+0x1b8` are `origin+halfSize-0x8000`; 320×240 projection and depth/lightmap rays use `(159.5,119.5)`. Native projects world coordinates through the combined view-projection matrix and emits black/depth-1 sentinel spans for uncovered pixels. |
