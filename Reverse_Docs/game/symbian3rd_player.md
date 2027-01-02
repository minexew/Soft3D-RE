# Symbian3rd player, sword, and 20 player states

**Covers:** Symbian3rd player, sword, and 20 player states.
**Read when:** working on this format, subsystem, analysis, or its native evidence.
**Read instead:** `../README.md` for navigation; `../conventions.md` for shared evidence and status rules.


## Scope and evidence

This document records the recovery of `Player`, `Sword`, and `PlayerStateSet`. The authority is the
ARMv5 Symbian 3rd binary, not the leaked early script sources. Native addressing follows `../conventions.md`.

The portable implementation is in `Reversed_Game/src/game/Player.*`, `PlayerStates.cpp`, and
`Sword.*`. It uses generic `Creature`, `StateMachine`, `CameraSpot`, `Object`, `GunFire`, physics,
render queues, and resource managers. Common enemy AI behind `CombatTarget` and every concrete
variant override are implemented. `Pushable` and concrete HUD/QTE drawing are also implemented.

## Native object layout

`Player_Ctor` is `0x0003867c` (alternate constructor `0x00038234`). Its arguments are resources,
renderer, BSP, scene, audio, and state set. The native player is **0xf44 bytes**:

```text
0x0000  Creature                         0x6f0 bytes
0x06f0  StateMachine<Player>             0x14 bytes
0x0704  CameraSpot                       0x08 bytes
0x070c  player-specific fields
0x0aa4  embedded GunFire                 0x44 bytes
0x0f44  end
```

The player creates a **0x27c-byte** `Sword` at `0x00027420`. `Sword` derives from `GameUnit` and has
a secondary `Renderable` base at `0x54`, unit type 7, five model slots and five shadow slots at
`0xa0`/`0xb4`, current object pointers at `0xc8`/`0xcc`, signed 16-bit type at `0xd0`, current
animation at `0xd4`, completion at `0xd8`, four interleaved `{first, second}` morph-history pairs
at `0xdc` with a 24-byte stride, and 16 animation pointers per weapon type at `0x13c`.
Both constructors initialize the signed history index to -1; `Sword_Reset` instead writes zero.

Important player fields are:

| Offset | Recovered meaning |
|---:|---|
| `0x6b4` | Inherited navigation/movement speed; adult `0xcccc`, young `0x8000`. |
| `0x6c4` | Inherited navigation-enabled flag. |
| `0x6d0` | Active script navigation flag; suppresses direct movement input. |
| `0x70c`, `0x710` | Item-use and secondary statistic counters. |
| `0x714`, `0x718` | Play time and death count. |
| `0x724`, `0x728` | Sixteen-frame counter and heal-to-full request. |
| `0x72c` | Young-Ken model flag. |
| `0x730`, `0x734`, `0x738` | HP, maximum HP, and danger/melee word `maxHealth/3` (33 at default `maxHealth` 100). `Player_Reset` (`0x000393f0`–`0x00039404`) sets `+0x738` once; damage, healing, and load do not rewrite it. Portable field `Player::healthThirds` (`GetDangerHealthThreshold()`). It aliases melee word index 2 and is the HUD danger threshold. |
| `0x73c`–`0x750` | Melee flat-table words 3–8: `10, 20, 20, 40, 20, 50` written in `Player_Reset` (`0x3916c`–`0x391a8`). |
| `0x754`–`0x783`, `0x784`–`0x78c` | 12-word gun damage table (`{27,27,15,15}, {40,40,20,20}, {60,60,30,30}`) and three gun distance thresholds (`0x140000`, `0x280000`, `0x3c0000`), initialized in `Player_Reset`. |
| `0x790`, `0x794` | Gun experience and level; level-up thresholds at `0x798`/`0x79c` are 50/100. |
| `0x7a0`–`0x7a8` | Current action, animation direction, and loop flag. |
| `0x7ac`, `0x7b0`, `0x7b4` | Control map, scene, and sword. |
| `0x7b8`–`0x7c4` | Hurt 1/2/3/4 requests. |
| `0x7c8`, `0x7cc` | Animated-death selector and death state: 0 alive, 1 dying, 2 death-anim complete (Ink), 3 game-over input. |
| `0x7d0`–`0x7d8` | Attacker, knockback speed, and initial knockback velocity. |
| `0x7e4`, `0x7e8` | Shared state timer and counter. |
| `0x7ec` | Automatically selected melee target. |
| `0x7f8`, `0x7fc`, `0x800` | Attack phase, gun-attack flag, and attack-input disable word. |
| `0x804`, `0x808`–`0x820` | Target range and per-weapon attack blend values. |
| `0x824` | Eighty animation pointers: 16 actions for each of five player/weapon types. |
| `0x964`–`0x96c` | Default stand/run/hurt-2 resources used when restoring adult mode. |
| `0x970`, `0x97c` | Cached camera forward and right vectors. |
| `0x988`–`0x9bc` | Push flag, original/combined bounds, and push target. |
| `0x9c0`–`0x9d4` | QTE delay, duration, required hits, current hits, key, and result. |
| `0x9dc`, `0x9e0`, `0x9e4` | Presentation visibility, FPS, and hidden flags. |
| `0x9e8`–`0xa0c` | Hide mask, return position, camera direction, return-to-FPS flag, and angular limits. |
| `0xa10` | External velocity added after state movement. |
| `0xaa0` | Last used item returned by script. |
| `0xae8`, `0xb0c` | Nine current and nine day-start inventory slots. |
| `0xb30` | Day-start health-pack count. |
| `0xb34`, `0xd34` | 128 current and 128 day-start note slots. |
| `0xf34`, `0xf38` | Selected note and inventory slots. |
| `0xf3c`, `0xf40` | Primary and secondary gun targets. |

The Ghidra `Player` and `Sword` structures contain these fields and explicit padding. The attack
arrays overlap other fields in native code; the documentation below gives the actual consumers
rather than pretending the object has a modern separated layout.

## State registration and common transitions

`PlayerStateSet` is 0x4f4 bytes: a vptr, 256 registration pointers, and 20 embedded 12-byte states.
`PlayerStateSet_InitializeStates` (`0x00032c50`) registers:

| ID | Class | Enter | Exit | Update | Register |
|---:|---|---:|---:|---:|---:|
| 0 | `CStand` | `0x32dfc` | `0x32e30` | `0x32e50` | shared `State_Player_Register` `0x36f14` |
| 1 | `CRun` | `0x330c8` | `0x33120` | `0x3315c` | `0x36ec4` |
| 2 | `CAttackA1` | `0x33660` | `0x336f4` | `0x33728` | `0x36e74` |
| 3 | `CAttackA2` | `0x33868` | `0x33990` | `0x339fc` | `0x36e24` |
| 4 | `CAttackA3` | `0x33bd0` | `0x33c4c` | `0x33ca8` | `0x36dd4` |
| 5 | `CAttackB1` | `0x33de8` | `0x33e80` | `0x33eb4` | `0x36d84` |
| 6 | `CAttackB2` | `0x33ff4` | `0x340fc` | `0x34168` | `0x36d34` |
| 7 | `CAttackB3` | `0x3433c` | `0x343b8` | `0x34414` | `0x36ce4` |
| 8 | `CAttackC1` | `0x34554` | `0x34620` | `0x34660` | `0x36c94` |
| 9 | `CAttackC2` | `0x347f4` | `0x348a8` | `0x348fc` | `0x36c44` |
| 10 | `CAttackC3` | `0x34abc` | `0x34b78` | `0x34be0` | `0x36bf4` |
| 11 | `CHurt` | `0x34d20` | `0x34de8` | `0x34e30` | `0x36ba4` |
| 12 | `CHurt2` | `0x34f70` | `0x34ffc` | `0x35064` | `0x36b54` |
| 13 | `CHurt3` | `0x350c8` | `0x351f8` | `0x3524c` | `0x36b04` |
| 14 | `CHurt4` | `0x35380` | `0x35408` | `0x35470` | `0x36ab4` |
| 15 | `CDie` | `0x355ac` | `0x3566c` | `0x356d8` | `0x36a64` |
| 16 | `CPush` | `0x357c8` | `0x35e14` | `0x35e88` | `0x36a14` |
| 17 | `CQTE` | `0x36090` | `0x36110` | `0x36158` | `0x369c4` |
| 18 | `CHide` | `0x3647c` | `0x3659c` | `0x36670` | `0x36974` |
| 19 | `CFPS` | `0x36734` | `0x3684c` | `0x368c4` | `0x36924` |

Every native state body was checked independently, including duplicate-looking A/B
implementations. Portable macros share only instruction-verified common behavior; inherited base
registration is not a claim that the native binary lacked a duplicate compiled body. Registration
only stores the borrowed pointer and sets enabled. The generic machine preserves child-first
enter/transition order and outer-first exit order.

The usual interrupt priority is death, hurt 1, hurt 2, hurt 3, hurt 4. `CHurt2` and `CHurt3` wait
for animation completion without testing even death in their own update bodies. `CHurt4` has its
own 24-frame countdown and omits a redundant self-transition. `CPush` likewise has no death/hurt
checks; `CQTE` checks death only; `CHide` and `CFPS` do not interrupt for damage. `CDie` never leaves
through its update callback. These are intentional asymmetries covered by a direct per-state matrix,
not candidates for a uniform interruption policy.

## Movement and ordinary states

`Player_Update` (`0x0003b4a4`) handles healing and play time first. The play-time word advances
every 16 player updates. Its increment, the frame counter, and the kill/death statistics use native
wrapping 32-bit arithmetic (`0x0003b4e4`, `0x0003b514`, `0x00075664`, and `0x0003c14c`).
Navigation-only mode zeros velocity and skips normal state/physics updates. Otherwise it polls the
state machine, adds external velocity, runs `PhysicUnit_Update`, synchronizes the sword's
position/right/up/forward, updates hit history, and refreshes gun targets.

`Player_NavigateTo` (`0x00038ffc`) always passes the player's navigation speed to the Creature
helper at `0x00039050`; it has no radius parameter and incoming r2 is unused. The portable override
retains an unnamed radius only for generic interface compatibility. Script command 122 supplies only
XYZ (`0x00067cb0`). Active navigation sets shared `Creature` mode word `+0x6d0` (`Player` `moveMode`) to
`1` when it is `0`, and clears `0` on arrival (both `Player_NavigateTo` and `Creature_NavigateTo`).
`Player_UpdateMovement` returns early while `+0x6d0 != 0`; `Creature_SetNavigationEnabled(true)` also
clears `+0x6d0`, so `Player_SetNavigationEnabled` (`0x0003cbbc`, which calls the base setter first)
cancels active scripted navigation on pause entry rather than letting it resume after unpause.

`Player_UpdateMovement` (`0x00039860`) uses camera forward/right and the real control map. Outside
FPS mode, cached camera axes refresh on action **first-down** edges or camera-instant state, not on
every held-down frame:

- Actions 1/2 move forward/backward; actions 3/4 strafe in non-FPS modes.
- In first-person mode, actions 3/4 stop movement and leave camera look to the controller.
- Forward is flattened in Y. If camera alignment with world up exceeds `0xe666`, the original
  cross/blend calculation uses `(alignment - 0xe666) * 0xa0000`.
- If both X and Z are `<= 0x4000` using signed comparisons, both are shifted left eight bits before
  normalization.
- The vector is scaled by navigation speed; X/Z below absolute `0x28f` become zero.

`CStand` selects action 0, looped. `CRun` selects action 1, sets physics step-offset bit `0x10`, and
loops sound 21 (`c_ken_run`); exit clears the bit and stops the sound. Either state enters run on
horizontal velocity or nonzero yaw velocity. With a weapon and attacks enabled, action 5 click
selects `A1`, except type 4 selects `C1`; action 5 press selects `B1`, except type 3 selects `C1`.

`CRun` also queries thing bucket 2 using the current collision bounds expanded by `0xfd70`: minimum
X/Z decrease and maximum X/Z increase. Exactly one hit of type `0x1d` is cached immediately at
manager `+0x08` (`0x000334d0`–`0x000334dc`), even if a later check rejects the push. Push enabled,
X or Z displacement below `0x20000`, and a dot product between normalized **velocity** and normalized
target displacement greater than `0x9999` then select `CPush` and store the player target. The
direction input is velocity, not `GetForward`; `test_game_player.cpp` checks both axes and the
rejected-alignment cache side effect through real mapped input.

## Attacks and damage

Actions map directly into the per-type animation table:

| State | Action | Next state and special behavior |
|---|---:|---|
| `A1` | 2 | Select/face target, non-looping; finished → `A2`. |
| `A2` | 3 | Phase 1, hit active/history -1, timer 1, counter 0; third finished poll → `A3`. |
| `A3` | 4 | Finished → stand. |
| `B1` | 5 | Same target selection; finished → `B2`. |
| `B2` | 6 | Phase 2, with A2's hit-window timing; third finished poll → `B3`. |
| `B3` | 7 | Finished → stand. |
| `C1` | 5 | Type 3 exits to stand when action 5 is up on both bindings; otherwise finished → `C2`. |
| `C2` | 6 | Phase 2 on entry, gunfire one frame, sound 24; third finished poll → `C3`. |
| `C3` | 7 | Finished → stand. |

`A2`/`B2` disable simple movement and enable keep-direction/step-offset. A positive counter disables
sword hits and clears the attack phase. The first completed update with timer 1 clears timer and
counter; subsequent completed updates increment the counter. This is intentionally three update
calls after completion, not a direct transition. B2's phase-2 store is at `0x00034020`; unlike A2,
B2 has no type-3 sound branch (`0x000340ac`–`0x000340f4`).

Type-3 level-2 attacks set player and weapon animation speed to `0x1c2`. Sounds are weapon 1 → 22,
weapon 2 in A2/B2 and weapon 3 only in A2 → 23, gun `C2` → 24, hurt → 25, death → 26. The
original decompiler sometimes shows a sound's `this` as the weapon index; disassembly confirms that
the player is the receiver.

Ordinary melee damage (`Player_GetAttackDamage` `0x0003bd80`, load at `0x0003c048`–`0x0003c078`) is
read from `0x730 + 4 * (2 * type + attackPhase)` with no index clamp after
`IsBoundsInside(sword.hitBounds)` passes. Weapon-3 phase 2 and weapon-4 phase 2 branch to their
special handlers before this load, so melee word indices 10 and above are not reached through melee:

| Type | Phase 0 | Phase 1 | Phase 2 |
|---|---:|---:|---:|
| 0 unarmed | current HP (`+0x730`) | maximum HP (`+0x734`) | `+0x738` (`maxHealth/3`, 33) |
| 1 knife | `+0x738` (`+0x730` word 2 aliasing, 33) | 10 | 20 |
| 2 sword | 20 | 20 | 40 |
| 3 musket | 40 | 20 | gun branch (`gunTargets` sum) |
| 4 special | 50 | 27 | weapon-4 segment branch (125 or 0) |

The `type=1, phase=0` aliasing of word 2 (`+0x738`, equal to word 2 of `type=0, phase=2`) is original
behavior, not a documentation mistake. Melee deliberately invokes the
target's **bounds-query** virtual with the full `sword.hitBounds`; testing only its minimum corner
loses valid intersections. Nonpositive damage with no attacker returns without changing health or
state (`0x0003c0d0`–`0x0003c0e0`). `Player_DamageFrom` checks only the healing flag at
`0x0003b9d8`; young mode does not grant immunity. All three damage paths use wrapping 32-bit
subtraction before a signed death test. In particular, `DamageHurt2` subtracts 30 at `0x0003d070`
and `DamageHurt3` subtracts the clamped attack at `0x0003d148`; an initial `INT32_MIN` therefore
wraps positive and survives. Portable wrapping helpers reproduce the ARM result without signed-
overflow undefined behavior.

Target selection (`Player_SelectAttackTarget`, `0x0003ba0c`) uses range `0xf0000`, or `0x270f0000`
when weapon > 2 and `gunAttackActive != 0` (`0x0003ba34`–`0x0003ba50`), regardless of gun level. It
rejects BSP occlusion and targets outside the forward cone and faces the nearest accepted enemy.
Native LOS traces here (`0x0003bc18`), in `Player_IsGunTarget` (`0x0003dae8`), and in weapon-4 phase-2
damage (`0x0003bf44`) call `Bsp_TracePerceptionLine` (`0x0001eb60`) and test word `result+0xc == 0`;
portable calls `bsp->TracePerceptionLine` at all three sites (`Player::SelectAttackTarget`,
`Player::SelectGunTarget`, `Player::GetAttackDamage`), matching native solid-leaf traversal rather than
physics brush clipping (`P15-K03` corrected, `../formats/sbp_format.md#collision-trace-entry-points`).
Enemy states 16/17 and dying state 15 are excluded. Gun-target refresh at `0x0003db24` filters `Enemy_IsRemoved` (states 16/17) in its outer loop and then
calls `Player_IsGunTarget` (`0x0003d984`). That function requires weapon 3 and `attackPhase == 2`, calls
slot `0x68` `IsSegmentInside(position, far)` with `far = position + forward * (2 * nPlayerDistance)` at
`0x0003da60`, and requires a clear BSP trace from `position` to `position + forward * nPlayerDistance`
(`0x0003da90`–`0x0003daec`). `IsSegmentInside` dispatches to `Enemy_QuerySegment` (`0x00072208`), which
rejects `nState >= 15` and disabled collision; consequently dying state-15 targets never enter
`gunTargets` despite passing the outer loop's filter. `SelectGunTarget` runs at the end of `Player_Update`
on the C2-entry frame (`attackPhase` is set to 2 by `CAttackC2::Enter`, and `C2_Update` clears it on frame
T+1 before `UpdateGunTargets` runs again); `Player_Update` precedes unit updates, so `Lord` polls the
fresh `gunTargets` on frame T while `attackPhase` is still 2.

Gun phase 2 maintains two targets (nearest in slot 0; slot 1 requires `gunLevel > 0`). Damage uses target
distance against signed strict-`<` thresholds `0x140000` (20), `0x280000` (40), and `0x3c0000` (60) units
in `Player_GetGunDamage` (`0x0003d890`). The fallback column (column 3) is used when no tier matched or
the matched entry's damage was 0 (`0x0003d944`):

| Level | Tier 0 | Tier 1 | Tier 2 | Fallback |
|---|---:|---:|---:|---:|
| 0 | 27 | 27 | 15 | 15 |
| 1 | 40 | 40 | 20 | 20 |
| 2 | 60 | 60 | 30 | 30 |

Special type 4 phase 2 instead returns 125 after its range and BSP checks. Its virtual slot `0x68`
is `Creature_IsSegmentInside`, testing the raised player position against a forward endpoint scaled
by twice the target distance; it is not the radius query used by the Lamper. The trace endpoint is
scaled by distance minus one before the BSP check.

`Player_AddGunExperience` (`0x0003dd1c`) skips progression when the extra-weapon unlock disables it.
At 50 and 100 it plays sound 142 and presents tutorial IDs 41 and 42 for 64 frames. Two upgrades can
be observed through the same entry point; the second check follows the first immediately. Common
`Enemy_Die` increments `killCount` through `NotifyEnemyKilled`, then selects death animation/sound,
countdown and state before calling `AddGunExperience` at native `0x000756e0`; Sam uses the same reward
ordering at `0x0001446c`. Lord and BullyDay3 have no native gun-experience call. The portable helper
therefore increments only the kill counter rather than combining a reward at entry.
`Player::DamageFrom` respects the healing state of the used item, so healing use suppresses the
incoming damage path tested by enemy perception/combat.

## Sword and gunfire

`Sword_Ctor` (`0x00027420`) initializes hit bounds to inverted/empty extrema, not a zero box. This
prevents spurious hits while no attack is active; map-unit regression tests prepare a real weapon
and use computed bounds. `Sword_SetAnimation` (`0x000288c0`) indexes `(type * 16 + action)` in the
80-entry table, applies direction/loop/time to model and shadow, copies primary bounds, and clears
completion. `Sword_Update` updates the primary transform, copies its matrix to the shadow, and
rebuilds hit bounds. `Sword_PostUpdate` advances both animations and records primary completion.

`Sword_LoadModel` (`0x00028244`) deliberately discards primary and shadow `Object_Load` results. It
propagates primary material failure, attempts the shadow only after material success, and otherwise
returns zero; its native null-primary branch returns `S3D_FILE`. `Player_PrepareWeaponModel`
(`0x0003b370`) gates only Sword animation loading on this result. Day preparation ignores the result
and still calls `Player_LoadWeaponAnimations`, whose type-3/4 branches load gunfire textures at
`0x0003a8d8`/`0x0003aa94`. Portable allocation exceptions and type guards are safety boundaries,
not native error-return claims.

Hit reconstruction (`0x000289c8`) samples morph targets 0 and 1 in model space and transforms them
by the model matrix. On a changed first point it computes normalized `(first - previousFirst) * 10`,
expands current bounds by both points and the indexed history pair, advances the signed history
index, clamps it to 3, shifts history, and stores the new pair. An unchanged first point leaves the
reset bounds empty for that update. Inactive hits decrement the index and clamp at -1.

`Sword_SubmitRenderables` (`0x000287e4`) refreshes frustum visibility and rejects a culled primary
before computing depth; it submits primary to queue 3 and shadow to queue 2. Player submission
suppresses the model in FPS/hide, suppresses sword animation/submission during push and hurt 2/4,
copies object intensity and shadow transform, and submits gunfire in queue 5 when frames remain.
The muzzle position is sword morph target 0. `C2` sets one remaining frame without sampling a new
position at entry (`0x00034894`–`0x0003489c`).

The exact animation-table consumers are preserved. For example, sword type 1 actions 0–9 use fixed
names 44–53, type 2 uses 54–63, type 3 uses 68–77, and type 4 uses 79/80, 81–84, and 86 in its
populated slots. Player type 1 uses stand/run/hurt/death/push from the base set and knife attacks
5–10; type 2 uses sword resources 11–20; type 3 uses gun resources 25–35.

Lord and BullyDay5 use different special-resource functions. Lord's `Player_LoadSpecialAnimations`
(`0x0003b0b8`) always loads base-player action 12/name 34. With event 1002 clear it loads player
type 3 action 12/name 34 and sword type 3 action 12/name 77 (`Sword+0x22c`); with the event set it loads
player type 4 action 12/name 40 and sword type 4 action 12/name 85 (`Sword+0x26c` at `0x0003b17c`). BullyDay5's
`Player_SelectSpecialAnimation` (`0x0003b1dc`) instead loads player type 3/4 action 12/name 36 and
copies the corresponding existing sword stand to action 12, without writing base action 12.
The distinct Day3 helper `Player_LoadQteAnimations` (`0x0003af98`) fills all four type-2 player
actions 12–15 from names 21–24 and calls the sword's type-2 QTE loader for names 64–67. Portable
`Player::LoadBullyQteAnimations` implements that path. See `symbian3rd_maidbully.md`.

## Hurt, death, push, QTE, hide, and FPS

- `CHurt`: faces the attacker if non-null, action 8, sound 25, clears its request on entry, and
  returns to stand when finished.
- `CHurt2`: action 11, sound 25, restore-X/Y/Z flags; exit clears the request. Its update only waits
  for completion.
- `CHurt3`: action 12, initial velocity `-forward * knockbackSpeed`. For the first four updates it
  adds `forward * 0x4000`; negative dot with initial knockback stops movement early. Completion
  returns to stand.
- `CHurt4`: looping action 12, 24-frame timer, movement still accepted. Death and hurt 1/2/3
  interrupts retain their priority.
- `CDie`: with animation enabled chooses action 11 when hurt 2 is pending and action 9 otherwise,
  plays sound 26. Completion sets death state 2 and clears the presentation shader. The hurt-2 path
  instead waits for exact animation time `0x1518`, then pauses all player objects and completes.
  Nonanimated death completes immediately. Scene post-update (`0x2e634`) runs Ink while `deathState` is
  2, sets `deathState = 3` on timeout/click or Ink completion, and in state 3 draws SDT `7/3` (`0x2e7b8`)
  and handles restart (`Number6`/`Accept`) and menu return (`SoftRight`/`Number9`) before zeroing
  `deathState`.
- `CPush`: action 10, keep-direction, computes a side position and expands player bounds to include
  the target, plays the target push sound, attaches the pusher, and disables target collision. Exit
  detaches and re-enables collision but **does not restore the enlarged player bounds**. While
  completed, no movement/turning exits to stand; movement away from forward exits to run; aligned
  movement restores the push animation and uses forward * speed * `0x4000`.
- `CQTE`: clears slide and sets restore-X/Y/Z. Entry copies delay/duration/required hits and sets
  result -1. After delay, key is `((Random_Next() % 1024) >> 8) + 1` at
  `0x0003621c`–`0x00036248`, not `%4+1`; single-hit mode uses UI mode 0 and mash mode 2. A wrong
  click fails single-hit immediately; the correct click succeeds it. Mash mode compares hits with
  the requirement at timeout. Result remains 0/1 and does not automatically select stand. Seed 0
  produces key 1, while seed `0x12345678` produces key 4 in the directed tests.
- `CHide`: freezes the camera, enters limited first-person mode, activates the optional mask, hides
  the model, and clears slide while setting restore-X/Y/Z. Action 5 or 7 click clears input and
  returns to stand or FPS. Exit restores position and visibility, unfreezes the camera, and disables
  the mask. `HideTrigger_EnterHide`, not this callback, clears the trigger's dialog-active latch;
  see `symbian3rd_triggers.md`. Native hiding uses mode 6's free-look callback, which does not write
  right/forward object axes; CameraSpot setters retain their stored axis lengths. The corrected
  portable callback dispatch therefore leaves Ken with nonzero model bounds immediately after an idle
  wardrobe exit. Exit itself does not restore object axes.
- `CFPS`: enters locked first-person mode with limits `0x9999`/`0xcccc`, hides the player, disables
  vertical camera panning, and changes local Y bounds to `[-0x10000, +0x10000]`. Up consequently
  moves forward without pitching the vent camera. Movement speed is multiplied by `0x4ccc`. Exit
  restores the model's original primary bounds and presentation visibility. Its native store at
  `0x00036890` also clears `fpsActive`; therefore `StateMachine_Reset` can clear an actively running
  FPS state before `Scene_FinishMapLoad` tests the field.

`Player_Reset` (`0x00039084`) clears both navigation-enabled and active script navigation. Its loop
at `0x000394ac`–`0x000394e8` clears current inventory slots 1–8 while preserving slot 0, notes, and
day-start arrays. Neither Reset nor `ResetAll` writes selected-note/item indices; both native
constructors initialize those to -1 (`0x00038908`–`0x0003891c`, duplicated at
`0x000384c4`–`0x000384d4`). Navigation-only
`Player_Update` does not clear `pushing` (`0x0003b53c`–`0x0003b56c`), including simultaneous
push/hurt/navigation states.

`Player_ResetForMap` (`0x000395dc`) resets transient navigation/combat/QTE/death state but does not
store health, maximum health, generic `GameUnit` visibility, FPS/hide-return state, or the debug
healing flag. Its explicit presentation-visible write is independent of generic visibility. It also
calls `Creature_SetNavigationEnabled(false)` (clears `+0x6c4` and `+0x6d0` shared mode), stores `0`
to `+0x6d0`, and clears only the two path-node pointers (`+0x6b8`/`+0x6bc` at `0x39710`/`0x39718`),
leaving `reachedCurrentPathNode` (`+0x6c0`) unchanged; portable `Player::ResetForMap` uses
`ResetNavigationPathNodes()` accordingly.
`Scene_LoadNextLevel` (`0x0002c900`) is the separate path that directly clears `fpsActive` and
`hideReturnFPS` before queuing the next episode. Saved-FPS restoration remains persistence scope.

## Inventory and saved state

Nine ordinary slots hold IDs below 1001; 128 note slots hold larger IDs. Item 1 is special: it
occupies slot zero, increments the manager's health-pack count, and recursively reinserts displaced
slot-zero content. That live count is item runtime word 1 at native manager `0x15c3c`, serialized with
manager content; Player `0xb30` remains the separate day-start snapshot (see
[save schema](symbian3rd_savegame.md#manager-content)). Other items use the first empty slot. Pickup sound is index
141. Adding items
updates model/document/photo unlocks through the existing configuration owner. Native unlock words
are at document/photo record `+8`: IDs 1001 and 2001 select indices 1, so the formulas are
`itemId - 1000` and `itemId - 2000` (`0x0003c328` and `0x0003c360`).

`Player_UseItem` (`0x0003c76c`) uses a health pack when health is not exactly max HP, increments
its item-use statistic, and adds `maxHP ASR 1` with 32-bit wrapping. Only a signed result above max
HP is then clamped (`0x0003c7ec`–`0x0003c830`); wrapped negative health is not repaired. It decrements
the live pack count and removes/compacts the slot when the count is nonpositive. Other items return
result 2 and set `usedItem` only when an overlapping enabled `ItemTrigger` accepts the ID. Native
has no slot bounds check; the portable slot guard is a deliberate safety difference.
The player clears its transient trigger-registration list in both `Player_Update` branches; this
list at native `0xa1c`/`0xa20` is distinct from the persistent item-use statistic at `0x70c`.
Ordinary health-pack success returns 1. Directional combination consumes both inputs and adds the
result. Compaction preserves slot zero and reinserts occupied later slots without sound/selection
side effects.

Day snapshots copy current and initial inventory, both note arrays, health-pack count, and the two
statistic counters. Game-over restart restores these before reloading the day.

`Player_SaveState` (`0x0003d4f4`) writes `VisUnit` state followed by:

```text
navigationEnabled, health, maxHealth, hidden, hideMask,
hideReturnPosition (three words), weapon, gunExperience, gunLevel, fpsActive,
inventory[9], inventoryDayStart[9], healthPackDayStart,
notes[128], notesDayStart[128]
```

The serialized health-pack word is the day-start snapshot at native `+0xb30`, not the manager's live
count (`0x0003d660`–`0x0003d66c`). `Player_LoadState` restores that snapshot directly at
`0x0003d43c`–`0x0003d44c` and does not write the live count. Native `ResetAll` also preserves the
live count; consequently a load can preserve the pre-load live count until `RestoreDayState` is
explicitly requested. By contrast, `GameEngine_StartNewGame` clears the live count at `0x00071284`
before calling `ResetAll`; portable `Scene::StartNewGame` performs the same clear. The load/new-game
distinction is intentional and covered by state-sequence regressions rather than replaced by a
conventional current-count restore.

`Player_LoadState` (`0x0003d278`) otherwise resets first, skips the consumed four-byte type word,
restores the fields in the same order, reapplies weapon resources, and resets to stand. To make
immediate second saves byte-deterministic, the portable implementation additionally replays the
saved visual record after those native resets so animation time and other visual fields are not
cleared; this deliberate completion correction is documented in `symbian3rd_savegame.md`.

## `GameSI` player commands

All handlers use the standard `(arguments, argumentCount, output)` convention. IDs and loaded ARM
addresses:

| ID | Handler | Behavior |
|---:|---|---|
| 117 | `0x679a4` `GameSI_SetPlayerDirection` | Three fixed direction components. |
| 116 | `0x67948` `GameSI_SetPlayerNavigationEnabled` | Primary-vtable slot `0x5c` is `Player_SetNavigationEnabled`; it does not clear `presentationVisible` or submit visibility. |
| 118 | `0x67a60` `GameSI_SetPlayerClipping` | Bool true selects normal render mode; false selects secondary streams. |
| 119 | `0x67ab8` `GameSI_SetPlayerAnimation` | Loads an animation from `common`, direction 1, scripted loop flag. |
| 120 | `0x67b60` `GameSI_IsPlayerAnimationFinished` | Returns the visual completion flag. |
| 121 | `0x67ba4` `GameSI_TeleportPlayer` | Sets XYZ, snaps to ground, translates collision bounds. |
| 122 | `0x67cb0` `GameSI_NavigatePlayer` | Three fixed XYZ; returns navigation arrival. |
| 123 | `0x67da8` `GameSI_PlayerHearSound` | XYZ plus fixed range; position-based hearing ID -1. |
| 124 | `0x67e94` `GameSI_PlayerPointInside` | Six fixed values form a full ObjectBounds; Player virtual `+0x60` tests bounds intersection. |
| 125 | `0x67fa8` `GameSI_PlayerPointOutside` | Same full-bounds intersection, negated. |
| 126 | `0x680c0` `GameSI_PlayerHearEnemy` | Enemy ID and range; missing unit returns false. |
| 127 | `0x68174` `GameSI_PlayerHearThing` | Thing ID and range; uses the ID-based hearing path. |
| 128 | `0x68228` `GameSI_PlayerAttack` | Zero directly enters `A1`; nonzero directly enters `C1`. |
| 129 | `0x68280` `GameSI_IsPlayerDead` | Returns deathState != 0. |
| 130 | `0x682d0` `GameSI_GetPlayerHealth` | Returns HP. |
| 131 | `0x6830c` `GameSI_SetPlayerHealth` | Negative or above max selects max; zero requests nonanimated death. |
| 132 | `0x683c4` `GameSI_AddPlayerHealth` | Adds signed-short delta and clamps to 0..max; zero requests nonanimated death. |
| 133 | `0x684ac` `GameSI_DamagePlayer` | Applies signed-short damage through the normal hurt/death method. |
| 134 | `0x684f8` `GameSI_SetPlayerWeapon` | Selects weapon type and reapplies current action/transforms. |
| 135 | `0x68540` `GameSI_GetPlayerWeapon` | Returns sword type. |
| 136 | `0x68584` `GameSI_IsPlayerAttacking` | Compares the current state against each of the nine attack states. |
| 137 | `0x687d0` `GameSI_IsPlayerHidden` | Returns hidden || FPS. |
| 138 | `0x68814` `GameSI_StartPlayerQTE` | Three signed shorts: delay, duration, required hits. |
| 139 | `0x68894` `GameSI_GetPlayerQTEResult` | Returns -1, 0, or 1. |
| 140 | `0x688d0` `GameSI_GetPlayerUsedItem` | Returns last used item. |
| 141 | `0x6890c` `GameSI_ClearPlayerUsedItem` | Sets last used item to zero. |
| 142 | `0x68944` `GameSI_EnterPlayerFPS` | Directly enters `CFPS` when alive. |
| 143 | `0x68978` `GameSI_HasAttackingEnemy` | Checks enemy bucket 0 for an attacking state. |
| 144 | `0x689bc` `GameSI_SetPlayerSpeed` | Writes fixed navigation/movement speed. |
| 145 | `0x68a10` `GameSI_IsPlayerPushing` | Returns whether pushing and target ID matches. |
| 146 | `0x68a68` `GameSI_SetPlayerYoung` | Bool selects young or adult resources and stand state. |
| 147 | `0x68af4` `GameSI_IsPlayerYoung` | Returns young flag. |
| 148 | `0x68b44` `GameSI_ExitPlayerHide` | Restores hidden state and enters stand/FPS. |
| 255 | `0x6d988` `GameSI_PlayerAddItem` | Adds signed-short ID with pickup sound. |
| 256 | `0x6d9d4` `GameSI_PlayerHasItem` | Returns ordinary/note membership. |
| 257 | `0x6da2c` `GameSI_PlayerRemoveItem` | Removes the signed-short ID. |

## Generic integration

- `Input::IsAnyKeyClick` now scans all 23 keys for `CLICK`, matching `0x000ef2a0`; the former
  member-only implementation could never report QTE input.
- `Object` exposes model-space morph sampling transformed by the model matrix, plus named texture
  override loading used by adult outfit variants.
- `StateMachine` exposes direct enter-chain and current-state comparison needed by player commands.
- `CameraController` exposes its recovered right vector and direct first-person setup, including
  lock and angular limits.
- `Scene` owns concrete `Player`, loads day weapon resources, snapshots inventory, enters FPS at map
  finalization, and connects completed death to the existing Ink/restart flow. GameUI consumes
  QTE/hide/tutorial state through the existing GameUI without adding a duplicate state machine.
  `killCount` is the recovered name for native `0x710`; gun upgrades check scene event 1002, and
  tutorials 41/42 are timed GameUI messages.

`Player_LoadMaterials` (`0x0003b2b0`) is the virtual slot used by `Scene_LoadMap`. After base
material loading, event 1000 selects `dj_ken_ab`, otherwise event 1001 selects `dj_ken_ac`; young mode
suppresses the override. Adult loading applies the same event rule directly, while young loading
calls the base material loader directly. `Player_SetAction` (`0x0003cce0`) uses
`weapon*16+action`, calls `PhysicUnit_SetAnimation`, then updates the sword with time zero.
`VisUnit_SetAnimationSpeed` (`0x000138a4`) updates the shadow only when shadow-enabled and present;
the portable player now calls it instead of updating disabled shadows.

### Additional player APIs

`Player_ConfigureOrbitCamera` (`0x0003b920`) and `Player_SetOrbitRotationEnabled` (`0x0003b97c`)
forward to the scene camera controller. `Player_IsFacingPoint` (`0x00077ab8`) flattens forward and
target-position delta to X/Z and accepts dot >= 0, so perpendicular and vertical-only deltas are
true. `Player_GetObjectBounds` (`0x000d9ee8`) computes object world bounds **minus** player position and
then replaces min/max Y from local bounds `+0x1c/+0x28`. Portable null-object fallback to local
bounds is an explicit safety difference.

`ControlMap_GetPrimaryBinding` (`0x00054028`) is the QTE key lookup, not an action-disable query.
`ControlMap_IsActionUp` belongs to gun `AttackC1`: both primary and secondary must be up and
primaryOnly must be false. The primary-only expression always returns false. `test_game_player.cpp`
checks facing, real-model bounds, orbit forwarding and a subsequent engine frame, ActionUp during a
real QTE frame sequence, and distinct primary/secondary gun cancellation through real frames. Camera
semantics are detailed in `symbian3rd_camera.md`.

## Current player regression baselines

Exact default dummy-presented FNV-1a hashes over 320×240 XRGB pixels are:

```text
stand  0xcfbb654d
run    0x12b687ad
attack 0x5628ef7d
hurt   0x77d055e5
QTE    0xb22c0fad
```

`run` and `QTE` changed from `0x6e792fad` and `0x68153bad` solely from native `v20` post-shift
negation parity (`WrapNegate((first.v - third.v) >> 6)` at `0xcde64`/`0xcde6c`/`0xcde74`,
[P20-A02](../status/parity/P20.md#p20-a02)); single-revert A/B item 2 restores both old values, and
`stand`, `attack` and `hurt` are unaffected. These frames include the HUD and the native
CameraSpot/orbit-clipping, ground/movement-trace, slide-dispatch, and global directional-scale behavior. They are not human-playthrough evidence.
## Verification

Verification: [`test_game_player.cpp`](../../Reversed_Game/tests/test_game_player.cpp); native evidence and dispositions: [P11](../status/parity/P11.md); current matrix: [recorded baseline](../status/human_validation.md#recorded-reproduction-baseline).

## Parity native behavior

These scoped native-behavior records belong to the parity rows in `../status/parity/P11.md`. Dispositions and tests are not repeated here.

| ID | Scoped native behavior and branches |
|---|---|
| <a id="p11-a01"></a>**P11-A01** | Both constructors store signed halfword history index -1 at `+0x6e`, clear active, create inverted bounds, and initialize four interleaved point pairs. |
| <a id="p11-a02"></a>**P11-A02** | Calls `Object_UpdateFrustumVisibility` (`0x0001e110`) via `bl` at `0x00028814` on primary (`Sword+0xc8`), rejects nonzero culled byte at `Object+0x68` (`0x28820`–`0x2882c`). Computes depth via `Object_GetCameraDepth` (`0x000ebfc8`, `bl` at `0x28838`) and material-0 runtime blend via `Object_GetMaterial0BlendMode` (`0x00028ea4`, `bl` at `0x28848`). Blend 0 stores `sortKey = -depth` at `primary+4` (`0x28864`) and submits primary to queue 3 (`mov r2,#3` at `0x28874`, `bl RenderQueues_Submit` at `0x28878`); nonzero blend stores `sortKey = +depth` (`0x2888c`) and still submits primary to queue **3** (`mov r2,#3` at `0x2889c`, `bl` at `0x288a0` — Sword never uses queue 4). Then submits shadow (`Sword+0xcc`) to queue 2 (`0x288ac`–`0x288b4`) unconditionally; `RenderQueues_Submit` (`0x0001e044`) has no null check and inserts while count < 100. |
| <a id="p11-a03"></a>**P11-A03** | Changed first point computes normalized `(first-previous)*10`, expands current/history points, preincrements/clamps 3; inactive decrements/clamps -1. Native history is four interleaved `{first,second}` pairs at `+0xdc`, stride 24. |
| <a id="p11-a04"></a>**P11-A04** | Lord always loads base action 12/name 34. Event clear: type-3 player action 12/name 34 and sword type-3 action 12/name 77 at `Sword+0x22c`. Event set: type-4 player action 12/name 40 and sword type-4 action 12/name 85 at `Sword+0x26c` (`0x3b17c`). |
| <a id="p11-a05"></a>**P11-A05** | Loads selected player type 3/4 action 12/name 36, copies existing sword action 0 to action 12, and never writes base-player action 12. |
| <a id="p11-b01"></a>**P11-B01** | `str 2,[owner+0x7f8]` at `0x34020`; timer/counter and hit window match A2, but B2 sounds cover only types 1/2. |
| <a id="p11-b02"></a>**P11-B02** | Native sequence forms `(Random_Next()%1024)>>8` then +1. Wrong/correct click, mash timeout and death branches otherwise match. |
| <a id="p11-b03"></a>**P11-B03** | Nonpositive amount with null attacker branches directly to return at `0x3c0e0`; no fallback 1 is applied. Valid attacker ATK clamps to >=1 and health subtraction wraps. |
| <a id="p11-b04"></a>**P11-B04** | Only `usedItemHealing` suppresses damage; young flag is never read. Stores attacker then calls Damage(0). |
| <a id="p11-b05"></a>**P11-B05** | Extended range requires weapon>2 AND gunAttackActive!=0 at `0x3ba34`–`0x3ba50`, otherwise `0xf0000`; no gun-level read. Removed and dying targets are rejected. |
| <a id="p11-b06"></a>**P11-B06** | Gun refresh outer loop filters `Enemy_IsRemoved` (states 16/17), but `SelectGunTarget` -> `IsSegmentInside` -> `Enemy_QuerySegment` rejects `nState >= 15` and disabled collision, so state-15 targets never enter `gunTargets`. |
| <a id="p11-b07"></a>**P11-B07** | `Player_Reset` clears shared mode word `+0x6d0` (also reached via `Player_ResetAll` `0x38f64`). `Player_ResetForMap` `0x395dc` calls `SetNavigationEnabled(false)` and writes `0` to `+0x6d0`; clears only path pointers `+0x6b8`/`+0x6bc` (`0x39710`/`0x39718`) without touching `+0x6c0`. `Reset`/`ResetAll` do not write selections. Both constructors initialize selectedNote/selectedItem to -1. |
| <a id="p11-b08"></a>**P11-B08** | Navigation-only branch clears velocity, conditionally updates shadow, clears item-trigger count and returns; no `pushing` store exists. |
| <a id="p11-b09"></a>**P11-B09** | Serialized word is day-start healthPackDayStart `+0xb30`, loaded back into that field; live manager count is not written by these bodies or native ResetAll. |
| <a id="p11-t01"></a>**P11-T01** | Output GetSize excludes the stored sentinel; constructing input without it makes the final derived read fail. Debugger first located the same pre-existing error in the older test. |
| <a id="p11-d01"></a>**P11-D01** | Both native tables contain five rows of 16 pointers, not 20. Portable row length 20 is an internal representation only and is not exposed as native layout. |
| <a id="p11-c01"></a>**P11-C01** | Stores action/direction/loop, indexes `weapon*16+action` at `0x3cd38`–`0x3cd58`, calls PhysicUnit then Sword with stack time zero. |
| <a id="p11-c02"></a>**P11-C02** | Base materials first; adult event 1000 -> `dj_ken_ab`, else event 1001 -> `dj_ken_ac`; young suppresses overrides. Scene uses native vtable slot `0x34`. |
| <a id="p11-c03"></a>**P11-C03** | Adult directly applies event-1000/1001 texture selection regardless of previous young state; young directly calls base materials and loads names 41/42/43. |
| <a id="p11-c04"></a>**P11-C04** | Every primary object updates; shadow updates only when shadowEnabled and nonnull. |
| <a id="p11-r01"></a>**P11-R01** | Signed index starts 1, continues while <=8, stores zero to current inventory; slot 0, notes, and day-start arrays are not cleared by this loop. |
| <a id="p11-r02"></a>**P11-R02** | Sole type-0x1d hit is written to manager+0x08 before push-enabled/displacement/dot filters; Player+0x9bc is written only after acceptance. |
| <a id="p11-r03"></a>**P11-R03** | Alternate constructor has the primary parameter order and no distinct game behavior. Command 117 directly calls Creature_SetDirection; current SceneCameraSpot forwards the same axis to the same player, making its adapter write effectively neutral. |
| <a id="p11-r04"></a>**P11-R04** | Native new game clears the live manager health-pack count before `Player_ResetAll`; native load restores that count through manager item runtime word 1 rather than clearing it. Removing the clear from ResetAll therefore required a new-game caller correction; P18-S23 completes the serialized alias. XBB-775 also distinguishes ARM from A320: ARM preserves the preexisting event-flag bytes into `Scene_LoadDay(1)`, while A320 adds a 0x2800-byte clear. Portable removed that extra clear and checks flag 900 remains 1 at the existing pre-frame LoadDay snapshot; its value after 62 script frames remains UNVERIFIED. [Correction evidence](../analysis/evidence/outbox/A5/XBB775_fix.md). |
| <a id="p11-m01"></a>**P11-M01** | Sign-extend the short delta, add modulo 2^32, clamp negative then above-maximum, and set death fields only at exactly zero. |
| <a id="p11-m02"></a>**P11-M02** | Subtract 30 or clamped attacker power with 32-bit wrap, then use signed `health<=0`; request and death stores remain in native order. |
| <a id="p11-m03"></a>**P11-M03** | Health-pack success requires `health!=maxHealth`, increments item-use count, adds `maxHealth ASR 1`, clamps only signed `health>maxHealth`, decrements live packs, and compacts at signed packs<=0. |
| <a id="p11-m04"></a>**P11-M04** | Both counters add modulo 2^32. Gun addition occurs before gun-level-2 return and signed 50/100 checks; both upgrades can run sequentially. |
| <a id="p11-m05"></a>**P11-M05** | Every discovered inline/common health subtraction is a 32-bit `rsb`/wrap before its signed death or stage tests. Enemy dispatcher itself does not subtract. |
| <a id="p11-t02"></a>**P11-T02** | The first fixture wrote little-endian health into the big-endian save-stream field and read -129. The field offset itself was confirmed by debugger at the native-equivalent load read. |
| <a id="p11-f01"></a>**P11-F01** | Native discards both Object_Load results, returns FILE for null primary Object allocation, propagates primary material failure, attempts shadow only after material success, then returns zero. |
| <a id="p11-f02"></a>**P11-F02** | Model failure skips only Sword_LoadAnimations inside the helper. Native manager discards that return and still calls Player_LoadWeaponAnimations. |
| <a id="p11-f03"></a>**P11-F03** | Native player loader itself calls GunFire_LoadTextures for types 3/4; its direct DarkKen type-1 call does not. |
| <a id="p11-f04"></a>**P11-F04** | Active changed samples preincrement/clamp signed halfword index to 3, shift six interleaved vectors at overflow, then store. Inactive decrements, shifts when signed >0, and clamps below -1. |
| <a id="p11-t03"></a>**P11-T03** | Cycling the actual three keyframes supplies six changed samples without weakening the native index assertions. |
| <a id="p11-n01"></a>**P11-N01** | Incoming r2 is never saved/read. Native accepts target only and always passes navigation speed +`0x6b4` to Creature_NavigateTo. First call sets shared `+0x6d0` mode word to 1 when 0; `Player_NavigateTo`/`Creature_NavigateTo` arrival and `SetNavigationEnabled(true)` clear it. |
| <a id="p11-s01"></a>**P11-S01** | Independently checked all state actions, loop flags, physics masks, attack counters/windows, hurt/death timers, push geometry, QTE/hide/FPS and registration. A/B duplicates differ only in verified action/blend/next-state constants; B2 remains the separately corrected phase-2 case. |
| <a id="p11-s02"></a>**P11-S02** | Common order is death,hurt1,hurt2,hurt3,hurt4. Hurt4 omits self; Hurt2/3 and Push do not test death; QTE tests death only; Hide/FPS have no damage interrupt; Die returns no next state. |
| <a id="p11-s03"></a>**P11-S03** | FixedLess is signed `<`, FixedGreater signed `>`. Run accepts push only when either absolute displacement is `<0x20000`, normalized velocity/target dot is `>0x9999`, and earlier gates pass. Push completion uses `!moving||turning` -> Stand and dot<=`0x9999` -> Run. |
| <a id="p11-m06"></a>**P11-M06** | Native counters/timers use wrapping 32-bit adds/subs. Run's four query-bound expansions are wrapping fixed operations. |
| <a id="p11-v01"></a>**P11-V01** | Original empty bodies stay empty; constructor pairs have no normalized semantic difference; destructor flag differences are equivalent before conditional deletion. Simple getters/axes/navigation/reset/post/submit calls match their native targets. `Sword_SetPosition` (`0x00026fd8`) writes `Object.position` (`+0x18`) on `pPrimary`/`pShadow` via `FixedVec3_Copy` after a `pPrimary` null check (no `Object_UpdateTransform`); `Sword_SetRight`/`SetUp`/`SetForward` (`0x00027030`/`0x00027088`/`0x000270e0`) copy `right`/`up`/`forward` via `FixedVec3_Copy` into `pPrimary->axisX/axisY/axisZ` (`+0x30`/`+0x3c`/`+0x24`) and `pShadow` (shadow not separately null-checked), with **no `Length` call, no `nAxisLength*` (`+0x48/+0x4c/+0x50`) store, and no `Object_UpdateTransform`**. `Player_SetWeapon` and `Player_Update` call these helpers (`+0x70` `Player_GetPosition`, `+0x74` `Player_GetRight`, `+0x78` `Player_GetUp`, `+0x7c` `Player_GetForward`) and then call `Sword` virtual `+0x20` `Update()` on `pSword` (`Player_Update` at `0x3b708`). |
| <a id="p11-k01"></a>**P11-K01** | Rechecked argument counts/order, signed-byte weapon, signed-short health/QTE/item IDs, full fixed coordinates/speed, output predicates, missing-unit hearing, item loops, native combination stride and snapshot ownership. |
