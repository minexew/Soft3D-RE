# Symbian3rd common enemy AI, pools, and script commands

**Covers:** Symbian3rd common enemy AI, pools, and script commands.
**Read when:** working on this format, subsystem, analysis, or its native evidence.
**Read instead:** `../README.md` for navigation; `../conventions.md` for shared evidence and status rules.


## Scope and portable status

This document covers the common `Enemy` implementation shared by the ordinary enemy classes, the
manager's pools and spawn records, StayBox integration, blood-splat rendering, and `GameSI` commands
180–204 and 208–218. The authority is the ARM Symbian 3rd binary; addresses below are the Ghidra
addresses used by the existing notes.

The portable common implementation is `Reversed_Game/src/game/Enemy.*`, with pool/day/spawn
integration in `MyGameUnitMgr.*`, commands in `GameSI.cpp`, kill/gun-experience notification in
`Player.*`, and lightmap modification in `src/soft3d/BspEffects.cpp`. Concrete Maid/Bully classes
live in `MaidBully.*`; Worm, Ghost, Lamper, and Weed in `SpecialEnemies.*`; Victor, Sam, Prisoner,
Kate, DarkKen, Lord, and Boss in `NamedEnemies.*`, `Lord.*`, and `Boss.*`. See
`symbian3rd_maidbully.md`, `symbian3rd_specialenemies.md`, and `symbian3rd_namedenemies.md`.

Every pool row now constructs its concrete class and the temporary common-behavior adapter has been
removed. Boss remains separately constructed and outside the 17-row pool. Variant-specific
resources, Kate's linked-Bully pointer, Lord's encounter, and Boss's sequence controller are
documented in `symbian3rd_namedenemies.md`.

## Native `Enemy` layout

`Enemy` is 0x83c bytes and derives from the 0x6f0-byte `Creature`. Its primary vtable is at
`0x00141b40`. Ghidra contains the full `Enemy` type and a separate `EnemyWaypointNode` type.

| Offset | Type/meaning |
|---:|---|
| `0x6f0` | Enemy type. |
| `0x6f4`, `0x6f8` | Maximum and current health. |
| `0x6fc` | Attack power. |
| `0x700` | State. |
| `0x704` | Horizontal player distance. |
| `0x708` | `Player*`. |
| `0x70c`, `0x710` | Hit-segment distance and attack range. |
| `0x714`, `0x718` | Knockback chance and speed. |
| `0x71c`–`0x730` | Six `Animation*`, indexed by state/resource slot. |
| `0x734`–`0x748` | Six `AudioData*`. |
| `0x74c`, `0x74e` | Signed-short attack hit-window start/end. |
| `0x750`, `0x752` | Hit cooldown and death countdown. |
| `0x754`–`0x7c3` | Embedded blood-splat state. |
| `0x7c8`, `0x7ca` | State time and an unused signed-short word. |
| `0x7cc` | Waypoint count. |
| `0x7d0`, `0x7d4` | Waypoint-list head and current node. |
| `0x7d8`, `0x7da` | Waypoint loop flag and direction. |
| `0x7dc`, `0x7de`, `0x7e0` | Alert-recovery delay, idle-alert delay, and wait timer. |
| `0x7e2` | Attack-hit latch. |
| `0x7e4`, `0x7e8` | Alert and chase speeds. |
| `0x7ec` | Player-visible latch. |
| `0x7f0` | Perception range. |
| `0x7f4` | Knockback-pending flag. |
| `0x7f8`, `0x7fa`, `0x7fc` | Attack cooldown (`int16`), attack interval (`int16`), and stopped/spawn state (**`int32`** at `0x7fc`, not two shorts). |
| `0x800`, `0x802`, `0x804` | StayBox-attached (`int16`), StayBox-outside (`int16`), and `StayBox*` (pointer at `0x804`). |
| `0x808` | Configured StayBox return position. |
| `0x814` | `EnemySpawnRecord*`. |
| `0x818`, `0x824` | Three default animation and sound pointers. |
| `0x830`, `0x834` | Spawn-time copies of alert speed and perception range. |
| `0x838` | Gun-experience reward. |

Relevant inherited `Creature` fields are navigation-enabled/frozen flag at `0x6c4`, saved animation/time at
`0x6c8`/`0x6cc`, and the **shared** movement-mode word at `0x6d0` and movement-target `Vec3` at `0x6d4`
(same storage used by `Creature_NavigateTo`, `Creature_SetNavigationEnabled`, and `Player` scripted
navigation — see [units `Creature`](../engine/symbian3rd_units.md#creature)). Portable stores both once on
`soft3d::Creature` (`moveMode`/`moveTarget`) and `Enemy` uses them for `moveMode`/`moveTarget` (`GetMoveMode`,
`GetMoveTarget`, `FollowPlayer`, `MoveTo`, state handlers) rather than duplicate fields. `Enemy_SetNavigationEnabled`
(`0x00075840`) wraps the `Creature` setter with saved-animation/`StopMotion`/`waitTimer = -1`/loop-sound side
effects, whereas `DarkKen_SetNavigationEnabled` (`0x00021af4`, `state <= 14` then direct `Creature` call) and
`Enemy_Spawn` (`+0x6c4`/`+0x6d0` direct stores) use the `Creature` behavior. `Enemy_SetStopped` (`0x000722b0`)
stores a 32-bit word at `+0x7fc` and, when stopping, also clears `+0x6d0` and `playerVisible`.

The serialized `EnemyWaypoint` is 0x1c bytes: position, wait time, and direction. The runtime linked
node is instead 0x24 bytes, adding previous/next pointers at `0x1c`/`0x20`. These are distinct
Ghidra types; portable code uses an owned vector and a current index rather than exposing native
allocation pointers.

## Common virtual slots

| Slot | Address | Ghidra name | Behavior |
|---:|---:|---|---|
| 28 | `0x00072bd8` | `Enemy_LoadResources` | Load model/materials, initialize animations/sounds, enable shadow, load blood textures, snapshot default resources. |
| 29 | `0x00072cf0` | `Enemy_Reset` | Mark removed/free, restore maximum health, clear pause/spawn/waypoint/animation state, stop sound. |
| 30 | `0x00074300` | `Enemy_UpdatePerception` | Range, facing, healing/hidden/FPS, and BSP visibility checks. |
| 31 | `0x000752f0` | `Enemy_Damage` | Apply damage, select hurt/knockback, trigger blood, set hit cooldown. |
| 32 | `0x0007561c` | `Enemy_Die` | Common death transition, player statistics/reward, death resources, spawn-record clearing. |
| 33 | `0x00072328` | `Enemy_InitializeAnimations` | Empty base hook; concrete classes supply resource slots. |
| 34 | `0x00072364` | `Enemy_InitializeSounds` | Empty base hook; concrete classes supply resource slots. |
| 35 | `0x00072304` | `Enemy_StopSound` | Common sound stop. |
| 36 | `0x00072dc4` | `Enemy_Spawn` | Initialize a free slot for active play. |
| 37 | `0x00074644` | `Enemy_UpdateIdle` | Player attack input, stopped state, movement, perception, and waypoint delay. |
| 38 | `0x00074784` | `Enemy_UpdateChase` | Target/follow navigation and attack selection. |
| 39 | `0x00074090` | `Enemy_UpdateAlertDelay` | Enter waypoint alert movement after the randomized delay. |
| 40 | `0x00074a68` | `Enemy_UpdateAlert` | Waypoint navigation, waiting, perception, and attack input. |
| 41 | `0x00074bc8` | `Enemy_SelectAttack` | Return 0 for unavailable, -1 for cooldown, or 1 for an allowed attack. |
| 42 | `0x00074cd0` | `Enemy_BeginAttack` | Enter state 3, face player, select nonlooping attack animation/sound, clear hit latch. |
| 43 | `0x00074dc8` | `Enemy_TestAttackHit` | Test the forward segment's AABB once inside the active frame window and damage the player. |
| 44 | `0x00074f64` | `Enemy_UpdateAttack` | Advance attack time, test hit, return to idle and start cooldown on completion. |
| 45 | `0x0007507c` | `Enemy_ReceivePlayerAttack` | Query player damage when hit cooldown is zero and apply a nonzero result. |
| 46 | `0x00075110` | `Enemy_UpdateHurt` | Hurt timing and recovery. |
| 47 | `0x00075200` | `Enemy_UpdateKnockback` | Knockback timing and recovery. |
| 48 | `0x0007570c` | `Enemy_UpdateDeath` | Secondary-stream rendering, motion stop, countdown, collision disable, final dead state. |
| 49 | `0x000759a4` | `Enemy_SetAnimationByIndex` | Select one of the six animation resources. |

Other recovered helpers include constructors/destructors at `0x000723a0`/`0x000728d0`,
`Enemy_MoveTo` `0x00072a8c`, `Enemy_AddWaypoint` `0x0007324c`, `Enemy_ClearWaypoints` `0x00073374`,
`Enemy_AdvanceWaypoint` `0x00073400`, `Enemy_Update` `0x0007388c`, `Enemy_BeginChase` `0x00073dd8`,
`Enemy_StopMotion` `0x00074004`, `Enemy_SetNavigationEnabled` `0x00075840`, and
`Enemy_SaveState`/`Enemy_LoadState` `0x000759fc`/`0x00075a68`.

Point, segment, and bounds queries at `0x000721b8`–`0x00072260` reject states 15 and above.
Submission skips only state 17. Enemy collision queries additionally append the player to the
unit-query result when their bounds overlap.

`Enemy_Damage` subtracts health with wrapping 32-bit `rsb` semantics at `0x00075320`, then uses a
signed `health <= 0` death test. For example, health 50 minus `INT32_MIN` becomes `INT32_MIN + 50`
and dies. The inline overrides in Victor (`0x00012744`), Lord (`0x0001c954`), BullyDay3
(`0x0008d29c`), BullyDay5 (`0x000248a4`), Lamper (`0x00090ac4`), and Weed (`0x00091680`) use the
same wrapping subtraction before their respective branches. Portable code expresses these
operations through the wrapping fixed-point helpers to avoid host undefined behavior without
changing ordinary results.

## State machine and perception

The common state values are:

| Value | State |
|---:|---|
| 0 | Idle |
| 1 | Alert/waypoint movement |
| 2 | Chase |
| 3 | Attack |
| 4 | Hurt |
| 5 | Knockback |
| 15 | Dying |
| 16 | Dead |
| 17 | Removed/free pool slot |

Spawn restores default resources, faces the player, performs spawn placement, enters idle, enables
collision, resets timers/movement/StayBox flags, restores snapshotted alert/perception
configuration, and selects normal rendering. Spawn directly clears `+0x6c4` and `+0x6d0` and clears
only the two path-node pointers (`+0x6b8`/`+0x6bc` at `0x73148`/`0x73150`); it does **not** clear
`reachedCurrentPathNode` (`+0x6c0`), which native `NavigateTo` clears only when `currentPathNode`
changes (`0x771a0`). Portable `Enemy::Spawn` mirrors this with direct field resets plus
`ResetNavigationPathNodes()`. The placement trace is copied to **movementTrace** at
`this+0xe4` (`0x00072f54`), and its `startSolid` at `0xf0` controls snapping from the trace endpoint.
The final store at `0x00073188` clears that movement-trace flag only. Spawn does not write the
separate ground trace at `0x11c`/`0x128`. Reset makes the slot available without destroying the pooled
object. Neither Reset nor Spawn clears `knockbackPending` (`+0x7f4`): a pending flag can intentionally
survive nondeleting reuse. Spawn also leaves blood life alone and binds blood RNG to the manager
generator at `0x0007319c`.

The common attack hit test sign-extends state time but zero-extends both 16-bit attack window limits
with `ldrh` at `0x00074e1c` and `0x00074e44`. Its inclusive comparisons therefore use limits in
0–65535 even though ordinary configured windows are small positive values.

The `Enemy_StopSound` virtual hook forwards to `VisUnit_StopSound`, but all nine internal common
Enemy call sites use a direct base-function call instead (`0x00072d3c`, `0x00073170`, `0x00074078`,
`0x00075890`, `0x00074ce8`, `0x0007530c`, `0x00075670`, `0x000746f0`, and `0x000738b4`). Common
reset/spawn/motion/navigation/attack/damage/death/idle/removed-update paths therefore bypass a
concrete class's Enemy-level override. An explicit virtual call still dispatches normally.

Perception is latched once acquired. Healing item use clears the latch; hidden/FPS and dying states
reject new acquisition. Range is tested first. Otherwise the direction must have `dot(direction,
enemyForward) >= 0xb333`, with the native dark-object rejection and eye-height BSP fallback
preserved. Player distance is horizontal: the enemy Y is replaced by player Y before measuring
length.

Waypoints ping-pong by default; loop mode wraps instead. Arrival uses the native squared-distance
threshold of `fixedOne`. Wait values and the alert/idle randomized delays use the manager RNG.
`Enemy_UpdateWaitTimer` (`0x00074204`) and `UpdateAlertDelay` (`0x00074090`) load their delays with
**LDRH**, store the signed-division remainder in 16-bit `stateTime`, and truncate delay+remainder
into `waitTimer`. Portable uses the same unsigned-16-bit promotion and wrapping; a directed
`0x8001`-delay test obtains remainder 13289 and wrapped sum `0xb3ea` from seed `0x12345678`. Both
native bodies call the signed division helper without a zero check (`0x00074264`/`0x00074118`).
The zero-divisor and host-guard boundary is [P12-I03](../status/parity/P12.md#p12-i03).

`Enemy_BeginChase` suppresses a new looping sound only when a same-type enemy has
`soundVoice != -1` and is already in chase state 2 (`0x00073fa8`–`0x00073fc8`), matching the helper
at `0x000720b0`. `Enemy_MoveTo` rejects navigation-enabled or dying/removed enemies, not enemies
that already have a movement mode (`0x00072aa4`–`0x00072ac0`). An ordinary call can therefore replace an active target.
A distant request leaves move-to-target active and returns false; a request within `chaseSpeed` of
the horizontal destination stops, snaps to that destination, and returns true. Outside an attached
StayBox, the enemy returns to the configured return position; ordinary player pursuit is suppressed
until it is back inside.

The common attack selector distinguishes cooldown (`-1`) from other rejection (`0`). `RequestAttack`
treats both `-1` and `1` as a request to enter the attack, matching command 196's nonzero test.
Damage selects knockback when `Random() % 250 <= knockbackChance`, sets an eight-frame hit cooldown,
and creates a nine-update blood effect. Death increments kill count, selects death animation/sound,
starts countdown 12, and enters dying before adding the type's gun-experience reward at
`0x000756e0`; it then clears the linked spawn record's active value. Lord and BullyDay3 have no
native reward-helper call, even with a zero reward.

## Pools, day preparation, and map spawning

`MyGameUnitMgr_InitializeEnemyPools` (`0x000419b0`) defines 17 type rows with eight-slot capacity.
Singleton types 1, 2, 3, 8, 12, 13, 14, 15, and 16 construct only slot 0; every other type
constructs all eight slots. Portable allocation mirrors that distinction. The hierarchy has 18 named
concrete classes including `Boss`, but the ordinary pool has 17 rows and excludes `Boss`.

| Type | Class/constructor | Singleton |
|---:|---|:---:|
| 0 | `Maid`, `0x0005138c` | no |
| 1 | `Bully`, `0x00081ac8` | yes |
| 2 | `BullyDay3`, `0x0008b7c4` | yes |
| 3 | `Ghost`, `0x0008f70c` | yes |
| 4 | `Lamper`, `0x000901b8` | no |
| 5 | `Weed`, `0x000910e0` | no |
| 6 | `FatMaid`, `0x00091c84` | no |
| 7 | `Maid2`, `0x00051a28` | no |
| 8 | `Lord`, `0x000154f0` | yes |
| 9 | `Maid3`, `0x000520dc` | no |
| 10 | `Worm`, `0x0000fbe4` | no |
| 11 | `Prisoner`, `0x0001499c` | no |
| 12 | `Victor`, `0x00011d40` | yes |
| 13 | `BullyDay5`, `0x000230e4` | yes |
| 14 | `DarkKen`, `0x0001f190` | yes |
| 15 | `Sam`, `0x0001403c` | yes |
| 16 | `Kate`, `0x0001e410` | yes |

All 17 constructor configurations were compared with their ARM bodies. `EnemyCommonConfig` records
unit type, HP/ATK, hit/attack ranges, attack interval/window, both delays, both speeds, knockback
chance/speed, perception, reward, and positional audio. Maid3 (type 9), Worm (10), Prisoner (11),
Victor (12), BullyDay5 (13), and Sam (15) assign nonzero gun-experience rewards: 2, 1, 1, 8, 30, and
10 respectively; every other ordinary pool type retains base zero. Native evidence includes Maid3 at
`0x000520dc`, Worm at `0x0000fbe4`, and Prisoner at `0x00014770` plus the `0x0001499c`/`0x000149f8`
constructor pair. Ghidra still ends the stored Prisoner body at `0x000149f7`; instructions at
`0x000149f8` through `0x00014bc3` are native fallthrough configuration, not a separate function.
Two failed repair attempts are recorded as a tool limitation, not a repaired boundary.
Bully/BullyDay3/Victor/BullyDay5 use recovery/idle delays 64/32, Victor has knockback chance 800,
and Sam uses interval 255, attack window 0/0, recovery/idle 9999/1. These corrections are covered
field-by-field by the `constructor defaults` test group rather than only by spot-checking health.

`MyGameUnitMgr_AddEnemy` (`0x000454a4`) rejects zero spawn state, invalid types, duplicate script
IDs already present in the map's spawn table, and exhausted pools. After initial collision, its
failed-placement path probes X=`requested.x-0x40000` with Z unchanged before the nested search
(`0x000457bc`–`0x000458a8`). It then searches X/Z offsets in 2.0 increments over the native -4.0
to just below 4.0 range. Removal resets and unlinks without deletion.

`MyGameUnitMgr_PrepareDayEnemies` (`0x00042ba0`) loads resources by day:

- Day 2: Bully, Maid, Weed.
- Day 3: Ghost, Maid, Lamper with shadows disabled, Weed.
- Day 4: Maid, Weed, FatMaid, Maid2.
- Day 5: Victor, Sam, Maid3, Worm, Prisoner.
- Day 6: Bully and Kate; native code links Kate to that Bully for variant behavior.
- Day 7: Maid and Ghost, after removing player item 1.

`Scene::LoadDay` snapshots player state before `PrepareDayEnemies`, then loads UI and day content in
native order. Weapon preparation lives in `PrepareDayEnemies`, including the unlock-dependent
selection and day-5 additional weapon; the scene no longer duplicates those calls.

Ghost deliberately receives an empty model-name string on days 3 and 7. Its slot-34 body loads
common sound indices 45–49 and a separate index-50 proximity sound at `Ghost+0x83c` Kate's slot 34 loads sound index 109
into slots 1 and 2. The reviewed common animation/sound tables match native 0x80-byte table strides.
All Maid/Bully and remaining variant resources use their native assignments, including the
Victor/Day3 sound-block order.

Null names passed to `Enemy_SetAnimationResource` or `Enemy_SetSoundResource` leave the existing
slot untouched (`0x00073788` and `0x00073834`); they do not clear it. Nonnull names replace the
slot through cache level 3, and replacing the animation whose index equals the current state also
reapplies it with forward looping playback. This no-op behavior matters when preparation is repeated.

`MyGameUnitMgr_SetMapId` (`0x00043c34`) snapshots old-map enemies before changing the ID and resets
all pool slots. `MyGameUnitMgr_FinishMapLoad` (`0x00043e80`) spawns items before enemies.
`MyGameUnitMgr_SpawnMapEnemies` (`0x00047470`) uses stored IDs or descending IDs from 9999, restores
active/health, appends waypoints, and links the originating record. It deliberately ignores
`AddEnemy`'s return at `0x000476cc` and immediately looks up the requested ID at
`0x000476d0`–`0x000476dc`. If that unit already exists after pool exhaustion, it still receives the
record and waypoints; the pool-failure regression proves this path.
`MyGameUnitMgr_UpdateEnemySpawnRecords` (`0x00047984`) writes health truncated to the active word,
clamping negative values to zero, plus current position, direction, and unit ID.

`Enemy_EnsureSpawnRecord` (`0x00075b5c`) appends only when its record link is null, then writes
enemy type, unit ID, zero waypoint count and null waypoint pointer. The append helper
(`0x00047aa0`) uses 0x484-byte map groups containing 32 records of 0x24 bytes. New groups start
with count 1 and return their first record; existing groups append at the old 16-bit count. Native
code has no capacity checks and does not initialize the appended record's `active`, position, or
direction. Portable null/capacity checks and deterministic field defaults are safety boundaries.
The appended-active boundary is [P12-I05](../status/parity/P12.md#p12-i05).

## Script commands

All handlers use the standard script dispatch signature. Portable missing-unit paths return safely;
native null-dereference bugs are called out where relevant.

| ID | Address / Ghidra name | Behavior |
|---:|---|---|
| 180 | `0x0006a298` `GameSI_AddEnemy` | ID, type, signed-short spawn/health, fixed position and direction; add through the pool. |
| 181 | `0x0006a408` `GameSI_PersistEnemy` | Ensure the enemy has a current-map spawn record. |
| 182 | `0x0006a468` `GameSI_SetEnemyNormalRendering` | Select normal rendering when true, secondary streams otherwise. |
| 183 | `0x0006a4f4` `GameSI_SetEnemyAnimation` | Load named animation and apply direction/loop selection. |
| 184 | `0x0006a5cc` `GameSI_IsEnemyAnimationFinished` | Return animation completion; missing enemy returns false. |
| 185 | `0x0006a64c` `GameSI_IsEnemyRemoved` | Return whether state is dead/removed; missing enemy returns true. |
| 186 | `0x0006a6f8` `GameSI_GetEnemyHealth` | Return health. Native missing-enemy path writes zero then dereferences null; portable code returns zero. |
| 187 | `0x0006a76c` `GameSI_SetEnemyHealth` | Negative restores maximum; zero enters death; positive assigns directly. |
| 188 | `0x0006a834` `GameSI_GetEnemyAttackPower` | Return attack power, with the same native missing-enemy null dereference as 186. |
| 189 | `0x0006a8a8` `GameSI_SetEnemyAttackPower` | Assign attack power. |
| 190 | `0x0006a920` `GameSI_SetEnemyDirection` | Set fixed XYZ facing. |
| 191 | `0x0006aa14` `GameSI_TeleportEnemy` | Set fixed XYZ position. |
| 192 | `0x0006ab0c` `GameSI_MoveEnemyTo` | Request movement to fixed XYZ and return its result; missing enemy returns false. |
| 193 | `0x0006ac1c` `GameSI_EnemyHearSound` | Test hearing at fixed XYZ through `Creature`; missing enemy returns false. |
| 194 | `0x0006ad44` `GameSI_EnemyBoundsInside` | Test six fixed bounds values; missing enemy returns false. |
| 195 | `0x0006ae9c` `GameSI_FollowEnemy` | Select player-follow movement. |
| 196 | `0x0006af04` `GameSI_AttackEnemy` | Enter attack for any nonzero selection, including cooldown result -1. |
| 197 | `0x0006afa0` `GameSI_RemoveEnemy` | Reset/unlink one enemy without deleting its pool object. |
| 198 | `0x0006b00c` `GameSI_RemoveEnemiesByType` | Remove all active enemies of one type. |
| 199 | `0x0006b0b4` `GameSI_RemoveAllEnemies` | Remove every active enemy. |
| 200 | `0x0006b138` `GameSI_PauseEnemy` | Set one enemy's navigation/pause flag. |
| 201 | `0x0006b1c8` `GameSI_PauseEnemiesByType` | Set the flag for all active enemies of one type. |
| 202 | `0x0006b298` `GameSI_PauseAllEnemies` | Set the flag for all active enemies. |
| 203 | `0x0006b33c` `GameSI_StopEnemy` | Set stopped/spawn state; stopping clears movement and visibility. |
| 204 | `0x0006b3bc` `GameSI_AddStayBox` | Construct an embedded StayBox with ID and six fixed bounds values. |
| 208 | `0x0006b7bc` `GameSI_SetStayBoxReturnPosition` | Set the enemy's configured fixed XYZ return position. |
| 209 | `0x0006b884` `GameSI_AddEnemyWaypoint` | Append fixed position, signed-short wait, and fixed direction. |
| 210 | `0x0006b9c8` `GameSI_SetEnemyWaypointLoop` | Set loop/wrap versus ping-pong behavior. |
| 211 | `0x0006ba48` `GameSI_ClearEnemyWaypoints` | Destroy/clear the route. |
| 212 | `0x0006baac` `GameSI_SetEnemyPerceptionRange` | Assign fixed perception range. |
| 213 | `0x0006bb34` `GameSI_IsEnemyAlerted` | Return the common alerted/attacking query; missing enemy returns false. |
| 214 | `0x0006bbb4` `GameSI_SetEnemyAnimationResource` | Replace one indexed animation from its resource name. |
| 215 | `0x0006bc50` `GameSI_SetEnemySoundResource` | Replace one indexed sound from `.\audio\`. |
| 216 | `0x0006bcec` `GameSI_SetEnemyAlertSpeed` | Assign fixed alert speed. |
| 217 | `0x0006bd78` `GameSI_AddCollisionUnit` | Add a base collision unit in bucket 1 with ID and six fixed bounds values. |
| 218 | `0x0006be7c` `GameSI_RemoveCollisionUnit` | Delete a bucket-1 collision unit by ID. |

StayBox commands 205–207 remain documented with the other map-unit commands in
`symbian3rd_mapunits.md`.

## Persistence

`Enemy_SaveState` first writes the inherited `VisUnit` record, then exactly four big-endian 32-bit
words:

```text
enemyType
navigationEnabled
health
state
```

`Enemy_LoadState` reads that same extension. The portable loader restores the raw navigation flag
through `Creature::RestoreNavigationEnabled`, avoiding pause side effects during reconstruction.

In `MyGameUnitMgr_LoadUnitState` (`0x00048314`), `0x26` consumes the next embedded 0x6c-byte StayBox at
manager `+0xa28`, loads it, and binds the player. There is no native pooled-enemy case in this
switch. The native writer also establishes that configured live enemies carry unit tags
`0x0a`–`0x1a`, one per pool row; the native writer can emit them even though the native switch
cannot reconstruct them. Portable full persistence accepts those writer-generated records through
the concrete pools, without using `0x26` or a generic runtime adapter. See `symbian3rd_savegame.md`
for this deliberate completion fix and deterministic round-trip tests.

StayBox despawn preserves the configured return position, type, active-byte health, and
stopped/spawn state, not the enemy's current world position. Missing units and states above 14 clear
the record's active byte.

## Blood-splat lightmap update

`Enemy::BloodSplat` loads `zv_jianxue_a` and `zv_jianxue_b` from `.\common\`. A hit initializes life
9 and randomized horizontal spread. `EnemyBloodSplat_Update` (`0x0005436c`) damps X/Z by `0xe147`,
subtracts `0x428f` from Y velocity, and decrements life without drawing RNG. `Enemy_Update` then
decrements the three positive cooldown/wait counters before calling the separate
`EnemyBloodSplat_BlendLightmap` body (`0x0005443c`).

At life 1, blending draws U flip, V flip, then texture selection. The U/V thresholds are 501/1000;
texture B is selected with probability 556/1000. The trace runs from `position + Y(8.0)` to
`position + velocity - Y(6.0)`. Native commit is gated by manager `vibrationEnabled` at `+0x2d4`
(`Enemy_Update` `0x00073da4`–`0x00073dcc`): disabling vibration suppresses the lightmap splat and its
three draws. This cross-feature coupling is intentional original behavior. The native field defaults
to 1 at `0x0003fd50`; portable code reads the synchronized engine configuration.

`Bsp_SetLightmapSplatTexture` (`0x00054684`) stores texture/flip state; `Bsp_BlendLightmapSplat`
(`0x00054640`) enters `Bsp_TraverseLightmapSplat` (`0x00105f5c`). Traversal visits the near child,
then node-owned faces at the crossing, then the far child. For each selected face it projects the
intersection through texinfo, clips a half-width/half-height splat against the face, skips the
transparent index, and blends each covered lightmap pixel.

The source color is `Texture_GetPaletteEntry(texture, index, 15)`, equivalent to palette byte offset
`(index * 32 + 15) * 2` for the extended palette. The blend is exactly:

```c
destination = ((destination & 0xf7de) >> 1) + ((source & 0xf7de) >> 1);
```

This is not rounded per-channel averaging. Native axis-plane intersection writes `Y =
-plane.distance`; general planes interpolate only Y from the crossing fraction. That fraction uses
`Fixed_ReciprocalSignedNormalized` (`0x00106d64`) and `Fixed_ReciprocalMagnitudeNormalized`
(`0x00106b90`), not exact host division. `Fixed_ReadReciprocalTable` (`0x00124214`) returns
`0x40000000/index` (or `0x7fffffff` at zero), with magnitude shifts at the native `<0x20000`,
`<0x80000`, `<0x200000`, and `<0x800000` boundaries. The portable code preserves these
truncation/wrapping rules. Portable bounds checks prevent malformed textures/faces from accessing
invalid memory.

## Verification

Verification: [`test_game_enemy.cpp`](../../Reversed_Game/tests/test_game_enemy.cpp), [`test_bsprender.cpp`](../../Reversed_Game/tests/test_bsprender.cpp); native evidence and dispositions: [P12](../status/parity/P12.md); current matrix: [recorded baseline](../status/human_validation.md#recorded-reproduction-baseline).

## Parity native behavior

These scoped native-behavior records belong to the parity rows in `../status/parity/P12.md`. Dispositions and tests are not repeated here.

| ID | Scoped native behavior and branches |
|---|---|
| <a id="p12-a01"></a>**P12-A01** | Reject `navigationEnabled != 0` or signed `state > 14`. Otherwise replace an existing move target; stopped stops/returns 1. Close horizontal target stops, snaps and returns 1; negative wrapped distance or distance >= chaseSpeed returns 0 with move mode retained. |
| <a id="p12-b01"></a>**P12-B01** | Null name returns before any slot/state access. Nonnull name replaces the slot through resource type 2, cache level 3; state==index reapplies forward looping animation. |
| <a id="p12-b02"></a>**P12-B02** | Null name is a no-op; nonnull name replaces the slot with type 0, level 3, `.\audio\`, without restarting sound. |
| <a id="p12-c01"></a>**P12-C01** | Complete Reset/Spawn field/call listing checked. Neither body writes `knockbackPending` (`+0x7f4`); Spawn binds blood RNG to manager `+0x198`, does not reset blood life, and restores the documented defaults/state. |
| <a id="p12-d01"></a>**P12-D01** | Every internal common-Enemy call bypasses the Enemy virtual override and invokes VisUnit directly. The virtual hook remains available to actual virtual callers. |
| <a id="p12-e01"></a>**P12-E01** | Update does movement/damping/life only. At life 1, Blend draws U,V,selection in that order; <=500 flips, <=555 selects B. Update runs before attack/wait/hit decrements; Blend runs after them and only when manager+0x2d4 is nonzero. |
| <a id="p12-e02"></a>**P12-E02** | Manager+0x2d4 is vibrationEnabled, default 1, restored from Scene+0x2c. Native setter performs no vibration call; Enemy_Update shares the field. Portable reads the synchronized engine configuration at the native decision point. |
| <a id="p12-f01"></a>**P12-F01** | Healing clears latch; existing latch returns true before state/hidden test; new acquisition rejects hidden/FPS, then range/darkness/facing/BSP checks follow. Command 137 directly returns hidden OR FPS. |
| <a id="p12-f02"></a>**P12-F02** | MoveToTarget/FollowPlayer/ordinary chase ordering, alert wait/waypoint order, attack -1/0/1 results and signed bounds match. |
| <a id="p12-f03"></a>**P12-F03** | Action 5/7 click exits Hide; direction actions drive first-person view; disabled global/action gates reject. Native ControlMap layout is 0x68 bytes with disabled, input, action-disabled[8], configured[8], primary[8]. |
| <a id="p12-g01"></a>**P12-G01** | Inclusive attack window, forward-point AABB, one hit latch, virtual damage calls, wrapping 16-bit state time, cooldown install, hurt>5/knockback>4 motion clears, death countdown only on animation completion and exact-zero terminal state match. |
| <a id="p12-g02"></a>**P12-G02** | Common/Sam increment kills before death setup but call AddGunExperience after it. Lord/BullyDay3 have no reward call. Common clears spawn active last. |
| <a id="p12-h01"></a>**P12-H01** | Overwrite copied target-node X/Z minima/maxima with absolute `-0x11999/+0x11999`; do not expand existing actor bounds. The start-node query retains the Y-shrunk path bounds. |
| <a id="p12-h02"></a>**P12-H02** | EnterHide clears dialogActive `+0x74`, not promptActive `+0x70`; hidden/disabled update clears the latter later. Close preserves result 0. CHide action-5/7 return and state-machine delivery match. |
| <a id="p12-k01"></a>**P12-K01** | Native FPS/hiding mode 6 installs `CameraController_UpdateFreeLook` (`0x0007e6c8`), not `UpdateFirstPerson`. It rotates the target around the bound position, disables pitch while FPS lock is set, and applies the configured horizontal/vertical limits while hiding. The earlier isolated collapse sequence belongs to the separate mode-8 callback and is not native map-1004 behavior. |
| <a id="p12-k02"></a>**P12-K02** | Player setters copy only object-zero axis vectors and retain stored lengths. SetDirection preserves axes for near-zero input; otherwise it scales normalized forward/right/up by prior stored Z/X/Y lengths, copies results without recomputing lengths, then updates primary and shadow transforms. |
| <a id="p12-i01"></a>**P12-I01** | Failed initial placement probes requested X-0x40000 with Z unchanged before the nested X/Z search; successful probe updates the requested-position output. |
| <a id="p12-i02"></a>**P12-I02** | Drop AddEnemy's return; immediately look up the requested ID and configure any nonnull existing unit. Decrement next ID under the nonnull guard. |
| <a id="p12-i03"></a>**P12-I03** | Delay loads are unsigned 16-bit; remainder and delay+remainder are truncated to 16 bits. Exact-zero completion branches match. |
| <a id="p12-i04"></a>**P12-I04** | Test `soundVoice != -1`; only a same-type unit already in chase state 2 suppresses the new looping sound. |
| <a id="p12-i05"></a>**P12-I05** | Native writes type, unit ID, zero waypoint count and null pointer; append uses 32×0x24 records in a 0x484 group. It does not initialize appended active/position/direction and has no capacity checks. |
| <a id="p12-j01"></a>**P12-J01** | PlaySound returns -1 for zero effects volume, null data, or exhausted voices 1–15. Native scene stores -1 and queries any nonzero voice. The device helper reads `this+0x154+(voice<<2)` without sign/range checks, so -1 reads outside the finished array. |
