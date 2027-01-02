# Symbian3rd Maid and Bully enemy families

**Covers:** Symbian3rd Maid and Bully enemy families.
**Read when:** working on this format, subsystem, analysis, or its native evidence.
**Read instead:** `../README.md` for navigation; `../conventions.md` for shared evidence and status rules.


## Scope and portable status

This document covers `Maid`, `Maid2`, `Maid3`, `FatMaid`, `Bully`, `BullyDay3`, and `BullyDay5` from
the ARM Symbian 3rd binary. Native addressing follows `../conventions.md`.

The portable implementation is `Reversed_Game/src/game/MaidBully.*`. `MyGameUnitMgr::Initialize`
selects these concrete classes, then the special classes in `SpecialEnemies.*` and the named classes
in `NamedEnemies.*`/`Lord.*`; no common fallback remains. Common `Enemy` behavior remains in
`Enemy.*`; the variants do not share an invented substitute for native overrides.

| Type | Class | Native size | Pool capacity |
|---:|---|---:|---:|
| 0 | `Maid` | `0x83c` | 8 |
| 1 | `Bully` | `0x844` | 1 |
| 2 | `BullyDay3` | `0x8d0` | 1 |
| 6 | `FatMaid` | `0x880` | 8 |
| 7 | `Maid2` | `0x83c` | 8 |
| 9 | `Maid3` | `0x83c` | 8 |
| 13 | `BullyDay5` | `0x8b4` | 1 |

Day 2 prepares Bully and Maid, day 4 prepares FatMaid and Maid2, and day 5 prepares Maid3. Day3 and
Day5 load their own models and cache-3 resources during `Spawn`; they are not additional
`PrepareDayEnemies` entries in the native manager.

## Gun-experience correction

`Maid3_Ctor` (`0x000520dc`) assigns **2** at native `Enemy+0x838`; Worm assigns **1** at the same
field. The complete nonzero ordinary-pool reward list is therefore:

| Type | Class | Reward |
|---:|---|---:|
| 9 | Maid3 | 2 |
| 10 | Worm | 1 |
| 12 | Victor | 8 |
| 13 | BullyDay5 | 30 |
| 15 | Sam | 10 |

Maid, Maid2, FatMaid, Bully, and BullyDay3 retain base zero. Day3's custom `Die` increments kill
count directly without calling the common reward helper; this is equivalent for its native zero
reward, but its other death differences are significant. Day5 calls common death after terminating a
thrown saw, so its 30-point reward is retained. Tests kill Maid3 and Day5 through their actual
damage/death paths and check experience, kill count, and reward uniqueness.

## Resource tables

All entries below are indices into the fixed 260-name animation and 143-slot sound tables.

| Class | Six common animation slots | Extra animations |
|---|---|---|
| Maid | 87–92 | none |
| Maid2 | 130–135 | none |
| Maid3 | 184–189 | none |
| FatMaid | 122,123,124,125,128,129 | throw 126 (`r_pangnvyong_atk_b`), projectile 127 (`ow_shuiguo_a`) |
| Bully | 93,94,95,96,98,99 | none |
| BullyDay3 | same as Bully | 97,100–109 |
| BullyDay5 | 213,214,214,216,217,218 | 219,220,222,221 in native field order |

The Bully common slots deliberately skip `r_bully_atk_b` (97): slots 4 and 5 are
`r_bully_hurt_a` (98) and `r_bully_die_a` (99). Day3 loads attack B as extra slot 0. FatMaid's slots
4 and 5 are the native empty entries 128 and 129, not animation indices 126 and 127.

Common sounds are Maid 0/33–37, Maid2 0/71–75, Maid3 0/77–81, FatMaid 0/64–68 plus projectile 69,
and Bully 0/39–43. Day3 adds 119–127. Day5 uses 128–133 in its common slots and
134,135,121,122,136,137,138,139,140 in native extra-field order.

The native sound-table order is: **Victor occupies 110–118 and the Day3 Bully block occupies
119–127**. The former portable table had those blocks reversed. The native missing assets
`c_bully_attack_a` and `ow_dianju_run_a` remain null resources; no replacement is invented.

BullyDay5 also owns an `ElectricSaw` with animation indices
223,224,224,225,226,227,228,229,230,231,232. These correspond to native saw offsets `0x90`–`0xb8`;
the portable `BullySaw` subclass retains the recovered `ElectricSaw_Update` collision expansion.

## Maid variants

Maid and Maid2 have no behavioral override beyond resource initialization. Maid3 adds:

- `Maid3_Spawn` (`0x00052570`): call common spawn, then set chase speed to `0x1999 +
  Random()%0x199a` every spawn. This is chase speed at `0x7e8`, not perception range.
- `Maid3_UpdateDeath` (`0x00052644`): after common death, each finished animation subtracts `0x1999`
  from position Y and clears `PhysicSlideMovement`; countdown zero removes the enemy through its
  manager immediately.

## Bully melee volume

`Bully` adds signed 32-bit second-window start/end fields at `0x83c`/`0x840`, initialized to 23/25.
`Bully_TestAttackHit` (`0x00081f68`) accepts frames 11–14 and 23–25. Entering 23 clears the hit
latch, allowing a second hit in the same attack.

Unlike the common forward segment, Bully-family hit tests construct a bounds box from the enemy
position and a forward endpoint at `hitDistance`. They expand by half the local height and half the
local X width along the object's X axis. Bully adds `fixedOne` to that half-width; Day3 and Day5 do
not. The portable `Enemy::TestAttackHitVolume` preserves this geometry and the latch reset.

## FatMaid layout and behavior

| Offset | Field |
|---:|---|
| `0x83c` | Throw cooldown; reused as state-6 elapsed time. |
| `0x840` | Projectile state: inactive 0, flying 1, ending 2. |
| `0x844` | Maximum throwing distance, `0x140000` (20.0). |
| `0x848` | Projectile start. |
| `0x854` | Projectile target. |
| `0x860` | Projectile velocity. |
| `0x86c` | Projectile animation-finished result. |
| `0x870` | Owned projectile `Object*`. |
| `0x874` | Projectile animation 127. |
| `0x878` | Throw animation 126. |
| `0x87c` | Projectile/impact sound 69. |

`FatMaid_LoadResources` (`0x00092454`) creates the independent `ow_shuiguo_a` object at cache level
2, loads materials, selects transform mode 0, and disables lighting. It is submitted to queue 3 only
while active and advances in `PostUpdate`.

`FatMaid_UpdateChase` (`0x000925b0`) preserves the common attack/cooldown and navigation behavior
but adds a ranged throw. `FatMaid_CanThrowProjectile` (`0x00092d80`) requires `playerDistance` at least
`FixedMultiply(attackRange, 0x18000)` (`attackRange` at `+0x710` loaded at `0x92dac`, ctor `0x88000` = 8.5,
so threshold `0xCC000` = 12.75 — **not** `hitDistance` `0x90000` which would give 13.5) and at most
`projectileRange` (`+0x844`, default `0x140000` = 20.0), plus a clear `Bsp_TracePerceptionLine` (`0x92f1c`)
from throw start to `player->position`. Throw start (both `CanThrowProjectile` and `UpdateThrow`) is
`position - projectile->axisX*0x23333 + projectile->axisY*0x1cccc + projectile->axisZ*fixedOne` where
projectile is `Object*` at `this+0x870` and `axisX`/`axisY`/`axisZ` are `Object` offsets `+0x30`/`+0x3c`/`+0x24`
(loads `+0x30` at `0x92e54` and `0x929c4`, `+0x3c` at `0x92e98` and `0x92a10`, `+0x24` at `0x92ed8` and
`0x92a58` — **X, not Z**, in the `-0x23333` term and **Z, not X**, in the `+fixedOne` term). A random value
above 400/1000 starts state 6; otherwise the cooldown is `12 + ((Random()%3072)>>8)`. Only `stopped`
invokes `StopMotion` at `0x0009260c`; StayBox attachment alone does not stop this override. The later
`stayBoxOutside` halfword test is at `0x0009268c`.

`FatMaid_UpdateThrow` (`0x0009292c`) tracks the player through elapsed `< 0x11` (0–16) and increments
`throwCooldown`, releasing at 22 (`0x16`). `vProjectileStart` (`this+0x848`) uses the throw-start formula
above; `vProjectileTarget` (`+0x854`) copies player `position`. Initial velocity at release is
`normalize(target-start)*0x2cccc`, with Y cleared before normalization; release plays `aSounds[3]` and sets
`projectile` position by `FixedVec3_Copy` and animation playback.

`FatMaid_UpdateProjectile` (`0x00092f4c`) moves before collision testing, multiplies all velocity
axes by `0xf333`, then subtracts `0x1999` from Y. A player hit uses attack power 15 for that call
and restores 25. BSP impacts choose either blood texture with the native `<=555` threshold and
independent `<=500` flips, then blend over a four-unit velocity segment. Bucket 0 excludes the owner
at `0x00093350`; bucket 2 deliberately has no owner comparison at `0x0009341c`, so a listed FatMaid
can hit itself there. Impact animation speed becomes 300, and state 2 ends only after the projectile
animation finishes.

`FatMaid_Damage` (`0x000934c4`) is an original empty method and `FatMaid_ReceivePlayerAttack`
(`0x000934a4`) always returns false. These are intentional native behavior, not unfinished hooks.

## BullyDay3 layout and encounter

| Offset | Field |
|---:|---|
| `0x83c`–`0x864` | Eleven extra animations: attack B at 97, then indices 100–109. |
| `0x868`–`0x888` | Nine extra sounds, indices 119–127. |
| `0x88c` | Encounter mode. |
| `0x890` | Attack kind. |
| `0x894` | Charge phase. |
| `0x898` | Charge target. |
| `0x8a4` | Owned QTE `VisUnit`. |
| `0x8a8` | QTE phase. |
| `0x8ac` | Successful QTE round count. |
| `0x8b0` | Saved player position. |
| `0x8bc` | QTE outcome. |
| `0x8c0`/`0x8c4` | Ordinary second hit window, 23/25. |
| `0x8c8`/`0x8cc` | Alternate hit window, 10/14. |

Spawn (`0x0008c37c`) creates a radius-2 fake shadow, loads cache-3 `r_bully_a`, applies
`dj_bully_b`, prepares the player QTE resources, and creates `oszv_anjian_a` with intensity `0x2666`
and two material intensity bounces. The native resource helper `Player_LoadQteAnimations`
(`0x0003af98`) fills all four type-2 player actions 12–15 from `r_ken_qte_a`–`d` and their sword
counterparts; portable `Player::LoadBullyQteAnimations` implements this separately from Day5's
special helper.

`BullyDay3_UpdateIdle` (`0x0008c854`) uses random thresholds 6500/4500/1000 in mode 0 and 3000/0/0
in mode 1 to select charge, attack, chase/delay, or idle delay. Mode 1 additionally calls
`SelectAttack` before its first random draw at `0x0008c8e4`; a positive result calls `BeginAttack`
and returns. `BeginAttack` (`0x0008cc00`) uses `Random()%10000 < 5001`: ordinary slot 3 with 20 ATK,
or extra animation 97 (`r_bully_atk_b`) with 25 ATK. Ordinary attacks use both native windows; the alternate attack
uses only 10–14.

`BullyDay3_ReceivePlayerAttack` (`0x0008d230`) applies real player damage and blood first. Without
event 1002, QTE starts at health at most 100 in mode 0 or below 1 in mode 1. With event 1002, it
starts the terminal QTE phase at health below 1. Early charge and QTE suppress the ordinary hurt
transition. Other hits enter knockback when `Random()%1000 <= knockbackChance`; only a greater
remainder enters hurt (`0x0008d6d4`–`0x0008d770`). The per-frame update sets the chance to 700 in
mode 0 and 1000 in mode 1.

State 6 (`0x0008d86c`) is a four-phase charge: `rush_a` windup, looping `rush_b` charge, `rush_c`
impact, and `rush_d` recovery. The target is traced and adjusted by plane normal times `0x28000` on
a partial collision. Charge adds forward velocity `0x4ccc`, tests an expanded player bounds, and
calls `Player_DamageHurt2`. Entry clears the **movement** trace's start-solid word at `this+0xf0`;
the impact test reads that same word at `0x0008deb4`, not the ground trace at `this+0x128`. Impact
uses sound 122 and camera shake 12/`0x8000`. Mode 1 uses faster initial velocity, animation speed
600, and 20 recovery frames; mode 0 uses 40.

State 7 (`0x0008e084`) implements QTE phases 0–7. Both entry paths select extra animation slot 5,
`r_bully_yundao_b`, at `0x0008d3a0`/`0x0008d4bc`; phase 0 completion selects slot 6,
`r_bully_qte_a`. Proximity acceptance, fades, relocation, player input and result animation follow
in the native phase order. Two successful rounds are required. Failure restores health to 150 in
mode 0 or 50 in mode 1; the first success changes to mode 1, and a later terminal success calls the
custom death method.

`BullyDay3_Die` (`0x0008ed8c`) increments kill count, stops sound, selects secondary-stream
rendering, clears state time, disables collision at `+0x50`, and enters dead state 16 immediately.
It preserves the logical animation at `+0x68`, does not run the common countdown, and does not clear
the linked spawn record. There is deliberately no dying/removed guard: each repeated call increments
the kill counter again. Player collision is excluded only during charge phase 1. Pause/navigation
calls below state 15 go directly to `Creature`, bypassing common Enemy side effects.

## BullyDay5 layout and saw encounter

| Offset | Field |
|---:|---|
| `0x83c`–`0x848` | Four extra animations in native order 219,220,222,221. |
| `0x84c`–`0x86c` | Nine extra sounds in the order listed above. |
| `0x870` | Charge phase. |
| `0x874` | Slam phase. |
| `0x878` | Throw phase. |
| `0x87c`, `0x880` | Charge distance 15.0 and slam range 40.0. |
| `0x884` | Saw state, initially 2. |
| `0x888` | Owned `ElectricSaw*`. |
| `0x88c` | Pending saw-impact sound flag. |
| `0x890` | Throw target. |
| `0x89c` | Throw speed, `0x38000` (3.5). |
| `0x8a0` | Throw velocity. |
| `0x8ac` | Throw timer. |
| `0x8b0` | Slam cooldown, set to 220 by `Spawn`. |

Spawn (`0x00023d8c`) loads cache-3 `r_bullyx_a`, creates a radius-2 fake shadow, resets charge
phase, positions the saw, selects special player resources by event 1002, and sets state time 16 and
slam cooldown 220. It deliberately does not reset saw state or throw phase. Native construction does
not initialize `slamCooldown`; portable's deterministic 220 is a host-initialization difference that
is not observable after a valid spawn.
`Player_SelectSpecialAnimation` (`0x0003b1dc`) loads player type 3/4 action 12 from animation index
36 in both event branches and copies that type's existing sword stand resource into sword action 12
(`0x0003b254`/`0x0003b2a0`). It does not write base-player action 12. BullyDay5 calls this distinct
helper, not Lord's `Player_LoadSpecialAnimations` at `0x0003b0b8`; portable
`Player::SelectSpecialAnimation` now preserves that distinction.

The indexed-animation override at `0x00024710`, installed at vtable `+0xc4`, first calls the common
enemy implementation and then forwards the same index/direction/loop to the saw when `sawState==2`.
It is not the pointer-based `SetAnimation` body at `0x000247a8`; labeling it as a duplicate hid this
fan-out.

Idle (`0x000240b4`) and chase (`0x000244e8`) select ordinary attacks, throws beyond 15.0, and slams
within 40.0 under their native random, hurt4, cooldown, and `SelectAttack` conditions. A missing saw
forces charge state 7. The charge-distance random threshold is 8000 in ordinary idle, 6500 when
hurt4 is requested, and 8500 during chase.

State 6 (`0x0002558c`) starts `rengdianju`, releases the saw after its own throw animation finishes,
selects the saw's second throwing loop, and computes velocity toward the captured player position.
The timer begins at 10 but is 9 on return because the same entry performs a thrown-saw update. State
7 (`0x00024b08`) charges toward the saw and tests player impact, saw/player overlap, squared
velocity versus squared remaining distance, movement collision, and unit collision in native order.
Entry and both thrown-saw charge transitions clear movement start-solid at `this+0xf0`; the test at
`0x000250a8` reads that word, not ground start-solid at `this+0x128`. Movement and unit collision are
independent branches and can both present their effects in one update. The thrown-saw manager query
at `0x00025a1c` also copies the full result into the enemy's own `unitQueryResult` before testing
its count.

State 8 (`0x000251c0`) first calls `ReceivePlayerAttack` and returns on an accepted hit. Otherwise
it plays saw-start and selects `jiandianju` on enemy and saw, then restores saw state 2 after the
enemy animation finishes. State 9 (`0x000252e0`) selects `zhuang` and the saw's death resource;
animation time `0xf3c` triggers sound, camera shake 12/`0x28f`, and player hurt4.

`BullyDay5_IsSegmentInside` (`0x0002544c`) applies during throw phase 2 when player weapon is above
2 and attack phase is 2. A segment hit on the saw sets the pending-impact flag. The next thrown-saw
update consumes it, plays the fall sound, and starts the ending animation. The common segment query
is still evaluated afterward.

`BullyDay5_ReceivePlayerAttack` (`0x00024838`) terminates a throw before common death at zero
health. Nonfatal damage triggers blood and enters hurt state 4 with `knockbackPending=1`, except
during charge phase 0 or slam. Player collision is excluded during charge phase 2, and
pause/navigation below state 15 goes directly to `Creature`.

## Verification

Verification: [`test_game_enemy.cpp`](../../Reversed_Game/tests/test_game_enemy.cpp), [`test_game_data.cpp`](../../Reversed_Game/tests/test_game_data.cpp); native evidence and dispositions: [P13](../status/parity/P13.md); current matrix: [recorded baseline](../status/human_validation.md#recorded-reproduction-baseline).

## Parity native behavior

These scoped native-behavior records belong to the parity rows in `../status/parity/P13.md`. Dispositions and tests are not repeated here.

| ID | Scoped native behavior and branches |
|---|---|
| <a id="p13-m01"></a>**P13-M01** | Type 0/configuration stores match; animation IDs 87–92 use cache 2; sounds are reserved slot 0 plus 33–37. Both constructor bodies are true equivalents; destruction adds no owned variant resource. |
| <a id="p13-m02"></a>**P13-M02** | Type 7/configuration match; animation IDs 130–135 and reserved sound 0 plus 71–75. No other virtual difference from common Enemy through slot `0xc4`. |
| <a id="p13-m03"></a>**P13-M03** | Type 9/configuration and reward 2 at `+0x838`; animation IDs 184–189 and reserved sound 0 plus 77–81. |
| <a id="p13-m04"></a>**P13-M04** | Common spawn, chaseSpeed=`0x1999`, exactly one RNG draw, signed remainder `%0x199a`, then wrapping 32-bit add. |
| <a id="p13-m05"></a>**P13-M05** | Common death first; finished animation subtracts `0x1999` from Y and clears physics bit 2; exact countdown zero calls manager removal. |
| <a id="p13-b01"></a>**P13-B01** | Type 1/configuration, second window words 23/25 at `+0x83c/+0x840`, nonpositional audio, animation IDs 93/94/95/96/98/99 and sounds 0/39–43. The constructor duplicate has the same stores. |
| <a id="p13-b02"></a>**P13-B02** | Inclusive 11–14 and 23–25 windows; entering 23 clears hit latch. Bounds use position/forward endpoint, half local Y height, half X width along object X, plus fixedOne only for Bully. |
| <a id="p13-f01"></a>**P13-F01** | Type 6/configuration, projectile range `0x140000`, independent `ow_shuiguo_a` Object, transform 0/cache 2/no lighting; Spawn clears only throwCooldown and projectileState. Common IDs 122–125/128/129, throw 126, projectile 127; sounds 0/64–68 plus 69. |
| <a id="p13-f02"></a>**P13-F02** | Dead/paused early paths, perception/state-6 throw before common update, active projectile update afterward; post-update stores actual Object animation result; queue 3 only while active. |
| <a id="p13-f03"></a>**P13-F03** | Only `stopped` stops motion. MoveTarget precedes stayBoxOutside test; attachment alone does not stop. Throw range/trace, strict `remainder>400`, cooldown arithmetic and navigation order match after correction. |
| <a id="p13-f04"></a>**P13-F04** | Track player through elapsed<0x11 (0..16), increment, release at 22; throw start on projectileStart and CanThrowProjectile uses position - projectile `axisX` (`+0x30`) *0x23333 + `axisY` (`+0x3c`) *0x1cccc + `axisZ` (`+0x24`) *one; horizontal normalized velocity*0x2cccc. CanThrowProjectile range is `[FixedMultiply(attackRange,0x18000), projectileRange]` (`attackRange` `+0x710`, not `hitDistance` `+0x70c`) with clear `Bsp_TracePerceptionLine` (`0x92f1c`). |
| <a id="p13-f05"></a>**P13-F05** | Move/damp before collision; player power 15 then restore 25; BSP random order U,V,texture and thresholds <=500/<=555; bucket 0 excludes owner, bucket 2 does not; ending waits for animation result 1. |
| <a id="p13-f06"></a>**P13-F06** | Receive always returns false; Damage has no effects for every amount. |
| <a id="p13-d301"></a>**P13-D301** | Type 2/configuration, cache 3/nonpositional audio, second windows 23/25 and alternate 10/14. Spawn loads r_bully_a/dj_bully_b, fake shadow radius 2, player QTE resources and oszv_anjian_a intensity/bounces. Extra animations 97/100–109 and sounds 119–127 match native field order. |
| <a id="p13-d302"></a>**P13-D302** | Dead/paused ordering, per-frame knockbackChance 700/1000, state 6/7 pre-pass before common update, QTE object only in state 7/phase 1. Player collision excluded only charge phase 1; state<=14 navigation calls direct Creature. |
| <a id="p13-d303"></a>**P13-D303** | Mode-1 `SelectAttack>0` precheck precedes RNG and calls BeginAttack; thresholds 6500/4500/1000 or 3000/0/0; chase decrements 16-bit stateTime and stops at <=0. |
| <a id="p13-d304"></a>**P13-D304** | Random%10000<5001 selects ordinary 20 ATK/slot 3 or alternate 25 ATK/extra animation 97. Ordinary uses 11–14 and 23–25; alternate uses only 10–14; native volume/latch calls match. |
| <a id="p13-d305"></a>**P13-D305** | Damage/blood/hit setup precede QTE tests. Knockback is remainder<=chance; hurt is remainder>chance. Both QTE entries select extra animation 5, not phase-1 slot 6. |
| <a id="p13-d306"></a>**P13-D306** | Four phases, target tracing/normal adjustment, forward acceleration, expanded next bounds, player Hurt2, movement-trace impact (`this+0xf0`), recovery sounds and mode-specific speed/timers match native order. Ground start-solid at `this+0x128` is independent. |
| <a id="p13-d307"></a>**P13-D307** | Phases 0–7 preserve timers, proximity expansion, fades, player relocation/actions, camera mode/freeze/warmup and health/mode/death outcomes. Two successes are required; phase 5/6 latch outcome before completion. |
| <a id="p13-d308"></a>**P13-D308** | No dying/removed guard. Every call increments kill count, stops sound, sets render mode 1/stateTime 0, clears collisionEnabled at `+0x50`, enters state 16. Animation at `+0x68` and spawn link are retained; no gun reward call. |
| <a id="p13-d501"></a>**P13-D501** | Type 13/configuration/reward 30, cache 3, owned ElectricSaw; common IDs 213/214/214/216/217/218, extras 219/220/222/221 and native sound order; saw IDs 223,224,224,225–232. Spawn resets charge/slam timer but deliberately not sawState/throwPhase. Native stores owner at saw+`0xbc`; all Day5/ElectricSaw bodies contain no read of that field. |
| <a id="p13-d502"></a>**P13-D502** | Update dispatches states 6/7/8/9 through native jump table before common update, then thrown saw/position/direction/saw update. Saw is always submitted/post-updated. Player collision is excluded in charge phase 2. Pointer SetAnimation only forwards to Enemy. |
| <a id="p13-d503"></a>**P13-D503** | Common indexed update first, then saw's indexed resource at saw+`0x90+index*4` only when sawState==2. This is not the pointer-based body at `0x247a8` and not a true duplicate. |
| <a id="p13-d504"></a>**P13-D504** | Receive/saw-missing/SelectAttack/stateTime order; one random draw before throw choice; idle thresholds 8000 ordinary/6500 hurt4, chase 8500; slam cooldown/range/gates and delay `%8+8` match signed branches. |
| <a id="p13-d505"></a>**P13-D505** | Fatal damage ends throw fast before common Die/reward. Nonfatal blood/cooldown/sound precede early charge/slam rejection; other hits enter hurt with pending knockback and wrapped velocity. Attack volume uses one inclusive ordinary window with no width bonus. |
| <a id="p13-d506"></a>**P13-D506** | Receive first; phase 1 initializes direction/loop/physics and clears movement start-solid `this+0xf0`; phase 2 acceleration, player impact, saw overlap, squared-distance arrival, movement and unit collisions follow native order. Movement/unit branches are independent. |
| <a id="p13-d507"></a>**P13-D507** | Throw start selects enemy/saw resources and captures target; release adds forward 0x20000, selects saw loop 9, timer 10 and normalized velocity*0x38000, then immediately updates once (timer 9). EndThrow selects saw 9; fast also speed 600/zero velocity. |
| <a id="p13-d508"></a>**P13-D508** | Virtual ReceivePlayerAttack precedes all pickup work and returns on accepted hit. Otherwise sawState 0 selects sound/enemy/saw animations; finished enemy animation installs sawState 2, StopMotion and stateTime 20. |
| <a id="p13-d509"></a>**P13-D509** | Slam receives attacks, selects resources once, exact animation time `0xf3c` triggers sound/shake/hurt4, finish stops. Segment gate is throwPhase 2, weapon>2, attack phase 2 and saw hit; common segment result is still evaluated. |
| <a id="p13-d510"></a>**P13-D510** | Timer/impact/player/BSP/manager tests do not mutually return; final saw position add remains. Manager's 0x104-byte result is copied to this+`0x558` before count testing. Phase 3 completion clears throw and conditionally starts charge; both charge transitions clear movement start-solid `this+0xf0`, and fast ending clears velocity. |
| <a id="p13-x01"></a>**P13-X01** | Pool types 0/1/2/6/7/9/13 select the seven concrete classes and preserve singleton capacities. Every native vtable difference through slot `0xc4` has a corresponding portable override or inherited implementation after D503. |
