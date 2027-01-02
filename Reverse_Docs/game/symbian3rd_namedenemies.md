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
inclusive and the random selection exceeds 7000. Idle uses short random delays below 5001 and chase
otherwise; chase can stop for a random delay above 9800 when ordinary attack selection is
unavailable.

`Victor_UpdateLeap` (`0x00012988`) has three phases:

1. Track the player for up to 18 frames, adjusting the target by `0x28000` along a blocking BSP
   normal. On animation completion select leap B, clear SimpleMovement/StepOffset, and clear the
   movement trace at `this+0xf0`; the separate ground trace at `this+0x128` is not cleared here.
2. Add forward velocity `0x6666` per update. Test expanded player bounds, invoke hurt2, and test a
   second impact volume after a 150-unit forward trace. Movement-trace/unit collision or a valid
   impact enters recovery with leap C and the shrink sound.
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
sequence. Equipment animations are 68, 69, 69, 73, 76, 78, 74, and 75. All animation resources use
cache level 2, although the model and sounds use level 3. Common sounds are 21, 21, 29, 30, and 31,
with extra sounds 24 and 28. The idle taunt at `0x00020f6c` plays the second extra sound (28), not
common slot zero.

The extra layout contains:

| Offset | Meaning |
|---:|---|
| `0x83c`–`0x844` | Two extra attack animations and two sounds |
| `0x84c`–`0x9cb` | Sixteen 0x18-byte world-space region bounds |
| `0x9cc`–`0xabb` | Sixteen rows of 15 farthest-first region indices |
| `0xabc`, `0xac0`–`0xac8` | Current region and three-history entries |
| `0xacc` | Current region target |
| `0xad8`, `0xadc` | Primary and secondary gun `Object*` |
| `0xae0`–`0xafc` | Eight equipment animations |
| `0xb00` | Taunt cooldown |

Spawn (`0x0001fd80`) loads the player's type-1 weapon animation set, DarkKen's own
`r_ken_shadow_a` alternate object, DarkKen's model/texture, and two `ow_qiang_a` objects. It creates
16 fixed arena rectangles and computes all pairwise center distances. For each region it sorts an
array of pointers to `{distance, index}` records with the original `Qsort` at `0x0009a0dc` and
comparator `0x0001fcd0`. The rows are farthest-first, including native tie ordering; they are not
nearest-neighbor rows. Region history is reset to -1 and target to the spawn position.

`DarkKen_ChooseNextRegion` (`0x00021c24`) adds half of region 0's Y extent (`0x8000`) to both
actors' Y coordinates; it does not use the model bounds for this elevation. It walks the player
region's farthest-first row, skips the current enemy region and three recent regions, and updates
target/history. Exhausting all 15 candidates selects row zero. Targets use region-center X/Z and
current enemy Y (`0x00021f04`). Chase navigates this graph rather than directly pursuing the player.

Attack selection (`0x000210ec`) rejects distance below attack range or nonzero cooldown, then
requires a clear same-height BSP line. Attack update (`0x00021220`) chains common attack → extra
attack B → extra attack C, synchronizing gun animations 6 then 7. The hit test (`0x00021504`) runs
only in the middle stage before its substep latch: it tests a near segment at
`FixedMultiply(0x20000, playerDistance)` (twice the stored distance), then a far segment at
`playerDistance+0x50000`, and finally requires a clear BSP trace before one damage event.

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
| <a id="p15-v02"></a>**P15-V02** | Common spawn/update order, paused early return, player append only outside airborne phase 1, random thresholds/delays and leap distance gates match. |
| <a id="p15-v03"></a>**P15-V03** | Two ordered RNG draws, strict 6000/7000 branches, unsigned window halves, half-width forward volume, health/death/blood and airborne return behavior match. |
| <a id="p15-v04"></a>**P15-V04** | Native clears/tests **movementTrace** `this+0xf0`, not groundTrace `this+0x128`, for airborne reset and recovery. Portable used groundTrace in both places. |
| <a id="p15-s01"></a>**P15-S01** | Constructor duplicate is equivalent. IDs 234/107/108 and constant perception/attack zero match. |
| <a id="p15-s02"></a>**P15-S02** | Blend 0 after spawn, common damage plus blood clear, kill/fade/16 countdown/10 reward, and blend bands after each decrement match. |
| <a id="p15-p01"></a>**P15-P01** | Both constructors assign reward 1; common/extra IDs 196–203/89–93 and constant perception/attack zero match. |
| <a id="p15-p02"></a>**P15-P02** | Idle transition or finished idle draws once and selects A/B/C at 11000/19000; common death then sink/clear slide/remove at exact zero. |
| <a id="p15-k01"></a>**P15-K01** | Reward 0, resources 235–237/109, perception true, attack -1, stopped/scripted/distance conditions match. |
| <a id="p15-k02"></a>**P15-K02** | Face player, common update, healing/alert gates, distance/intensity/dot thresholds and direct/fallback traces match ordinary noncoincident inputs. Latch is a direct store to Bully+`0x7ec`. |
| <a id="p15-k03"></a>**P15-K03** | `Bsp_TracePerceptionLine` (`0x1eb60`) dispatches on exact `FixedVec3_Equal` (`0x11454`) to point branch `Bsp_TracePointSolid` (`0x107210` via `0x1ebdc`): zeroed result (`fraction=0`), `endPosition=point`, word `+0xc` = `leaf.contents & 1`. Non-equal endpoints run `Bsp_TraceBounds` (`0x1072b0`)/`Bsp_TraceNodeRecursive` (`0x1074c0`) solid-leaf plane traversal (`±0x800` split margins) that sets `+0xc=1` on any visited `contents & 1` leaf and never clips brushes. See `../formats/sbp_format.md#collision-trace-entry-points` for the 11 native call sites and comparison with portable's substituted `bsp->Trace` (`0x11378` semantics). |
| <a id="p15-d01"></a>**P15-D01** | Configuration/equipment IDs match. Native virtual call at `0x1fe00` loads `r_ken_shadow_a` on **this DarkKen**, not the player. |
| <a id="p15-d02"></a>**P15-D02** | Native builds 15 eight-byte records per region and Qsorts record pointers. Comparator polarity yields farthest-first rows with exact tie permutations; portable used ascending `std::sort`. |
| <a id="p15-d03"></a>**P15-D03** | Both point elevations use half of **region 0** Y extent (`0x8000`), not model local bounds. Current/recent skips and rank-15 fallback match existing loop outcomes. |
| <a id="p15-d04"></a>**P15-D04** | Taunt plays second extra sound at `this+0x848` (sound 28), then `(Random()%3072)>>8 + 20`; portable used null common slot zero. |
| <a id="p15-d05"></a>**P15-D05** | Region navigation, clear-line gate, three animation stages, middle-stage hit and transform/animation updates match. Near distance is `FixedMultiply(0x20000, playerDistance)`, not `/8`. Gun sync in `DarkKen_Update` (`0x21780`) does `FixedVec3_Copy` of `Object.position` (`+0x18`) from `GameUnit.position` (`this+0xc`) and of `axisX`/`axisY`/`axisZ` (`+0x30`/`+0x3c`/`+0x24`) from body object 0 onto both `pGun` and `pGunSecondary` with no `Length` call and no `nAxisLength*` (`+0x48/+0x4c/+0x50`) stores, then `Object_UpdateTransform(pGun)` and `Object_SetModelMatrix(pGunSecondary, pGunMatrix)` (no separate `UpdateTransform` on `pGunSecondary`). |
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
