# Symbian3rd Worm, Ghost, Lamper, and Weed

**Covers:** Symbian3rd Worm, Ghost, Lamper, and Weed.
**Read when:** working on this format, subsystem, analysis, or its native evidence.
**Read instead:** `../README.md` for navigation; `../conventions.md` for shared evidence and status rules.


## Scope and portable status

This document covers the four special enemy classes from the ARM Symbian 3rd binary. The loaded
memory block begins at `0x8000`; addresses below are loaded addresses and already include that bias.
Do not add it again.

The portable implementation is `Reversed_Game/src/game/SpecialEnemies.*`.
`MyGameUnitMgr::Initialize` selects these concrete classes after the Maid/Bully factory and before
the named classes. The former common adapter has been removed. Common behavior remains in `Enemy.*`;
these classes retain their native overrides rather than receiving a shared approximation.

| Type | Class | Native size | Pool capacity | Day/resource preparation |
|---:|---|---:|---:|---|
| 3 | `Ghost` | `0x844` | 1 | Days 3 and 7, empty model name |
| 4 | `Lamper` | `0x83c` | 8 | Day 3, `r_lamper_a`, shadows disabled |
| 5 | `Weed` | `0x83c` | 8 | Days 2, 3, and 4, `r_weed_a` |
| 10 | `Worm` | `0x840` | 8 | Day 5, `r_bug_a` |

Common animation slots are Worm 190–195, Lamper 110–115, and Weed 116–121. Worm slot 4 is
deliberately empty. Common sound indices are Worm 83–87, Ghost 45–49, Lamper 52–56, and Weed 58–62.
Native missing resources remain null.

## Worm

`Worm` adds only the attack-path-clear byte at `0x83c`, padded to a 0x840-byte native object. Its
constructor also assigns **1** gun experience at `Enemy+0x838`; the common configuration uses this
native value.

### Spawn variation

`Worm_Spawn` (`0x00010080`) calls common spawn and then performs three manager-RNG draws:

1. Chase speed becomes `0x3333 + Random() % 0x3333`.
2. The primary object transform is reset to identity and scaled by `1.0 + Random() % 80000` on X and
   Z, with Y unchanged at 1.0.
3. `Random() % 30000` selects a material-0 texture override on every object: `dk_bug_a` for 0–10999,
   `dk_bug_b` for 11000–18999, and `dk_bug_c` for 19000–29999.

The draws occur exactly in that order, with no draw in common spawn or texture replacement. Native
`Random_Next` returns only `0..0x7fff`, so the scale remainder is actually limited to 32767 even though
its modulus is 80000. The colours are therefore per-spawn cosmetic variants of the same type-10 class,
not separate enemy classes and not a common-class parameter. Attack behavior, health, and type are
shared. The portable `Object::ResetTransform` implements the native reset at `0x000ea7a0`.

### Attack path and movement

`Worm_Update` (`0x000102d8`) runs the common update, then, only while unpaused, recomputes the path
byte. The path is rejected when:

- absolute player/enemy Y difference exceeds `0x50000`;
- the BSP trace to the player using the worm's local bounds is blocked; or
- bucket 0 or 2 contains another unit in the expanded bounds.

Those bounds combine current collision bounds with the player's local bounds behind the player along
worm forward. The offset is `enemyHalfWidth + playerHalfWidth - fixedOne`. Queries exclude the worm
itself.

`Worm_UpdateAlert` (`0x000105f0`) stores `0` as 16-bit `strh` into **`waitTimer` (`+0x7e0`)** at `0x10644`
when `FixedLessEqual(playerDistance, attackRange)` (`+0x704` vs `+0x710` at `0x1061c`; ctor `attackRange`
is `0x80000` = 8 units while `hitDistance` is `0`) and `Worm_IsAttackPathClear` (reads path-clear byte
`+0x83c`) are both true. It does **not** write `attackCooldown` (`+0x7f8`). It then calls
`Enemy_UpdateAlert` (`0x00074a68`) unconditionally at `0x1064c`, so `waitTimer = 0` takes effect inside
common alert's wait-timer handling on the same frame. `Worm_SelectAttack` (`0x00010658`) additionally requires normal
stopped/movement/alert state and `playerDistance <= attackRange`; it returns -1 for cooldown and
does not perform the common BSP visibility check. `Worm_IsAttackPathClear` (`0x00010c74`) simply
reads the byte.

### Jump attack and death

`Worm_BeginAttack` (`0x0001073c`) uses common entry, then sets `PhysicKeepDirection` and clears
`PhysicStepOffset` and `PhysicUseMoveSlide`.

`Worm_TestAttackHit` (`0x0001079c`) checks whether the last unit-query result is the player and sets
the latch; it does not damage directly. `Worm_UpdateAttack` (`0x00010864`) implements the jump:

- Player damage during the attack clears velocity, snaps to ground, clears
  KeepDirection/SeparateAxisCollision, and restores StepOffset/PhysicUseMoveSlide.
- At state time 14, velocity becomes `forward * 0x20000` with Y `0xcccc`, SeparateAxisCollision is
  enabled, and the ground collision flag is cleared. No other attack work runs on that update.
- Before the first landing, animation time is clamped to `0x12c0`.
- A latched collision damages the player and changes only X/Z velocity to `-forward * 0x1999`.
- After time 14, nonpositive Y velocity plus ground collision clears velocity and
  SeparateAxisCollision. The first landing sets animation time `0x13ec`; every landing increments
  the counter at common `0x7ca`.
- Finished animation clears KeepDirection, restores StepOffset/PhysicUseMoveSlide, selects idle
  animation, enters idle, and starts the attack interval. State time is not reset here.

`Worm_UpdateDeath` (`0x00010c9c`) follows common death, sinks by `0x1999` on each finished
animation, clears SlideMovement, and removes the enemy through its manager at countdown zero.

## Ghost

Ghost adds `AudioData* proximitySound` at `0x83c` and `int proximityVoice` at `0x840`. Both native
constructors initialize only the voice to -1; the sound pointer is stored by `Ghost_InitializeSounds`
(`0x0008f93c`), which loads common sound indices 45–49 and the **separate index-50** proximity resource
`c_ghost_walk01`. Portable null initialization of the pointer before resource loading is a safety
difference. The constructor at `0x0008f4dc` is a true duplicate of `0x0008f70c`.

`Ghost_SubmitRenderables` (`0x0008f49c`) is an original empty method. `Ghost_ReceivePlayerAttack`
(`0x0008f4bc`) always returns false, so the ordinary player attack path cannot damage Ghost.

For states above 15, `Ghost_Update` (`0x0008fabc`) stops only proximity audio and returns before common
update. Otherwise it copies the player's local bounds, forces X/Z extents to ±1.0, and runs common
update. While unpaused and no fade is active, it selects presentation by horizontal player distance:

- `<= 0xa0000`: Twist shader with amplitude 2; the existing proximity voice is left alone.
- `> 0xa0000` and `<= 0x140000`: Twist amplitude 1 and start the independent looping proximity sound
  if its voice is -1.
- `> 0x140000`: select the default renderer shader and stop proximity audio.

Fade or pause leaves the previous shader and voice state untouched. The disassembly uses native Scene
offset `0x928`, which is the Twist owner, not MotionBlur. Portable `TwistShader::SetAmplitude` exposes
the native amplitude field. Renderer deselection selects the basic/fog shader, so a null
`Renderer::SelectShader` argument does not imply a null active-shader pointer.

`Ghost_UpdateAttack` (`0x0008fd60`) advances state time and performs the common hit test without
checking player attacks. At exactly 20 it resets state time, starts the interval, and enters idle
without selecting the idle animation. `Ghost_StopSound` stops both the independent proximity voice
and the common voice. `Ghost_SetNavigationEnabled` stops proximity audio on a pause rising edge
before common pause handling. `Ghost_Spawn` overwrites the voice handle with -1 after common spawn
without stopping an existing independent voice, intentionally preserving the native handle-loss quirk.

## Lamper

Lamper has no fields beyond `Enemy`.

`Lamper_Spawn` (`0x00090634`) is not common spawn. It copies position/previous position, selects
stand twice, resets core health/timers/movement/waypoint state, computes horizontal player distance,
disables collision, clears the two navigation path-node pointers, selects normal rendering, stops
the base visual sound, and sets physics flags `0xb`. Its final store at `0x000908cc` clears
**movementTrace.startSolid** at native `this+0xf0`; the separate ground trace at `0x11c`, including
its `startSolid` at `0x128`, remains unchanged. It does not perform common facing, spawn placement,
default-resource restoration, spawn-record clearing, or all of the common path/configuration resets.

`Lamper_UpdatePerception` (`0x00090ce0`) recomputes on every call: living state, player not
hidden/FPS, and distance below range. Every rejection clears visibility; there is no latch, facing,
healing, darkness, or BSP test. `Lamper_UpdateIdle` (`0x000908d8`) updates perception, checks player
attack, and attacks when the common selector returns positive.

`Lamper_BeginAttack` (`0x00090978`) resembles common entry but does not face the player.
`Lamper_TestAttackHit` (`0x00090b5c`) tests a point at `position` **lowered** by half its local Y height:
copies `position` to stack `Vec3` (`0x90c0c`), computes `halfHeight = (localBounds.maximum.y (+0x28) -
localBounds.minimum.y (+0x1c)) >> 1` (`FixedShiftRight` `0x90c34`), and applies
`Fixed_SubtractAssign` to `point.y` at `0x90c4c` (`point.y = position.y - halfHeight`, not `+ halfHeight`).
It then calls virtual slot `0x6c` on `player` (`0x90c90` -> `Creature_IsWithinRadius` `0x00077a18`, direct
slot target in Player vtable `0x13db30`) with receiver `player` and `r1 = point`; `Creature_IsWithinRadius`
reads `hitDistance` from the adjacent word at `center+0x0c` (so `hitDistance` passed as second C++ argument
by portable `player->IsWithinRadius(point, hitDistance)` supplies that word), then latches and damages once.
State time is sign-extended, but both attack
window limits are **zero-extended** by `ldrh` at `0x00090bb0` and `0x00090bd8`; the inclusive upper
limit therefore spans 0–65535 rather than a signed-short range. The temporary's fourth word receives
`hitDistance` at `0x00090c68`; the radius query reads that word at `center+0x0c`, rather than using a
third register argument or testing point containment.

`Lamper_ReceivePlayerAttack` (`0x00090a40`) temporarily enables collision only around
`Player_GetAttackDamage`, then disables it again. Any nonzero hit subtracts health and calls `Die`
unconditionally, even if health remains positive. It does not use common hurt recovery or set the
common eight-frame cooldown. `Lamper_Damage` (`0x00090da4`) instead calls common damage and then
clears blood-splat life at native `Enemy+0x758`.

## Weed

Weed also has no fields beyond `Enemy`.

`Weed_UpdatePerception` (`0x00091558`) is range-only but latched: once acquired, visibility remains
set. New acquisition requires a living enemy, player not hidden/FPS, and distance below range. It
omits common healing, facing, darkness, and BSP tests.

`Weed_ReceivePlayerAttack` (`0x00091614`) is a separate inline damage path. Rejected or fatal hits
perform no RNG draw. After a nonfatal hit, exactly one `Random() % 1000` draw selects hurt when the
remainder is greater than `knockbackChance`, or knockback when it is less than or equal to that
chance. The common tail sets direction/velocity and hit cooldown 8 after either hurt, knockback, or
death. This differs from common damage's modulus 250 and does not trigger blood. `Weed_Damage`
(`0x00091910`) calls common damage and then clears blood life at `0x758`.

The Ghidra `EnemyBloodSplatLayout` records the confirmed resource-manager and life fields at
relative offsets 0 and 4; the remaining 108 bytes stay opaque. Its placement makes life native
`Enemy+0x758`, distinct from `knockbackPending` at `0x7f4`.

## Verification

Verification: [`test_game_enemy.cpp`](../../Reversed_Game/tests/test_game_enemy.cpp); native evidence and dispositions: [P14](../status/parity/P14.md); current matrix: [recorded baseline](../status/human_validation.md#recorded-reproduction-baseline).

## Parity native behavior

These scoped native-behavior records belong to the parity rows in `../status/parity/P14.md`. Dispositions and tests are not repeated here.

| ID | Scoped native behavior and branches |
|---|---|
| <a id="p14-w01"></a>**P14-W01** | Type 10/unit type 20, one HP, ATK 5, reward 1 and remaining common constructor stores match. Animation IDs 190–195 preserve empty slot 4; sound IDs 83–87 follow reserved slot 0. Destructors add no variant resource behavior. |
| <a id="p14-w02"></a>**P14-W02** | Common spawn first, clear path byte, then exactly three draws in speed/scale/colour order. Speed base `0x3333`, scale base `0x10000`, X/Z scale only; colour thresholds 11000/19000 are strict signed `bgt` branches. Texture helper `0x10dd0` iterates every object/material 0 without RNG. |
| <a id="p14-w03"></a>**P14-W03** | Common update first; paused returns. Otherwise path starts true and rejects Y difference >`0x50000`, start-solid BSP trace, or signed count >0 from bucket 0 then bucket 2. Expanded bounds use player bounds behind player along forward by enemy/player half-width sum minus one; both queries exclude self. Getter reads byte `+0x83c`. |
| <a id="p14-w04"></a>**P14-W04** | Alert writes `strh 0` to `waitTimer` (`+0x7e0`, not cooldown) when `playerDistance <= attackRange` (`+0x710`) and `+0x83c` path-clear byte is nonzero, then always calls common alert. Selection rejects stopped/scripted movement/non-alert/blocked/range, returns -1 only for signed cooldown >0 and does no BSP check. Begin sets KeepDirection and clears StepOffset/UseMoveSlide. Hit query latches only when the last query result is player and does not damage. |
| <a id="p14-w05"></a>**P14-W05** | Accepted player hit resets motion/physics and returns. Signed 16-bit time increments; exactly 14 performs jump and returns. Before landing clamp `0x12c0`; hit assigns backward X/Z and damages; landing requires time>14, Y velocity<=0 and ground trace, assigns `0x13ec` once and increments count. Finished animation restores idle/cooldown without resetting state time. |
| <a id="p14-w06"></a>**P14-W06** | Common death first; every finished-animation update subtracts `0x1999` from Y and clears SlideMovement; exact signed-short countdown zero removes through manager. |
| <a id="p14-g01"></a>**P14-G01** | Both constructors have identical type/configuration stores and set only proximityVoice `+0x840` to -1. Neither initializes proximitySound `+0x83c`; sound loading stores separate index-50 resource there after common slots 45–49. |
| <a id="p14-g02"></a>**P14-G02** | Submission body is empty; receive always returns false without querying player damage. |
| <a id="p14-g03"></a>**P14-G03** | Common spawn, then overwrite proximity voice with -1. No independent-voice stop precedes the overwrite; common spawn stops only the base VisUnit voice directly. |
| <a id="p14-g04"></a>**P14-G04** | State>15 stops only proximity and returns. Otherwise copy player local bounds and force X/Z ±one before common update. Fade/pause preserve old presentation. Distance<=`0xa0000` Twist 2 leaves voice alone; <=`0x140000` Twist 1 starts loop only at voice -1; farther selects default and stops. |
| <a id="p14-g05"></a>**P14-G05** | Increment 16-bit time, virtual common hit test without ReceivePlayerAttack, and at exactly 20 reset time/start interval/enter idle without selecting idle animation. |
| <a id="p14-g06"></a>**P14-G06** | Stop proximity handle if not -1 then direct common VisUnit stop. Pause rising edge stops proximity before common Enemy navigation; other edges do not. |
| <a id="p14-l01"></a>**P14-L01** | Type 4/unit type 14, one HP, ATK 15, nonpositional audio and common configuration match. IDs 110–115 and 52–56 match native strides; destructors add nothing. |
| <a id="p14-l02"></a>**P14-L02** | Custom spawn resets listed core state without common spawn. Final `str [this,#0xf0]` clears **movementTrace.startSolid**, not groundTrace `+0x128`; ground trace remains unchanged.  |
| <a id="p14-l03"></a>**P14-L03** | Perception recomputes alive/not-hidden-or-FPS/strict distance<range and clears on every rejection. Idle orders perception, ReceivePlayerAttack, positive SelectAttack then BeginAttack. Begin is common entry without facing, slot 3 nonlooping and sound 3. |
| <a id="p14-l04"></a>**P14-L04** | State time uses `ldrsh`, but both inclusive window limits use `ldrh` zero extension. Center is `position` minus half local Y height (`point.y = position.y - halfHeight`, `Fixed_SubtractAssign` `0x90c4c`, not plus); virtual slot `0x6c` on `player` performs `Creature_IsWithinRadius`, with `hitDistance` stored at `center+0xc` (`0x90c68`). Latch/damage once. |
| <a id="p14-l05"></a>**P14-L05** | Collision enabled only around damage query then always disabled. Any nonzero damage wraps health subtraction and calls Die unconditionally, even with positive remaining health; no common eight-frame cooldown. Damage forwards common then clears blood life `+0x758`. |
| <a id="p14-v01"></a>**P14-V01** | Type 5/unit type 15, 80 HP, ATK 15, chance 500, speeds/delays/range and resource IDs 116–121/58–62 match. Destructors add nothing. |
| <a id="p14-v02"></a>**P14-V02** | Existing visible latch returns true before every other test. New acquisition requires alive/not-hidden-or-FPS/strict distance<range; rejection does not explicitly clear an already zero field. |
| <a id="p14-v03"></a>**P14-V03** | Rejected and fatal hits draw nothing. Nonfatal hit draws exactly once; remainder>chance hurts, remainder<=chance knockbacks. Common tail after all damage outcomes resets time, faces player, assigns backward velocity and cooldown 8; no blood. |
| <a id="p14-v04"></a>**P14-V04** | Common Damage then clear blood life `+0x758`, not pending knockback `+0x7f4`. |
| <a id="p14-c01"></a>**P14-C01** | Spawn placement trace is copied to this+`0xe4` (**movementTrace**); +`0xf0` controls endpoint snapping and is cleared at the end. Separate groundTrace +`0x11c`/`+0x128` is untouched. Portable used groundTrace for placement, snapping and final clear. |
| <a id="p14-c02"></a>**P14-C02** | Same signed-stateTime versus zero-extended 16-bit limits as Lamper. Portable direct signed-short promotion diverged for high-bit limits. Native returns Boolean byte, not signed char. |
| <a id="p14-x01"></a>**P14-X01** | Native sizes `0x840`/`0x844`/`0x83c`/`0x83c`, types 10/3/4/5 and every vtable difference through `0xc4` map to a portable override or common inherited method. No hidden SetAnimation/indexed or resource override exists. |
| <a id="p14-r01"></a>**P14-R01** | Little-endian counts/records yield two type-4 Lampers on map 1008 and one type-5 Weed on map 2001, both with zero waypoints. These are real shipped spawn scenarios, not inferred from class names or docs. |
