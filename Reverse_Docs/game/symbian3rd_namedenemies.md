# Symbian3rd Victor, Sam, Prisoner, Kate, DarkKen, Lord, and Boss

**Covers:** Symbian3rd Victor, Sam, Prisoner, Kate, DarkKen, Lord, and Boss.
**Read when:** working on this format, subsystem, analysis, or its native evidence.
**Read instead:** `../README.md` for navigation; `../conventions.md` for shared evidence and status rules.


## Scope and portable status

This document covers the six remaining ordinary enemy classes and the separately constructed `Boss`.
The authority is the ARM Symbian 3rd binary. Addresses below are loaded Ghidra addresses and already
include the file-to-memory `0x8000` bias; do not add it again.

The portable implementation is split into:

- `Reversed_Game/src/game/NamedEnemies.*`: Victor, Sam, Prisoner, Kate, and DarkKen;
- `Reversed_Game/src/game/Lord.*`: Lord's combat and complete scripted encounter;
- `Reversed_Game/src/game/Boss.*`: the generic native Boss action-sequence controller.

`MyGameUnitMgr::Initialize` now constructs a concrete class for every one of the 17 pool rows. No
common-behavior adapter remains. Boss remains outside the pool and has no construction caller in
this binary; no new pool type or script command was invented for it.

| Type | Class | Native size | Pool capacity | Model/resource preparation |
|---:|---|---:|---:|---|
| 8 | `Lord` | `0x958` | 1 | Spawn loads `r_nanjue_b`, sword, shield, and encounter objects |
| 11 | `Prisoner` | `0x848` | 8 | Day 5, `r_qiutu_a` |
| 12 | `Victor` | `0x86c` | 1 | Day 5, `r_victor_a` |
| 14 | `DarkKen` | `0xb04` | 1 | Spawn loads `r_ken_a`, `dj_evilken_b`, and two guns |
| 15 | `Sam` | `0x83c` | 1 | Day 5, `r_sam_b` |
| 16 | `Kate` | `0x840` | 1 | Day 6, `r_kate_a`, linked to the day-6 Bully |
| — | `Boss` | `0x870` | not pooled | Generic; no native construction call or fixed resource table |

## Victor

Victor's common animation slots are 204–209. Extra leap animations 210–212 are
`r_victor_leapattack_a/b/c`. Common sounds are 110–115; extra sounds are 116 (`c_victor_shrink`),
117 (`c_victor_jump`), and 117 again. Fields after `Enemy` are leap phase at `0x83c`, animation
pointers at `0x840`, sound pointers at `0x84c`, target at `0x858`, and minimum/maximum leap
distances `0x140000`/`0x280000` at `0x864`/`0x868`.

`Victor_BeginAttack` (`0x00012560`) uses common entry and window 7–9. A `Random()%10000` result
above 6000 selects speed 600 and halves the unsigned window; a second result above 7000 halves
attack interval. `Victor_TestAttackHit` (`0x000134ec`) uses the full-width forward volume.

Idle and chase (`0x00013050`, `0x000132d0`) add a leap when distance is within 20–40 world units
inclusive and the random selection exceeds 7000. Leap start from both Idle (`0x000131f0`) and Chase
(`0x00013410`) plays `pLeapSounds[0]` (`+0x84c` = sound 116 `c_victor_shrink`), sets `state = 6`,
`leapPhase = 0`, `stateTime = 18`, leap animation A (`+0x38` with `pLeapAnimations[0]`, speed 600),
and clears KeepDirection (`~0x100` physics flags). `Victor_UpdateChase` reads `moveMode` (`+0x6d0`)
**before** base chase: when nonzero (`0x132ec`–`0x132fc`) it calls `Enemy_UpdateChase` (`0x132f8`)
and jumps straight to the epilogue with **no** random draw; when zero it calls `Enemy_UpdateChase`
(`0x13304`) and then checks `playerVisible != 0` (`0x1330c`–`0x13318`). Thus entry `moveMode != 0`
skips RNG rolls even if base chase clears `moveMode` during arrival/follow, and entry `moveMode == 0`
still rolls after base chase. Idle uses short random delays below 5001 (`selection < 0x1389`) and
`Enemy_BeginChase` otherwise; chase can stop for a random delay above 9800 when ordinary attack
selection is unavailable.

`Victor_UpdateLeap` (`0x00012988`) has three phases:

1. Track the player for up to 18 frames, adjusting the target by `0x28000` along a blocking BSP
   normal. On animation completion select leap B, play `pLeapSounds[1]` (`+0x850` = sound 117
   `c_victor_jump` at `0x12b50`), clear SimpleMovement/StepOffset, and clear the movement trace at
   `this+0xf0`; the separate ground trace at `this+0x128` is not cleared here.
2. Add forward velocity `0x6666` per update. Test expanded player bounds, invoke hurt2, and test a
   second impact volume after a 150-unit forward trace. Impact overlap (`0x12ebc`), movement trace
   `+0xf0` (`0x12f30`), or unit collision (`+0x554`, `0x12fa4`) enters recovery with leap C and
   `pLeapSounds[2]` (`+0x854` — native loads sound 117 `c_victor_jump` into slot 2 as well as slot 1,
   so landing plays 117 via slot 2, **not** the shrink sound in slot 0). All three native bodies are
   identical (`VisUnit_StopSound` direct call, zero velocity, `leapPhase = 2`, sound slot 2, leap C)
   with side-effect-free field conditions.
3. On completion stop motion, apply attack cooldown, and set the ordinary delay to 24.

Player collision is not appended during airborne phase 1. `Victor_ReceivePlayerAttack`
(`0x000126d8`) preserves a nonzero airborne phase after subtracting health/triggering blood; other
hits use custom hurt and knockback. Death uses common behavior and the confirmed eight-point gun
reward.

## Sam

Sam has no fields beyond `Enemy`. Animation slots 0 and 1 both use index 234 (`r_sam_walk_a`); the
remaining animation slots are null. Sounds are index 107 (`c_sam_help`) in slot 1 and 108
(`c_sam_fade`) in slot 5.

Perception (`0x00013dd0`) and attack selection (`0x00013df0`) are original constant-zero methods.
Spawn resets material-0 blend mode to zero. Damage calls common damage and clears blood life.

`Sam_Die` (`0x000143f0`) increments kill count, plays the fade sound, starts countdown 16, enters
dying, and adds the confirmed 10-point gun reward. It does not select common death animation.
`Sam_UpdateDeath` (`0x000144b0`) selects secondary streams and decrements the countdown each update.
Blend modes are 0 through 13–15, 3 through 9–12, 2 through 5–8, and 1 through 1–4. At zero it
disables collision and removes the pooled slot through the manager.

## Prisoner

Prisoner adds three idle animation pointers at `0x83c`–`0x844`. Common slots are 196, 199, 200, 201,
202, and 203; the extra idle resources are 196, 197, and 198 (`r_qiutu_stand_a/b/c`). Sounds are
89–93.

The constructor assigns **1** gun-experience point. Both duplicate constructor bodies (`0x00014770`
and `0x0001499c` plus its continuation at `0x000149f8`) confirm this value.

Perception and attack selection (`0x00014730`, `0x00014750`) always return zero. After common update
(`0x00014ec4`), entering idle or completing an idle animation draws `Random()%30000`: 0–10999
selects stand A, 11000–18999 stand B, and 19000–29999 stand C. Death (`0x00015024`) sinks by
`0x1999` on completed animation, clears SlideMovement, and removes the slot at countdown zero.

## Kate

Kate adds `Bully* linkedBully` at `0x83c`. `MyGameUnitMgr_PrepareDayEnemies` day 6 assigns the
pooled Bully after loading both models. Common animations are 235, 236, and 237; sound 109 is loaded
into slots 1 and 2.

`Kate_UpdatePerception` (`0x0001e1a0`) always returns true, while `Kate_SelectAttack` (`0x0001e1c0`)
always returns -1. Common `RequestAttack` consequently treats a request as nonzero and enters common
attack. Idle (`0x0001ea84`) calls that always-true perception override and begins chase beyond
`0x50000`; scripted movement modes enter chase directly. It does not perform the common idle
player-attack check.

`Kate_Update` (`0x0001e784`) faces the player before common update. Unless the player used a healing
item or Bully is already alerted, Kate relays detection to Bully:

- Kate/Bully distance below Bully's perception range immediately sets Bully's `playerVisible` latch.
- Otherwise Kate's object intensity must be at least `-0x1999` and the normalized Bully-to-Kate
  direction must have forward dot product at least `0xb333`.
- A trace from Bully's eye to Kate can succeed directly, with a second trace to Kate's eye as
  fallback.

`Kate_AlertLinkedBully` (`0x0001eb34`) writes Bully's native latch at `Enemy+0x7ec`; it does not
call common perception.

## DarkKen

DarkKen uses body animations 25, 26, 26, 30, 33, and 35, plus 31/32 for the additional attack
sequence. Equipment animations are 68, 69, 69, 73, 76, 78, 74, and 75. `DarkKen_InitializeAnimations`
(`0x0001f834`) loads all 16 animation resources by calling `ResManager_GetResource` (`0x000e4e78`)
directly with `resourceType = 2` and `cacheLevel = 2` (param `r1` is the `0x80`-byte / 64-UTF-16-unit
name-table slot base, not a single string). The generic `Enemy_SetAnimationResource` (`0x0007376c`)
hardcodes cache level 3, so portable `DarkKen::InitializeAnimations` loads its six base animations
directly through `LoadEnemyAnimationResource(..., 2)` instead of that setter. `this->cacheLevel` stays
3 and `DarkKen_InitializeSounds` (`0x0001fb58`) loads all seven sounds at level 3. Common sound IDs are
`{0, 21, 21, 29, 30, 31}` (chase loop `sounds[2]` is 21 `c_ken_run`, `BeginAttack` plays `sounds[3]` =
29 `c_damnedken_laugh`), with extra sounds 24 (`c_ken_atc_gun`) and 28 (`c_damnedken_whistle`) at
`+0x844` and `+0x848`. The idle taunt at `0x00020f6c` plays `attackSounds[1]` (28 whistle), then resets
taunt cooldown to `((Random()%3072)>>8) + 20`. `DarkKen_PostUpdate` (`0x00021aa8`) calls
`VisUnit_PostUpdate` (`0x00011940`) first and advances `pGun` then `pGunSecondary` only when body
animation `this+0x68` (`GetAnimation()`) is non-null.

The extra layout contains (`sizeof(DarkKen) == 0xb04`):

| Offset | Meaning |
|---:|---|
| `0x83c`–`0x84b` | Two attack animations (`0x83c`/`0x840`) and two extra sounds (`0x844`/`0x848`) |
| `0x84c`–`0x9cb` | Sixteen `0x18`-byte world-space region bounds (`ObjectBounds[16]`) |
| `0x9cc`–`0xabb` | Sixteen rows of 15 farthest-first region index bytes (15-byte row stride) |
| `0xabc`, `0xac0`–`0xac8` | Current region (`int32_t`) and three `int32_t` recent-history entries |
| `0xacc` | Current region target (`Vec3`, 12 bytes through `0xad7`) |
| `0xad8`, `0xadc` | Primary and secondary gun `Object*` |
| `0xae0`–`0xafc` | Eight equipment animation pointers (`0xae0`–`0xaff` span) |
| `0xb00` | Taunt cooldown |

Type-14 config is stored inline by `DarkKen_Ctor` (`0x0001f190`) and matches `commonConfigs[14]`:
HP 40, attack power 35, `attackRange` `0x1e0000` (30.0 units), `chaseSpeed` and `alertSpeed` `0x13333`,
`perceptionRange` `0x3e80000` (1000.0 units), `attackInterval` 40 (`int16_t` at `+0x7fa`). `vptr` is
`0x13bf58` (Itanium header at `0x13bf50`). Spawn (`0x0001fd80`) runs `Player_LoadWeaponAnimations(..., 1)`
(preloads Ken's knife animation set), virtual `Enemy_LoadResources` (`+0x70` → `0x00072bd8`) with
`r_ken_a` and the animation/sound name-table bases, `VisUnit_LoadAlternateObject` (`r_ken_shadow_a`) on
this DarkKen, loads two `ow_qiang_a` objects (level 2, primary materials level 2, secondary transform
mode 2), `Enemy_Spawn`, then `VisUnit_LoadTextureOverride` (`0x00010dd0`, which loops all group objects
using `this->cacheLevel` = 3) for texture index 0 `dj_evilken_b`. It initializes 16 fixed arena rectangles
in `aRegions` (all with Y slab `[0x10000, 0x20000]` = `[1.0, 2.0]`, X/Z tiling `[-76, 26] × [-53, 49]`)
and computes pairwise `ObjectBounds_Center` (`0x00126b6c`) distances via
`CalculateFixedPointDistance` (`0x00129824`). For each region it Qsorts (`0x0009a0dc`, count 15,
width 4) 15 pointers to 8-byte `{Fixed distance; int32_t index}` records with comparator `0x0001fcd0`
(`+1` when left distance `<` right, `-1` when `>`, `0` equal → farthest-first, including native tie
permutations) and writes each selected `index` byte to `regionNeighbors`. `currentRegion` and
`recentRegions[0..2]` reset to `-1`, `regionTarget` to spawn `position`, `attackCooldown` to `0`,
`tauntCooldown` to `16` (`0x10`), `stateTime` and `unused7ca` to `0`.

`DarkKen_ChooseNextRegion` (`0x00021c24`) copies enemy `position`, **overwrites** sample Y with
`(regions[0].min.y + regions[0].max.y) >> 1` (`FixedAdd` `0x111e4` wrapping add and `FixedShiftRight`
`0x11230` arithmetic shift → `0x18000` = 1.5), keeping enemy X/Z; it does not add half extent to actor Y
(arena actor Y is ≈ 5.48 units, outside `[1.0, 2.0]`). It finds `enemyRegion` (`0..16`, 16 when outside
all 16 boxes) by looping `0..15` with inclusive `ObjectBounds_ContainsPoint` (`0x000223a0`, point in
`r0`, bounds in `r1`). It then copies `player->position` (`pPlayer` at `this+0x708`), again overwrites
Y with `0x18000`, and finds `playerRegion` (`0..16`). Native dereferences `pPlayer` without a null check
and has **no** `playerRegion >= 16` early return. It then walks `rank = 0..14`, loading candidate with
signed `ldrsb` from flat byte address `this + 0x9cc + playerRegion*15 + rank`:
- `candidate == enemyRegion`: abort the walk immediately with **no** `SetRegionTarget` and **no**
  fallback (`rank` is `< 15`).
- `candidate` equals any of `recentRegions[0..2]` (`+0xac0`/`+0xac4`/`+0xac8`): `rank++` and continue
  (recent regions are skipped, unlike `enemyRegion` which aborts).
- Otherwise: call `DarkKen_SetRegionTarget` (`0x00021f04`, computes X/Z = `(min+max)>>1` wrapping and
  Y = current enemy `position.y`); if `currentRegion` (`+0xabc`) `!= candidate`, shift history
  (`recent[2]=recent[1]`, `recent[1]=recent[0]`, `recent[0]=old currentRegion`, `currentRegion=candidate`).
  Done.

Only exhausting all 15 candidates via the recent-region `continue` (`rank == 15` at loop exit) falls back
to `SetRegionTarget(row[0])` **without** changing `currentRegion` or history. For `playerRegion == 16`,
native row bytes at `0x9cc + 240 + rank` alias `currentRegion`/`recentRegions` bytes (`0xabc`–`0xaca`).

Portable `DarkKen::ChooseNextRegion` uses `AddFixed`/`ShiftRightFixed` for `regionY`, keeps a
`player == nullptr` guard, reproduces flat row-16 bytes at `0xabc..0xaca` from local
`currentRegion`/`recentRegions[0..2]` via endian-independent shifts and exact `int8_t` sign conversion
(no out-of-bounds read), and keeps `SetRegionTarget`'s `0 <= index < 16` guard as a documented safety
boundary: for every `playerRegion` in `0..15` all row entries are `0..15` so the guard never fires, while
out-of-range `index` values produced only by native row-16 byte aliasing do not trigger native's unchecked
`regions[index]` read. Because rows of `playerRegion` are farthest-first **from the player's region**,
chasing `regionTarget` (`DarkKen_UpdateChase` copies `chaseSpeed` to `navigationSpeed` `+0x6b4`, navigates
`regionTarget` via virtual `NavigateTo` `+0x58` = `Creature_NavigateTo` `0x00076c94`, and calls
`StopMotion` when `NavigateTo` returns true) moves this gunner away from Ken to gain shooting distance.

`DarkKen_Update` (`0x00021780`) returns after `VisUnit_StopSound` when `state > 15`; when frozen flag
`+0x6c4 != 0` it copies position to object 0, calls `ObjectGroup_UpdateTransforms` (`0x000ee190`, which
copies object 0's matrix and world bounds to all group objects) and `PhysicUnit_UpdateShadow`
(`0x000e6238`), and returns. Otherwise it calls virtual `UpdatePerception` (`+0x78` →
`Enemy_UpdatePerception` `0x00074300`, which updates the `playerVisible` latch and does not write `state`
directly), then `ChooseNextRegion`, then `Enemy_Update` (`0x0007388c`), and resets `tauntCooldown` to
`((Random()%4096)>>8) + 16` only when `previousState != 0 && state == 0`.

`DarkKen_UpdateIdle` (`0x00020df8`) faces the player, runs `ReceivePlayerAttack` (`+0xb4`), calls
`BeginAttack` (`+0xa8`) if `SelectAttack() > 0`, otherwise calls `BeginChase` when squared
`position - regionTarget` distance is `< 0 || >= chaseSpeed` (`+0x7e8` — native compares squared distance
against linear `chaseSpeed`; preserve this quirk), then runs the whistle countdown above. Attack
selection (`0x000210ec`) rejects `playerDistance < attackRange` (close range `< 30` units intentionally
returns 0 so close Ken gets whistled at, not shot), `attackCooldown >= 1`, or solid
`Bsp_TracePerceptionLine` (`0x0001eb60`, portable `Bsp::TracePerceptionLine`) from `eye` (`position` with
Y minus half model Y-extent) to player position at that same Y. `Enemy_BeginAttack` (`0x00074cd0`) clears
`stateTime`, `unused7ca`, and `attackHitDone`, sets state 3 and animation index 3 (body 30
`r_qiang_zhong_a`, gun slot 3 = resource 73 `ow_qiang_zhong_a`) and laugh sound 29. Attack update
(`0x00021220`) uses separate signed-halfword stage loads on ARM, tests `TestAttackHit` (`+0xac`) each
frame and faces player only at `stateTime == 0`, then on `IsAnimationFinished` advances three stages:
`stateTime 0→1` plays `attackSounds[0]` (24 `c_ken_atc_gun`) and sets body `attackAnimations[0]`
(resource 31 `r_qiang_zhong_b`) with gun `extraAnimations[6]` (resource 74 `ow_qiang_zhong_b`);
`stateTime == 1 && unused7ca == 0` sets body `attackAnimations[1]` (resource 32 `r_qiang_zhong_c`) with
gun `extraAnimations[7]` (resource 75 `ow_qiang_zhong_c`) and
`unused7ca = 1`; `stateTime == 1 && unused7ca == 1` sets `stateTime = 0`, virtual
`SetAnimationByIndex(0,1,true)` (`+0xc4`), `attackCooldown = attackInterval`, `state = 0`,
`knockbackPending = 0`, leaving `unused7ca = 1` until the next `BeginAttack` clears it. The hit test
(`0x00021504`) runs only when `attackHitDone == 0`, `stateTime == 1`, `unused7ca == 0`: start Y is
`position.y - (halfHeight - 0x18000)`, near point is `start + forward * FixedMultiply(0x20000,
playerDistance)` (twice distance, not `/8`), requiring player `IsSegmentInside(start, near)` (vtable
`+0x68` = `Creature_IsSegmentInside` `0x000779b0`); it then checks a clear `Bsp_TracePerceptionLine`
(`0x1eb60`) to `start + forward * (playerDistance + 0x50000)` before setting `attackHitDone = 1` and
calling `Player_DamageFrom` once.

Dual guns inherit body transforms and animation indices. Running index 2 selects speed 450 on body
and guns. Submission copies the primary object's intensity only to the primary gun, copies the
shadow object's secondary transform to the secondary gun, and submits them in queues 3 and 2. It
does not copy the body's render sort key to either gun.

## Lord

### Resources and equipment stages

Lord owns sword and shield objects, 19 extra body animations, 16 sword animations, 13 shield
animations, and seven extra sounds. Base animation indices are 136, null, 138, 142, 145, and null.
Extra body indices are 137, 139, 140, 141, 143, 144, 146–158 in recovered slot order. Base sounds
are 95–99 and extras are 100–106.

Spawn (`0x000167b0`) loads `r_nanjue_b`, `ow_dajian_atk_a`, and `ow_dun_atk_a`. Initial descriptor
scroll is V=`0x60000` for body/sword and U=`-0x60000` for shield. These dereferenced descriptor
writes are not blend-mode changes. The transformation phase loads `dj_nanjue_a` and clears
runtime/descriptor scrolling.

Spawn also creates four `oszm_shuijing_aa` Things with IDs 1–4, the event-dependent
`ow_qiang_a`/`ow_shaying_a` Thing 0, and five ActTriggers. The original fixed positions, axes, and
bounds are preserved in `Lord.cpp`.

Equipment stages are:

| Stage | Meaning |
|---:|---|
| 0 | Introduction; player attacks rejected |
| 1 | Combat with sword and shield |
| 2 | Shield removed; body stand/walk B, hurt B, adjusted leap/landing/equipment resources, hit distance 10, range 9, alternate impulse `0x20000`, HP 160 |
| 3 | Sword removed; body walk C and attack D, shared walk sound, hit distance 7.5, range 8.5, impulses `0x8000`/`0x10000`, HP 80 |
| 4 | Encounter complete |

### Combat

Ordinary attacks (`0x0001be70`) choose kind 0 below 5001/10000 and kind 1 otherwise. Attack power is
25/20 for kind 0 before/after stage 2 and 20/15 for kind 1. Kind 0 uses the common window/full-width
volume with zero-extended 16-bit limits; kind 1 uses native window 11–13 and half width. Haste selects
speed 600 and halves windows arithmetically. `Lord_UpdateAttack` (`0x0001c14c`) clears haste at
`this+0x93c` when the animation finishes; it does not modify the alternate window. Both attack kinds
use `Player_DamageHurt3` with stage-specific impulses. Stage 2 changes only the alternate impulse at
`this+0x94c`, leaving the primary impulse at its spawn value.

Player-hit thresholds (`0x0001c8b0`) are stage 1 HP≤160 → encounter phase 12, stage 2 HP≤80 → phase
24, and stage 3 HP<1 → phase 36. These paths enter state 7 and return false after applying the hit.
Other hits use custom hurt/knockback behavior and can set haste. Direct `Lord_Die` increments kill
count without gun reward and immediately enters dead state with secondary streams and collision
disabled.

Leap is available before stage 3 at inclusive distance `0x100000`–`0x140000`. `Lord_UpdateLeap`
(`0x0001ce80`) tracks the target, computes vertical velocity from `playerDistance/4+1`, uses
separate-axis collision, lands through the ground trace at `this+0x128`, tests recovery hits in
frames 2–4, and finishes with a randomized delay.

### Encounter state machine

`Lord_UpdateEncounter` (`0x00017b04`) is the complete original cinematic/boss lifecycle, not an
empty hook. Its phases cover:

- initial weapon selection and event-1002-dependent weapon 3/4;
- timed messages 100/101/102/104/105/106 and the native dialog-result checks;
- four crystal replacement/break sequences using `oszm_shuijing_ab`, player actions 6/7, sound 24,
  `t_crystalbreak`, fixed cameras, fades, and control-map gating;
- transformation to `dj_nanjue_a`, body/equipment rendering restoration, and shield/sword broken
  models;
- cancellation paths restoring 200, 120, and 40 HP at the three break dialogs;
- final `r_nanjue_die_b` corpse Thing, camera shake 64/`0x8000`, `e_landquake`, map/menu action
  gates, and `m_oddity_01` music.

Phase 3's timer-expiry path is an intentional loop: `0x0001802c` stores timer 4 and `0x00018044`
decrements the phase back to 2. It does not advance directly to the first crystal break. The
transformation at `0x00018998` and post-crystal blocks at `0x000197b0`, `0x0001a7c8`, and
`0x0001b6ec` set `renderActive` after fixed-camera setup. Only the final post-crystal block stops
sound (`0x0001b6f4`); the first two leave the current voice playing.

The native control map uses 0 for enabled and 1 for disabled; portable Boolean conversions are
inverted at this boundary. Post-crystal camera waits are 22 frames, while the initial transformation
uses 38. Lord's body remains hidden after the final corpse spawn. Sword and shield submission copies
the body's object intensity at `Object+0x5c`, not its render sort key.

## Boss

Boss is present in RTTI and has a complete native vtable, but no constructor xref exists in this
binary. It is not an ordinary pool row and no shipped SST command constructs it. Its native fields
are four attack animation pointers, sequence count/current index/action index, delay timer/current
action, and three arrays of per-sequence integer arrays for actions, delays, and random-delay
ranges.

`Boss_Update` (`0x00083364`) calls the original empty custom slot-50 `Boss_SelectNextSequence`
(`0x0008384c`) when common Enemy movement mode is zero. Configured actions are:

| Action | Behavior |
|---:|---|
| 0 | Stop motion |
| 2 | Wait until player distance is within attack range, then stop and advance |
| 3–6 | Enter attack using animation slots 0–3 respectively |
| 7 | Stop, reset action index, and clear current sequence |

Delay -1 means immediate advancement. Nonnegative delays count down before the next action; a
positive random range adds `(Random()%(range<<8))>>8`. Both the shift and delay addition wrap to 32
bits. A positive range whose shifted value is zero reaches the imported unsigned-division runtime at
`0x00083558`; its zero-divisor boundary is [P15-B04](../status/parity/P15.md#p15-b04). Attack
entry does not perform common sound playback. Idle uses the same movement-mode word: no movement
faces the player, while a movement mode enters common chase.

Portable `Boss::ConfigureSequences` owns equivalent arrays and validates equal lengths.
`StartSequence` is an explicit host/test operation, not a newly invented game command. Base
`SelectNextSequence` remains an original no-op.

## Verification

Verification: [`test_game_enemy.cpp`](../../Reversed_Game/tests/test_game_enemy.cpp); native evidence and dispositions: [P15](../status/parity/P15.md); current matrix: [recorded baseline](../status/human_validation.md#recorded-reproduction-baseline).

## Parity native behavior

These scoped native-behavior records belong to the parity rows in `../status/parity/P15.md`. Dispositions and tests are not repeated here.

| ID | Scoped native behavior and branches |
|---|---|
| <a id="p15-v01"></a>**P15-V01** | Type 12/unit 22, HP 150, ATK 30, reward 8, leap bounds and IDs 204–212/110–117 match instruction stores and name-table strides. |
| <a id="p15-v02"></a>**P15-V02** | Common spawn/update order, paused early return, player append only outside airborne phase 1, random thresholds/delays and leap distance gates match. `Victor_UpdateChase` (`0x132d0`) branches on entry `moveMode` (`+0x6d0`) before base chase: nonzero calls `Enemy_UpdateChase` then returns with no RNG draw; zero calls base chase then checks `playerVisible`. Leap start in Idle (`0x131f0`) and Chase (`0x13410`) plays `pLeapSounds[0]` (`+0x84c`, 116 `c_victor_shrink`). |
| <a id="p15-v03"></a>**P15-V03** | Two ordered RNG draws, strict 6000/7000 branches, unsigned window halves, half-width forward volume, health/death/blood and airborne return behavior match. |
| <a id="p15-v04"></a>**P15-V04** | Native clears/tests **movementTrace** `this+0xf0`, not groundTrace `this+0x128`, for airborne reset and recovery. Launch (phase 0→1) plays `pLeapSounds[1]` (`+0x850`, sound 117); all three identical landing bodies play `pLeapSounds[2]` (`+0x854`, also loaded with sound 117). |
| <a id="p15-s01"></a>**P15-S01** | Constructor duplicate is equivalent. IDs 234/107/108 and constant perception/attack zero match. |
| <a id="p15-s02"></a>**P15-S02** | Blend 0 after spawn, common damage plus blood clear, kill/fade/16 countdown/10 reward, and blend bands after each decrement match. |
| <a id="p15-p01"></a>**P15-P01** | Both constructors assign reward 1; common/extra IDs 196–203/89–93 and constant perception/attack zero match. |
| <a id="p15-p02"></a>**P15-P02** | Idle transition or finished idle draws once and selects A/B/C at 11000/19000; common death then sink/clear slide/remove at exact zero. |
| <a id="p15-k01"></a>**P15-K01** | Reward 0, resources 235–237/109, perception true, attack -1, stopped/scripted/distance conditions match. |
| <a id="p15-k02"></a>**P15-K02** | Face player, common update, healing/alert gates, distance/intensity/dot thresholds and direct/fallback traces match ordinary noncoincident inputs. Latch is a direct store to Bully+`0x7ec`. |
| <a id="p15-k03"></a>**P15-K03** | `Bsp_TracePerceptionLine` (`0x1eb60`) dispatches on exact `FixedVec3_Equal` (`0x11454`) to point branch `Bsp_TracePointSolid` (`0x107210` via `0x1ebdc`): zeroed result (`fraction=0`, `sideIndex=0`), `endPosition=point`, word `+0xc` = `leaf.contents & 1`. Non-equal endpoints run `Bsp_TraceBounds` (`0x1072b0`, root `[bsp+0x2aecc]`, best distance `0x40000000`)/`Bsp_TraceNodeRecursive` (`0x1074c0`) solid-leaf plane traversal (`±0x800` split margins, crossing point overwritten to far split before second child, never clips brushes); `+0xc=1` sets contact/nudge `normal*0x8000` or restores `end`. Portable `Bsp::TracePerceptionLine` reproduces this and is called at all 11 native sites; physics `Bsp::Trace` (`0x11378`) is unchanged. See `../formats/sbp_format.md#collision-trace-entry-points`. |
| <a id="p15-d01"></a>**P15-D01** | Configuration/equipment IDs match. All 16 animation loads in `0x1f834` use `cacheLevel` 2 directly (not generic `0x7376c` level 3); all 7 sound loads in `0x1fb58` use level 3. Native virtual call at `0x1fe00` loads `r_ken_shadow_a` on **this DarkKen**, not the player; `PostUpdate` gates gun animation advance on `pAnimation` (`+0x68`). |
| <a id="p15-d02"></a>**P15-D02** | Native builds 15 eight-byte `{Fixed distance, int32_t index}` records per region (`CalculateFixedPointDistance` on `ObjectBounds_Center` centers) and Qsorts pointers to them (count 15, width 4). Comparator polarity yields farthest-first rows with exact tie permutations. |
| <a id="p15-d03"></a>**P15-D03** | Both probes overwrite Y with `(regions[0].min.y + regions[0].max.y) >> 1` (`0x18000`), keeping actor X/Z; neither adds `0x8000` to actor Y. `enemyRegion` hit aborts walk with no target/fallback; recent entries are skipped; non-recent calls `SetRegionTarget` then shifts history iff `currentRegion != candidate`; only `rank == 15` exhaustion sets row 0 target without history change. No native `playerRegion >= 16` return; row 16 aliases `0xabc..0xaca` bytes. |
| <a id="p15-d04"></a>**P15-D04** | Taunt plays second extra sound at `this+0x848` (sound 28), then `(Random()%3072)>>8 + 20`; portable used null common slot zero. |
| <a id="p15-d05"></a>**P15-D05** | Region navigation and `chaseSpeed` speed copy, `Bsp_TracePerceptionLine` (`0x1eb60`) LOS and hit-line gates, three attack stages (initial `BeginAttack` index 3 body 30/gun resource 73 + laugh 29, then 31/gun resource 74 + sound 24, then 32/gun resource 75), middle-stage hit and transform/animation updates verified. Near distance is `FixedMultiply(0x20000, playerDistance)`, not `/8`. Gun sync in `DarkKen_Update` (`0x21780`) does `FixedVec3_Copy` of `Object.position` (`+0x18`) from `GameUnit.position` (`this+0xc`) and of `axisX`/`axisY`/`axisZ` (`+0x30`/`+0x3c`/`+0x24` = X/Y/Z) from body object 0 onto both `pGun` and `pGunSecondary` with no `Length` call and no `nAxisLength*` (`+0x48/+0x4c/+0x50`) stores, then `Object_UpdateTransform(pGun)` and `Object_SetModelMatrix(pGunSecondary, pGunMatrix)`. |
| <a id="p15-d06"></a>**P15-D06** | Copies primary Object intensity +`0x5c` only to primary gun and shadow Object secondary transform to secondary gun; no sort-key copies. Queue order is primary 3, secondary 2. |
| <a id="p15-d07"></a>**P15-D07** | Base wrappers, PhysicUnit-only query, dying gate, equipment index/speed behavior and uncalled helper's +1/-1/0 ordering match. |
| <a id="p15-x01"></a>**P15-X01** | Every native vtable difference maps to a portable override or common inherited body; constructor duplicates are true equivalents. |
| <a id="p15-r01"></a>**P15-R01** | Actual archive models/animations/sounds, spawn records and scripts construct every P15-A class and continue real frames. |
| <a id="p15-l01"></a>**P15-L01** | Type 8/unit 18, HP 240, common/alternate windows 14–16/11–13, body/equipment animation IDs 136–183 and sounds 95–106 match. Constructor duplicate and equipment deletion are equivalent. |
| <a id="p15-l02"></a>**P15-L02** | Loads body/sword/shield and scrolling, common spawn, speeds/impulses, special player animations, four crystals, event-dependent weapon, five triggers, and final equipment transforms match. Final equipment setup in `Lord_Spawn` copies `Object.position` (`+0x18`) from `GameUnit.position` and `axisX/Y/Z` (`+0x30`/`+0x3c`/`+0x24`) from body object 0 onto `pSword` and `pShield` via `FixedVec3_Copy` (preserving each equipment Object's stored `nAxisLength*` — no `SetAxis*`/`Length` recompute), then calls `Object_UpdateTransform` once on `pSword` and once on `pShield`. |
| <a id="p15-l03"></a>**P15-L03** | RNG kind threshold 5000/5001, stage powers/equipment animations, hit/blood/cancel thresholds, haste setup, leap distance/velocity/collision/recovery and random delay match. |
| <a id="p15-l04"></a>**P15-L04** | Kind-0 common limits are zero-extended halfwords with full width; kind-1 signed 32-bit limits use half width. Haste uses ASR 1. Portable sign-extended common limits. |
| <a id="p15-l05"></a>**P15-L05** | Finished animation clears **haste** at `this+0x93c`, then common attack update runs. Portable cleared alternateAttackStart at `+0x940`. |
| <a id="p15-l06"></a>**P15-L06** | Stage 2 writes `0x20000` to alternateHitImpulse `this+0x94c`; primaryHitImpulse `+0x948` remains at spawn value. Portable changed the primary field. Stage 3 writes both `0x8000`/`0x10000` and already matched. |
| <a id="p15-l07"></a>**P15-L07** | Encounter then navigation/combat/equipment transform order and stage-gated animation advancement match. Equipment transform sync in `Lord_Update` (`0x1bb98`) uses the same copy-only `Object.position` and `axisX/Y/Z` `FixedVec3_Copy` from `GameUnit.position` and body object 0 (no `nAxisLength*` changes) plus one `Object_UpdateTransform` on each synced `pSword`/`pShield` (skipping `pSword` at `equipmentStage >= 3` and `pShield` at `equipmentStage >= 2`). Submission copies primary Object intensity to sword/shield, not sort key. |
| <a id="p15-l08"></a>**P15-L08** | Weapon/event selection, dialogs, first crystal, transformation and stage-1 restoration match. Native phase-3 timeout decrements back to phase 2 with timer 4; portable advanced to phase 7. |
| <a id="p15-l09"></a>**P15-L09** | Damage entry, animations, trigger/cancel HP 200, crystal replacement, camera, shield break, and stage-2 setup match apart from P15-L06. |
| <a id="p15-l10"></a>**P15-L10** | Stage-2 damage entry, HP 120 cancellation, third crystal, sword break and stage-3 setup match. |
| <a id="p15-l11"></a>**P15-L11** | Post-crystal phases set renderActive after camera setup. Phases 18/30 preserve sound; only phase 42 stops it. Portable stopped sound in all three and set renderActive earlier. Final corpse/quake/music transitions match. |
| <a id="p15-l12"></a>**P15-L12** | Dying gate, sound transitions, stage-gated equipment indices, kill-without-reward, secondary streams/collision-off and base wrapper match. |
| <a id="p15-b01"></a>**P15-B01** | Duplicate constructor is equivalent. Native leaves sequenceCount/delay/currentAction/randomRanges indeterminate while clearing attack slot 0, current sequence/index and actions/delays arrays. Nested array deletion matches RAII. |
| <a id="p15-b02"></a>**P15-B02** | Resets all sequence fields, computes player distance before common spawn using current position at player Y, then delegates common spawn. |
| <a id="p15-b03"></a>**P15-B03** | Movement gating, action 2 range wait, delay countdown, action loading, attacks 3–6, action 7 reset, RNG draw timing and common update match. `range<<8` and delay addition wrap 32 bits. |
| <a id="p15-b04"></a>**P15-B04** | Native reaches imported unsigned division by zero; runtime result/exception is absent from out.bin. |
| <a id="p15-b05"></a>**P15-B05** | Receive-hit first, no-movement face versus chase, attack slot 0–3 without common sound, original empty selector and advance predicate match. |
| <a id="p15-x02"></a>**P15-X02** | Every native vtable difference maps to a portable override or common inherited method; Boss remains outside the pool with no native constructor xref. |
| <a id="p15-r02"></a>**P15-R02** | Lord creates native encounter objects and progresses real subsequent frames; Boss runs generic sequences with real model/animation resources. |
| <a id="p15-w01"></a>**P15-W01** | Native negates each fixed component with RSB, including `INT32_MIN` unchanged. Unary signed minus was host UB at that edge. |
