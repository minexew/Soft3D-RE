# Symbian3rd interaction triggers

**Covers:** Symbian3rd interaction triggers.
**Read when:** working on this format, subsystem, analysis, or its native evidence.
**Read instead:** `../README.md` for navigation; `../conventions.md` for shared evidence and status rules.


## Scope and evidence

This document recovers `EventTrigger`, `PickTrigger`, `DoorTrigger`, `ActTrigger`, `HideTrigger`,
`ItemTrigger`, and `TalkTrigger` from the ARMv5 Symbian 3rd binary. The loaded Ghidra memory block
starts at `0x8000`; addresses below are loaded addresses and already include that bias. Do not add
it again. Leaked early command tables are not evidence for IDs, signatures, or behavior.

The portable implementation is in `Reversed_Game/src/game/Triggers.*`, with construction and
map-item integration in `MyGameUnitMgr.*` and commands in `GameSI.*`. `TriggerUiHost` remains the
narrow interaction boundary. `Scene` installs its concrete `GameUiController` as the production
host, forwarding to the real `GameUIDlg`; the manager-owned `InteractionState` is a standalone
fallback/test host, not the application substitute. Dialog input, rendering, pause, and result
behavior are documented in `symbian3rd_gameui.md`.

## Shared proximity and interaction rules

All seven classes derive from `GameUnit` and enter manager bucket 4. Their types are Event `0x1b`,
Act `0x21`, Door `0x22`, Hide `0x23`, Pick `0x25`, Item `0x27`, and Talk `0x28`.

These triggers query the player's ordinary collision bounds when not pushing. While pushing,
`ObjectBounds_Translate` (`0x00013b30`) instead adds the saved push-local bounds to the current
player position. Pick, Door, Act, Hide, and Talk require a living player; Event and Item do not
perform the death-state check. Hide also suppresses interaction while the player is already hidden
or in FPS mode.

The interaction prompt IDs written by `GameUI_SetInteractionPrompt` (`0x0005a6a0`) are:

- `-1`: no prompt;
- `0`: pickup;
- `1`: door;
- `3`: act/interaction;
- `4`: hide;
- `5`: talk.

Pick, Door, Act, Hide, and Talk also set the player's attack-input disable word at native `0x800`
while their proximity prompt is active. Each trigger clears it independently when its own prompt
ends, including when another trigger may still be active. `GameUI_ShowEventMessage` (`0x0005df50`),
`GameUI_ShowSimpleMessage` (`0x0005e0d0`), and `GameUI_ShowChoiceDialog` (`0x0005e2ac`) pause the
manager. `MyGameUnitMgr_SetPaused` (`0x00045cc8`) also forwards the pause flag to every bucket-0
enemy and the player; the player setter clears input and resets transient attack state. This
prevents the click that opened a dialog from being consumed again by its first rendered frame. Scene
camera/warmup updates run only while the player pause flag is clear. `GameUI_GetDialogResult`
(`0x0005e358`) returns -1 while pending. Choice results are zero-based; Act stores result + 1.
`GameUI_IsDialogActive` (`0x00054fd0`) reads the active word at GameUI `0x344`; `GameUI_CloseDialog`
(`0x0005ded4`) clears it and unpauses the manager while preserving the result. Slot 4 aliases the
secondary label at `0x35c`; choice setup clears that label after Pickup writes the item name,
preserving the original ordering quirk.

## Native layouts

### `EventTriggerLayout` — 0x64 bytes

| Offset | Field |
|---:|---|
| `0x00` | `GameUnit base` |
| `0x54` | Player pointer |
| `0x58` | GameUI pointer |
| `0x5c` | Text/string ID |
| `0x60` | Signed 16-bit remaining count |
| `0x62` | Signed 16-bit outside flag, initially 1 |

`EventTrigger_Update` (`0x00071dd8`) returns immediately when count is zero. On entry it shows
kind-0 event text, decrements only a positive count, and sets outside to zero. Exit sets outside to
one only while count remains nonzero. Consequently, a finite event whose last activation changes the
count to zero stays latched as inside/completed even after the player exits. Count -1 repeats after
every exit/reentry; other negative counts also avoid decrementing. `EventTrigger_IsInside`
(`0x00071c9c`) returns `outside == 0`.

Persistence at `0x00071f34`/`0x00071f98` appends `int16 count`, `int32 textId`, `int16 outside` to
`GameUnit` state.

### `PickTriggerLayout` — 0x74 bytes

| Offset | Field |
|---:|---|
| `0x00` | `GameUnit base` |
| `0x54` | Enabled word, initially 1 |
| `0x58` | Dialog title text ID, initially -1 |
| `0x5c` | Prompt-active word |
| `0x60` | Dialog-active word |
| `0x64` | Linked `Pickable *` |
| `0x68` | Player pointer |
| `0x6c` | Control map pointer |
| `0x70` | GameUI pointer |

Callers and field consumers establish two setter names: `0x000498f8` is `PickTrigger_SetPickable`
(`+0x64`), and `0x000498cc` is `PickTrigger_SetPlayer` (`+0x68`), not a native-64/linked-thing-ID
pair. `MyGameUnitMgr_AddPickTrigger` resolves the bucket-2 Pickable and installs the manager Player.
Portable `PickTrigger::Configure` already establishes both links; no behavior change or extra public
setter was needed.

`PickTrigger_IsAvailable` (`0x0003f514`) requires enabled, a linked Pickable, and item ID != -1.
`PickTrigger_Update` (`0x0003ef90`) displays prompt 0 while available and nearby. Action 5 behaves
as follows:

1. For item IDs below 1000, `Player_IsInventoryFull` (`0x0003c168`) rejects pickup with simple
   message 5 when all nine slots are occupied. An empty slot or an existing health-pack slot permits
   pickup.
2. Otherwise it opens a two-choice dialog. Its title is the trigger's text ID, option strings 0 and
   1 are text IDs 3 and 4, and dialog string slot 4 receives the item/document/photo name.
3. Result 0 invokes `PickTrigger_TryPickUp` (`0x0003f3a4`); result 1 clears dialog-active state
   without pickup.

A successful pickup calls `Pickable_PickUp`, destroys the linked bucket-2 unit, nulls the trigger
pointer, and hides the prompt. `PickTrigger_TryPickUp` then clears dialog-active at `+0x60`, not
prompt-active at `+0x5c` (`0x0003f42c`–`0x0003f434`). The following update observes the unavailable
link and clears prompt/attack state; picking up an item therefore does not itself re-enable attacks.
Disabling with `PickTrigger_SetEnabled` (`0x0003ef34`) hides an active prompt immediately; the next
update clears the remaining proximity/attack state.

The `+0x04` gameitem word is therefore a **dialog title text ID**, not a sound index. The actual
generic item-acquisition sound is separately played by `Player_AddItem` at index 141.

Save (`0x0003f440`) appends enabled, title text ID, and linked thing ID. Load (`0x0003f4c0`) reads
only enabled and title text ID; `MyGameUnitMgr_LoadUnitState` reads the following linked thing ID and
calls `FindUnit(2, id)` unconditionally. An existing ID-0 Pickable is linked; missing IDs, including
`-1`, return null. Portable follows that lookup and null continuation but rejects a wrongly typed match
as a memory-safety boundary.

### `DoorTriggerLayout` — 0xa4 bytes

| Offset | Field |
|---:|---|
| `0x00` | `GameUnit base` |
| `0x54`, `0x58` | Unlocking flag and eight-frame timer |
| `0x5c` | Enabled word, initially 1 |
| `0x60` | Door/cinematic resource index |
| `0x64`, `0x68` | Next map and episode IDs |
| `0x6c`, `0x78` | Spawn position and direction |
| `0x84` | Required item ID |
| `0x88` | Locked-message text ID |
| `0x8c`, `0x90` | Prompt-active and dialog-active words |
| `0x94`, `0x98`, `0x9c`, `0xa0` | Player, controls, GameUI, and manager pointers |

`DoorTrigger_Update` (`0x00075fbc`) shows prompt 1 while enabled and nearby. On action 5:

- Required item zero, or a negative item ID after a previously stored open state, opens immediately
  through `DoorTrigger_OpenDoor` (`0x00076484`).
- A present positive item plays sound 8, removes the item, and sets unlocking. Eight subsequent
  enabled updates request the transition.
- A missing item plays sound 9 and shows the locked text. A negative required item is always locked.
- Door IDs 10000 and above use the manager's door-state array. State 1 opens without another item
  check; state 2 records a missing positive item; state 3 records a negative-item lock; successful
  access stores state 1.
- Door ID 10056 additionally checks registration and calls `Scene_BeginAuthorization` (`0x00030dd0`)
  plus input clearing when registration is incomplete. The compare at `0x000761fc`–`0x00076210`
  constructs 0x2748; ID 10000 has no such check. The portable scene records the same two
  authorization words; the network/license protocol is implemented by `License.*`.

`DoorTrigger_OpenDoor` calls `Scene_SetLoadMapParams` with black, then `Scene_LoadNextLevel`, and
hides the prompt. Disabling a prompted door hides the prompt and resets unlocking/timer
(`0x00075f48`).

The manager owns 1024 32-bit door states at native `0x2500c` (0x1000 bytes). Native tracking
computes `unitId-10000` and has no upper-bound branch; the portable helper rejects indices above
1023 instead of performing that out-of-bounds access. `MyGameUnitMgr_LoadDayContent`
(`0x00043de4`) clears this block on every day load. It is distinct from the scene's two 0x2800-byte
event/snapshot blocks.

Door persistence (`0x00076518`/`0x000765cc`) includes enabled, resource index, next map/episode,
spawn position/direction, required item, and locked text, in that order. The first derived write at
`0x0007653c`–`0x00076548` and read at `0x000765f0`–`0x00076600` both target enabled at `+0x5c`.
Unlocking, timer, prompt, and dialog state remain transient.

### `ActTriggerLayout` — 0xa0 bytes

| Offset | Field |
|---:|---|
| `0x00` | `GameUnit base` |
| `0x54` | Enabled word |
| `0x58` | Option count |
| `0x5c`–`0x68` | Four option text IDs |
| `0x6c` | Dialog title text ID |
| `0x70` | Prompt-active word |
| `0x74` | Dialog-active word |
| `0x78` | Selection/result + 1 |
| `0x7c`, `0x80`, `0x84` | Player, controls, and GameUI pointers |
| `0x88`, `0x94` | Optional camera position and target |

There are **four** option strings followed by a separate dialog title. `GameSI_SetActTriggerString`
(`0x000694b8`) uses 0 = title, 1–4 = options 0–3, 5 = title alias, and 6 = prompt-active. ARM writes
index 0 directly to title `+0x6c`; other nonzero indices write `+0x58 + 4*index`.
`ActTrigger_Update` supplies choice `i` from `+0x5c + 4*i`, so the decompiler's apparent
`aOptionIds[i - 1]` was an array-base artifact, not a native off-by-one. Shipped `day1/ep2008.sst`
uses title 15 and choices 3/4 (Yes/No). The former mapping dropped index 1, leaving an empty title
and shifted/missing labels.

`ActTrigger_Update` (`0x0008ae18`) shows prompt 3 unless `ActTrigger_IsSuppressed` (`0x0008b308`)
finds an attacking enemy while option count is zero. A nonzero option count permits interaction
during that combat condition. Action 5 opens a kind-3 simple message for zero options or a choice
dialog otherwise.

Different camera position/target components select fixed mode, normalize target-minus-position,
freeze and immediately update the camera, and hide the player. On a non-pending dialog result, the
trigger unfreezes the camera, resets the scene's camera-warmup counter, requests instant mode, and
restores player visibility when not in FPS mode, stores result + 1, and clears dialog-active state.
This field is not the audio-listener selector. `ActTrigger_SetEnabled` (`0x0008ada4`) clears both
camera vectors on every enable or disable call.

Act persistence (`0x0008b35c`/`0x0008b3f8`) stores enabled, option count, all four option strings,
and title in that order. Selection, prompt/dialog state, and camera vectors are transient. The four
options occupy consecutive words `+0x5c` through `+0x68`; no reserved word is serialized between
them.

### `HideTriggerLayout` — 0x90 bytes

| Offset | Field |
|---:|---|
| `0x00` | `GameUnit base` |
| `0x54` | Enabled word, initially 1 |
| `0x58`, `0x64` | Hide position and camera-direction vectors |
| `0x70`, `0x74` | Prompt-active and dialog-active words |
| `0x78` | Mask index, initially 0 |
| `0x7c`, `0x80` | Horizontal/vertical angular limits, initially `0x9999`/`0xcccc` |
| `0x84`, `0x88`, `0x8c` | Player, controls, and GameUI pointers |

`MyGameUnitMgr_AddHideTrigger` (`0x00044708`) stores `maskIndex = scriptMask - 1`.
`HideTrigger_Update` (`0x00054ad8`) shows prompt 4 while nearby. Mask -1 enters hiding directly when
no enemy is attacking. Other masks open choice title 24 with option text IDs 3 and 4; result 0
enters and result 1 clears dialog state. An attacking enemy shows simple text 25 for a masked
trigger, while the direct mask--1 path simply does nothing. `HideTrigger_EnterHide` (`0x00054de8`)
calls `Player_BeginHide`, hides the prompt, and clears **dialog-active** `+0x74` at
`0x00054e84`–`0x00054e8c`. It does not clear prompt-active `+0x70`; the hidden/FPS/dead/disabled
branch of the next update clears that field. `GameUI_CloseDialog` preserves result 0, so clearing
the trigger's dialog field is required to prevent immediate re-entry after `CHide` exits. The
previous prompt/dialog assignment was a documentation and portable-code error, not native behavior.
Disabling through `0x00054a7c` hides an active prompt immediately, and the next update clears the
remaining proximity/attack state.

`PlayerStateSet_CHide_Update` (`0x00036670`) accepts action 5 or action 7 with
`primaryOnly=false` and the action gate respected, clears input, and returns to Stand or the previous
FPS state. Native `CameraController_UpdateFirstPerson` accepts direction actions 1–4. The trigger
suite exercises right-arrow view movement and an actual soft-right click rather than calling
`ExitHide` directly. Both real map-1004 route variants place the player at an actual overlapping
position, exit through full engine frames, and verify that the player remains unhidden on later
frames. The tests also complete two re-entry cycles in both route variants and check restored visibility and
changed pixel hashes. Idle hide retains camera separation and nonzero Ken bounds immediately after
exit. Human states and pending retests: [D2-B002](../status/human_validation.md#d2-b002),
[D2-B004](../status/human_validation.md#d2-b004), and [D2-B005](../status/human_validation.md#d2-b005).

Hide persistence (`0x00054e98`/`0x00054f2c`) appends enabled, hide position, camera direction,
prompt-active, dialog-active, and mask index. **The two angular limits are not serialized.**

### `ItemTriggerLayout` — 0x7c bytes

| Offset | Field |
|---:|---|
| `0x00` | `GameUnit base` |
| `0x54` | Enabled word, initially 1 |
| `0x58` | Player pointer |
| `0x5c`–`0x78` | Eight item IDs, initially -1 |

`ItemTrigger_AddItem` (`0x0008f410`) fills the first negative slot and ignores additions once all
eight are occupied. `ItemTrigger_Update` (`0x0008f13c`) does not pick up or grant anything: while
enabled and overlapping, it appends itself to the player's transient item-trigger list.
`ItemTrigger_AcceptsItem` (`0x0008f38c`) scans all eight IDs. `Player_UseItem` returns 2 and sets
`usedItem` for a match without removing the item. The player clears the registration list in both
update branches; the persistent item-use statistic is a different field.

Item persistence (`0x0008f284`/`0x0008f308`) appends enabled and all eight signed 32-bit item IDs.

### `TalkTriggerLayout` — 0xb8 bytes

| Offset | Field |
|---:|---|
| `0x00` | `GameUnit base` |
| `0x54`, `0x58` | Enabled and fade-at-end words |
| `0x5c` | State timer |
| `0x60` | Fixed camera position |
| `0x6c`, `0x7c` | Native growable camera and line vectors |
| `0x8c` | Prompt-active word |
| `0x90`, `0x94` | Running and active words |
| `0x98` | Phase: 0 dialogue, 1 final fade-out, 2 final fade-in |
| `0x9c` | Completed latch |
| `0xa0`, `0xa4`, `0xa8` | Current-line pointer, line index, and write-only line-advance state |
| `0xac`, `0xb0`, `0xb4` | Player, controls, and GameUI pointers |

A camera record is 0x1c (28) bytes: `{int32 actorId; Vec3 position; Vec3 direction}` (`position` at
`+0x04`, `direction` at `+0x10`). Actor `-1` selects the player (`pPlayer` at `+0xac`); other IDs
select bucket-2 units via `GameUnitManager_FindUnit` (`0x000ef854`). `position` is the actor's
placement position at dialogue start and the fixed camera's look-at base (`+Y 0x10000`);
`direction` is the actor's facing vector passed to `SetDirection`. A line record is four bytes:
`{int16 textId; uint8 duration; int8 cameraIndex}`. Both vector headers at `+0x6c` and `+0x7c` are
16-byte `{nCount, nCapacity, nGrowth, pData}` records whose `At` helpers (`0x0009521c` camera,
`0x00095128` line) grow `nCount` to `index+1` when needed and never shrink it. Ghidra names the
record helpers `TalkCameraRecord_*` and `TalkCameraVector_*` (28-byte stride) versus
`TalkLineVector_*` (4-byte stride); `TalkCameraRecord_Ctor` (`0x00094c18`) zeroes only the two Vec3
fields and leaves `actorId` uninitialized.

`TalkTrigger_Update` (`0x00093b70`) shows prompt 5 and sets player `nAttacksDisabled` (`Player+0x800`)
to 1 when overlapping the query bounds (`vptr+0x18`, using `collisionBounds` at `+0x30` or translated
`pushLocalBounds` when `nPushing` at `Player+0x988` is nonzero) with no attacking enemy; otherwise it
clears an active prompt and attack-disable. A new interaction requires prompt-active, running==0,
active==0, `ControlMap_IsActionClicked(controls, 5, false, true)` (`0x00053dc0`), and player
`nNavigationEnabled` (`+0x6c4`) == 0; the entry gate has no phase test. It calls
`ControlMap_SetActionDisabled` (`0x00053250`, writes 32-bit disabled words at `ControlMap+8+4*action`)
with `1` for controls 6, 7, 1, 2, 3, 4 in that order, sets running=1 and timer=6, starts fade-out
`FadeShader_StartFade(1, 0, 5, 1)` (`0x000e3370`), and returns immediately. While `running != 0 &&
active == 0`, positive timer decrements by one and returns, and timer==0 calls `StartDialogue` and
returns. At timer zero, `TalkTrigger_StartDialogue` (`0x000941ac`):

1. Sets `nActive` (`+0x94`) to 1, clears line index/phase/completed (`+0xa4`/`+0x98`/`+0x9c`) and
   write-only `nLineAdvanceState` (`+0xa8`, never read anywhere in this binary). For each camera it
   builds a stack copy of the 28-byte record (`0x00094c54`), resolves `actor` (`pPlayer` for
   `actorId == -1`, else bucket-2 `FindUnit` with no native null check on the result), copies
   `record.position` into `actor->position` (`GameUnit+0xc`) via `FixedVec3_Copy` (dst `actor+0xc`,
   src `record+4`), calls virtual slot `+0x3c` = `SetDirection` (`VisUnit_SetDirection` for both
   `Player` and `Things` vtables) with `record.direction` (`record+0x10`), and calls virtual slot
   `+0x20` = `Update()` (`Player_Update` or `Things_Update`). `cameras` vector elements are never
   written back. `SetDirection` rebuilds orthonormal forward/right/up axes scaled by prior axis
   lengths (or preserves axes for horizontal `abs(x), abs(z) < 0x28f`); it is not `SetAxisX` (slot
   `+0x40`), which would overwrite a single axis and its length unnormalized.
2. Sets `pCurrentLine = TalkLineVector_At(lines, 0)` (no native empty guard; growable `At` on empty
   `lines` grows `nCount` to 1 with uninitialized new record bytes; portable guards empty `lines` as
   a malformed-state safety boundary), reads `cCameraIndex` (signed byte), computes `lookTarget =
   cameras[cameraIndex].position` with Y `+0x10000` from the unmodified vector element, freezes the
   camera (`CameraController_SetFrozen(ctrl, 1)` at `0x00079d14`), and selects fixed mode via
   `CameraController_SetFixedMode(ctrl, &cameraPosition, lookTarget - cameraPosition, 0, 0)`
   (`0x0007bb24`) followed by `CameraController_Update(ctrl, NULL, 0)` (`0x0007a1ac`).
3. Closes any old dialog (`GameUI_CloseDialog` `0x0005ded4`) and calls `GameUI_ShowSimpleMessage`
   (`0x0005e0d0`, two args `(pGameUi, textId)`): when `nMenuOpen == 0` it resets the dialog, sets
   `nDialogActive=1` and pauses the unit manager (`MyGameUnitMgr_SetPaused(..., true)`), stores
   `textId`, and sets `nDialogKind=3`, `nDialogResult=-1`. Portable `ui->ShowMessage(textId, 3)` is
   this kind-3 simple message. Then `ControlMap_ClearKey` (`0x00053228`), `nTimer = 6`, and fade-in
   `FadeShader_StartFade(0, 0, 5, 1)` run.
4. Adds five to a nonzero `lines[0].bDuration` (through `pCurrentLine`, mutating the vector element)
   with byte wrapping. No other Talk consumer of duration exists in this build.

While active in phase 0, positive timer decrements by one and returns; for signed `timer <= 0`
(`ble` at `0x00093f4c`) it calls growable `TalkLineVector_At(lines, nLineIndex)` (discarded result;
only side effect is growing `lines` on out-of-range index) and checks `GameUI_IsDialogActive`
(`0x00054fd0`). When the dialog is inactive it calls `TalkTrigger_AdvanceDialogue` (`0x00094544`):
that increments `nLineIndex`; if `< lines.Size()` it sets `nLineAdvanceState=0` and `pCurrentLine`,
aims the fixed camera (`SetFixedMode`/`Update`) at `cameras[line.cameraIndex].position + (0,0x10000,0)`,
reopens `ShowSimpleMessage` after `GameUI_CloseDialog`, and returns false; otherwise it returns true
with no other side effects (it never changes `nPhase` or `nTimer`). When `AdvanceDialogue` returns
true, `Update` sets `nPhase=1`, stores `nTimer=6`, starts fade-out `FadeShader_StartFade(1, 0, 5, 1)`,
and branches straight to the epilogue at `0x0009403c` — `nTimer` stays **6** on that transition tick
(no decrement). Phase 1 decrements positive timer by one and calls `FinishDialogue` at timer zero.

At phase-1 zero, `TalkTrigger_FinishDialogue` (`0x000946d8`) unfreezes the camera, resets the
scene's **camera-warmup counter** (`Scene+0x1af8`) to zero, sets `bInstant` via
`CameraController_SetInstant(ctrl, 1)` and runs `CameraController_Update`, closes the dialog, and
clears input. It stores `phase=2` first; without fade-at-end it writes native zero via
`ControlMap_SetActionDisabled` to restore controls 6, 7, 1–4 and immediately sets `nRunning=0`,
`nActive=0`, `nPhase=0`, `nCompleted=1` (`nTimer` is left at 0). Otherwise phase 2 sets timer 6,
starts fade-in, and completes at zero (`Update` phase-2 timer-zero branch restores those six controls
to 0 and stores `nRunning=0, nActive=0, nPhase=0, nCompleted=1`). The active word is set at dialogue
start and cleared at completion; the completed word is a separate latch. `TalkTrigger_IsPromptActive`
(`0x00093758`, non-virtual, unreferenced in this build) returns `nPromptActive` (`+0x8c`) != 0.
`TalkTrigger_SetEnabled` (`0x00093afc`) hides an active prompt UI via `GameUI_SetInteractionPrompt(-1)`
on disable without itself clearing `nPromptActive` or `nAttacksDisabled` (the next disabled `Update`
pass clears them when `nPromptActive != 0`), and always resets line index and timer, but does not
reset running/active/phase/completed state.

Talk persistence (`TalkTrigger_SaveState` `0x000948c0` / `TalkTrigger_LoadState` `0x00094a68`) starts
with `GameUnit_SaveState`/`LoadState`, then stores BE int32 enabled, BE int32 fade-at-end, and BE Vec3
`cameraPosition`. It writes/reads the BE int32 camera count and each camera record in the stream order
**`{int32 actorId (+0), Vec3 direction (+0x10), Vec3 position (+4)}` — direction Vec3 before position
Vec3 on the stream**, even though `position` precedes `direction` in memory (`0x00094964`/`0x00094988`/
`0x000949a8` writes and `0x00094b0c`/`0x00094b2c`/`0x00094b4c` reads). Then it writes/reads the BE int32
line count and each line as three BE int32 values `{duration (+2 zero-extended byte), textId (+0
sign-extended halfword), cameraIndex (+3 sign-extended byte)}` (verified `ldrb`/`ldrsh`/`ldrsb` and
`strb`/`strh`/`strb`). Runtime `nTimer` and prompt/running/active/phase/completion/line-index/
current-line state are excluded (`nEnabled` and `nFadeAtEnd` are stored). Native `LoadState` reads
through growable `At(i)` without clearing/shrinking an existing vector (an already larger `nCount`
retains extra tail elements) and skips loops on negative counts; portable's negative-count rejection,
resizing to `count`, and bounds guards are intentional malformed-input safety differences, and its
stream order must still match native for valid records. Portable `SaveState`/`LoadState` also use the
portable BE stream helpers (`OutputStream::WriteInt32`/`WriteVec3` corresponding to `WriteInt32BE`/
`WriteVec3BE`).

`MyGameUnitMgr_Update` (`0x0004519c`) updates every Talk trigger before its pause gate. An unpaused
normal unit pass updates Talk a second time; a paused pass updates only bucket 1 and Item triggers
after that Talk pre-pass. This ordering is required for dialogue progress while simple messages
pause the manager.

## Manager helpers and real map items

`MyGameUnitMgr_AddEventTrigger` (`0x000442bc`), `AddPickTrigger` (`0x000443a8`), `AddDoorTrigger`
(`0x000444bc`), and `AddActTrigger` (`0x0004460c`) allocate the layouts above and insert bucket 4.
Additional helpers are `AddHideTrigger` (`0x00044708`), `AddItemTrigger` (`0x00044820`), and
`AddTalkTrigger` (`0x000448e8`). Talk construction snapshots the current controller position as its
default fixed-camera position.

`MyGameUnitMgr_FinishMapLoad` (`0x00043e80`) calls `MyGameUnitMgr_SpawnMapItems` (`0x00047198`) only
for a new map, not when restoring saved state. `SpawnMapItems` selects the first gameitem group
matching the current map, skips zero item IDs, and creates descending-ID Pickable/PickTrigger pairs
beginning at 9999. Ordinary spawning establishes each Pickable's mutable originating-record pointer;
pickup then zeroes that record and suppresses later respawn. Full restore does not reconstruct the
pointer, so a post-restore pickup leaves the record nonzero and permits later table-driven respawn.
Duplicate map groups remain valid and the first wins.

Real day-1 map 2008 creates exactly one pair: unit ID 9999, item 1005, and dialog title text ID 26.

## `GameSI` commands

All handlers use the standard argument array/count/output convention.

| ID | Handler | Arguments and behavior |
|---:|---|---|
| 149 | `GameSI_AddEventTrigger` `0x68b78` | Short ID, signed low-byte count stored into 16 bits, short text ID, six fixed bounds values. |
| 150 | `GameSI_SetEventTriggerCount` `0x68cbc` | Sign-extends the low byte and stores the signed 16-bit count. |
| 151 | `GameSI_SetEventTriggerText` `0x68d24` | Sets the text ID. |
| 152 | `GameSI_IsEventTriggerInside` `0x68d8c` | Returns `outside == 0`, including the finite completion latch. |
| 153 | `GameSI_AddPickTrigger` `0x68df0` | Short trigger ID, linked thing ID, dialog title text ID, six bounds values. |
| 154 | `GameSI_EnablePickTrigger` `0x68f34` | Sets enabled state. |
| 155 | `GameSI_AddDoorTrigger` `0x68fa4` | ID, required item, locked text, door resource, next map/episode, spawn XYZ, direction XYZ, six bounds values. |
| 156 | `GameSI_SetDoorTriggerItem` `0x69200` | Sets required item. |
| 157 | `GameSI_SetDoorTriggerLockedText` `0x69268` | Sets locked-message text ID. |
| 158 | `GameSI_EnableDoorTrigger` `0x692d0` | Sets enabled state; missing IDs are ignored. |
| 159 | `GameSI_AddActTrigger` `0x6934c` | Short ID and six bounds values. |
| 160 | `GameSI_SetActTriggerOptionCount` `0x69450` | Sets option count. |
| 161 | `GameSI_SetActTriggerString` `0x694b8` | Index/text mapping described above. |
| 162 | `GameSI_GetActTriggerSelection` `0x69578` | Returns selection; missing IDs return zero. |
| 163 | `GameSI_ClearActTriggerSelection` `0x695f8` | Stores -1; missing IDs are ignored. |
| 164 | `GameSI_SetActTriggerCamera` `0x69660` | Sets camera position/target; missing IDs are ignored. |
| 165 | `GameSI_EnableActTrigger` `0x6979c` | Sets enabled state and clears camera vectors. |
| 166 | `GameSI_AddHideTrigger` `0x6980c` | Short ID, one-based mask, hide XYZ, camera-direction XYZ, six fixed bounds values. |
| 167 | `GameSI_SetHideTriggerLimits` `0x699f8` | Sets horizontal and vertical fixed angular limits. |
| 168 | `GameSI_EnableHideTrigger` `0x69a9c` | Sets enabled state. |
| 169 | `GameSI_AddItemTrigger` `0x69b0c` | Short ID, initial item ID, six fixed bounds values. |
| 170 | `GameSI_AddItemTriggerItem` `0x69c30` | Uses the untyped bucket-4 result without a native null/type check and adds a short item ID to the first signed-negative slot. Missing or incompatible hits cause invalid native field accesses. |
| 171 | `GameSI_EnableItemTrigger` `0x69ca0` | Uses the untyped bucket-4 result without a native null/type check, then directly calls `ItemTrigger_SetEnabled` to write the normalized Boolean to `+0x54`. A missing ID causes an invalid native store. |
| 172 | `GameSI_AddTalkTrigger` `0x69d10` | Short ID, six fixed bounds values, fade-at-end boolean. |
| 173 | `GameSI_SetTalkTriggerCameraPosition` `0x69e34` | Sets fixed camera XYZ. |
| 174 | `GameSI_AddTalkTriggerCamera` `0x69eec` | Short trigger ID, short actor ID (`-1` player, else bucket-2 thing), actor position XYZ (`GetFixed` args 2–4 to record `+4`), facing direction XYZ (`GetFixed` args 5–7 to record `+0x10` for `SetDirection`); no native null check on trigger `FindUnit`. |
| 175 | `GameSI_AddTalkTriggerLine` `0x6a020` | Short ID, text ID (`GetShort` to `int16`), duration (`GetShort` low byte to `uint8`), camera index (`GetShort` low byte to `int8`); no native null check on trigger `FindUnit`. |
| 176 | `GameSI_IsTalkTriggerActive` `0x6a0cc` | Returns the active word; missing IDs return false. |
| 177 | `GameSI_IsTalkTriggerCompleted` `0x6a14c` | Returns the completed latch; missing IDs return false. |
| 178 | `GameSI_EnableTalkTrigger` `0x6a1d8` | Sets enabled and resets line index/timer. |
| 179 | `GameSI_RemoveInteractionTrigger` `0x6a248` | Deleting removal from bucket 4. |

`GameUnitManager_FindUnit` compares only the ID and returns the first bucket-4 match. Item, Act, Pick,
Hide, and Talk triggers have their enabled word at `+0x54`; Event instead has a player pointer and Door
has its unlocking flag there. Shipped `day5/ep1055` function 0 ordinal 1 uses command 171 on Act
trigger 3, and `day5/ep2051` does the same on Act trigger 1. In `day7/ep1012`, Act trigger 2 is the
newest duplicate and command 171 disables it while leaving the older Item trigger 2 enabled. These are
valid native writes. The direct item setter changes only the enabled word; it does not run the target
class's ordinary prompt, camera-vector, line-index, or timer side effects.

Portable command 170 retains its Item-specific class/null guard. Command 171 reproduces the direct
enabled-only write for Item, Act, Pick, Hide, and Talk hits without calling their ordinary setters.
Missing, Event, Door, and other incompatible hits throw `GameSIError` instead of reproducing the
native null access or corruption of unrelated `+0x54` state. Other argument/count, null, and class
checks remain explicit portable safety boundaries.

## Verification

Verification: [`test_game_triggers.cpp`](../../Reversed_Game/tests/test_game_triggers.cpp); native evidence and dispositions: [P10](../status/parity/P10.md); current matrix: [recorded baseline](../status/human_validation.md#recorded-reproduction-baseline).

## Parity native behavior

These scoped native-behavior records belong to the parity rows in `../status/parity/P10.md`. Dispositions and tests are not repeated here.

| ID | Scoped native behavior and branches |
|---|---|
| <a id="p10-b00"></a>**P10-B00** | Non-pushing queries use player bounds +0x30; pushing translates saved push-local bounds at +0x98c by current position. Prompt writes and attack-disable stores occur before click processing. Native click receives primaryOnly=0 and respectActionGate=1; portable's fourth default argument supplies that gate. |
| <a id="p10-b01"></a>**P10-B01** | Count zero returns. Entry shows event text, decrements only signed-positive count, clears outside; exit sets outside=1. Final finite activation remains latched inside after exit. Persistence is signed16 count, int32 text, signed16 outside. |
| <a id="p10-b02"></a>**P10-B02** | Availability requires enabled, linked Pickable and item!=-1. Action 5 uses full-inventory rejection below 1000, otherwise two choices and item/document/photo title lookup. Native TryPickUp's final store is `str zero,[this+0x60]` at `0x3f434`; there is no store to prompt-active +0x5c. |
| <a id="p10-b03"></a>**P10-B03** | Eight-frame unlock opens only at equality 8. Tracked index is signed `unitId-10000`; negative IDs disable tracking, while IDs >=10000 have no native upper-bound check. Authorization compare constructs 10056. Save/load begins with enabled at +0x5c before resource/map/episode/spawn/item/text. |
| <a id="p10-b04"></a>**P10-B04** | Prompt 3 is combat-suppressed only with zero options. Camera override compares all components, freezes/normalizes/updates/hides on entry, then restores freeze/warmup/instant/visibility on any nonpending result before storing result+1. Enabled setter always clears both camera vectors. Seven words persist: enabled/count/four options/title. |
| <a id="p10-b05"></a>**P10-B05** | Hidden/FPS/dead/disabled paths clear active prompt/attack state. Mask -1 enters only with no attacking enemy; other masks use title 24/options 3,4 or busy text 25. EnterHide leaves dialog-active unchanged. Enabled, two vectors, prompt/dialog and mask persist; angular limits do not. |
| <a id="p10-b06"></a>**P10-B06** | Eight slots start -1; AddItem takes the first signed-negative slot and stops. Update registers itself while enabled and overlapping, with no death check. AcceptsItem scans all eight; persistence stores enabled then eight 32-bit IDs. |
| <a id="p10-b07"></a>**P10-B07** | Entry checks prompt-active, active==0, running==0, action-5 click (`primaryOnly=0`, `respectActionGate=1`) and player `nNavigationEnabled(+0x6c4)==0`; native has no phase test there and writes `ControlMap_SetActionDisabled` 1 to actions 6,7,1,2,3,4, `running=1`, `timer=6`, fade-out `(1,0,5,1)` then returns. `StartDialogue` (`0x941ac`) does NOT snapshot actor positions into camera records: for each stack camera copy it copies `position(+4)` into `GameUnit.position(+0xc)` of `pPlayer` (`actorId==-1`) or bucket-2 `FindUnit(actorId)`, calls virtual `+0x3c` `SetDirection(direction at +0x10)` then virtual `+0x20` `Update()`, and never mutates `cameras` elements. It then aims frozen fixed mode at `cameras[cameraIndex].position + (0,0x10000,0)`, opens first line via 2-arg `GameUI_ShowSimpleMessage` (`0x5e0d0`, kind 3, pauses units), clears input, sets `timer=6`, starts fade-in `(0,0,5,1)`, and adds 5 to nonzero byte duration with wrap. Phase-0 timer counts down while `>0`; at signed `timer<=0` with inactive dialog `AdvanceDialogue` (`0x94544`) advances lines without touching actors/timer/phase. On last line `Update` sets `phase=1`, `timer=6`, starts fade-out `(1,0,5,1)` and exits with `timer` still 6 (no `--timer` on that tick). `FinishDialogue` (`0x946d8`) sets warmup `Scene+0x1af8=0`, `SetInstant(1)` + `Update`, restores controls to disabled=0 and completes immediately only when `fadeAtEnd==0` (else `phase=2`, `timer=6`, fade-in). Stream camera order is `{actorId(+0) BE32, direction(+0x10) Vec3BE, position(+4) Vec3BE}` (direction before position, unlike memory offsets), lines are `{duration, textId, cameraIndex}` BE32 words. |
| <a id="p10-b08"></a>**P10-B08** | Frozen controller returns. Entry applies mode, saves only at trigger count zero, appends and clears outside. Exit with <=1 restores snapshot; top-of-stack exit restores previous mode; non-top exit only unlinks. Mode 5 loads a 64-capacity SPL collection. Persistence order is mode/two vectors/time/snap/pathSpeed/active/outside/targetMode. |
| <a id="p10-b09"></a>**P10-B09** | On ordinary collision overlap, obtains renderer and selects normalized(player position-trigger position) when usePlayerDirection is nonzero, else stored direction. Loads three entity pairs and six signed brush shorts. Persistence writes 32-bit direction-source word then XYZ; position is not serialized. |
| <a id="p10-b10"></a>**P10-B10** | Listed post/message/submit bodies have no semantic calls/stores. Destructors release native vector/path storage where present; other classes only run GameUnit teardown. Constructor/destructor duplicates differ only in ABI deletion path, not game state. |
