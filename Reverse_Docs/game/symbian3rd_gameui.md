# Symbian 3rd GameUI, HUD, maps, inventory, and extras

**Covers:** Symbian 3rd GameUI, HUD, maps, inventory, and extras.
**Read when:** working on this format, subsystem, analysis, or its native evidence.
**Read instead:** `../README.md` for navigation; `../conventions.md` for shared evidence and status rules.


## Evidence and portable ownership

This document records the game UI/runtime behavior from the ARMv5 Symbian binary. Addresses are
native offsets; addressing follows `../conventions.md`.

The implementation is split without creating a second UI system:

- `src/soft3d/GameUIDlg.*` retains the existing SDT dialog, menu/input state, native overlay state,
  and resource acquisition.
- `src/game/GameUiController.*` supplies concrete gameplay drawing, player/content synchronization,
  item operations, map projection, and item-model submission.
- `GameUiController` implements the existing `TriggerUiHost`; `Scene` owns it and installs it as the
  manager's real interaction UI. The old `InteractionState` remains useful as a standalone
  test/fallback host, but is not the application's production substitute.
- `Scene_SubmitRenderables` (`0x0002f088`) calls the GameUI item-model preparation hook before
  day-title drawing. `GameEngine_PrepareRender` does not call it. This native placement lets the
  later BSP preparation preserve the map during menu sliding instead of leaving it cleared behind
  the briefly visible models. Item preparation also replaces the renderer's current view matrix in
  modes 1/2/6/10/14; native BSP projection consumes that renderer matrix, not a forced world-camera
  matrix. Portable `Scene::PrepareRender` now skips world BSP/object rendering in those opaque
  model-view modes, preventing queued world props from surviving the black clear; slide modes 0/11
  retain the backdrop. This is an intentional portable integration guard, not an invented native
  branch. Item models already queued by `Scene_SubmitRenderables` remain intact. Inventory and About
  use the same controller-owned `Object` array.
- Full scene save records and script sidecars are implemented. The save menu invokes the
  real slot callback and `Scene::SaveSaveSlot` writes the complete scene; `LoadDlg` continues to use
  the 44-byte header only for display. See `symbian3rd_savegame.md`.

## Native `GameUIDlg` layout

The recovered native object is **0x524 bytes**. Ghidra stores `GameUIDlgLayout` with named fields
and explicit padding, plus `GameUIMapMarkerRecord` (0x0c). The main regions are:

| Offset | Native contents |
|---:|---|
| `0x238` | Temporary photo texture. |
| `0x244` | Small digit texture. |
| `0x248` | Menu mode: -1 game, 0/11 transitions, 1 main, 2 inventory, 3 map, 4 files, 5 options, 6 examine, 7 bindings, 8/9 confirmations, 10 item actions, 12 completion, 13 save, 14 combination. |
| `0x254`–`0x268` | Six interaction-prompt textures. |
| `0x26c`, `0x270` | Prompt ID and animation frame. |
| `0x274`–`0x284` | QTE time, zero-based key, blink/mash mode (reused as failure counter), failure flag, and wait-hint mode. |
| `0x288`–`0x2d4` | QTE key, alpha, result, guide, and waiting-hint textures. |
| `0x2dc`–`0x2e4` | HUD bar and left/right help textures. |
| `0x2f8`–`0x318` | Current map texture, four floor textures, map ID texture, offsets, and floor. |
| `0x324`–`0x338` | Three story panels, portrait, and directional player-marker textures. |
| `0x340`–`0x374` | Dialog kind/active/text, four options, secondary label, line/result/count/portrait/timer state. |
| `0x378`, `0x37c` | Hide-mask active and resource index. |
| `0x380` | Item error-message timer. |
| `0x384`–`0x38c` | Player, base font string manager, and GameEngine pointers. |
| `0x390` | Item action; reused as map blink direction. |
| `0x3bc` | Combination source; reused as map blink frame. |
| `0x3c4`, `0x3c8` | Portrait and simple-dialog text widths. |
| `0x3d0` | Item-preview view matrix. |
| `0x410` | Menu-open flag (distinct from mode `+0x248`). |
| `0x430`, `0x434` | Subtitle active and text ID; special doors use the same path. |
| `0x438` | Direct-map flag. |
| `0x43c`–`0x444` | Shared selection, document scroll, and document-view flag. |
| `0x448` | Eight 12-byte `{int x, y, type}` custom marker records. |
| `0x4b0`–`0x4c0` | Gun HUD enable (`0x4b0`), `qiang_01` fill (`0x4b4`), `qiang_02` level-0 background (`0x4b8`), `qiang_03` level-1 background (`0x4bc`), and `qiang_04` level icons (`0x4c0`). |
| `0x4c4`, `0x4c8` | Two door-marker textures. |
| `0x4e4` | Eight `{sin,cos}` map-direction vectors. |

`GameUI_ResetLevelState` (`0x0005fc10`) clears menuOpen, item/map/direct actions, combination source,
shared selection, prompt state, dialog kind/active/text/options, hide state, active QTE state, map floor,
dialog timer, subtitle state, item error, centering and the photo pointer. It stores zero rather than -1
for combination source, hide index and subtitle text. It does **not** clear custom marker descriptors,
dialog result/secondary/lines/count/portrait, save status, gun-HUD enable, map offsets, document-view
state, or QTE wait-hint mode `+0x284`. Initialization at `0x00055360` is a separate sequence and must
not be confused with this narrower reset. Portable `Scene` owns QTE fields (`qteUiMode` doubles as
`+0x27c` active mode / failure counter via `AdvanceQteFailureFrame`); the reset hook calls `ShowQte(1,0,0)`
and preserves wait mode `+0x284`, matching native `+0x27c`/`+0x284` reset writes.
Day resource loading (`0x562dc`) loads `qiang_01`–`qiang_04` from `.\ui\` at cache level 2 for day 5,
nulls all four pointers otherwise (`0x563ac`), and zeroes `+0x4b0` on the common tail (`0x563dc`).
`GameUI_ClearDayResources` (`0x563fc`) is an original empty body.

The uncalled getter at `0x0006e120` returns inherited storage: `+0x80` is inherited Dialog
element-template 1 `value3`, not an unknown GameUI gameplay field. It is now named
`GameUI_GetDialogTemplate1Value3` in Ghidra. The portable generic `Dialog::GetElementTemplate` API
exposes the same storage, so no duplicate GameUI wrapper was added.

## HUD and overlay order

`GameUIDlg_Update` (`0x000566cc`, vtable `+0x14` at `0x13f47c`) is called first by
`Dialog_UpdateAndRender` (`0xf8480`), then empty `Dialog_Update` (`0xf84e4`, `+0x10`); base `Dialog`
draws no SDT states here. Non-menu path (`menuOpen` `+0x410` == 0 -> `0x59808`): `transitionTimer`
(`Scene+0x9cc`) != 0 (`0x59818`) skips to tail `0x59eb4`. With timer 0, `deathState`
(`player+0x7cc`) == 2 draws SDT `7/1`/`7/2`; any `deathState != 0` returns without subtitle. Only
timer 0/death 0 call in order prompt, QTE, hide mask, dialog, health, gun HUD, then input/note/item
blocks, then tail `0x59eb4` (`RenderSubtitle` `0x5e3e8` if `menuOpen == 0` for any death state).

Prompt (`0x5a518`) checks `+0x26c` != -1, pre-increments `+0x270` (`0x5a554`), and blits cell
`((frame&15)>>2)` of width `W>>2` at `(blitterW-cellW-1, 1)`. Health (`0x5a4a8`) advances `7/0` via
`Dialog_AdvanceElementTime` for subtitle 0 and signed `0 < health <= +0x738` (`maxHealth/3` from
`Player_Reset`, 33 at max 100). `GameUIDlg_RenderInventoryHealth` (`0x0005a3f4`) is the portrait's
health-status overlay, not a current/max-health selector. It reads signed player health at `+0x730`
and the danger threshold at `+0x738`: health `<= threshold` selects state-0 element 8; otherwise
health `<= threshold << 1` (wrapping 32-bit shift) selects element 9; otherwise element 10. Native
calls at `0x00056b1c`, `0x000570a8`, `0x00058934`, `0x00058e48`, and `0x00059274` cover the main
menu, inventory, examine, item-action, and combination paths. Portable `GameContent` carries current
health/threshold from the player, and `GameUIDlg::RenderInventoryHealth` now runs in all five paths.

QTE (`RenderQte` `0x5a6cc`; `ShowQte` `0x5ac74`, `FailQte` `0x5acdc`): `+0x274` time, `+0x278`
zero-based key, `+0x27c` mode/failure counter, `+0x280` failure flag, `+0x284` wait mode (priority
`+0x284` -> `+0x280` -> active). Show writes `key-1`/`time`/`mode` and zeroes `+0x280`/`+0x284`;
fail stores `0,0,1,0` to `+0x274`/`+0x27c`/`+0x280`/`+0x284`; level reset keeps `+0x284`. Active
(`qteTime>0`, `0<=key<=3`) decrements `+0x274` (`0x5aa18`) before blink (`Input_IsKeyDown(key+13)`
if mode 0 else `qteTime % (mode*2) <= mode`); draws `+0x288` icon with `+0x2a8` alpha at
`((W-tw)>>1, ((H-th)>>1)+40)` and `+0x2c8` guide at `(x+22,y+28)` if mode != 0. Write
`(x,y) = ((W-tw)>>1, ((H-th)>>1)+40)`. Wait hints read only `stateTimer` (`player+0x7e4`) and
`qteDelay` (`player+0x9c0`): blends 3/4/5 for `timer<1 || timer>delay-1` /
`timer<2 || timer>delay-2` / `timer<3 || timer>delay-3` else 0 (so timer 1 is blend 4; `delay=12`
timers `12..1` give `3,4,5,0,0,0,0,0,0,0,5,4`), drawing `+0x2d0+(waitMode-1)*4` full at `(x,y)` with
blend reset to 0. Failure reuses `+0x27c` (`[P17-U03](../status/parity/P17.md#p17-u03)`):
pre-increment, draws `+0x2b8[counter>>1]` at `(x,y)` for signed `counter <= 7` (indices
`0,1,1,2,2,3,3` over 7 draws), else clears `+0x280` on render 8 undrawn, leaving `+0x27c=8`
(`0x5a904`). `CQTE` owns QTE input/results.

Gun HUD (`0x60d6c`, `0x60d84`–`0x60dd8`) requires subtitle `+0x430` == 0, enable `+0x4b0` != 0 (any
nonzero), weapon == 3 (`Player_GetWeapon`, `pSword` `+0x7b4` halfword `+0xd0`), `mapProgress`
(`Scene+0x9f0`) == -1 exact (`cmn #1`), `day` (`Scene+0x38`) != 7 (ARM-only vs A320 `0x80ab0ed0`);
no special-door guard. A320 `0x80ab0ed0` corroborates `mapProgress == -1` (`0x80ab0f24`) and A320
HUD dispatcher `FUN_80aaa66c` corroborates outer `transitionTimer == 0` (`0x80aac144`); A320 omits
`day != 7` and does not clear `+0x2f8` in its `LoadDayResources` (`XBB-932`), so ARM stays
authoritative for those two. Level 0/1/2 bg `qiang_02`/`qiang_03`/`qiang_01` at `(5,5)`; levels 0/1
partial `qiang_01` fill `{0,0,right,qiang_02_H}` with `right=(exp*W)/t0` or `((exp-t0)*W)/(t1-t0)`;
level 2 `qiang_01` full; others no bg/fill. `t0`/`t1` (`player+0x798`/`+0x79c`) = 50/100 from
`Player_Reset` only (unsaved, reset on load); wrap mul/sub, `__aeabi_idivmod` quotient `r0`. Icons
for signed `0 <= i <= level` use `qiang_04` at `(x,20)` (`x=68` step `-(W/3)-2`), `left=(i*W)/3`,
`right=left+W/3` (shipped `80x19`/`42x14`). Native derefs textures without null guards. Saved enable
loads before map load (`0x2fdfc`); native load frame 0 can have timer 0/progress 0 (`Scene_Update`
`0x2d3c8`–`0x2d4c4` exits `0x2e62c` pre-increment) and timer stays != 0 until timer-36 reset
(`0x2ddbc`) past progress -1. Native has no loading bar (`Scene_PrepareRender` `0x2ee0c` stage
clears/fades only) and no gun HUD while loading.

Hide masks use `fengmian_bj` and `fengmian_bj2` from `ui`, selected by the hide index. Subtitles
fill the top and bottom 32-pixel strips black and draw anchored base-font text in the lower strip.
Rendering is suppressed when Scene `+0x990` (show-day-title) is nonzero (`0x0005e40c`–`0x0005e41c`);
transition stage is not the native condition. A high-`0x10000` door resource index selects the same
subtitle path, with the low word as its text ID.

## Dialogs

`GameUIDlg_RenderDialog` (`0x0005e570`) implements five kinds:

| Kind | Background | Behavior |
|---:|---|---|
| 0 | `juqing_01` plus `touxiang_02` | Event text; action 5 advances one wrapped line and closes after the final line. |
| 1 | `juqing_02` | Choice; left/right clamp at the ends, action 5 records a zero-based result. Portrait mode closes and clears the four options. |
| 2 | `juqing_03` | Timed tutorial/text; setup does not change manager pause. Closes at timer zero and unpauses only when player navigation is enabled. |
| 3 | `juqing_01` | Simple message; action 5 advances lines, stores result 0, and closes. |
| 4 | `juqing_01` | Timed result; at zero stores result 0 and becomes inactive without an extra implicit close. Values outside kinds 0–3 take this same branch (`0x0005f21c`). |

`GameUI_CloseDialog` (`0x0005ded4`) clears active and secondary-label state and unpauses the
manager. **It does not clear the result.** `GameUI_ClearDialogResult` (`0x0005e380`) is the explicit
-1 reset.

Slots 0–3 are choices; `GameUI_SetDialogString` (`0x5e268`) stores unchecked at `this+0x34c+4*index`
(`0x5e2a0`), so slot 4 aliases `+0x35c`. Pickup writes slot 4 before `ShowChoiceDialog`
(`0x3f32c`/`0x3f348`); `ResetDialog` clears `+0x35c` (`0x5df44`) and all six trigger calls precede it.
All 217 `.sst` in `res.spk` use command 74 only with slots 0/1 (twice), so dual text needs host calls or
out-of-contract slot 4 after `ShowChoiceDialog`. Portable maps index 4 and guards other indices; reset
order is preserved.

Dialog fonts/geometry match native (formulas in [`sbn_format.md`](../formats/sbn_format.md#dialog-text-caller-geometry)
and [P17-U04](../status/parity/P17.md#p17-u04)): `pBaseFont` = `baseFont` (`GE+0xca38`), `GE+0xca3c` =
`secondaryFont`; kind-0 `left` = `portraitW+8`, kind-1 rect/`pointY`/managers/centering.

## Inventory, documents, and unlocks

The existing native `Player` functions remain authoritative:

- `Player_AddItem` (`0x0003c230`), `Player_UseItem` (`0x0003c76c`), and `Player_CombineItems`
  (`0x0003c940`);
- nine ordinary slots and 128 note slots;
- health packs occupy slot 0, increment the manager-owned count, heal half maximum health, and
  compact only when the count reaches zero;
- item-trigger use returns 2 and publishes the used item ID;
- combination is directional and takes **slot indices**, consumes both records, adds the configured
  result, and preserves its newly selected slot.

The portable hooks pass the selected native slot, and
the controller forwards to these player functions. Inventory/action/combination screens draw
`nameString`; examine mode draws `descriptionString`. Error text uses string 14 in red, and
selecting the same combination slot uses string 26.

Item IDs below 1001 update model unlock progression. Native document/photo unlock words are at
record `+8`, so notes 1001–2000 select `documents[itemId - 1000]` and photos 2001 upward select
`photos[itemId - 2000]`; IDs 1001 and 2001 therefore unlock index 1. Pickup titles use those same
indices (`0x0003c328`, `0x0003c360`, `0x0003f250`, `0x0003f2a8`). The portable
`GameConfiguration` remains the persistent unlock owner, while `GameContent` mirrors current player
inventory/notes for the existing dialogs. The files screen lists documents and photos, supports
scrolling and close/reopen, and honors player-selected note/document slots.

`GameUIDlg_RenderFiles` (`0x0005cf24`) places the list highlight from selected-note field `+0x43c`;
`+0x440` is document-text scroll. Portable now uses `documentIndex` for the native
`baseY + index*15 - 2` placement and the `baseY + linesPerPage*15 - 17` page-boundary override.
Native calls the renderer at `0x00057754` before list input, so a changed selection appears on the
following frame. It also gates list navigation and Accept solely on `noteIds[0] == 0` even though its
render loop scans all 128 entries. Portable preserves that quirk without changing Back or the
all-entry render scan. `TestFilesSelectionRendering` covers movement, the page boundary, and the
first-slot-only navigation/Accept gate through real engine frames.

A freshly picked-up document keeps `player.selectedNote` non-`-1` while open. Soft-right clears that
sentinel and returns directly to gameplay through the document-close hook, rather than entering
Files and the main menu. The real map-2008 pickup test verifies this document path, its script-state
transition, and the follow-up dialogs 48 then 72.

Direct item pickup similarly retains `player.selectedItem` (`+0xf38`) instead of clearing it on entry.
Native entry at `0x00059e58` tests only that sentinel, calls `GameUI_SetMenuOpen(true)`, selects mode
6, disables preparation, and copies the selected slot to `+0x43c`; it does not require the slot's item
ID to remain nonzero. On Back/Accept, the direct branch (`0x00058a60` onward)
sets mode `-1`, clears `menuOpen`/selection/sentinel, restores shader/preparation/script/music, and
unpauses without the ordinary cancel sound. Ordinary inventory examine (`selectedItem == -1`) instead
selects mode 2 and plays UI sound 4 at `0x00058be0`. Portable retains the sentinel and implements the
direct close through `closeGameplayItem`. Real idle-frame coverage verifies one-soft-right direct
close and subsequent world advancement; the fresh exact-rendering path separately verifies ordinary
examine fallback. Human retest of the originally reported file/photo variants remains pending.

Opening a GameUI menu saves the current script state and switches it to 3 (initializer complete), so
script tasks do not run behind the menu; closing restores the previous state. The HUD renders the
active dialog before processing selected documents/items, in native order.

`HelpDlg` displays item uses, kills, files, deaths, and secrets in that order, plus elapsed time.
The former `nPlayerCounter710` is now `nKillCount` in Ghidra and `killCount` in portable code. Files
come from Help `+0x250`, deaths from Player `+0x718`, and secrets from Help `+0x254` (`0x0004d7b4`).
The wrapping score is `files + secrets - itemUses/2 - kills/3 - overtime - deaths + 60`
(`0x0004dba4`–`0x0004dc24`), not deaths plus secrets minus files. Secret count is the number of set
scene events in this 22-entry table at `0x001414e8`:

```text
51 55 60 72 74 8 189 234 245 248 250
282 306 307 309 314 301 322 323 508 522 515
```

Game completion sets `extraWeapon0` from event 998, `extraWeapon1` from event 999, and
`newGameOptions` to one before the normal configuration save. After the transition reset, level
unload and menu-backdrop load, `GameUI_ShowCompletionStatistics` (`0x00050544`) activates Help in
completion mode rather than returning directly to the ordinary menu. It counts all 128 note slots
and the 22 secret events at entry, resets dialog time, but deliberately preserves any existing
credits scroll offset.

Ordinary Help credits select the default shader. Completion credits start a black 16-frame fade-out
only when dialog time equals **954** (`0x0004dcbc`–`0x0004dd14`), then explicitly complete the Scene
fade when the credits finish and show statistics on the following path. Input during completion
credits skips to statistics without that explicit completion call. Fade mode 0 sets `completed`
without clearing `active` when its frame count elapses; do not conflate those flags. Leaving
statistics selects New Game (main selection 6) and orders StopAllSounds, UI sound 4, input clear,
then `e_wind01`; unlike ordinary Help exit, it does not stop music. `CalcRank` (`0x000669fc`) remains
empty. Real-scene `TestCompletionFlow` covers event unlocks, saved config, live file/secret counts,
post-game activation, the 953/954 boundary, fade flags, statistics and return to New Game.

Gun upgrades are guarded by scene event **1002**, not by the persistent `extraWeapon1` field.
Tutorials 41 and 42 are 64-frame kind-2 timed GameUI messages.

## Inventory, options, and modal lifetime

Inventory direction priority is Up, Down, Right, Left. Empty-slot Accept only plays sound 6.
Combination always calls the player hook, including invalid slots: failure sets error timer 48 and
plays sound 6; success plays sound 3 and enters examine mode 6. Item-use result 0 retains native
error 10/mode 2/sound 6; nonzero results play sound 3 before selecting mode 2 or closing. The error
timer decrements in `GameUIDlg_RenderInventory` at `0x0005ad48`, immediately before the health
overlay on all five inventory-family paths, rather than at dispatcher end.

GameUI `+0x238` owns its temporary photo texture. Release it after horizontal-navigation sound 7,
after document-close sound 4, and when the mode-11 transition completes; reset merely clears the
pointer. Option selection 1 intentionally opens bindings because the apparent skip guards are dead
in this native body. GameUI binding sound 1 precedes mutation, unlike main Option. Its volume sound
instead follows the global-volume write, also unlike main Option; the two variants are not unified.

Save status 3 calls the save hook, ignores its result and selects status 4 without a separate header
refresh. Save Back stores mode/menuOpen/selection, then enables preparation, clears direct-map state,
restores script state, unpauses and restores music in that order. Hide-mask rendering occurs before
transition advancement on every mode-0/11 opening and closing frame. Both confirmation dialogs accept
action 7/soft-right; action 6/soft-left does not close them.

## Maps

`GameUIDlg_RenderMap` (`0x0005af24`), `GameUIDlg_ProjectMapPosition` (`0x0005fda0`), and
`GameUIDlg_LoadMapTexture` (`0x0006149c`) contain the native behavior.

Unavailable maps fill black using blend mode 4 (50% RGB565 average with high state `0x6fff0000`),
then draw string 29 and the standard help textures. This includes the explicit native ID set and the
5000-series group. Day 6 additionally treats 2008 and 6006 as unavailable; 2008 remains available on
other days. Day 6 uses `day6` from the Chinese `ui` directory and fixed screen positions for its
other maps. Other days select floor resources as follows:

- day 5: `_1f_day5`, `1f_day5`, `2f_day5`, `3f_day5`, including floor zero;
- other days: no floor-zero image, then `1f_00`, `2f_00`, `3f_00`.

Maps pan by ten pixels per held direction with `primaryOnly=true` and action gates ignored, and
clamp to the image/help-bar bounds. Accept/Number6 increments the raw floor, releases the current
texture, then wraps to zero on day 5 and one otherwise. A non-recentering floor transition leaves
the pointer null until the next render. Returning to the current floor re-centers and reloads through
`GameUIDlg_ProjectMapPosition`, which calls the texture loader on every invocation. Maps 1030 and
1052 select floor 2 and project through 2030/2048 only above the native -10.0 Y threshold; below it,
the original map ID and `mapId/1000` floor are used for both markers and Accept recentering.

Map close at `0x00057518`–`0x0005772c` is separate from floor navigation: Accept does not close the
map. Ordinary and direct close accept Number9/action 7, with direct close additionally accepting
action 6. Both release the map texture. Ordinary close enables preparation, restores mode 1 and the
saved selection, then plays sound 4. Direct close restores gameplay, the saved shader, preparation,
script state and unpausing; it plays sound 4 before restoring music volume 255. The saved shader
pointer itself is retained. `game_ui` checks these branches and actual map-resource release.

### Calibration

The table at `0x0013f594` contains **700** `{width,height,offsetX,offsetY}` int16 records. For
ordinary maps:

```c
group = mapId / 1000;
slot = mapId % 100 - 1;
record = table[group * 100 + slot];
xRatio = (position[xAxis] - minimum[xAxis]) / (maximum[xAxis] - minimum[xAxis]);
zRatio = (position[zAxis] - minimum[zAxis]) / (maximum[zAxis] - minimum[zAxis]);
x = record.width - FixedToInt(xRatio * record.width) + record.offsetX;
y = FixedToInt(zRatio * record.height) + record.offsetY;
```

The manager's six type-102 values are maximum/minimum XYZ triples, not an opaque header. The search
at `0x000601ac`–`0x000601bc` reads IDs at four-byte stride from `0x00140214`; the effective sequence
is `2023, 2024, 2006, 2022, 2025, 2020, 1020`. Seven records at `0x00140230` remap axes and
optionally invert each ratio. Native reads axis fields at record offsets 0/4 and negative inversion
flags at 6/10. Map **1061**, handled separately, swaps
X/Z ratios for position and builds its direction vector as `(forward.z,forward.x)` instead of
`(forward.x,forward.z)` (`0x0005c778`–`0x0005c7a0`). All calibration, axis and marker fields match the original bytes exactly.

The eight-direction marker uses the recovered fixed-point arc cosine (`FixedArcCosine`,
`0x00125454`; arc sine at `0x00125050`). Its truncated polynomial is intentionally approximate:
outputs for inputs 0, +1, and -1 are `0x800`, `0x0ea`, and `0x0f17`. Do not replace these with host
`acos` in the faithful configuration. Native accepts the first direction whose angle is at most
`0x1ff`, equivalent to portable `<0x200`. Real map-1061 direction and off-diagonal/special-map
projections are covered in `game_ui`; current map hashes are `52acd2f5` and `a8606f15`.

### Door markers

The table at `0x00140284` has **256** `{x,y,floor,day,icon}` int16 records. A record displays when
its floor matches and the manager's corresponding door-state entry is positive. On day 5 the special
branch additionally requires native record day 5 (`0x0005c230`–`0x0005c2a8`); day 6 takes the
ordinary branch and does not filter that field. The door-state value minus one selects one of three
horizontal animation frames in `door01`/`door02`. This is the existing 1024-entry manager block at
`0x2500c`; it is not a second marker array.

Commands 104/105 also write/clear the eight custom descriptor records in GameUI. The native map
function does not consume those descriptors as substitutes for the fixed table, so portable code
does not invent such rendering.

## Item and About model rendering

`GameUIDlg_PrepareItemModels` (`0x0005f388`) and `AboutDlg_PrepareModelRenderer` (`0x0004b78c`)
share item objects:

- inventory uses cache level 2, an 18-unit distant look-at camera, and a nine-cell grid;
- examine uses cache level 3, distance 8, and translation `(1.5,1,0)`;
- About uses cache level 1. Zoom starts at -8.0, changes by `0x6666`, and clamps at -4.0/-12.0.
  Direction starts a 16-frame transition; when the decremented counter reaches 8, native repeatedly
  adds direction, wraps `<=0` to 99 and `>99` to 1, and stops at an unlocked model or the original.
  It retains the original if all unlocks vanish mid-transition. Initial entry instead scans 1–99
  upward without wrapping and selects -1 only when none is unlocked. The active About renderer clears
  target 0 even on non-model pages or with no model; portable uses a clear-only callback for this.
  Negative direction shifts use `ShiftLeftFixed` so portable C++ retains native wrapping without
  undefined signed-left-shift behavior. `TestAboutModelLeftTransition` checks both translation
  directions through real resources and the native preparation/update frame order.
- inventory rotates the selected item by `0xcc` exactly once in modes 2/10/14, but not in mode 1;
  examine rotates once independently. The portable preparation helper takes the rotation decision as
  an argument, avoiding the former second rotation in the grid.
- all paths apply the recovered `0xfc00` X rotation and submit to render queue 3.

Scene preparation is controlled by the UI lifecycle, not a scene-local mode-name guard. When the
mode-0 opening transition completes, native `0x00056a24`–`0x00056a5c` saves the fog flag at
GameUI `+0x4ac`, disables fog when set, disables engine preparation, and enters mode 1. Item model
submission still runs through scene submission. This prevents BSP/world queues and the fog shader
from leaking into the inventory. Closing through `GameUI_SetMenuOpen(false)` (`0x00056478`)
re-enables preparation, restores the saved non-fade shader, and restores fog only if it was saved
enabled. A directly selected pickup enters examine mode 6 through `0x00059e58`–`0x00059eb0`, which
disables preparation at `0x00059e9c` without executing the mode-0 branch. Portable tests exercise
manual open/close, fog and gray-shader restoration, and the direct pickup path through real frames.

### Menu open/close guards

Inner `GameUI_SetMenuOpen` guards (`0x56478`, `0x56494`–`0x56524`): `qteTime` (`+0x274`) > 0 rejects
(`<= 0` incl. negative passes), mode `== 0 || == 11` (negative passes), `+0x98c`/`+0x998`/`+0x994`
!= 0, `mapProgress` `+0x9f0` >= 0, `showDayTitle` `+0x990` != 0; no timer/death/click-guard checks.
Open sets `menuOpen` (`+0x410`)=1, mode 0, `+0x43c`=0, `+0x390`=0, offsets 0, saves shader if !=
`Scene+0x918`, keeps `directMap` (`+0x438`); close sets mode 11, `+0x390`=0, `+0x3a8`=0 (not
`menuOpen`=0, cleared at `0x56aa8` mode 11 end then tail `0x59eb4`). Click-only guards after six HUD
calls (`0x598a8`–`0x598f4`): `+0x344` (dialog), `+0x280` (qteFailure), `+0x274` (`qteTime == 0`
exact), `+0x430`, `+0x378` all == 0. Action 7 always sounds 4 after `SetMenuOpen(true)`; action 6
always sets mode 3/`+0x390`=1/map state/`directMap`=1 and sounds 7 after it, even on inner refusal
(`menuOpen` may stay 0, mode 3). Note (`player+0xf34`, `0x59d30`) and item (`+0xf38`, `0x59e58`)
auto-opens are two sequential blocks after clicks and on click-guard failure (skipped on timer/death
!= 0), setting mode 4/6 after `SetMenuOpen(true)`, item last. `CanChangeMenu` maps inner,
`CanOpenMenu` outer click guards. Menu prologue (`0x56740`–`0x56804`): modes 1/3/4/6 reset shader if
!= `Scene+0x918`; `day>1` blits `pRegistrationTexture` (`GE+0x11258`) at `(0,0)` (omitted by
portable; [P21-B11](../status/parity/P21.md#p21-b11)). The `saveSlotPending` (`+0x998`) inner guard
is unit-tested; production slot load bypasses `saveSlotPending` deferred scheduling
([P18-S27](../status/parity/P18.md#p18-s27)).

## Recovered commands

| IDs | Behavior |
|---|---|
| 60 | Completion/unlock/save/return flow. |
| 61 | Open in-game save menu. |
| 62 | Pause/unpause manager. |
| 73–80 | Event text, dialog strings, choice, simple/timed text, result, close, and finished query. |
| 81 | Open map directly. |
| 82 | Empty `CalcRank`. |
| 83 | Another confirmed empty callback (`0x00066a24`). |
| 96–97 | Timed result dialog and close. |
| 101 | Subtitle/special-door text state. |
| 102 | Action enables: 5, 6, 7 individually and 1–4 together. |
| 104–105 | Set/clear custom map-marker descriptor. |
| 106 | Gun HUD enable. |
| 107–110 | Item-use, kill, play-time, and death counters. |
| 111–112 | Note and secret counts. |

The real `day1/ep0` path passes command 102 and executes input query ID 47 (`0x00065560`) through
the completed dispatcher. ID 102's native Boolean arguments are suppression values: nonzero disables
the selected actions.

## Current GameUI regression baselines

Exact FNV-1a dummy-presented frame baselines are:

```text
hud            792f4515    event          e7836f65
simple         df7f1715    choice         ddd76815
timed          e862a7f5    qte            797fdd1d
qte_failure    85e143cd    subtitle       9e2694ed
hide           c9b6175d    menu           727b19fd
inventory      e6374345    item_actions   b4291cb5
item_examine   bed9d55     map            52acd2f5
about          73d4e91d
mapOtherOrientation  a8606f15
```

`event` through `hide` changed from `9705cd1d`, `7fde026d`, `059d8e8d`, `d0f0ff0d`, `6a4fff85`,
`08aa8bf5`, `5dcdb875`, `984d70e5` solely from native `v20` post-shift negation parity (`0xcde64`–`0xcde74`,
[P20-A02](../status/parity/P20.md#p20-a02)); single-revert A/B item 2 restores all eight old values and
`hud`, `menu`, `inventory`, `item_actions`, `item_examine`, `map`, `mapOtherOrientation` and `about` are
unchanged.
`TestExactRendering` waits for the initial transition to finish (`transitionStage == 0`,
`transitionTimer == 0` per the outer `0x59808`–`0x59818` gate) before capturing; each `FrameHash()` runs
one `RunFrames(1)` and hashes dummy presented pixels. `subtitle` is captured after `SetSubtitle(true, 24)`
immediately following `qte_failure` without clearing failure: `FailQte` set `+0x27c = 0`, so `qte_failure`
drew `qte_over` index 0 and the next frame's failure render uses counter 2 (index `1`) under the strips.

The choice hash includes native `0x6fff0000` FillRect high state; the five menu hashes include the
health overlay. The menu/inventory/action/examine hashes use homogeneous row-3 vertex depth from
`Renderer_TransformVertex` and its stream variant. These are native-derived portable regressions,
not original-emulator comparisons.
## Verification

Verification: [`test_game_ui.cpp`](../../Reversed_Game/tests/test_game_ui.cpp), [`test_game_triggers.cpp`](../../Reversed_Game/tests/test_game_triggers.cpp), `TestGameplayMenuInput`; native evidence and dispositions: [P16](../status/parity/P16.md); current matrix: [recorded baseline](../status/human_validation.md#recorded-reproduction-baseline).

## Parity native behavior

These scoped native-behavior records belong to the parity rows in `../status/parity/P16.md`. Dispositions and tests are not repeated here.

| ID | Scoped native behavior and branches |
|---|---|
| <a id="p16-b01"></a>**P16-B01** | `cmp/bgt` at `0x5a438/0x5a43c`: signed health<=threshold selects element 8. Otherwise `mov r2,r3,lsl#1` at `0x5a464`, signed health<=wrapped threshold×2 selects 9; else 10. All five menu rendering paths call it. |
| <a id="p16-b02"></a>**P16-B02** | Instruction stores produce primary {0,15,16,13,14,19,17,18}, secondary {0,5,11,7,9,8,1,3}, input at +4 and global disabled 0. No SetOrientation(1). |
| <a id="p16-b03"></a>**P16-B03** | Only values 0/1/2 install both tables; invalid values leave state unchanged. Handedness overwrites custom secondary bindings too. |
| <a id="p16-b04"></a>**P16-B04** | On changed global word, `ldr r0,[this,#4]; bl 0xeecec` calls Input_ClearKey before storing zero-extended Boolean. It does not clear the input pointer. Input_ClearKey zeroes states/repeats, not any-key byte. |
| <a id="p16-b05"></a>**P16-B05** | Native requires primary UP AND secondary UP AND !primaryOnly, plus global/optional action gates. Other action queries use primary OR allowed secondary. |
| <a id="p16-b06"></a>**P16-B06** | Generic direction queries pass primaryOnly=true and respectActionGate=false; secondary number directions and action gates do not drive these menus. |
| <a id="p16-b07"></a>**P16-B07** | Engine key 11 is Number9; Number0 is key 12. Ordinary Back combines native soft-right/action paths with direct Number9 as applicable; it is not phone 0. |
| <a id="p16-b08"></a>**P16-B08** | Down/up each call PlaySoundByIndex(1,false) before and after selection increment/decrement, then wrap >3/<0. |
| <a id="p16-b09"></a>**P16-B09** | Accept 19/Number6 key 8 leads to `0x4fbec` PlaySoundByIndex(3,false), then helper. Helper virtual +0x18 resolves through vtable bytes `0x141888+0x18` to `0x6f6a4` SaveConfigSdt, then `0x506f4` calls Engine_Shutdown. Back 11/18 returns mode 5 with sound 4. |
| <a id="p16-b10"></a>**P16-B10** | All four renderer Back branches call Input_IsKeyClick with r1=11 only. Separately, vtable+8 accepts type1/8 key18 SoftRight from any page and directly activates Main/select2, resets page0, deactivates About, plays sound4 and returns1. |
| <a id="p16-b11"></a>**P16-B11** | Photo resource path is fixed `.\\ui\\`; language 2 does not select uien on this native path. |
| <a id="p16-b12"></a>**P16-B12** | State 2 numbers use element 1, coordinates element 4. Display order is uses/kills/files/deaths/secrets. Signed hours=/3600, wrapping remainder, minutes=/60, seconds=wrapping remainder. Overtime above 18000 is /900. Wrapping score = files+secrets-itemUses/2-kills/3-overtime-deaths+60; rank >=90/80/70 selects 0/1/2 else 3. |
| <a id="p16-b13"></a>**P16-B13** | Ordinary credits select default shader. Completion entry sets time=0, +24c=1/+24d=0 but preserves scroll. At time==954 native starts black fade-out(1,0,16,0); natural credits completion sets +24d=1 and completes Scene fade. Input skip omits that completion. Statistics exit selects main entry 6 and orders StopAllSounds/sound4/clear/wind, without StopMusic. Mode-0 fade timeout sets completed but not active. |
| <a id="p16-b14"></a>**P16-B14** | Initial selection clears scroll/textLines. Already-unlocked starting document skips CountTextLines and cannot initially scroll; scanning or moving to a document computes lines at width-30. Signed quotient/remainder logic equals min(scroll+1,max(0,textLines-linesPerPage)) on valid positive input; Up clamps <=0. Range end=scroll+linesPerPage. |
| <a id="p16-b15"></a>**P16-B15** | Highlight uses selected-note/list field +0x43c: baseY+index*15-2, then baseY+linesPerPage*15-17 at index>=linesPerPage; first-text Y adjusts by -(index-linesPerPage)*15-15. Field +0x440 is text scroll. Native renders before processing the click. |
| <a id="p16-b16"></a>**P16-B16** | Renderer scans all 128 entries, but caller captures noteIds[0]==0 and suppresses list directions and Accept when set. Back remains available. |
| <a id="p16-b17"></a>**P16-B17** | Caller loads record+0x14/header word 5 (save number) for LoadDlg_DrawSaveNumber, not +0x24/word 9 play time. |
| <a id="p16-b18"></a>**P16-B18** | Same native header-word-5 selection for in-game save display. |
| <a id="p16-b19"></a>**P16-B19** | Missing file plays sound 6 and stays active. Existing file calls load and deactivates without reading the result. Native filename helper opens rb and closes on success; it is not cached header.present. |
| <a id="p16-b20"></a>**P16-B20** | Direct entry retains Player+0xf38 and copies it to selection. Direct Back/Accept stores mode=-1/menuOpen=0/selection=0/sentinel=-1, restores shader/preparation/script/music and unpauses, without sound 4. Ordinary selectedItem==-1 stores mode 2 and plays sound 4. |
| <a id="p16-b21"></a>**P16-B21** | Inner guards: qteTime>0 (negative passes), mode==0 or ==11 (negative passes), dayIntro+98c, savePending+998, nextLevel+994, mapProgress+9f0>=0, showTitle+990!=0; no timer/death/click-guard checks. Open stores menuOpen+410=1/mode=0/selection+43c=0/+390=0, offsets 0, shader if != Scene+0x918, keeps directMap+438; close stores mode=11/+390=0/savedShader=0, keeps menuOpen until 0x56aa8. Non-menu HUD needs timer+9cc==0 and deathState+7cc==0. Click-only guards after 6 HUD calls: dialog+344, qteFailure+280, qteTime+274 (exact 0), subtitle+430, hide+378 all ==0. Action 7 always sounds 4; action 6 always sets mode 3/+390=1/directMap=1 and sounds 7 after SetMenuOpen, even on inner refusal. |
| <a id="p16-b22"></a>**P16-B22** | Native body remains an original no-op. Inline Help arithmetic must not be moved into this function. |
| <a id="p16-b23"></a>**P16-B23** | Raw streams write/read 32 secondary-binding bytes, volume, vibration, three 100-word arrays, then three completion words: exactly 1,252 bytes in the existing portable order. Missing file leaves state untouched; primary tables are not serialized. Native valid-file behavior matches. |
| <a id="p16-b24"></a>**P16-B24** | GameUI+0x4e0 is Scene+0x770 manager (store `0x2c9b8`); digit value is manager+0x15c3c. Native increments/decrements that same live word. Portable uses corresponding healthPackCount. ARM/source path agrees. |
| <a id="p16-b25"></a>**P16-B25** | Ordinary output X uses X ratio and output Y uses Z ratio; portable swapped them. Map 1061 intentionally swaps position ratios and uses flat=(forward.z,forward.x). Special IDs are 2023,2024,2006,2022,2025,2020,1020; axis offsets 0/4 and negative inversions 6/10. Direction accepts angle<=0x1ff. |
| <a id="p16-b26"></a>**P16-B26** | `str r1,[this,#0x284]` sets selection, not mode (+0x280). Help statistics selection6 and About returns were already semantically correct. |
| <a id="p16-b27"></a>**P16-B27** | Native cracked helper scans <=16 words and returns1 only when first-nonone index==9. Day>1/check<=0/inactive begins authorization. Native logo transition loads the separate248-byte `7days.bin` record, and local authorization saves it; portable now has the corresponding load/save paths and fresh-engine continuation. Original-device record interchange remains at P21-B11. |
| <a id="p16-b28"></a>**P16-B28** | Opening Option resets only its selection +0x24c to0. Starting from new-game options stores Main mode5 before startup; it does not leave mode8. |
| <a id="p16-b29"></a>**P16-B29** | Accept remains floor navigation. Ordinary/direct close accept Number9/action7; direct also accepts action6. Both release the map texture. Ordinary restores mode1/selection/preparation then sound4. Direct restores game/shader/preparation/script/unpause, plays sound4, then restores music255; it does not clear the saved shader pointer. |
| <a id="p16-b30"></a>**P16-B30** | Direction priority is Up, Down, Right, Left. Empty ordinary Accept only plays sound6. Use result0 retains error10/mode2/sound6; nonzero plays sound3 first, result1 selects mode2, other nonzero closes then clears selection. Examine clears the error timer. |
| <a id="p16-b31"></a>**P16-B31** | Always invoke the game hook, even for empty/invalid input. Failure sets timer48 and plays sound6; success plays sound3, enters mode6 and clears the timer. |
| <a id="p16-b32"></a>**P16-B32** | Error timer +0x380 decrements in the shared inventory renderer immediately before health overlay on all five paths, not at dispatcher end. Newly assigned10/48 therefore remains intact for that frame. |
| <a id="p16-b33"></a>**P16-B33** | GameUI dialog owns the temporary photo pointer. Release after horizontal-navigation sound7, after document-close sound4, and when mode11 completes. Reset only clears the pointer; no reset/destructor release is native. |
| <a id="p16-b34"></a>**P16-B34** | Render the hide mask on every opening/closing transition frame before advancing the transition, not only after completion. |
| <a id="p16-b35"></a>**P16-B35** | GameUI's local fixed at4 makes the apparent selection1 skips dead, so selection1 opens bindings. Binding algorithms match, but GameUI plays sound1 before reading/changing a binding; Option plays after SetBinding. GameUI volume instead writes global volume before sound1 and must not inherit Option's order. |
| <a id="p16-b36"></a>**P16-B36** | Status3 calls the save hook, ignores its result, then selects status4; no native header-refresh call follows. Back order is mode=-1, menuOpen=0, selection=0, enable preparation, directMap=0, restore script, unpause, restore music. |
| <a id="p16-b37"></a>**P16-B37** | Both confirmations include action7, which native tables map to soft-right/key18. Soft-left/key17 is action6 and must not close these confirmations. |
| <a id="p16-b38"></a>**P16-B38** | Fifteen schedule pairs, reverse/forward order, alternating destinations, native rotate/mask networks, OR-combined SP terms, output order and wrapper lengths are exact. Effective mixing mask is0x55555555; second Feistel input is `ROR(value,4)^scheduleWord`. |
| <a id="p16-b39"></a>**P16-B39** | Native opens `7days.bin` and consumes248 bytes: schedule128, schedule MD5 plaintext16, encrypted identity MD5/STX16/24, encrypted verification64. Identity MD5 covers 1024 zero-initialized bytes with descriptors at 0/0x200 and UTF-16LE `DingooGames2006 7days` NUL at 0x320. Identity then schedule MD5 checks gate the64-byte verification copy. Portable implements the reader/writer and accepts separate raw identity buffers; original-device capture remains at P21-B11. |
| <a id="p16-b40"></a>**P16-B40** | Active About clears renderer target0 on every page and with no model. Page1/model>=0 loads shared item/about objects at cache1, applies native look-at/model×rotation order and queue3. Transition translation uses `(16-transition)` above8, otherwise transition, times `FixedDivide(zoom,-0xa0000)` and signed direction. Native LSL wraps negative direction; portable uses ShiftLeftFixed to avoid C++ UB without changing the result. |
| <a id="p16-b41"></a>**P16-B41** | Entry scans1–99 upward without wrapping and stores -1 only after passing99. Direction starts16 frames with sound1. At decremented8, repeatedly add direction, wrap <=0→99/>99→1, stop on unlocked OR original. If all unlocks vanish, retain original. Zoom increment0x6666 and signed limits -4/-12 match. |
| <a id="p16-b42"></a>**P16-B42** | Boundary crossing scans the other category from1/99; if empty, continue in the same category. Stop on unlocked or original and always play sound7. Scroll resets only for documents, not photo destinations. About photos reload type3/cache3 through fixed `.\\ui\\` every frame; no retained release is native. |
| <a id="p16-b43"></a>**P16-B43** | Constructor orientationChoice=1; activation resets selection only. Option volume plays sound1 before SetGlobalVolume, so up-from-mute is silent and down-to-mute is audible. Handedness direction clicks sound even with no choice change; confirmation sound3 precedes applying orientation. Back directly activates Main/select1/deactivates Option and does not force Main mode. |
| <a id="p16-b44"></a>**P16-B44** | Type1/8 always returns1; only key8/19 deactivates and starts a new game. Other types use base0. Update skips advancement when reserved+0x278!=0, otherwise advances state0/deactivates at completion. |
| <a id="p16-b45"></a>**P16-B45** | Back directly activates Main, sets selection0, deactivates Load, then sound4. It does not call the broad portable ShowMainMenu helper, force Main mode, or globally deactivate every dialog. Slot rendering/navigation/load acceptance at B17/B19 otherwise match. |
| <a id="p16-b46"></a>**P16-B46** | Both exits directly activate Main/select3 or6 and deactivate Help without forcing Main mode. Completion-credits input sets statistics-ready then falls through to base and returns0; exits return1. Ordinary/statistics audio order remains as B13. |
