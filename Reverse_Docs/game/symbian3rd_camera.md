# Symbian 3rd game camera and scene presentation

**Covers:** Symbian 3rd game camera and scene presentation.
**Read when:** working on this format, subsystem, analysis, or its native evidence.
**Read instead:** `../README.md` for navigation; `../conventions.md` for shared evidence and status rules.


## Scope and evidence

This document records the game-specific camera controller and the scene consumers recovered from the
ARMv5 Symbian binary. It supplements `symbian3rd_game.md`, `../formats/spl_format.md`,
`../formats/sbp_format.md`, `../engine/symbian3rd_audio.md`, and `../engine/symbian3rd_shaders.md`.

The mode names below are descriptive labels, not RTTI names. ARM addresses, field offsets, argument
order, frame counts, fixed-point constants, and state transitions are the behavioral authority. The
portable implementation is in `Reversed_Game/src/game/CameraController.*`, `Triggers.*`, `Scene.*`,
`GameSI.*`, and `MyGameUnitMgr.*`.

## Native layouts

`CameraController_Ctor` (`0x0007984c`, duplicate `0x00079384`) constructs a **0x208-byte** object.
It is not the menu-only `soft3d::CameraPathController`, and it is not itself a `CameraSpot`. It owns
a 32-entry trigger-pointer list and consumes an engine `Camera`, `CameraSpot`, `Bsp`, `ControlMap`,
renderer, and manager random state.

Ghidra contains the saved `GameCameraController` structure with 87 fields. Important offsets are:

| Offset | Purpose |
|---:|---|
| `0x00`, `0x04` | Trigger-resume and freeze words. |
| `0x08` | Embedded trigger-pointer list. |
| `0x18` | Path loop byte. |
| `0x1c`, `0x28`, `0x34` | Current position, target, and up vector. |
| `0x40`, `0x4c`, `0x58` | Desired position, right, and forward vectors. |
| `0x64`–`0xa0` | Previous position/target/binding/desired/direction state. |
| `0xac`, `0xb8` | Desired target and direction. |
| `0xc4`, `0xc8` | Follow-height delta and nearest-path time. |
| `0xcc` | Path direction-selection byte, distinct from the loop byte. |
| `0xd0`–`0xf0` | Position/target velocity and acceleration vectors. |
| `0xf4` | Follow distance or time parameter. |
| `0xf8`, `0xfc` | Active update callback and adjustment. |
| `0x100`, `0x104` | Previous mode and bound `CameraSpot *`. |
| `0x108`–`0x10a` | Input-cancel, instant, and saved-state bytes. |
| `0x10c`–`0x150` | Saved camera state used by triggers. |
| `0x154`, `0x158` | Shake frames and amplitude. |
| `0x15c` | Manager/random context. |
| `0x160`–`0x18f` | Orbit timing, angle, radius, target, and position. |
| `0x190`, `0x194`, `0x1a0` | Previous mode, saved direction, and saved follow distance. Ghidra represents these with same-size `CameraModeHistoryPrefix`, saved-direction Z, and fixed-point follow-distance fields. |
| `0x1a4`–`0x1b4` | BSP, screen blitter, controls, camera, and manager pointers. |
| `0x1b8`–`0x1bc` | Shared snap/preserve-position byte, direct-follow flag, and direct-follow speed. The first byte is not a binding-present flag; the spot pointer remains at `0x104`. |
| `0x1c0`–`0x1e4` | First-person/free-look axes, shared lock, reference, and angular limits. |
| `0x1e8`–`0x1f4` | SPL collection, path time, path speed, and target mode. |
| `0x1f8`, `0x1f9` | Collision-enabled and path-completed bytes. |
| `0x1fc` | Fixed target used by path target mode 3. |

`CameraTrigger` is 0x90 bytes: 0x54-byte `GameUnit`, controller/player pointers, mode, position,
direction, time, owned SPL collection, snap byte, path speed, active/outside bytes, and target mode.
Ghidra names this layout `CameraTriggerLayout`. `LightTrigger` is 0x68 bytes and has a
fixed-direction word/vector plus player pointer (`LightTriggerLayout`).

Each randomized environment channel is 0x4c bytes (`EnvironmentAudioChannel`):

| Offset | Purpose |
|---:|---|
| `0x00` | Resource count, zero through four. |
| `0x08` | Four `AudioData *` slots. |
| `0x28`, `0x30` | Base delay and random-delay range in scene updates. |
| `0x38`, `0x40` | Elapsed count and next delay, with `-1` selecting a new delay. |
| `0x48` | Active voice, zero when idle. |

## Eight camera modes

`CameraController_SetMode` (`0x0007b930`) dispatches these modes. The public script command takes
position and target vectors and computes `direction = target - position`; it normalizes that delta
except for path target mode 2.

| Mode | Setup callback | Update callback | Behavior |
|---:|---|---|---|
| 1 | `CameraController_SetFixedMode` `0x0007bb24` | `CameraController_UpdateFixed` `0x0007db20` | Fixed position; relative direction or bound target. |
| 2 | `CameraController_SetFrontFollowMode` `0x0007bdbc` | `CameraController_UpdateFrontFollow` `0x0007dcac` | Position behind the bound spot along direction, with projection-aware smoothing and clipping. |
| 3 | `CameraController_SetOrbitFollowMode` `0x0007c06c` | `CameraController_UpdateOrbitFollow` `0x0007dd9c` | Third-person follow using follow distance, vertical delta, horizontal radius, and collision recovery. |
| 4 | `CameraController_SetOffsetFollowMode` `0x0007c34c` | `CameraController_UpdateOffsetFollow` `0x0007e040` | Fixed offset position with bound target. |
| 5 | `CameraController_StartPath` `0x0007cc44` | `CameraController_UpdatePath` `0x0007ec08` | SPL playback or zero-speed closest-point projection. |
| 6 | `CameraController_SetFirstPersonMode` `0x0007c5c0` | `CameraController_UpdateFreeLook` `0x0007e6c8` | Bound first-person view, target rotation, optional position/pitch lock, and angular limits. |
| 7 | `CameraController_SetSideFollowMode` `0x0007c904` | `CameraController_UpdateSideFollow` `0x0007e144` | Side-follow using the spot right vector and follow distance. |
| 8 | `CameraController_SetFreeLookMode` `0x0007cb84` | `CameraController_UpdateFirstPerson` `0x0007e2f0` | Position orbit around the target, input rotation, spot-axis updates, and pitch clamp. |

`CameraController_Update` (`0x0007a1ac`) refreshes the bound position before invoking the active
callback. Modes 2, 3, 4, and 7, plus fixed/path modes with a bound target, use bound position +
`(0,2,0)` as the look target. `previousDesiredTarget` preserves the desired camera pose for
fixed/orbit updates, while `previousDirection` receives `previousDesiredTarget` at the end of an
update; they are not interchangeable. `previousDesiredPosition` receives the bound position at the
end of an update.
`CameraController_Reset` (`0x0007b608`) clears triggers and restores the default mode-3 camera from
the bound spot, normalized `{0,-0x6666,-0x10000}` direction, and `0x1a8000` follow distance. Its
horizontal offset uses the negated spot-right vector and its height delta is
`previousDesiredTarget.y - previousDesiredPosition.y`. Native binds the Player itself as the
CameraSpot, so this right vector is the current model axis X. Portable `SceneCameraSpot` now
delegates orientation queries to an underlying CameraSpot instead of returning stale cached axes.

The original snap polarity is important: **snap zero selects the immediate pose** (also when the
separate instant byte is set), while nonzero snap interpolates. Normal interpolation uses `0x1999`,
approximately 0.1. Its desired heading is `Normalize(desiredTarget - desiredPosition)`, whereas the
current heading is `Normalize(target - position)` (`0x0007a984`–`0x0007a9e0`). The target step is
`(desiredForward - currentForward) * 0x2666`; target then becomes
`updatedPosition + currentForward + targetStep`.

Direct-follow mode instead caps position motion by its configured fixed speed. Its target movement is
`Scale(Scale(targetDelta, directFollowSpeed), FixedDivide(0x10000, distance))`: `0x0007a874` performs
the speed multiplication before `0x0007a8a4` calls `ScaleVectorByInverseDenominator` (`0x0008106c`),
which computes one reciprocal and multiplies all three components. Using current position for the
desired heading, precomputing `speed / distance`, or directly dividing each scaled component changes
observable fixed-point results. Three Reset cases matched all 18 compiled observable fields, and 108
updates across six follow/fixed/offset/side/direct scenarios matched native state after these
corrections; collision, input and the final Camera sink were stubbed in that harness.
`CameraController_MoveCamera` (`0x00080978`) performs independent component-wise position/target
steps and returns true only after all position components arrive.

`CameraController_Bind` (`0x00078fa4`) changes the spot and the shared snap/preserve byte at
`0x1b8`. With preserve=false it also writes spot position to `desiredPosition` and current `target`,
not previous target. Player and enemy/dummy-spot binding are separate `GameSI` commands.
`CameraController_SetFrozen` (`0x00079d14`) records freeze state; frozen-to-false always sets the
resume state, even with an empty stack, and a nonempty stack first reapplies its last trigger.
`SetInstant` controls the two-frame warmup used by scene startup.

### Orbit and accessor behavior

The player orbit wrappers at `0x0003b920`/`0x0003b97c` are public. For
`CameraController_ConfigureOrbit` (`0x00079e38`), non-null **target** selects current target and
orbitTarget; non-null **center** sets `position=target-center` and `orbitVertical=center.y`. The
initial angle is `Vec3AngleXZ(Normalize(flatTarget-flatPosition))`. Configuration always enables
rotation; `vertical` sets the repeat flag instead. `CameraController_SetOrbitTarget`
(`0x00079178`) independently implements null disable and non-null copy-to-both-targets behavior.

The update branch also retains a native edge: with `orbitFrames <= 8`, the terminal interpolation
branch has priority and the rotation phase is never reached. Longer sequences reach rotation at
`orbitFrames == orbitEndFrames`. Initial eight-frame blending uses `(orbitInitialFrames -
orbitFrames) / 8`; using `orbitEndFrames` instead produced negative interpolation factors and
inverted camera poses. `MoveCamera` moves the actual target, not `desiredTarget`, direct-follow
thresholding compares squared length with `0x28f`, and the orientation cross products are not
additionally normalized. `test_game_camera.cpp` uses 16-frame orbits to verify enabled/disabled
rotation and vertical repetition, bounded initial blending, and immediate center/target forwarding
through the real Player wrapper.

The simple accessors at `0x00078c60`, `0x00078c88`, and `0x00078cc0` respectively return previous
mode (`+0x190`), saved direction (`+0x194`), and saved follow distance (`+0x1a0`). Additionally, `0x00078f6c`
copies the right vector and is now `CameraController_GetRightVector`, while `0x00078f34` copies the
cached forward vector and is now `CameraController_GetForwardVector`; their former
GetTarget/GetRight names were swapped/misleading. `GetUp`, `GetDirection`, target distance,
saved-state query/clear, opaque unit-manager access, indexed trigger access, and `UpdateTriggers`
(`0x00080f68`) complete the recovered public surface. Trigger updates capture count and use storage
order. `Player_IsFacingPoint` and `Player_GetObjectBounds` are covered in `symbian3rd_player.md`;
the latter subtracts rather than adds player position.

Shake consumes three random values per update, each mapped from `0,1,2` to `-1,0,1`, multiplied
independently by amplitude and added to target XYZ. `CameraController_UpdateOrbitFollow` writes its
newly computed candidate to `previousDesiredTarget`, not directly to `desiredPosition`.
`CameraController_ClipCamera` (`0x0007fad4`) uses `previousDesiredTarget` for the forward trace
endpoint, clear candidate, reverse trace start, and orbit early-out comparison against
`previousPosition`; it then handles opposing planes and a sideways recovery candidate before the
follow-distance vertical correction.

## SPL playback and target modes

For nonzero speed, `CameraController_StartPath` initializes the desired position from global spline
time zero; only zero-speed paths perform closest-point projection. `CameraController_UpdatePath`
then evaluates position at current time and advances time by:

```text
step = 1 / (16 * speed)
```

At speed 30 the exact fixed-point increment is 136; the 482nd update crosses 1.0. Position uses
pre-increment time while derivative targeting uses advanced time. Completion sets the completed byte
and clamps to 1.0 or wraps to zero according to the independent loop byte. Derivative scale is
`0xa0000` (10.0).

Zero speed uses the closest projection of bound position + `(0,2,0)` onto the endpoint line. The ARM
code computes projection/endpoint cases, perpendicular offset, a quadratic discriminant, clamped
root times, and direction-specific root selection. It does not degenerate into simple timed
playback.

Path target modes are:

| Target mode | Look target |
|---:|---|
| 0 | Position + SPL derivative × 10. |
| 1 | Bound spot + `(0,2,0)`. |
| 2 | Position + the supplied unnormalized direction. |
| 3 | Setup computes fixed target + `(0,2,0)`; each update then copies the retained fixed target without adding the offset again. |

Endpoint distance selects the root-selection direction; this byte is not the loop flag. The original
start also snaps desired position when `snap == 0` or instant is set. Path setup with a nonpositive
projection discriminant selects time zero; the update path maps it to 1.0. Only zero speed performs
closest-point projection. `0x00078b08` is a path-specific signed approximate multiply, not ordinary
`FixedMultiply`: both inputs first shift right arithmetically by two, and its split-product/overflow
behavior is intentional.

The callback assignments are reversed relative to their descriptive function names. Mode-6 setup at
`0x0007c5c0` installs `CameraController_UpdateFreeLook` (`0x0007e6c8`); mode-8 setup at `0x0007cb84`
installs `CameraController_UpdateFirstPerson` (`0x0007e2f0`). Portable dispatch preserves that native
assignment.

Mode 6 rotates `target-position` and writes `target=position+normalizedLook`. Its lateral is
`Normalize(Cross(worldUp,target-position))`, and its horizontal dot reads the saved right vector at
`+0x1c8`. The shared lock copies the bound position and disables both pitch input and angular-limit
checks; hiding leaves it clear so the configured horizontal and vertical limits apply. Left subtracts
no angle here: action 3 uses `+0x51` yaw and action 4 uses `-0x51`. Together with the native axis
matrix this gives Left a negative-X view change and Right a positive-X change from an initial +Z view.

Mode 8 rotates `position-target` and writes `position=target+rotatedDelta`; target itself is unchanged
by the callback. Its post-clip forward is `target-position` (`0x7e594`–`0x7e5b0`), flattened in Y and
normalized before the CameraSpot axis writes. The main update stores `previousDesiredTarget`, not
`desiredTarget`, in `previousDirection`. Offset follow performs no clipping call, and side follow
stores its clipping candidate in `previousDesiredTarget`. Trigger save/restore has no saved-path
pointer: restoration uses the current collection and restores the saved current target and direction.

The native main update copies `desiredTarget` to `target` before the mode-8 callback when snap is zero.
The portable implementation retains an explicit **operability correction** for this mode only:
first-person setup initializes `previousPosition`/`previousTarget`, and the mode-8 rotation uses their
previous-pose delta rather than the newly overwritten current target. Mode 6 uses the native free-look
body directly and needs no such stabilization. Real map-1004 and map-5001 regressions cover ordinary
hiding rotation and Up-only vent movement without pitch.

## Map camera and light triggers

`MyGameUnitMgr_EntityFactory` (`0x00043ed8`) handles camera type 10, light type 11, type-102
six-word records, and lensflare type 202. Types 10, 11, and 102 return no renderable `BspEntity`, so
null entity slots remain valid.

A type-10 record contains eight 32-byte entity-pair fields, each split on disk into two 16-byte
key/value arrays and treated as one logical string:

```text
mode, position, direction, time, snap, SPL name, path speed, target mode
```

Position/direction use parenthesized comma-separated fixed-point text. Mode 5 allocates a 64-entry
SPL collection and loads `.\common\<name>`. Bounds come from the entity brush's six signed 16-bit
values shifted to 16.16 fixed point. A scan of the 152 shipped day maps finds **802 camera
triggers**, **29 light triggers**, **124 type-102 records**, and **4 lensflare records**.

`CameraTrigger_Update` (`0x000782d4`) uses inclusive AABB overlap. It selects translated push bounds
when player `+0x988` is nonzero and ordinary collision bounds otherwise. Entry applies the mode and
pushes the trigger. If this is the first active trigger, the controller snapshots state **after
applying the outer trigger's mode**, not before it. Nested exit resumes the previous trigger; outer
exit restores the saved state. Non-top exits only remove their pointer. Frozen controllers ignore
trigger updates.

A type-11 record contains:

```text
use-player-direction flag, position, fixed light direction
```

`LightTrigger_Update` (`0x00052d04`) applies fixed direction when the flag is zero, otherwise
normalized `playerPosition - triggerPosition`, while the player overlaps. It preserves ambient
intensity and does not restore the old direction on exit. `LightTrigger_SaveState`/`LoadState`
(`0x00052fb0`/`0x00053000`) append the 32-bit direction-mode word and light-direction vector to
`GameUnit` state; position and bounds already come from the base record. Type-102 brush values are
stored as six 16.16 words at manager offsets `0x24ff4`–`0x25008`. Their higher-level meaning is not
established by this consumer alone; they must not be renamed as proven fog planes or an AABB. The
six floats in the SBP header also remain intentionally unnamed in `../formats/sbp_format.md`.

## Scene transitions and presentation

`Scene_BeginMapLoad` (`0x0002ca50`) sets the transition camera, renderer direction
`Normalize({0xa666,-0x10000,0xcccc})`, the global directional-light scale `0xb333` (stored in the
structure named FogParameters), fog off, global controls to native zero (enabled), and
an eight-frame fade-in when no fade is active. Camera and door vectors are obtained from
`VisUnit_GetForward(player)`, not from a separately cached spot; the initial half-height offset is
followed by **subtracting** one forward vector. Door index zero has special initial framing; other
door indices start from the player position. A high `0x10000` index selects the GameUI special-door
path, whose actual dialog rendering belongs to GameUI.

The 22 model/sound records from `Scene_InitializeDoorResources` (`0x0002b554`) are already tabulated
in `ResourceNames.cpp` and `game_data_tables.md`. Standard transitions use these exact update
numbers:

| Timer | Recovered action |
|---:|---|
| 8 | Load door model and **materials**, disable lighting on door object 0, and load animation entry 238+index; position model at target + player-forward×20; fade out over 4; stop sounds; choose door-specific camera; play open sound; enter stage 2. |
| 24 | Apply spawn position/direction when not restoring; clear special-door UI state; fade in over 4; enter stage 3. |
| 28 | Disable player navigation through vtable slot `0x5c` and rebind the player spot with preserve=false. Generic and presentation visibility are not hidden by this step. |
| 31 | If fog is disabled, fade out over 8; if fog is enabled, skip that fade so it cannot replace the fog shader. Enter stage 4 and play a positive standard-door close sound in either case. |
| 36 | Clear transition and restore-saved words and reset timer. |

Native model-name entries 9 and 10 are intentionally empty and select model-less standard
transitions; nearby shipped SOJ filenames must not be shifted into those slots. Native ignores the
resulting object-load status and continues camera, sound, and map sequencing. Portable retains checked
errors for nonempty names, ignores only these valid empty-name failures, and guards the object-zero
lighting dereference. This guard is a host-safety boundary, not evidence that a native null dereference
would be safe.

Camera speed before stage 2 is `distance / 8`; after door creation it is `distance / 20`. Door model
update occurs in stages 2–3 and post-update only before timer 29. Door submission is restricted to
stages 2–3 before timer 29; stage 1 with a negative door index instead submits the player. The
timer-8 `Object_SetLightingEnabled(false)` call is essential: transition doors use the unshaded
texture palette, so their brightness does not depend on model orientation or the previous map.
Leaving lighting enabled caused both the dark door and direction-dependent lighting. Map-chunk
loading and finalization continue in the same update, so `Player_ResetForMap` can restore
presentation visibility after frame 28 without changing generic visibility. Tests distinguish both
fields and continue through later transition frames.

`Scene_FinishMapLoad` (`0x0002d018`) resets the player/camera, forces an immediate update, finalizes
manager content, clears input, and starts script tasks. It calls `Player_EnterFPS` only when the
post-reset `nFpsActive` flag is nonzero; ordinary map starts must not force first-person mode or
hide the player. `Scene_LoadNextLevel` clears triggers and unfreezes before queuing script/map
state.

Day titles load `riqi_<day>` and `<day>nd` from the active UI directory. On day 7 with event flag
699 clear, ARM appends `_a` to the formatted name, selecting **`7nd_a`** instead of `7nd`. These are the two shipped ending-specific textures. The
portable dummy-presented hashes for these two frames are `0x84f3b875` and `0x506a0bad` respectively.

## Environment audio and listener selection

`Scene_AddEnvironmentSound` (`0x0002f3d0`) appends one resource to either channel, assigns
base/random delay, forces `nextDelay = -1`, and clears voice. `Scene_ClearEnvironmentChannel`
(`0x0002f590`) clears only resources/count/voice; it does not stop the active voice or reset timing
fields. Full unload resets both channels completely and sets both next delays to -1.

When resources exist, scene update performs:

```text
if nextDelay == -1:
    nextDelay = baseDelay + (randomDelay ? Random() % (randomDelay << 7) >> 7 : 0)
    elapsed = 0
else:
    if voice != 0:
        if voice is not finished:
            skip this channel
        voice = 0
    ++elapsed
    if elapsed >= nextDelay:
        nextDelay = -1
        voice = PlaySound(resources[Random() % (resourceCount << 7) >> 7])
```

The RNG is `state = state * 0x343fd + 0x269ec3` with wrapping 32-bit arithmetic, returning `(state
>> 16) & 0x7fff` (`Random_Next` `0x0009a29c`). `MyGameUnitMgr_ResetRandomSeed` (`0x00043e38`) seeds
from the platform clock. Tests inject the seed for deterministic scheduling. Environment scheduling
runs before BSP/player/unit/camera update and only when transition processing reaches world update.

The native voice test at `0x0002e298`–`0x0002e2d0` accepts every nonzero value, including a failed
PlaySound result of -1, and reaches unchecked `IsAudioVoiceFinished` indexing. Portable code uses
`voice > 0` solely as a host-memory-safety boundary and retains -1 rather than inventing a native
completion result. The host assertion is tracked in [D2-B005](../status/human_validation.md#d2-b005); valid voice
IDs 1–15 and the scheduler's native delay ordering are unchanged.

Listener selection uses player position by default and controller position when enabled. Music
commands operate on voice 0; environment/effect voices use 1–15. Game over stops sounds, plays
`m_gameover`, unloads script, pauses the manager, selects Ink, and disables submit/prepare. Ink
timer above 16, completion, or input after frame 8 disables pre-update and enters the restart/menu
stage. Accept/number 7 restarts the current day from the snapshot; soft-right/number 9 returns to
menu.

## Camera and scene `GameSI` commands

All callbacks below are implemented in the portable dispatch and named in Ghidra:

| IDs | Behavior |
|---|---|
| 51–52 | Fade-out/in with mode-0 completion polling. |
| 63–68 | Freeze, direct look-at, component move, eight-mode selection, path completion, player bind. |
| 70–72 | Enemy/dummy-spot bind, shake, direct-follow speed. |
| 84–85 | Play/stop music. |
| 86–87 | Add environment resource / clear channel. |
| 88–91 | Play sound, stop all, create positional instance, clear instances. |
| 98–100 | Lightstyle set/get and fog configuration/disable. |
| 103 | Complete fade and select Gray, MotionBlur+reset, Blind, Twist, or default. |
| 117, 121 | Basic player direction and position/ground/bounds synchronization used by the real startup script. |

`GameSI_SetCameraMode` (`0x000660b4`) takes 12 arguments and loads SPL for mode 5, appending `.spl`
when missing. `GameSI_SetFog` (`0x00066fc8`) disables fog for nonpositive range; otherwise it packs
RGB565, sets start/end, and enables fog. The real `day1/ep0` proceeds beyond ID 121 and reaches the
later command **221** (`0x0006c08c`).

## Portable integration and safety

The reusable menu `CameraPathController` is separate from game controller/trigger classes.
`SceneCameraSpot` delegates to the concrete Player while preserving writable native-update axes. Map
triggers are destroyed through `ClearBucket(..., true)` before `ResetBuckets`; the controller clears its
raw trigger list on unload as a lifetime-safety boundary.

Native `Scene_LoadMenuBackdrop` (`0x0002c268`) reuses the persistent game controller, sets path speed
`0x1e0000` and loop=1, then starts mode 5. Portable `MenuBackdrop` uses the reusable path controller.
Arbitrary prior native orbit/right/up state remains [P08-B16 UNVERIFIED](../status/parity/P08.md#p08-b16);
the controller state layouts are not interchangeable.
## Verification

Verification: [`test_game_camera.cpp`](../../Reversed_Game/tests/test_game_camera.cpp), [`test_game_scene.cpp`](../../Reversed_Game/tests/test_game_scene.cpp); native evidence and dispositions: [P08](../status/parity/P08.md); current matrix: [recorded baseline](../status/human_validation.md#recorded-reproduction-baseline).

## Parity native behavior

These scoped native-behavior records belong to the parity rows in `../status/parity/P08.md`. Dispositions and tests are not repeated here.

| ID | Scoped native behavior and branches |
|---|---|
| <a id="p08-b01"></a>**P08-B01** | 0x208-byte controller; trigger list, current/desired/history vectors and service pointers mapped by offset. +0x1b8 is snap/preserve, +0x1c4 is shared lock, +0x1e0/+0x1e4 are limits. |
| <a id="p08-b02"></a>**P08-B02** | Shared byte stores the preserve argument; false also writes desiredPosition and current target from spot position. |
| <a id="p08-b03"></a>**P08-B03** | Frozen->false always sets resume state; nonempty stack reapplies its last trigger first. |
| <a id="p08-b04"></a>**P08-B04** | Native default orbit reset and unsigned eight-entry dispatch match; mode history and follow distance are stored before setup. |
| <a id="p08-b05"></a>**P08-B05** | Fixed target selection, projection-aware follow, orbit blending/terminal priority and native orbit center/target semantics match after the earlier native corrections. |
| <a id="p08-b06"></a>**P08-B06** | No ClipCamera call; desired position remains unchanged. Previous target adds only `{previousBound.y-previousDesiredPosition.y,0,0}`. |
| <a id="p08-b07"></a>**P08-B07** | Candidate is written to previousDesiredTarget for clipping; desired position is not directly replaced by the candidate. |
| <a id="p08-b08"></a>**P08-B08** | Native rotates current position-target after the main target overwrite; position=target+rotatedDelta. Post-clip spot forward is target-position, and final previousDirection=previousDesiredTarget. Portable matches those operands but intentionally rotates the previous-pose delta to prevent zero separation. |
| <a id="p08-b09"></a>**P08-B09** | Lateral=Normalize(Cross(worldUp,target-position)); lock is shared with FPS; horizontal dot uses saved right at +0x1c8. |
| <a id="p08-b10"></a>**P08-B10** | Zero-speed projection and timed playback share endpoint/discriminant logic with different nonpositive fallbacks (setup 0, update 1). Target mode 3 drops its setup +2 on update. |
| <a id="p08-b11"></a>**P08-B11** | Signed ASR 2, 14-bit low/truncated-high split, cross products, low>>18, high low16<<14, clear bit31, reapply sign; wrapping is intentional. |
| <a id="p08-b12"></a>**P08-B12** | Inclusive overlap uses push bounds when pushing; entry/exit order and first-trigger post-setup snapshot match. Restore uses current paths, saved current target/direction and exact target mode after its temporary Boolean use. |
| <a id="p08-b13"></a>**P08-B13** | ActionClick 1..4 then ActionFirstDown 1..4, all primaryOnly=false with enabled gate; no ActionDown query exists. |
| <a id="p08-b14"></a>**P08-B14** | Bound refresh, callback, smoothing/orientation/orbit/shake and LookAt order match after B17/B18. Near is component-wise <=0x28f; MoveCamera returns position-arrival only; shake draws exactly three mapped random components. |
| <a id="p08-b15"></a>**P08-B15** | Native loads menu into scene BSP, sets speed 0x1e0000/loop=1 and starts mode 5. Portable reusable controller matches normal position/derivative/step/wrap output and restart timing. |
| <a id="p08-b16"></a>**P08-B16** | Native can retain prior orbit/right/up/other controller fields that the portable helper does not represent. Ordinary tested path state does not prove those arbitrary histories. |
| <a id="p08-b17"></a>**P08-B17** | `0x7a98c: add r2,r3,#0xac` selects desiredTarget and `0x7a994: add r3,r3,#0x40` selects desiredPosition before the vector subtraction at `0x7a9a0`; current position is used only for the separate currentForward calculation beginning at `0x7a9a4`. |
| <a id="p08-b18"></a>**P08-B18** | ARM first calls vector FixedMultiply at `0x7a890`, then `0x8106c` computes `FixedDivide(0x10000,distance)` at `0x810a4` and multiplies XYZ at `0x810b8`/`0x810d0`/`0x810e8`. Target step is `Scale(Scale(targetDelta,speed),1.0/distance)`, not `Scale(targetDelta,speed/distance)` or three direct component divisions. |
