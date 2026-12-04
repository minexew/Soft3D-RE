# Symbian3rd generic units, messaging, states, and physics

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
slots. See `symbian3rd_streams.md` for the exact records, last-object playback rule, and tests.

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
zero. Submission selects opaque queue 3 with negated depth or transparent queue 4 with positive
depth. A shadow is submitted in queue 2 only when its transform is dirty, then the dirty flag
clears.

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
`VisUnit_SetDepthBias` and `VisUnit_SetLightingEnabled` (`0x000d9fdc`/`0x000dc07c`) each process
object slots 0 and 1; portable null/range checks prevent native invalid accesses on shorter groups.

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
fraction from the remaining scale. Portable code previously double-translated collision bounds,
cleared unblocked velocity components, and multiplied the remaining fraction.

At `0x000e6700`, ARM calls vtable slot `0x50` (`MoveSlide`) when bit 2 is set and slot `0x54`
(`MoveSimple`) when it is clear. The player default `0xf` therefore selects sliding. Portable had
this dispatch inverted even though both movement bodies matched ARM; the flag is now named
`PhysicUseMoveSlide`. A real map-2019 regression through `PhysicUnit::Update` matches native
exactly: start `(-4994391,-606963,9532184)`, velocity `(-0xcccc,0,0x4000)`, final position
`(-4992678,-606963,9586205)`, and final velocity `(1757,0,54986)`.

The collision-query correction is explicit: `QueryUnitCollision` queries the stored
`collisionBounds`, `MoveSimple` replaces those bounds with `localBounds + target` before its virtual
query, and the BSP result is retained in `movementTrace`. `MoveSlide` uses that virtual query with
only the candidate axis nonzero. These are covered by exact bounds/trace assertions in
`test_units.cpp`; the reported wall climb and stuck positions no longer reproduce, and the
wall-speed case is covered by the native-derived map-2019 assertion above.

Ground checks trace down `0x8000`. Native has two distinct trace members: the field formerly called
`groundTrace` in Ghidra is written by `MoveSlide` and `Creature_SnapToGround` (portable
`movementTrace`), while the field formerly called `shadowTrace` is written by
`PhysicUnit_CheckGround` and read by `IsOnGround` and ground projection (portable `groundTrace`).
`PhysicUnit_UpdateShadow` uses only a stack trace; it does not overwrite either member. Portable
previously swapped these roles, allowing the last wall/slide normal to drive ground projection.
Step-down uses X/Z bounds shrunk by `0x28f`. Shadow tracing runs from +`0x20000` to -`0x140000` in
Y. Its matrix is `I - direction * plane`, where direction is `(0,1,0)` for `FakeShadow`; for a
shadow object it is the **negated renderer global/fog direction**, with X/Z halved and the full XYZ
vector normalized. Dropping Y or using SBP header words produces oversized, incorrectly oriented
shadows.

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

1. Snaps and returns true inside the horizontal radius.
2. Uses direct movement when the target trace has `startSolid == 0`.
3. Retries after adding the trace plane normal, but still navigates toward the original target if
   that succeeds.
4. Otherwise finds visible nearest start/target path nodes, tracks previous/current nodes, and
   follows a path-pair link.

The nearest-node calls use a second bounds copy whose X/Z minima and maxima are overwritten with
**absolute** `-0x11999` and `+0x11999` (`0x00076fe8`–`0x00077088`); they are not offsets added to
the actor bounds. The later next-node trace uses the original Y-shrunk path bounds. On real map 1004,
these native queries select start node 1 and target node 0, and the corrected Bully route reaches
its destination and despawns (D2-B003). Reaching the current node requires a nonnegative squared
distance strictly below `0x10000`.
The path-pair selection preserves the original cumulative `nodes[1]` comparison against
`targetNode.index`; it is not replaced with an invented A* search.

Direct, retry, missing-node, same-node, and blocked-next paths normalize and scale navigation velocity
unconditionally. Only the unobstructed final next-node branch at `0x00077690` checks whether any
absolute component is at least `0x28f` before normalizing. These are intentionally different native
paths, not one shared threshold rule.

`Creature_IsWithinRadius` (`0x00077a18`) computes `Length(center-position)` but compares it with the
word at `center + 0x0c`, ignoring its third register argument. Native execution confirms that changing
only this adjacent word changes the result. `Player_IsGunTarget` passes the embedded player position,
so the effective threshold is the following `localBounds.minimum.x`; portable code passes that field
explicitly instead of performing an out-of-field read. `Player_GetAttackDamage` instead passes a stack
local, making its threshold an indeterminate adjacent stack word. That heavy-attack outcome remains
UNVERIFIED pending a native stack trace; no fixed radius is inferred from the disassembly.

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
`../game/symbian3rd_player.md`. `Input::IsAnyKeyClick` was separately corrected to scan the key
array for QTE use.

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

### Leaf traversal correction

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

The unit suite uses synthetic message receivers, manager units, state chains, a six-plane solid
brush, physics units, and creature helpers. It checks virtual dispatch, message capacity, all three
query types, bucket ownership/removal, update ordering, transition order, swept collision and solid
flags, movement, destruction, hearing, and navigation.

Real-resource tests load `menu.sbp` without an episode and exercise leaf/point/swept queries, and
load `cg_bully_tuomao_a` twice through `VisUnit`, materials, transforms, direction, shadow creation,
and submission.
