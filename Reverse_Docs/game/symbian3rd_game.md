# Symbian 3rd game-specific architecture

**Covers:** Symbian 3rd game-specific architecture.
**Read when:** working on this format, subsystem, analysis, or its native evidence.
**Read instead:** `../README.md` for navigation; `../conventions.md` for shared evidence and status rules.


## Scope and evidence rules

This document describes the 7 Days game layer and its boundary with reusable Soft3D engine
facilities. Evidence comes from the ARMv5 Symbian 3rd binary, its RTTI/vtables, and the shipped
resources. Portable implementations of these classes belong in `Reversed_Game/src/game`; reusable
engine and platform facilities remain in `src/soft3d` and `src/platform`.

**Do not use `Leaked_Source/commandlist.txt`, the leaked episode sources, or
`Tools/SimpleScriptDecompiler/bin/Debug/names/commands_mobileold.txt` as command-ID, signature, or
behavior authorities.** They describe an earlier build and disagree with the ARM callback table and
shipped SST arguments. The current `commands_mobile.txt` is a tool-facing transcription of the
`GameSI` matrix, not independent evidence. `GameSI` names and behavior must be recovered from ARM
code; shipped SST files are execution fixtures and coverage evidence, not naming evidence.

## Portable boundary

The `seven_days_game` library implements the concrete scene, all 218 GameSI callbacks, game camera,
player and states, map units, all nine interaction trigger classes, GameUI and progression, common
and concrete enemies, deterministic scene/script-sidecar persistence, and license/device policy. The
application installs concrete `game::Scene` and `game::GameSI` objects rather than empty gameplay
hooks.

- `src/app/Application.cpp` owns application binding and clears the non-owning script interface
  before engine destruction.
- A new game selects day 1 and `day1/ep0`, then incrementally loads map 2008 through the production
  SBP path.
- `Scene` owns the BSP, manager, player, game camera, camera paths, presentation shaders,
  transitions, event/snapshot arrays, and environment channels.
- The SBP factory creates concrete renderable map units, camera/light triggers, header state, and
  lensflares. Non-renderable records skipped by native loading remain skipped.
- `SaveGame.cpp` implements scene/slot and script-sidecar persistence; the load dialog reads only
  the display header.
- `License.*` and `src/platform` implement recovered protocol and authorization boundaries. The
  default preserves the analyzed binary's cracked policy.
- The dormant debug console remains disabled unless a host explicitly opts in. Symbian
  application/document/UI boilerplate is outside portable game scope.

Detailed behavior belongs in the subsystem documents indexed in `../README.md`. Automated
integration coverage does not establish human completion or exhaustive audiovisual parity; see
`../status/validation_limits.md`.

## Scene and engine wiring

`Scene` is a 0x6b68-byte `s3dBase`-derived game object constructed at `Scene_Ctor` (`0x0002a0f4`).
Important native members identified from consumers are:

| Scene offset | Purpose |
|---:|---|
| `0x40` | Owned `Bsp`. |
| `0x4c` | Embedded game `CameraController`, not the menu-only camera path helper. |
| `0x254` | Owned concrete `Player`. |
| `0x770` | Owned `MyGameUnitMgr`. |
| `0x90c` | `GameUIDlg` pointer. |
| `0x914`–`0x928` | Ink, Fade, Gray, MotionBlur, Blind, and Twist presentation-shader owners. |
| `0x92c`–`0x978` | Two randomized environment-audio channels, each with four resources, interval state, countdown, and voice. |
| `0x98c`–`0x9f4` | Day-intro, next-script, next-map, save-request, spawn, door-transition, and incremental-load state. |
| `0x9f8`–`0x14f7` | Twenty-two 64-character door/cinematic model-name records. |
| `0x19f8`–`0x1acf` | Two 22-entry `int32_t` door open/close sound-index arrays. |
| `0x1afc`, `0x42fc` | Two 0x2800-byte progression/snapshot blocks. |
| `0x6b04`, `0x6b08` | Authorization/registration state. |

Construction is split rather than performed entirely by `Scene_Ctor`. `BindGameStateSubsystems`
(`0x0006f908`) fills the service pointers at `0x754`–`0x774` and calls `Scene_BindEngineServices`
(`0x0002badc`), which creates the 0x26018-byte manager, creates `ControlMap`, installs the entity
factory, clears the event block, and sets minimum intensity to `0x0ccc`.
`GameEngine_LoadPlayerAndLicenseData` (`0x0006f9b8`) calls `Scene_CreatePlayer` (`0x0002bd6c`) to
allocate the 0xf44-byte player, initialize its state set, and load `r_ken_a`/`r_ken_shadow_a`.
`Scene_InitRendering` then binds the player/camera and loads `default.s3dsty` plus the 64-entry
`1000.spl` collection. `GameEngine_StartNewGame` (`0x00071250`) resets state and calls
`Scene_LoadDay(1)`.

`Scene_Ctor` initializes the day to 1. `Scene_LoadDay` clears the interaction prompt, reloads day
content, seeds the manager RNG from the platform clock and directly clears its pause word before
clearing shared script variables. The native `MyGameUnitMgr_Reset` at `0x00043b40` does neither of
those resets; it clears the requested buckets, lensflare count and 32 timer pairs only.

`Scene_LoadDay` ignores the SBN loader result, so a missing localized day font is nonfatal. The
application defaults to language 0; native language-2 paths use `uien`, while other languages use
`ui`. The supplied English archive therefore loads `ui/day1.sbn`, `ui/riqi_1`, and `ui/1nd`
successfully. Earlier portable code inverted the startup resource paths and left these assets null.
Cache-level-2 clearing must be followed by player-resource reload; otherwise the retained
`ObjectRes` pointers dangle. Portable `GameEngine` also destroys its scene before `UiManager`,
because scene teardown resets `GameUIDlg`.

The incremental loader uses 26 calls and chunk progress values 0, 4, …, 96, 98, 100 (`mapProgress` at
`Scene+0x9f0`). Map IDs below 1000 use native format `0%d.sbp` (`Scene_Update` `0x0002df0c` loads
`0x0013cf40`), so map 101 is `0101.sbp`; larger IDs use `%d.sbp`. A failed current-day map restarts at
zero under `day1`; failure of the fallback frees the BSP. Above 99 and not 103, native stores `100 + delay`
(`0x2e044`–`0x2e068`): `delay` starts at 1 and becomes 2 when `restoreSavedState != 0` and
`transitionTimer` (`+0x9cc`) == 29 (`0x2de74`–`0x2de98`), or when `restoreSavedState == 0` and script
state is 3 (`Initialized`, `0x2de9c`–`0x2dec4`); reaching 100 disables player navigation (`0x2e018`–
`0x2e03c`). A newly assigned 102 immediately increments to 103 in the same update; 103 on the following
update calls `Scene_FinishMapLoad`, then stores -1 (`0x2e0b8`–`0x2e0c4`). `Scene_FinishMapLoad` uses
`SimpleScript_StartTasks` (`0x00031bd0`) to set state 4 and update immediately. The real `day2/ep0` map
1001 exercises the day-1 fallback in the portable tests.

`Scene_LoadMap` calls `Player_LoadMaterials` through primary vtable slot `0x34` after unloading and
then clears only player presentation visibility at `+0x9dc`. It does not clear generic visibility.
`Scene_BeginMapLoad` door zero writes initial camera fields directly rather than inventing fixed
mode, and nonnegative doors enable player navigation through vtable slot `0x5c`. Native unload also
calls that slot with true. Portable trigger-list clearing and null/bounds guards are explicit safety
differences around native dangling-pointer paths.

Ordinary `Scene_PostUpdate` (`0x2e634`) calls `Bsp_PostUpdateEntities` (`0x0010702c`) before player
post-update (`+0x24` virtual) and death/game-over handling, then manager `PostUpdateUnits` on paths
that fall through to `0x2ebf4`. The native BSP loop invokes virtual `+0x24` for each nonnull entity;
reachable BspUnit update/post-update bodies at `0x000fd904`/`0x000fd920` are original no-ops. Game-over
state lives directly in `player->deathState` (`+0x7cc`): state 2 runs Ink progression (`nInkTimer` `+0x910`),
transitions to state 3 on `inkTimer > 16` or `inkTimer > 8` with any key click (`0x2ea94`/`0x2eadc`,
disabling pre-update and skipping `PostUpdateUnits` via `0x2ec18`) or when Ink completes (`0x2eb14`,
running `PostUpdateUnits`). While `deathState == 3` (checked first at `0x2e798`–`0x2e7a0`), native draws
SDT `7/3` via `Dialog_RenderElementAtTime(gameUi, 7, 3, 0)` at `0x2e7b8` before input checks, then checks
restart keys key 8 (`Number6`) or key 19 (`Accept`) (`0x2e7c4`/`0x2e7dc`) and menu-return keys key 18
(`SoftRight`) or key 11 (`Number9`) (`0x2e9d8`/`0x2e9f4`), storing `deathState = 0` after restart
(`0x2e9cc`) or main-menu return (`0x2ea28`). `Scene_PostUpdate` runs in `Engine_RunFrame` after
`Engine_RenderFrame` and before `video.Update` (GameEngine vtable `+0x28` `GameEngine_PostUpdate`
`0x708d8`). `Scene_PrepareRender` has no GameUI-mode early return: BSP/visible-entity work precedes the
`GameEngine +0xca34` gate on player/unit submission, and for transition stages 1–3 (`+0x9c8`) it clears
`transitionColor` (`+0x9c4`) and submits only the stage door/player models (`0x2eecc`–`0x2efe4`), with no
loading progress bar. Covered dialogs suppress the caller through the GameUI/engine-prepare lifecycle
documented in `symbian3rd_gameui.md`.

`Scene_ReturnToMainMenu` (`0x2ec28`) clears day (`+0x38`), transition stage (`+0x9c8`), day-intro
(`+0x98c`), show-day-title (`+0x990`), next-level (`+0x994`), and save-slot pending (`+0x998`) plus
authorization fields, calls `InitializeGameState`, `Scene_UnloadLevel`, and `Scene_LoadMenuBackdrop`,
and does not natively reset map ID, map progress, or transition timer. Native has no Scene `gameOverStage`
or `specialDoorIndex` fields: game-over state is `player->deathState` (`+0x7cc`, zeroed by the game-over
return caller at `0x2ea28`) and special doors use GameUI subtitle state. Those former portable stores
were removed rather than treated as required host cleanup.

The principal methods are `Scene_Update` (`0x0002d100`), `Scene_PostUpdate` (`0x0002e634`),
`Scene_PrepareRender` (`0x0002ee0c`), and `Scene_SubmitRenderables` (`0x0002f088`). Named
game-lifecycle methods now recorded in Ghidra include:

- `Scene_LoadDay` `0x0002c3e0`;
- `Scene_UnloadLevel` `0x0002c700`;
- `Scene_SetLoadMapParams` `0x0002c87c`;
- `Scene_LoadNextLevel` `0x0002c900`;
- `Scene_LoadMap` `0x0002c984`;
- `Scene_BeginMapLoad` `0x0002ca50`;
- `Scene_FinishMapLoad` `0x0002d018`;
- `Scene_ReturnToMainMenu` `0x0002ec28`;
- `Scene_LoadSave` `0x0002f864`;
- `Scene_ResetEnvironmentAudio` `0x0002f6bc`;
- `Scene_DrawAuthorization` `0x000302fc` and `Scene_BeginAuthorization` `0x00030dd0`.

`GameEngine_BindSceneInterface` (`0x00070464`) initializes scene rendering and populates the
`GameSI` context with the scene, unit manager, camera controller, player, GameUI, audio/resource
managers, BSP, and control map before calling `SimpleScript_SetScriptInterface`. This is the
required integration model for the portable `game::Scene` and `game::GameSI`.

The 0x208-byte `GameCameraController` includes all eight mode callbacks,
`CameraTrigger`/`LightTrigger` layouts, randomized environment channels, exact door transitions,
ending-specific titles, and game-over presentation. The detailed field tables, mode semantics,
environment algorithm, command list, and verification are in `symbian3rd_camera.md`.

The scene includes the following behavior that was not covered by menu work:

- new-game/day initialization and day-specific SBN loading;
- SST episode selection and incremental SBP loading, including the day-1 fallback;
- next-level/next-day transitions, door playback, fades, spawn position/direction, and camera
  restoration;
- map submission and game-unit update/post-update ordering;
- listener selection between player and camera;
- randomized environment audio and music transitions;
- day-title and game-over rendering, including Ink progression and restart/menu actions;
- authorization/registration flow and its gating of scene processing;
- full save/load and the script sidecar.

## `GameSI` and script commands

`GameSI_Ctor` is `0x000636e0` (duplicate constructor `0x00061df0`), and `GameSI_ExecuteCommand` is
`0x0006528c`. The executor indexes a table at `0x00140cc0` by `commandId - 43`. It contains **218
eight-byte records** for IDs **43–260**:

```c
struct GameSI_Callback {       // 0x08 bytes
    void *handler;             // +0x00
    int32_t thisAdjustment;    // +0x04; all observed entries are zero
};
```

Each callback receives the argument-pointer array, argument count, and output `ScriptValue` as
selected by the generic script interface. The native `GameSI` is 0x738 bytes: `ScriptInterface` at
0, context pointers at `0x40`–`0x60`, reserved word at `0x64`, and the callback array at `0x68`. The
context order is scene, manager, camera controller, player, GameUI, audio, resources, BSP, and
ControlMap.

The following scene commands are recovered and implemented:

| ID | Handler | Behavior |
|---:|---:|---|
| 53 | `GameSI_LoadNextDay` `0x00065964` | Calls `Scene_LoadDay(day + 1)`. |
| 54 | `GameSI_SetLoadMapParams` `0x000659ac` | Takes door/resource word, two fixed XYZ vectors, and an RGB short triple. |
| 55 | `GameSI_LoadNextLevel` `0x00065b18` | Takes signed-short map and episode IDs. |
| 56 | `GameSI_LoadMap` `0x00065b78` | Takes a signed-short map ID; `day1/ep0` passes 2008. |
| 57 | `GameSI_IsMapLoaded` `0x00065bc0` | Writes `mapProgress == 100` to the output. |
| 58 | `GameSI_SetEventFlag` `0x00065c10` | Sets the selected byte at scene `0x1afc` to one. |
| 59 | `GameSI_GetEventFlag` `0x00065c64` | Returns whether that event byte is nonzero. |

ID 69 is also an original empty callback at `0x00066504`, in addition to IDs 258 (`0x00064fd0`) and
260 (`0x00065034`). ID 259 (`0x00064ff8`) writes one to shared script word 255. These callbacks have
no shipped-script use and must not be assigned invented meaning. The complete ARM address table is
preserved in `Reversed_Game/src/game/GameSI.cpp`, and every entry has an explicit handler. Only the
four ARM-confirmed empty callbacks are no-ops. The complete signature and test matrix is in
`gamesi_matrix.md`.

A direct parse of all 217 shipped Mobile SST files found:

- 19,251 host-command calls in total;
- 2,261 calls to generic IDs 37–42; ID 36 is unused;
- 16,990 calls to game IDs 43–257;
- 162 of the 215 game IDs used, with 53 game IDs unused;
- no use of IDs 258–260.

Every callback now has directed coverage. The 53 unused game IDs and three final slots are exercised
with synthetic scripts because loading shipped scripts alone cannot reach them.

Confirmed ARM-derived examples illustrate why the stale tables must not be used:

| ID | Handler | ARM-confirmed behavior |
|---:|---:|---|
| 149 | `GameSI_AddEventTrigger` `0x00068b78` | Constructs an `EventTrigger` with ID, count, string, and bounds. |
| 153 | `GameSI_AddPickTrigger` `0x00068df0` | Constructs a `PickTrigger`. |
| 154 | `GameSI_EnablePickTrigger` `0x00068f34` | Sets pick-trigger enable state. |
| 155 | `GameSI_AddDoorTrigger` `0x00068fa4` | Constructs a `DoorTrigger` with map/spawn/direction/bounds data. |
| 158 | `GameSI_EnableDoorTrigger` `0x000692d0` | Sets door-trigger enable state. |
| 159 | `GameSI_AddActTrigger` `0x0006934c` | Constructs an `ActTrigger` from ID and six fixed bounds values. |
| 160–163 | `0x00069450`, `0x000694b8`, `0x00069578`, `0x000695f8` | Set option count/string, get selection, clear selection. |
| 165 | `GameSI_EnableActTrigger` `0x0006979c` | Sets act-trigger enable state. |
| 166 | `GameSI_AddHideTrigger` `0x0006980c` | Constructs a `HideTrigger`. |
| 169 | `GameSI_AddItemTrigger` `0x00069b0c` | Constructs an `ItemTrigger`. |

IDs 229–257 form a further thing/item/player command family with distinct handler addresses. They
include animation pause/frame/completion, break model/animation/sound, push sound, rotation,
absolute/relative/smooth movement, destruction, depth bias, removal/existence/hit/bounds tests,
lighting/pushability, magic-cube orientation, and player inventory operations. Related earlier
handlers are not automatically interchangeable aliases; implement each slot from its own ARM body.

`CalcRank` at `0x000669fc` is intentionally empty in this build. Preserve that no-op instead of
inventing a ranking algorithm.

## Player and player states

`Player` multiply inherits `Creature`, `StateMachine<Player>` at 0x6f0, and `CameraSpot` at 0x704.
`Player_Ctor` is `0x0003867c` (duplicate `0x00038234`). ARM call evidence gives its parameters as
`(resources, renderer, bsp, scene, audio, states)` after `this`. Its embedded `GunFire`, sword model, physics, combat,
QTE, inventory, note/event state, and camera bindings are all game work.

The primary vtable's slots 28–34 implement the `CameraSpot` getters/setters: `Player_GetPosition`,
`Player_GetRight`, `Player_GetUp`, `Player_GetForward`, `Player_SetRight`, `Player_SetUp`, and
`Player_SetForward` (`0x000380bc`–`0x000381f8`). The three setters copy directly into object zero's
axis vectors at `0x38198`–`0x381b0`, `0x381d4`–`0x381ec`, and `0x3820c`–`0x38228`; unlike
`VisUnit_SetAxisX/Y/Z`, they do not recompute the corresponding stored axis lengths.
`VisUnit_SetDirection` subsequently multiplies its normalized forward/right/up vectors by those
retained lengths at `0xd9a68`–`0xd9c40`, then copies the results without recomputing the lengths.
Portable `RestoreAxes` preserves this copy-only behavior, including the SceneCameraSpot dispatch path.

For example, `Player_SetRight` loads object zero and copies directly into `axisX` at `0x38198`–
`0x381b0` (`bl ObjectGroup_GetObject`, `add r0,#0x30`, `bl FixedVec3_Copy`), with no `FixedVec3_Length`
call or length store. `VisUnit_SetDirection` reads the old X length at `0xd9a90`, calls
`FixedVec3_Scale` at `0xd9aa0`, and copies the result at `0xd9ab0`; the Y and Z sequences likewise use
their prior stored lengths. These direct stores, rather than the similar `VisUnit_SetAxis*` wrappers,
are the behavior now covered by the portable tests.

`Player_SaveState` and `Player_LoadState` are `0x0003d4f4` and `0x0003d278`.

`PlayerStateSet` contains all 20 concrete states and 80 state-specific virtual implementations:

- `CStand`, `CRun`;
- `CAttackA1/A2/A3`, `CAttackB1/B2/B3`, `CAttackC1/C2/C3`;
- `CHurt`, `CHurt2`, `CHurt3`, `CHurt4`, `CDie`;
- `CPush`, `CQTE`, `CHide`, `CFPS`.

`PlayerStateSet_InitializeStates` (`0x00032c50`) registers them in slots 0–19. Every
enter/exit/update/registration body and its chain transitions are implemented. The concrete `Player`
owns `Sword` and `GunFire`, uses the real control map and camera, and connects death to scene
game-over. Player commands 117–148 and 255–257 are implemented. Native layouts, animation actions,
combat tables, QTE/hide rules, save order, and exact frame tests are in `symbian3rd_player.md`.
Concrete pushable and enemy descendants use and connected them to the same combat interfaces.

## Unit manager, things, and map entities

`MyGameUnitMgr_Ctor` (`0x0003fce4`) extends the generic manager with content tables, enemy pools,
lensflares, map data, player/trigger links, statistics, and persistence. Important recovered methods
are:

- `MyGameUnitMgr_InitializeEnemyPools` `0x000419b0`;
- `MyGameUnitMgr_PrepareDayEnemies` `0x00042ba0`;
- `MyGameUnitMgr_Reset` `0x00043b40`;
- `MyGameUnitMgr_LoadDayContent` `0x00043de4`;
- `MyGameUnitMgr_EntityFactory` `0x00043ed8`;
- `MyGameUnitMgr_Update` `0x0004519c`;
- `MyGameUnitMgr_SubmitRenderables` `0x00045414`;
- `MyGameUnitMgr_LoadUnitState` `0x00048314`.

`MyGameUnitMgr_GetEnemyBucket` (`0x00047cb0`) only
returns bucket zero's count/head record; the sole `bl` at `0x00045408` discards the result and has no
state-writing side effect. The actual Talk pre-pass is the type-filtered bucket-4 loop at the start
of `MyGameUnitMgr_Update`, followed by the ordinary unpaused second update documented with Talk.

The SBP factory handles camera triggers (type 10), light triggers (type 11), six fog/header words
(type 102), and lensflare entities (type 202), alongside the ordinary map-model path.
`BspUnit_LoadEntity` (`0x000fd5c0`) and `BspUnit_Submit` (`0x000fd790`) implement concrete map-model
entity configuration, animation, transparency selection, and queue submission. The portable scene
now uses these methods through `game::BspUnit`, not the former generic `BspEntity` submission path.

The game layer implements `Breakable`, `Pushable`, `Pickable`, `ElectricSaw`, `StayBox`, `Trap`, and
all seven script-created interaction triggers, including state records and commands. `Sword`,
`CameraTrigger`, and `LightTrigger` are concrete game classes; Light persistence does not replace
the map-trigger/controller logic. `symbian3rd_mapunits.md` and `symbian3rd_triggers.md` record
native layouts and exact behavior. The concrete StayBox enemy-pool host is implemented.

The trigger unit-type words confirmed by constructors are Event `0x1b`, Camera `0x20`, Act `0x21`,
Door `0x22`, Hide `0x23`, Light `0x24`, Pick `0x25`, Item `0x27`, and Talk `0x28`. `Breakable`,
`Pushable`, and `Pickable` use `0x1c`, `0x1d`, and `0x1e`; `Trap` uses `0x1f`.

## Enemy hierarchy

`Enemy` extends `Creature` with 22 additional virtual slots (28–49). They cover model/animation
setup, spawn/reset, perception, idle/alert/chase/attack updates, attack selection and hit tests,
damage, death, and save/load. `Enemy_Die` (`0x0007561c`) is shared by many classes and performs the
common death transition, statistics update, sound/animation, and player notification. Enemy save
adds four big-endian 32-bit state words to `VisUnit`: type, navigation-enabled, health, and state.
This common layer is implemented; see `symbian3rd_enemy.md` for the layout, states, commands, and
tests.

The hierarchy has **18 named concrete classes**: 17 ordinary pool classes plus `Boss`. The pool
variants are:

`Bully`, `BullyDay3`, `BullyDay5`, `DarkKen`, `FatMaid`, `Ghost`, `Kate`, `Lamper`, `Lord`, `Maid`,
`Maid2`, `Maid3`, `Prisoner`, `Sam`, `Victor`, `Weed`, and `Worm`.

`MyGameUnitMgr_InitializeEnemyPools` constructs only slot 0 for singleton types and all eight slots
for non-singleton types, assigns the player and manager, and initializes their shadows.
`MyGameUnitMgr_PrepareDayEnemies` selects resources and outfit variants by day. `Boss` has separate
construction/behavior from the ordinary pool and must not be omitted merely because it is not in
that pool's constructor loop.

Every pool row uses the native classes documented in `symbian3rd_maidbully.md`,
`symbian3rd_specialenemies.md`, and `symbian3rd_namedenemies.md`; the adapter has been removed.
Special perception, movement, attacks, transformations, death, linked actors, Lord's encounter, and
Boss scripting are implemented individually. Boss remains outside the ordinary pool and has no
native constructor caller in this binary.

## Full save format and unit reconstruction

`Scene_SaveSave` (`0x0002ff34`) and `Scene_LoadSave` write/read the complete stream after the
44-byte header: day/map, music and environment resources, both `0x2800` progression blocks, gun HUD,
player, manager/content, typed units, and the separate `spt\\slot%d.sav` script archive. The
header's `0x14` word is the displayed save number; play time is at `0x24`.

The native `MyGameUnitMgr_LoadUnitState` switch handles 0, 4, `0x1b`–`0x1f`, `0x21`–`0x23`, and
`0x25`–`0x28`. Record `0x26` consumes the next embedded 0x6c-byte StayBox at manager `+0xa28`; it is
not pooled-enemy reconstruction. PickTrigger appends its linked-thing ID. Map camera/light entities
are rebuilt from BSP data.

Native writing can nevertheless emit concrete enemy tags `0x0a`–`0x1a`, and the native writer omits
embedded StayBoxes. Portable persistence deliberately completes those asymmetries with concrete-pool
enemy reconstruction and explicit StayBox emission. Reverse-order bucket insertion and post-reset
player visual replay provide deterministic second-save bytes. The complete schema, native/portable
distinction, validation, and tests are in `symbian3rd_savegame.md`; `SaveGame.cpp` owns the complete stream.

## Game-data tables

### `itemdata.sdt`

`LoadItemDataSdt` (`0x00045d98`) parses 67 52-byte item records and 65 12-byte text records, exactly
4,272 bytes. Item fields are now confirmed as name string, 32-byte model name, directional
combination input/result, and description string. Text IDs 1000–1999 populate documents and
2000–2099 populate photos; there is no separate populated model-text section. The 0x264-byte runtime
item includes its 0x20c-byte `Object`, 64-character model name, those four words, saved runtime
state, and model unlock. About-model rendering shares this same item array. See
`game_data_tables.md` for complete layouts and consumers.

### `gameitem1.sdt`–`gameitem7.sdt`

`LoadGameItemSdt` (`0x00046288`) reads a 32-bit group count and
**two 32-bit header words per group**, not a packed `{int16 id, int16 count}` pair. Each 0x60 record
contains item ID, pickup dialog title text ID, 16-byte packed model name, position, three
orientation axes, and pickup bounds. `PickTrigger_Update` consumes the title field. Shipped group counts are 9, 13, 13, 18, 14, 4, and
3. `MyGameUnitMgr_SpawnMapItems` (`0x00047198`) selects the first matching map group and creates
`Pickable`/`PickTrigger` pairs.

### `einfo1.sdt`–`einfo5.sdt`

`LoadEnemyInfoSdt` (`0x00046750`) uses the same eight-byte
group-header rule. A 0x20-byte spawn contains enemy type, position, direction, and waypoint count,
followed by 0x1c-byte `{position, waitTime, direction}` waypoints. Runtime entries are 0x24 bytes
with active/type/unit-ID/count words and a nested pointer; groups hold 32 entries in 0x484 bytes.
Shipped group counts are 0, 4, 9, 1, and 5. Missing day-6/day-7 files are valid. Spawn and
persistence consumers are documented in `game_data_tables.md`.

### `message.sdt` and `domain.sdt`

These are not UI string hierarchies. `GameEngine_Init` reads 512 bytes from `message.sdt` into two
256-byte encrypted license/message buffers, with an external-file fallback.
`Scene_SendAuthorizationSms` decrypts them for its SMS recipient/body. `domain.sdt` is a 36-byte
opaque record with no string or code consumer in this ARM build. The portable implementation
preserves it as a fixture without inventing a role. See `symbian3rd_license.md`; neither file is
decoded with `ParseStateSdtTable` or treated as item text.

### Resource-name and statistics tables

`InitializeAnimationResourceNames` (`0x00089238`) fills 260 names. `InitializeSoundResourceNames`
(`0x00088594`) fills 142 named slots following a reserved
empty index 0, producing a 143-slot indexed table now present in `src/game/ResourceNames.cpp`.
`Scene_InitializeDoorResources` (`0x0002b554`) has 22 model records and two 22-entry sound-index
arrays; animation entries 238–259 mirror the door models. The HUD/inventory/map/QTE/story,
item-effect, statistics, and runtime-unlock consumers are implemented; `symbian3rd_gameui.md`
records them. Full scene save records and script sidecars are documented in
`symbian3rd_savegame.md`.

## Game UI and progression

`GameUIDlg_Update` (`0x000566cc`) and its helpers include much more than the portable menu shell:

- normal HUD and player status;
- interaction prompts, tutorial text, subtitles, story/door displays;
- portrait/simple/choice dialogs and selection results;
- QTE display/input/result handling;
- inventory acquisition, use, combination, descriptions, and item effects;
- map/floors/markers and files/documents;
- game-over, options, controls, and return/exit flows.

`GameUI` resource pointers connect it to the player, scene, unit manager, content records, and map
state. These consumers live in `game::GameUiController` and `GameUIDlg`, including the native
statistics and unlock updates. ID 81 opens the map,
`CalcRank` remains the original no-op, and ID 83 is another confirmed empty callback. Full layouts,
map tables, dialog quirks, command IDs, and verification are in `symbian3rd_gameui.md`.

## License and platform services

The recovered RTTI includes `ClientSession`, `MyClientSession`, `SessionDevice`, `HttpSession`,
`TCPSession`, `CSocketReader`, `CSocketWriter`, `CIMEI`, `CPhoneObserver`, and
`CSmsSessionObserver`. Their portable protocol/device boundaries live in `game::License` and
`src/platform`. The day-1 door checks slot 7, scene phases use slots 7/9/12/14, and the current
binary's helper ignores the requested slot and compares against hard-coded 9. The default
`CrackedBinary` policy preserves that observed behavior; `OfflineAuthorized` is explicit test/host
policy only.

`MainUIDlg` mode 4 and scene authorization now implement native text, connection/retry/cancel, SMS
progress/failure/timeout, and gating. Protocol records use libdes DES and MD5 with initial/session
schedules. The default host test identity is the Luhn-valid test IMEI `001001000000007` on Linux and
Windows; host SMS is deterministic, network is unsupported unless injected, and SDL haptics report
unsupported when rumble is unavailable. Detailed records, suspected crack evidence, and test
coverage are in `symbian3rd_license.md`.

`CSymbian3rdApplication`, `CSymbian3rdDocument`, `CSymbian3rdAppUi`, and `CSymbian3rdAppView` are
Symbian shell classes rather than new game logic. They matter only for lifecycle, focus/suspend,
vibration, and service ownership; the SDL app should not reproduce Symbian UI boilerplate.

## Native analysis notes

Native layouts, function addresses, and recovered semantics are recorded with their owning
subsystems. The current `out.bin` database resolves native offsets directly despite reporting image
base `0x8000`; do not apply a second bias. Ghidra writeback history is not required to use this
document.

## Parity native behavior

These scoped native-behavior records belong to the parity rows in the linked scope files in `../status/parity/INDEX.md`. Dispositions and tests are not repeated here.

| ID | Scoped native behavior and branches |
|---|---|
| <a id="p08-a01"></a>**P08-A01** | Both compiled bodies store initial day 1 at Scene+0x38. |
| <a id="p08-a02"></a>**P08-A02** | Prompt=-1; content load precedes platform-clock RNG seed; manager+0x194 pause is cleared directly; shared variables then clear. |
| <a id="p08-a03"></a>**P08-A03** | Clear triggers/unfreeze, queue map/episode, then clear player fpsActive(+0x9e0) and hideReturnFPS(+0xa04). |
| <a id="p08-a04"></a>**P08-A04** | Vtable+0x34 is LoadMaterials, not visibility. The later store at `0x2ca20` clears presentationVisible only. |
| <a id="p08-a05"></a>**P08-A05** | Door zero directly seeds desired/current camera fields, then computes transition target; no fixed-mode setup. Nonnegative door calls navigation=true. |
| <a id="p08-a06"></a>**P08-A06** | Preserve health, generic visibility and other unwritten fields; reset transient combat/QTE/death/path state. Active FPS exits and clears itself. |
| <a id="p08-a07"></a>**P08-A07** | Unload calls navigation=true. Manager reset clears buckets/lensflares/timers only; no pause or interaction reset exists. |
| <a id="p08-a08"></a>**P08-A08** | Sub-1000 maps use `0%d.sbp` without an underscore; 26 chunk steps, current-day then day-1 fallback, `100 + delay` (`delay` 2 on restore timer 29 or non-restore script state 3, else 1), 102->103 and finalization order. |
| <a id="p08-a09"></a>**P08-A09** | Timer 28 disables navigation, not visibility. Timer 31 calls StartFade only when Renderer_IsFogEnabled()==0; stage 4/close sound still occur. |
| <a id="p08-a10"></a>**P08-A10** | Clear native day/transition-stage/pending/day-title/authorization stores and call InitializeGameState/Unload/LoadMenuBackdrop; do not reset mapId/progress/transitionTimer. Native has no Scene gameOverStage or specialDoorIndex fields (deathState is player+0x7cc; special doors use GameUI subtitle). |
| <a id="p08-a11"></a>**P08-A11** | Door post-update has no special-door high-word exclusion; ordinary order is BSP PostUpdateEntities, player PostUpdate, then deathState game-over handling, then manager PostUpdateUnits on fallthrough paths. deathState is the game-over state word: 2 runs Ink and sets 3; 3 draws SDT 7/3 at 0x2e7b8 first, checks Number6(8)/Accept(19) restart and SoftRight(18)/Number9(11) menu return, and stores deathState 0 on those paths (0x2e9cc, 0x2ea28). |
| <a id="p08-a12"></a>**P08-A12** | BSP prepare/render/visible submission precede engine+0xca34 gate on player/units. No GameUI-mode switch exists in the scene body. |
| <a id="p08-a13"></a>**P08-A13** | Mode-0 completion saves/disables fog and disables preparation; close restores preparation, saved non-fade shader and conditionally saved fog. |
| <a id="p08-a14"></a>**P08-A14** | Pickup selects mode 6, clears error timer and disables scene preparation without executing mode 0. |
| <a id="p08-a15"></a>**P08-A15** | Native constant is 10056 from 0x2740+8, not 10000. Slot-7 failure begins authorization and clears input; normal door handling then continues. |
| <a id="p08-a16"></a>**P08-A16** | Four resources/channel, next-delay=-1 selection, finished-voice gate, elapsed>=delay, random ranges and player/camera listener selection match. |
| <a id="p08-a17"></a>**P08-A17** | Day-7 `7nd_a` selection, centered blits, fade polling and shader choices match. |
| <a id="p08-a18"></a>**P08-A18** | Inlined game-over restart (0x2e7f0–0x2e9cc): shader/ink/input/camera/prepare/control-map setup, RestoreDayState, Player_Reset, script/camera Reset, manager map=-1 and restoreSavedState=0, InitializeGameState(engine,1,1) at 0x2e988, copy 0x2800 event snapshot, Scene_LoadDay(day), then store player deathState=0 at 0x2e9cc. |
| <a id="p08-a19"></a>**P08-A19** | GameEngine_LoadSaveSlot (0x7143c) schedules slot restore by storing Scene+0x998 (0x7158c) and calls MyGameUnitMgr_ResetRandomSeed at 0x715c0 before Scene_Update decodes Scene_LoadSave (0x2d438). Helper 0x43e38 passes platform clock low word to Random_SetSeed and directly clears manager pause +0x194; reset is not gated on body-load success (Scene_Update ignores Scene_LoadSave return at 0x2d43c–0x2d444). Only other native caller is Scene_LoadDay at 0x2c590. |
| <a id="p08-a20"></a>**P08-A20** | All 22 door model/open/close entries match native-initialized memory. Actual day resource counts are 9,13,13,18,14,4,3. |
| <a id="p08-a21"></a>**P08-A21** | These bodies are intentionally empty or true compiled duplicates. |
| <a id="p08-a22"></a>**P08-A22** | Native unchecked malformed pointers, resource errors and stale trigger pointers can fault; portable guards valid behavior while preventing those faults. |
| <a id="p10-c00"></a>**P10-C00** | Reset destroys buckets 1,2,4,5,6,7, resets bucket heads, clears lensflare count and writes 32 timer pairs to -1. It does not clear pause or StayBox count. Day loading derives numbered resources from scene day and zeroes exactly 0x1000 door-state bytes. Manager save/load transfers that raw block. |
| <a id="p10-c01"></a>**P10-C01** | Map assignment snapshots old spawn records, stores map, and resets one slot for singleton types 1,2,3,8,12,13,14,15,16 versus eight otherwise. Pause invokes native slot-0x5c on bucket-0 enemies then player, then stores the flag. |
| <a id="p10-c02"></a>**P10-C02** | restoreSavedState==0 calls SpawnMapItems then SpawnMapEnemies. Both paths clear pause and StayBox count. |
| <a id="p10-c03"></a>**P10-C03** | Types -1/0 allocate/load BspUnit; all others forward to manager and return null. Manager handles camera 10/bucket6, light 11/bucket7, six signed header words 102 and lensflare 202. Type 202 skips exactly count==16, loads three elements and parses pair zero. |
| <a id="p10-c04"></a>**P10-C04** | Signed-byte variant selects ordinary/Breakable/Pushable/Pickable. Loads model/materials, applies native option-dependent material-0 replacements, sets ID/position/axes, updates object zero, stores collision, sets manager/leaf and inserts bucket 2. Pickable then receives bounce and collision=0. Command hardcodes collision=1 and writes inverted Boolean to render mode 0/1. |
| <a id="p10-c05"></a>**P10-C05** | Each body allocates the confirmed native layout, installs player/control/UI/manager links, copies fields/bounds and inserts bucket 4, 1, or 5 respectively. Hide subtracts one from script mask. Talk snapshots the controller position. FindStayBox scans active 0x6c-byte slots in ascending index order. |
| <a id="p10-c06"></a>**P10-C06** | Type-0x28 bucket-4 pre-pass always runs. Unpaused path increments active timer pairs, updates active StayBoxes, then all units. Paused path updates bucket 1 then only Item type 0x27. Final unpaused helper returns bucket 0 and is discarded; it does not update Talk. |
| <a id="p10-c07"></a>**P10-C07** | Base unit submission precedes active lensflares; each active lensflare enters queue 6 in ascending slot order. |
| <a id="p10-c08"></a>**P10-C08** | First map-ID group wins; zero item IDs are skipped. Each 0x60 record creates Pickable/PickTrigger with descending IDs from 9999, links the mutable item ID, then forwards title text and pickup bounds. |
| <a id="p10-c09"></a>**P10-C09** | IDs and special missing-ID results follow native branches. Item commands 170/171 use untyped bucket-4 results; 171 directly stores the Boolean at `+0x54`, the enabled word for Item/Act/Pick/Hide/Talk, while Event/Door use that offset for unrelated state and a genuinely absent ID causes an invalid native store. Event count uses sign-extended low byte; Act index 0/5 aliases title and 6 targets prompt. Talk line reads signed shorts then stores text16/duration8/camera8. StayBox attaches before prepending the record. |
| <a id="p10-c10"></a>**P10-C10** | Trap/thing creation and removal buckets, direction/collision/visibility, animation playback order, alternate model/material/animation calls, rotations, position-versus-move bounds asymmetry, depth/lighting/texture and break event all match native consumers. Bounds Outside swaps native result predicates exactly. Magic-cube probes native X/Y/Z offsets +0x30/+0x3c/+0x24 with strict 0x1999 and signed-Y result order. |
| <a id="p10-c11"></a>**P10-C11** | Argument 3 calls `GetShort` (`0x6dbc8`, `LSL16`/`ASR16` `int16_t` sign extension) at `0x6c544` (`lh $a3` on A320), producing a signed 16-bit period; args 1 and 2 use raw 32-bit `GetFixed` (`0x6dbfc`). The material sets intensity speed to 0 when `period == 0` and otherwise computes `FixedMultiply(max - min, FixedDivide(fixedOne, period << 16))`. |
| <a id="p10-c12"></a>**P10-C12** | With native `GetShort` arg3, `period` is an `int16_t`, so `period << 16` is zero exactly when `period == 0`, which takes the material's explicit zero-speed branch before LSL16 or division. A raw `0x10000` word therefore becomes `period = 0` (speed 0), and no `int16_t` period reaches Symbian `__aeabi_idiv0` from this command. |
| <a id="p10-c13"></a>**P10-C13** | Both manager constructors contain 200 corresponding instructions with identical callee sequence and field effects. Four textual differences are literal addressing/register allocation around the same vtable and +0x2d4 stores; both literal pools point to `0x13e298`. ClearDayResources is empty. |
