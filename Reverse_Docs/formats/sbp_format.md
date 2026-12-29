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
bypassing their owners. `Bsp_SubmitVisibleEntities` (`0x000fdf5c`) submits each marked visible
entity once, selecting the opaque queue in the generic reconstruction. Host-specific transparency
and behavior remain outside the generic BSP layer.

## Rendering and projection

The live rendering path is `Scene_PrepareRender` → `Bsp_PrepareRender` (`0x000fdd70`) →
visibility/face construction and surface rendering. `Bsp::Render` is now implemented in the portable
code; the invalid vtable target is not used.

The primary Bsp vtable still contains `0x000f0e20` in the apparent render slot. Direct disassembly
shows this is the middle of `FakeShadow_Initialize` (`0x000f06e8`), which builds the twelve-vertex
XZ shadow ring: there is no function prologue at `0x000f0e20` and the instructions use the enclosing
function's frame. It must not be created or named as `Bsp::Render`.

`Bsp_RenderFace` (`0x000ff964`) selects face edges and clips/projects them. Face edges greater than
zero use the first vertex; zero and negative edges use the second. The `iVar3 < 1` branch is
specific to rendering: `Bsp_BuildFaceLightmapInfo` still treats only negative values as reversed
when computing lightmap bounds. Faces are backface-culled from the camera-plane distance: distances
above `0x28f` require flag bit `0x0800` to be clear, while distances below `-0x28f` require it set.
Eight faces in `menu.sbp` have no texinfo and use the constant `0x00010000` black/depth-1 path
rather than a lightmap lookup.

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

BSP depth is reciprocal: larger values are nearer, and the untextured constant 1 is consequently far
away. Native `Bsp_RasterizeLightmappedSpans` (`0x00104e14`) contains no depth compare and no framebuffer
read: it advances `depth` per pixel by a wrapping add of `depthX` from one initial span-start depth and
unconditionally stores `lightmapColor | ((depth >> 8 & 0xffff) << 16)` on the span nodes built upstream
by `Bsp_BuildSurfaceSpans`/`Bsp_SortSpans`/`Bsp_BuildSpans` (`0x001019e4`–`0x00102c13`). Visibility and
overlap ordering are decided by that linked-span occlusion pipeline rather than a per-pixel Z test.
The portable polygon renderer instead walks each convex face and rejects a new pixel when
`depth16 <= oldDepth`, not with the forward-Z comparison used by the generic SOJ path. At the start of
each `Bsp::Render`, it initializes pixels to `0x00010000` (black with the far depth 1), then emits
current-frame faces. Removing this `oldDepth` guard is not native parity either: faces are visited in
front-to-back BSP node order without linked-span clipping, so later farther faces overwrite nearer
floor pixels and leave their smaller `depth16` in the shared buffer.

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

The portable renderer uses vectors rather than the original linked-span allocations, but retains the
recovered clipping, fixed-point depth, palette, and high-16-bit depth behavior. Before extracting
its side planes, it reconciles the projection X/Y scales with `screenScaleX/Y` and the viewport
centers. This is a portable integration correction: the ARM camera constructor's angle/aspect
inconsistency otherwise clips BSP polygons about eight pixels inside each horizontal edge at 320×240
while the BSP projector still uses the wider scale, exposing stale dialog pixels there. It does not
use the invalid vtable target or the generic SOJ triangle-depth path for BSP faces.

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
`Bsp_RasterizeLightmappedSpans` clamps UV to face dimensions, masks V by the rounded-width shift, and
writes RGB565 in the low 16 bits with reciprocal depth in the high 16 bits.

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
`Enemy_SelectAttack` `0x74ca0`, `FatMaid_CanThrowProjectile` `0x92f1c`). Portable currently has no separate
`Bsp_TracePerceptionLine` method and calls `bsp->Trace` at those sites (`P15-K03`).

Instruction-verified `Bsp_TracePerceptionLine` behavior:
- Returns the result struct pointer (`r0 = out`, 48 bytes); callers read the signed 32-bit word at
  `result + 0xc` (`startSolid`) as a hit/no-hit boolean (`0`/`1`).
- Dispatch uses `FixedVec3_Equal` (`0x00011454`, exact per-component `FixedEqual` `0x000114dc` `cmp`):
  nonzero when all three coordinates are equal.
- Equal-endpoint point branch `Bsp_TracePerceptionPoint` (`0x0001ebdc`) -> `Bsp_TracePointSolid`
  (`0x00107210`): zeroes all 48 result bytes (`memset` via `0xa76dc`, so `fraction` stays 0), calls
  `Bsp_FindLeaf` (`0x001070c8`) on the point itself (not `point + bounds.minimum`), sets word `result+0xc`
  to `1` iff `(leaf->contents & 1) != 0` (`str` word at `0x00107274`, leaving other solid flags 0), and
  copies the point into `endPosition` (`+0`). With default zero bounds, portable `Bsp::Trace` returns the
  same `.startSolid` boolean and `endPosition`; it differs only in leaving `fraction = 1` and setting
  `brushStartSolid`/`allSolid` flags that `0x1eb60` callers do not read.
- Line branch calls `Bsp_TraceBounds` (`0x001072b0`) with stack argument root node pointer
  `[bsp + 0x2aecc]`, which zeroes the result, stores initial `endPosition = end`, and recurses
  `Bsp_TraceNodeRecursive` (`0x001074c0`) over BSP split planes:
  - Internal node (`*node == -1`): plane at `node+0x18`, children `+0x1c` and `+0x20`. Distances are
    `point[type] + distance` for `type <= 2` and helper `0x81298` for non-axial planes. Same-side segments
    recurse only the matching child (`+0x1c` when both `d1, d2 >= 0`, `+0x20` when both `< 0`). Crossing
    segments compute `inv = TraceReciprocal(d1 - d2)` (`0x00109e28`) and overlapping `0x800` (0.125-unit)
    margin fractions clamped to `[0, 1.0]` (`0x800` and `0x10000` constants with add/sub and multiply
    helpers), build sub-endpoints via `0x127ffc`, and recurse both child halves.
  - Leaf: if `(contents & 1) == 0` returns 0 without setting any flag. If `contents & 1` is nonzero, it
    sets word `result + 0xc` to `1` **unconditionally** (`0x0010758c` `str`), optionally updates
    `endPosition` from the current sub-segment start when distance metric `0x001296f4` improves on best
    at `bsp + 0x2af60`, and returns `1`. It **never clips individual brushes** (`ClipBrush` is not called).
  - After recursion, `Bsp_TraceBounds` leaves `endPosition = end` if `+0xc` is still 0, or nudges
    `endPosition` along the contact plane normal by `0x8000` when nonzero.

Consequence of substituting `bsp->Trace` (`0x11378` semantics): for `.startSolid` checks the two line paths
both return a collision boolean, but native `0x1eb60` tests **solid-leaf plane volumes (`contents & 1`)**
with `±0.125`-unit overlap margins and no brush-hull clipping, whereas `Bsp_Trace` sweeps bounds through
`TraceNode` (with `+0x50000` = 5-unit non-axial split offset) and clips **individual brushes** (`ClipLeaf`/
`ClipBrush`), setting `startSolid` when `fraction < 1`. Inside open cavities of `contents & 1` leaves,
around non-solid brushes, or near diagonal BSP splits they can disagree. In the baseline Lord arena trace
`SelectAttackTarget` candidates had `ss = 0` (LOS clear), so this gap did not block Lord targeting; it is a
remaining cross-game perception/LOS divergence (`P15-K03`).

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
visible faces, and three queue-3 map models. Exact raw/dummy-presented hashes are `0x5374e20c` and
`0xdb50b98d`. The loader reaches 100 in exactly 26 calls and accepts arbitrary magic with valid version.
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
