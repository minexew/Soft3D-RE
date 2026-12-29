# Symbian3rd generic units, messaging, states, and physics

**Covers:** Symbian3rd generic units, messaging, states, and physics.
**Read when:** working on this format, subsystem, analysis, or its native evidence.
**Read instead:** `../README.md` for navigation; `../conventions.md` for shared evidence and status rules.


## Scope and reconstruction status

This document covers the reusable infrastructure, not episode-specific `Scene`, `Player`, `Enemy`,
trigger, or game-data behavior. `Reversed_Game/src/soft3d/Units.*`, `StateMachine.hpp`, and
`BspCollision.cpp` implement it, with directed tests in `Reversed_Game/tests/test_units.cpp`.

The RTTI hierarchy is:

```text
MsgReceiverInterface
├── MsgReceiver
└── GameUnit
    └── VisUnit
        └── PhysicUnit
            ├── Things
            └── Creature
```

`GameUnitManager` derives from `s3dBase`. `StateMachine<Player>` and `CameraSpot` are separate
`Player` bases at `0x6f0` and `0x704`; they are not `Creature` bases.

Confirmed native sizes are `GameUnit` `0x54`, `VisUnit` `0x90`, `PhysicUnit` `0x668`,
`Things` `0x684`, `Creature` `0x6f0`, `GameUnitManager` `0x194`, and `PlayerStateSet` `0x4f4`. The
public BSP trace result is 48 bytes. Two ordinary alternate `GameUnitManager` constructors were
recovered at `0x000ef53c` and `0x000ef6d0`.

The concrete game layer remains separate: `MyGameUnitMgr`, `Player`, 20 player states, `Enemy` plus
18 named enemy classes (17 ordinary pool classes and `Boss`), and the trigger/thing/map classes.
Player, Sword, all nine trigger classes, the three `Things` descendants, `BspUnit`, `ElectricSaw`,
`StayBox`, `Trap`, and the common enemy layer are implemented; all 18 concrete enemy classes are
implemented without a common adapter. Class/method inventories, save type codes, and integration
points are documented in `../game/symbian3rd_game.md`, `../game/symbian3rd_enemy.md`,
`../game/symbian3rd_maidbully.md`, `../game/symbian3rd_specialenemies.md`,
`../game/symbian3rd_namedenemies.md`, `../game/symbian3rd_mapunits.md`,
`../game/symbian3rd_triggers.md`.

## Messages

`MsgReceiverInterface` has two destructor slots followed by `GetMsgReceiver` and `ProcessMessages`.
The defaults at `0x000119c8` and `0x000119ac` return null and do nothing.

`MsgReceiver` is `0xf8` bytes: a vptr, 20 three-word messages, and a 32-bit count at `0xf4`. Its
constructor only clears the count. `MsgReceiver_AddMessage` (`0x000ecc8c`) appends `{type, value,
data}` without a capacity check. `MsgReceiverInterface_SendMessage` (`0x000ece68`) calls virtual
slot 2 and appends only when it returns a queue. The portable implementation ignores messages beyond
capacity 20 instead of overwriting the object.

The routines at `0x000ece38` and `0x000eced0` belong to the scene's separate receiver-pointer array,
not to the embedded 20-message `MsgReceiver` queue.

## `GameUnit` and manager

The `GameUnit` constructor (`0x00026ba4`) sets type 0, id -1, zero position/local/collision bounds,
no bucket link, visible = true, and collision enabled = true.

Important native fields are:

| Offset | Meaning |
|---:|---|
| `0x04` | Unit type |
| `0x08` | Unit id |
| `0x0c` | Position |
| `0x18` | Local min/max bounds |
| `0x30` | Collision min/max bounds |
| `0x48` | Next unit in manager bucket |
| `0x4c` | Visible/submission flag |
| `0x50` | Collision enabled |

The three query methods return `this` on a hit and null otherwise. Point and AABB tests are
inclusive on all six comparisons (`0x00026914`, `0x0002682c`). Segment/AABB testing (`0x0002689c`)
uses the center and half extents of the box, half the segment direction, and the three face and
three cross-product separating axes. `GameUnit_SaveState` (`0x000267a0`) serializes type, id,
visibility, position, and both bounds; collision-enabled is omitted. `GameUnit_LoadState`
(`0x00026334`) expects the manager to consume type before constructing the unit, then restores id
and the remaining base state. `VisUnit_SaveState`/`LoadState` (`0x000263b8`/`0x00025eac`) add visual
resources and object/material/animation state; `PhysicUnit`, `Things`, and `Creature` reuse those
slots. ARM writes these records big-endian with wide names; A320 uses little-endian fields and narrow
names. See `symbian3rd_streams.md` for the exact records, last-object playback rule, and tests.

`GameUnitManager` has eight `{count, first}` buckets at `0x38`, a result count at `0x78`, 64 result
pointers at `0x7c`, and six host context pointers at `0x17c`–`0x190`.

- `GameUnitManager_AddUnit` (`0x00049860`) links at the bucket head. It does not set the unit's
  manager back-pointer.
- Removal supports identity and id, with optional deleting destruction (`0x000ef95c`, `0x000efa74`).
  Both leave the removed unit's `next` field unchanged; preserving that stale link is required for
  native nondeleting reuse, not a cleanup opportunity.
- `ResetBuckets` (`0x000ef8dc`) only zeros counts/heads; `ClearBucket` (`0x000efb90`) can destroy
  the old chain.
- Update, post-update, and submission visit all eight buckets. Update saves `next` before virtual
  dispatch so a unit may remove itself.
- `FindUnit` searches only the requested bucket.
- Bucket `-1` queries visit only buckets 0 through 2. Point, segment, **and bounds** queries then
  require `visible`; the bounds body checks it at `0x000f00fc`–`0x000f010c`. Specific-bucket queries
  do not check `visible`. This asymmetry is original behavior.

The original result writer has no count bound. The portable result is capped at 64 hits.

## `VisUnit`

`VisUnit` sets type 1 and owns an object group, optional alternate shadow object or `FakeShadow`,
animation state, resource/renderer/audio pointers, and an optional positional `SoundInstance`.

`ObjectGroup` stores count, current LOD, camera depth, objects, and renderer. The transform update
at `0x000ee190` builds one matrix from object zero's axes and the unit position, writes that matrix
to every object, and recomputes every object's world bounds before LOD depth is sampled. LOD update
(`0x000ee0a8`) starts at 70 fixed-point units and halves the threshold while moving toward object
zero. Submission selects queue 3 with negated depth or queue 4 with positive depth. In native
`VisUnit_SubmitRenderables` (`0x000d9db8`) the queue/sort-key branch calls `0x00028ea4` on `pPrimaryObject`
(`this+0x58`), which returns word `+0x28` of the material-0 runtime object (`[obj+0x58]`, null-checked)
or 0 when material 0 is absent. `ObjectMaterial_BindDescriptor` (`0x000ec410`) initializes runtime
`+0x28` from SOJ descriptor `blendMode` (`+0x10`), and runtime updates can change it (for example the
3→2→1 destruction transitions); it is **not** `ObjectGroup_GetCameraDepth` despite that historical
Ghidra label (`0x000da4c4` on `objectGroup` at `this+0x54` supplies camera depth). Native takes queue 4
with positive depth (`object0+4`) when material-0 runtime `blendMode != 0` and queue 3 with negated
depth otherwise (`0x000d9e10`–`0x000d9e74`). Portable `VisUnit::SubmitRenderables` currently branches
on `Object::HasTransparency()` (`Units.cpp:734`), which is true for **any** material with `blendMode != 0`
or any non-null `detailTextures[i]`, rather than material-0 runtime blend alone — a remaining native
divergence for multi-material or detail-textured objects. Single-material opaque models (such as
`oszm_fu_aa`, material-0 blend 0, no detail texture) take queue 3 under both rules. A shadow is
submitted in queue 2 only when enabled (`+0x5c`) and dirty (`+0x5d`), then `+0x5d` clears.

`VisUnit_LoadObjects` (`0x000d9374`) allocates the group only when absent, clears old objects, and
selects object zero as the primary pointer. Existing current-LOD/depth fields survive until the next
update. The multi-entry loader constructs LOD names but passes the original name to `Object_Load`;
those constructed names have no effect. Portable groups use vectors rather than reproducing the
original fixed-allocation overflow risk.

`SetDirection` (`0x000d98c0`) operates on object zero even when another LOD is selected. It keeps
existing axes for `abs(x) < 0x28f && abs(z) < 0x28f`; otherwise it flattens Y, normalizes forward, and
constructs right/up/forward axes. The separate axis setters use the current primary object, copy the
vector, and recompute its length. Animation is applied to every group object and the optional shadow
object. The group call at `0x000d98ac` clears pause after setting playback; it has no additional
animation-time write. `Object_SetAnimation` itself resets time to zero when clearing a null animation
and leaves direction, looping and pause unchanged; the group pause clear still follows. Portable code
clears its logical matrix-palette container on null rather than retaining the native stale allocation.
Primary and secondary bounds refresh from object zero at `0x000d987c` and `0x000e787c`.
`VisUnit_SetDepthBias` (`0x000d9fdc`) and `VisUnit_SetLightingEnabled` (`0x000dc07c`) on ARM each loop
only **slot 0**: index starts at 0 and the loop test is `cmp r3, #0x0; bgt exit` (`0x000d9ffc`–`0x000da004`,
`0x000dc0a0`–`0x000dc0a8`), so only `i = 0` runs before `i = 1` exits. Each fetches `ObjectGroup_GetObject`
(`0x00010ec8`) slot 0, null-checks it, and calls `Object_SetDepthBias` (`0x000da4f4`) or
`Object_SetLightingEnabled` (`0x00031cfc`). A320 (`VisUnit_SetDepthBias` `0x80a78594`,
`VisUnit_SetLightingEnabled` `0x80a76984`) instead loops `slti v0, a2, 3` over slots 0–2. This is a real
ARM↔A320 version delta, and ARM is authoritative: ARM touches slot 0 only. Portable
`VisUnit::SetDepthBias`/`SetLightingEnabled` currently loop `index < 2` and `test_units.cpp` asserts both
slots 0 and 1 change — a remaining divergence from ARM slot-0-only behavior, not an intentional safety
guard (native already null-checks slot 0).

Direct one-shot sounds return voice -1. Positional sound uses `SoundInstance` and removal by its
list index, not its mixer voice. `VisUnit_StopSound` (`0x000da37c`) preserves that distinction.
Only newly allocated instances run `SoundInstance_Initialize`; replay at `0x000da178` overwrites data
and looping while preserving distance, volume, ownership, voice, and list state. Visual position
updates require a nonnull manager and a registered list slot (`0x000d9d58`–`0x000d9dac`).

## `PhysicUnit`

The constructor (`0x000e5f10`) sets type 2, flags `0xf`, friction `0x8000`, zero velocity/yaw, and
empty traces.

Flag meanings confirmed from `PhysicUnit_Update` (`0x000e64b8`) are:

| Bit | Behavior |
|---:|---|
| 0 | Subtract friction from Y velocity when not on ground |
| 1 | Use the collision movement branch; clear integrates velocity directly |
| 2 | Select `MoveSlide` when set and `MoveSimple` when clear |
| 3 | Enable step/ground handling |
| 4 | Apply the `0x4000` step-up offset |
| 5–7 | Restore previous X/Y/Z after movement |
| 8 | Keep the current direction instead of deriving it from velocity |
| 9 | Test Y separately during unit collision and include Y in zero-velocity checks |

Update order is significant: clear axis-collision flags; save previous position; apply friction;
update direction/yaw; move or integrate; restore selected axes; perform step/ground traces; update
visuals and LOD; sample BSP light; update shadow; translate collision bounds. Yaw reloads a signed
halfword, rotates the current primary object's stored Z axis at `Object + 0x24`, and calls virtual
`SetDirection` (`0x000e6590`–`0x000e6600`). It does not read the model matrix or substitute a forward
vector for a zero axis. The light value minus `0x4ccc` is written to **object intensity at
`Object + 0x5c`**, not depth bias at `+0x60`.

`MoveSimple` (`0x000e74b4`) rejects a unit-overlap result, otherwise performs one BSP trace.
`MoveSlide` (`0x000e6b78`) first builds per-axis candidates from `localBounds + candidatePosition`,
restores the original velocity after the queries, then zeroes blocked X/Z and optionally Y
components. If any axis is blocked, it applies the native scale-by-100 normalization before
restoring original speed. BSP sliding performs at most five iterations, projects velocity with
multiplier `0x1028f` (approximately 1.01), restores original speed, and **subtracts** each hit
fraction from the remaining scale.

At `0x000e6700`, ARM calls vtable slot `0x50` (`MoveSlide`) when bit 2 is set and slot `0x54`
(`MoveSimple`) when it is clear. The player default `0xf` therefore selects sliding. The portable flag is `PhysicUseMoveSlide`. A real map-2019 regression through `PhysicUnit::Update` matches native
exactly: start `(-4994391,-606963,9532184)`, velocity `(-0xcccc,0,0x4000)`, final position
`(-4992678,-606963,9586205)`, and final velocity `(1757,0,54986)`.

`QueryUnitCollision` queries the stored
`collisionBounds`, `MoveSimple` replaces those bounds with `localBounds + target` before its virtual
query, and the BSP result is retained in `movementTrace`. `MoveSlide` uses that virtual query with
only the candidate axis nonzero. These are covered by exact bounds/trace assertions in
`test_units.cpp`; the reported wall climb and stuck positions no longer reproduce, and the
wall-speed case is covered by the native-derived map-2019 assertion above.

Ground checks trace down `0x8000`. Native has two distinct trace members: portable `movementTrace` is written by `MoveSlide` and
`Creature_SnapToGround`; portable `groundTrace` is written by `PhysicUnit_CheckGround` and read by
`IsOnGround` and ground projection.
`PhysicUnit_UpdateShadow` uses only a stack trace; it does not overwrite either member.
Step-down uses X/Z bounds shrunk by `0x28f`. ARM shadow tracing starts at +`0x20000` and ends at
`-0x140000` in Y; A320 instead starts at the current Y with no added offset and uses the same end.
Its matrix is `I - direction * plane`, where direction is `(0,1,0)` for `FakeShadow`; for a shadow
object it is the **negated renderer global/fog direction**, with X/Z halved and the full XYZ vector
normalized. Dropping Y or using SBP header words produces oversized, incorrectly oriented shadows.

After movement, `GameUnit.collisionBounds = localBounds + position`, while `secondaryCollisionBounds
= secondaryLocalBounds + position`. These are separate assignments.

## `Things`

`Things` sets type 4 and physics flags `0x1e0`. Destruction disables all three collision queries.
Normal rendering uses the visual base for nonzero render mode or a cached leaf whose `renderMarker`
equals the current PVS leaf-mark counter; destruction renders the alternate object. The helper at
`0x00032a20` compares runtime leaf `+4` with BSP `+0x74`, so it is a visibility-mark test, not a
same-cluster test. The serialized cluster is retained separately at runtime leaf `+0x30`. The field
checked on the object is its render mode, not material blend mode. At the end of `Things_Update`,
collision bounds are copied from the primary object's world bounds; the unit position is not
overwritten with the world-bounds minimum.

Destruction (`0x000dbf3c`) stores a signed 16-bit duration and resets the timer. The update increments
the timer with `LDRH`/add/`STRH`, then reloads timer and duration with `LDRSH` for all comparisons.
At signed duration-6, -4, and -2, material 0 blend becomes 3, 2, and 1 only when the signed timer
reaches those thresholds. Equality and removal are likewise signed reloads of the same bits. This
includes negative/high-bit timer behavior rather than treating the timer as an unsigned C++ counter.
`Things_Update` also performs initial ground placement. While destroying, it copies object zero's
position, X/Y/Z axes, and model matrix into the alternate object (`0x000dbe50`–`0x000dbf14`), then
copies the selected primary object's world bounds into the unit collision bounds.

Alternate model/animation loaders return zero even when the underlying load fails. The main
name-based animation helper at `0x000dbac0` likewise accepts null/missing resources, applies the
resulting null animation, and returns zero. Null-manager/object checks in portable code are explicit
safety boundaries rather than reproducing native invalid accesses.
`MoveTowards` (`0x000dbf90`) compares squared distance, snaps on arrival, and otherwise takes one
normalized fixed-point step.

`Things_SaveState`/`LoadState` (`0x0003261c`/`0x0003276c`) after the visual record: alternate model
and animation presence/name/directory, destroying int32, duration/timer int16, and the opaque
serialized word at `0x67c`. This word is not the transient BSP leaf pointer at `0x680`; portable
code keeps them separate. Shared visual animation time/playback/speed helpers operate on all LODs
and the optional shadow as recovered from their ARM consumers.

## `Creature`

`Creature` sets type 6, navigation speed `0x8000`, and empty path/hearing state. `NavigateTo`
(`0x00076c94`) does the following:

1. Copies the current position, replaces only its Y with target Y, and compares squared horizontal distance
   with `radius*radius`. Arrival clears velocity and copies that destination back, preserving current X/Z.
2. Uses direct movement when the target trace has `startSolid == 0`.
3. Retries after adding the trace plane normal, but still navigates toward the original target if
   that succeeds.
4. Otherwise finds visible nearest start/target path nodes, tracks previous/current nodes, and
   follows a path-pair link.

The target-node nearest query uses a second bounds copy whose X/Z minima and maxima are overwritten with
**absolute** `-0x11999` and `+0x11999` (`0x00076fe8`–`0x00077088`); they are not offsets added to
the actor bounds. The start-node nearest query at `0x000770b0` instead uses the original Y-shrunk path
bounds, and the later next-node trace retains those path bounds. On real map 1004,
these native queries select start node 1 and target node 0, and the corrected Bully route reaches
its destination and despawns; see [D2-B003](../status/human_validation.md#d2-b003). Reaching the
current node clears both Y components before the distance calculation and requires nonnegative
squared X/Z distance strictly below `0x10000`
(`0x000771c0`–`0x00077288`). This prevents vertical separation from trapping an enemy at a path node.
The path-pair selection preserves the original cumulative `nodes[1]` comparison against
`targetNode.index`; it is not replaced with an invented A* search.

Direct, retry, missing-node, same-node, and blocked-next paths normalize and scale navigation velocity
unconditionally. Only the unobstructed final next-node branch at `0x00077690` checks whether any
absolute component is at least `0x28f` before normalizing. These are intentionally different native
paths, not one shared threshold rule.

`Creature_IsWithinRadius` (`0x00077a18`) computes `Length(center - position)` through `0x00129824`
and compares it with the word at `center + 0x0c`, ignoring its third register argument (`r2`). Its
only native caller is `Lamper_TestAttackHit` (`0x00090b5c`, `blx` through player vtable slot `0x6c`
at `0x00090c90`): `r1` points to a stack `Vec3` at `fp-0x24` whose adjacent `+0x0c` word (`fp-0x18`)
holds `hitDistance`. Portable `Creature::IsWithinRadius(center, radius)` takes that adjacent word
explicitly as `radius`, and `Lamper::TestAttackHit` passes `hitDistance`. Neither gun targeting nor
weapon-4 heavy attack calls `0x77a18`: `Player_IsGunTarget` (`0x0003d984`) calls virtual slot `0x68`,
`Creature_IsSegmentInside` at `0x000779b0`, via `blx` at `0x0003da60` with `player.position` and
`far = position + forward * (2 * nPlayerDistance)`, and weapon-4 heavy attack calls the same slot
via `blx` at `0x0003bea8` with explicit `start`/`end` stack vectors (`fp-0x2c` and `fp-0x54`).

`HearSound` (`0x00076aec`) distinguishes position-based and id-based events and clears stale state
outside range. `SetNavigationEnabled` clears destination state and velocity when enabled.
`SnapToGround` traces down `0xa0000` and updates previous position. The portable
`RestoreNavigationEnabled` accessor restores the raw flag without those pause side effects;
`Enemy_LoadState` uses it after reading the serialized word.

## State templates

`State<Player>` is 12 bytes: vptr, enabled byte, and next-state pointer. Its five slots include
enter, exit, update, and shared registration; registration stores the state in the set and enables
it.

`StateMachine<Player>` stores current, owned previous, owned pending, and the state set. Current
states are borrowed from the set. `StateMachine_Player_Reset` exits the old chain, obtains the
initial state, and enters the new chain. Enter is child/next-first; exit is outer-first. Transition
polling is also child-first and uses the first non-null update result. After a transition, any
pending state is deleted.

`PlayerStateSet` has 256 registration pointers (1024 bytes) followed by 20 embedded 12-byte states,
giving `4 + 0x400 + 20 * 12 = 0x4f4` bytes. Registration does not transfer ownership.

The portable templates reproduce these rules and also expose direct enter-chain/current-state
operations used by recovered player commands. All concrete states are implemented in
`src/game/PlayerStates.cpp`; their behavior and native layouts are in
`../game/symbian3rd_player.md`.

## BSP collision and path queries

`BspTraceResult` layout:

| Offset | Meaning |
|---:|---|
| `0x00` | End position |
| `0x0c` | Start-solid flag |
| `0x10` | Plane normal and distance |
| `0x20` | Brush start-solid flag |
| `0x24` | All-solid flag |
| `0x28` | Fraction |
| `0x2c` | Brush side index |

`Bsp_Trace` (`0x00011378`) dispatches equal endpoints to point-solid traversal and other endpoints
to swept-bounds tracing. The equal-endpoint path unusually classifies `start + bounds.minimum`,
returns `start` as its end position, and sets all three solid flags for a solid leaf. Swept tracing
projects local bounds onto node planes, uses a `0x50000` margin for non-axis planes, and clips solid
leaf brushes once per trace. At each split, ARM's `local_9c` fraction is used for the near child and
`local_a0` for the far child; reversing them skips solid leaves on short traces. In the parallel
case (`-0xff <= first-last < 0x100`), `local_9c = 0x10000` and `local_a0 = 0`: near uses the full
remaining segment and far starts at zero. The previous portable branch reversed these two values,
which could miss ground leaves or produce false all-solid states. This was confirmed both by
disassembly at `0x00108f9c` and by executing the original ARM trace in Unicorn against
`day1/2019.sbp`. A fraction below one sets public `startSolid`; this is a "hit anything" flag, not
Quake II's start-inside-solid flag. A successful hit adds plane normal * `0x51e` to the interpolated
endpoint. Brush `brushStartSolid` records a start inside a brush; native does not force fraction to
zero for that case. Brush `allSolid` is set only when the start is inside and **no** plane has the
endpoint outside, and only `allSolid` forces fraction zero. These native behaviors must not be
replaced with conventional Q2 semantics.

Trace reciprocals use the same table as the renderer: `0x40000000 / index`, with index zero
returning `0x7fffffff`, followed by range-dependent shifts. Each range-reduced index is truncated to
16 bits before lookup. Portable arithmetic does not substitute an exact floating-point division.

`Bsp_FindNearestPathNode` (`0x00106dd8`) selects the nearest nonnegative squared-distance node whose
trace has `startSolid == 0`; `0xffff` is the null path-node index.

`Bsp_GetLightIntensity` (`0x000fe2cc`) traverses to a lower lightmapped face, applies additional
style frames, adds positive point-light contributions, clamps, and scales. In the recursive sampler
(`0x00105940`), non-axis split interpolation uses `Fixed_ReciprocalSigned17` at `0x00105b10`, not the
trace reciprocal; axis splits unusually overwrite middle Y with `-plane.distance` regardless of the
split axis. A successful face sample returns constant 1 at `0x00105ed4`, not the face index. The
current intensity consumer distinguishes only -1 from a match. Portable bounds checks for serialized
indices and lightmap storage are safety differences. The generic unit implementation writes the
result to object intensity as described above.

### Leaf traversal

`Bsp_FindLeaf` (`0x001070c8`) selects serialized child 0 when plane distance is greater than zero
and child 1 otherwise. `Bsp_LoadNodes` also resolves a negative child `-n` directly to leaf `n`; the
former portable `-n - 1` decoding shifted every leaf and collision query. Leaf 0 is an unused
sentinel in `menu.sbp`, whose referenced leaves are 1–177.

With the fixed camera `(-66,-22,-43)`, corrected rendering reports cluster 18, PVS bytes `{1, 248,
47, 254, 31}`, 68 visible faces, and three queue-3 map models. Raw/presented hashes are
`0x9919103f`/`0x566dc515`. The render traversal independently had its near-child order reversed:
like point lookup, it must visit child 0 first for nonnegative distance. Synthetic collision
fixtures include the sentinel and expect solid/empty leaves 1 and 2.

## Shared fixed-point geometry and utility boundary

Shared generic operations live in the engine rather than concrete game files, without changing their
arithmetic. `src/soft3d/Geometry.hpp` now owns `ObjectBounds` and the shared translation, inclusive
point containment, inclusive AABB overlap, center/half-extent segment intersection, reset/expand,
ordered-bound construction, and center operations. `GameUnit`, triggers, player/enemy hit tests, and
license UI code use these definitions rather than maintaining game-local copies. The segment test
retains the native three-face/three-cross-axis comparisons and fixed-point rounding; it was not
replaced with a floating-point slab test.

Other consumer-driven utilities are `Fixed.*` (`LookAt`, `RotateXMatrix`, `TranslateMatrix`, and the
existing fixed vector/matrix operations), `Color.hpp` (RGB565 packing/expansion), and `Endian.hpp`
(raw big/little-endian readers and big-endian append). These are engine utilities because multiple
generic and game consumers use identical logic, not because game classes were moved into the engine.
Concrete enemy table/resource loading was instead deduplicated in `src/game/Enemy.*`; episode rules
remain outside `src/soft3d` and `src/platform`. Directed boundary and intersection checks are in
`test_units.cpp`, while existing exact frame/save tests cover the shared arithmetic's consumers.

## Verification

Verification: [`test_units.cpp`](../../Reversed_Game/tests/test_units.cpp); native evidence and dispositions: [P09](../status/parity/P09.md); current matrix: [recorded baseline](../status/human_validation.md#recorded-reproduction-baseline).

## Parity native behavior

These scoped native-behavior records belong to the parity rows in `../status/parity/P09.md`. Dispositions and tests are not repeated here.

| ID | Scoped native behavior and branches |
|---|---|
| <a id="p09-a01"></a>**P09-A01** | Default null/empty methods; append `{type,value,data}` at `count*12+4`; sender uses virtual slot 2 and appends only a nonnull queue. Native has no 20-message bound. |
| <a id="p09-a02"></a>**P09-A02** | Type/id/zero bounds/link defaults; 32-bit visible/collision flags; inclusive point/AABB helpers and collision-gated virtual query results. Save omits collision-enabled; load starts after consumed type. |
| <a id="p09-a03"></a>**P09-A03** | Unlink head/predecessor, decrement count, optionally invoke deleting destructor. No native store clears removed `unit+0x48`. |
| <a id="p09-a04"></a>**P09-A04** | Eight `{count,head}` buckets; head insertion; reset/clear distinction; update saves next before virtual dispatch, post-update does not; submission checks visible. |
| <a id="p09-a05"></a>**P09-A05** | Bucket -1 visits 0..2 and checks visible in **all three** bodies; specific bucket omits that check. Exclusion and native unbounded result writes match by branch. |
| <a id="p09-a06"></a>**P09-A06** | State size 12, enabled at +4, next at +8; reset exits old chain/gets initial/enters new; enter child-first, exit outer-first, first nonnull child transition wins; pending deletion follows transition. |
| <a id="p09-a07"></a>**P09-A07** | Native stores argument 3 into `this+8`, tests target enabled byte, and may invoke target virtual slot `0x0c` with argument 2. Only data/vtable references were found. |
| <a id="p09-a08"></a>**P09-A08** | Group allocation occurs only when absent; reload clears objects but retains current LOD/depth until update. Name construction is ineffective. Main Things animation accepts null/missing resource, applies it with direction=loop=1, and returns zero. Native null clear sets animation null/time 0 and restores primary model bounds without changing direction, loop or pause; the group helper subsequently clears pause. Opcode 228 still sets speed, but playback with null leaves direction/loop unchanged. |
| <a id="p09-a09"></a>**P09-A09** | Build/transpose object-zero axis matrix, add position, update every matrix and world bound, sample depth, then select LOD. Direction and animation bounds use object zero; rendering/post-update use current primary. |
| <a id="p09-a10"></a>**P09-A10** | Native animation handling does not force time zero: playback sets native start/end and the final helper clears pause. On ARM, `SetDepthBias` (`0xd9fdc`) and `SetLightingEnabled` (`0xdc07c`) each process **slot 0 only** (`cmp i, #0; bgt`); A320 processes slots 0–2 (`slti i, 3`). Portable currently loops `index < 2`, diverging from ARM. |
| <a id="p09-a11"></a>**P09-A11** | Existing positional instance receives direct data/looping stores; Initialize is new-allocation-only. Stop uses list index for positional sound and voice for direct sound. Position update requires listIndex!=-1 and nonnull manager. |
| <a id="p09-a12"></a>**P09-A12** | Near-zero uses signed <=0x28f and optional Y bit 9; per-axis candidate order X,Y(if enabled),Z; all-blocked/partial rules, scale-by-100/normalize/original length; at most five traces, remaining -= hit fraction, slide multiplier 0x1028f. |
| <a id="p09-a13"></a>**P09-A13** | Clear axis flags/save old position/friction/direction/yaw/movement/restore/step-ground/visual-light/shadow/bounds order. Yaw uses signed halfword and current primary stored axis Z at Object+0x24, not matrix/fallback. Ground and shadow traces remain distinct. |
| <a id="p09-a14"></a>**P09-A14** | Type 4/flags 0x1e0; destroying suppresses all three queries; alternate loaders return zero; current leaf is native pointer/null while portable uses checked index/sentinel; MoveTowards signed-overflow guard and snap threshold match. |
| <a id="p09-a15"></a>**P09-A15** | Timer increments as 16 bits, then timer and duration use signed LDRSH for thresholds/equality. Destruction copies object-zero position/X/Y/Z/model matrix to alternate, then selected primary world bounds to collision bounds. |
| <a id="p09-a16"></a>**P09-A16** | Navigation enable clears destination state/velocity when true; hearing has position versus ID dedupe/clear behavior; snap traces down 0xa0000 into movement trace and updates previous position; query wrappers use virtual hits. |
| <a id="p09-a17"></a>**P09-A17** | Arrival copies target Y into current position and preserves current X/Z. Direct/retry/fallback paths always normalize/scale; only the final unobstructed next-node branch applies >=0x28f. Target-node X/Z bounds are absolute ±0x11999; start-node and next-node traces retain Y-shrunk path bounds. Current-node arrival clears both Y components and requires distance>=0 and <1.0. |
| <a id="p09-a18"></a>**P09-A18** | Native `IsWithinRadius` ignores its third register and compares distance with `center+0x0c`. Its sole native caller is `Lamper_TestAttackHit` (slot `0x6c`, `blx` at `0x90c90`), where `center+0xc` is stack `hitDistance`. Gun `SelectGunTarget` (`0x3d984`) does not call it; it calls slot `0x68` `IsSegmentInside` at `0x3da60`. |
| <a id="p09-a19"></a>**P09-A19** | Weapon-4 phase-2 branch calls slot `0x68` `IsSegmentInside` (`0x779b0`, `blx` at `0x3bea8`) with explicit stack `start` (`fp-0x2c`) and `end` (`fp-0x54`), then a `nPlayerDistance - 1.0` BSP trace for 125 damage. No adjacent-word read is involved. |
| <a id="p09-a20"></a>**P09-A20** | Native destruction releases group/shadow/alternate/sound objects and manager subobjects; duplicate constructors inspected independently have matching stores. |
