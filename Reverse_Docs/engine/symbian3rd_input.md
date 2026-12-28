# Symbian 3rd input

**Covers:** Symbian 3rd input.
**Read when:** working on this format, subsystem, analysis, or its native evidence.
**Read instead:** `../README.md` for navigation; `../conventions.md` for shared evidence and status rules.


## Object layout and key numbers

`Input_Ctor` (`0x000eec68`) allocates no storage itself; `S3dEngine_ctor` allocates the 49-byte
(`0x31`) object at `Engine + 0x8c`. The exact layout is:

| Offset | Type | Meaning |
|---:|---|---|
| `+0x00` | `uint8_t` | Legacy any-key flag, initialized to zero but never changed by the recovered event methods. |
| `+0x01` | `uint8_t[24]` | Key-state slots. Slot zero is unused; valid engine keys are 1–23. |
| `+0x19` | `uint8_t[24]` | Repeat counters, indexed identically. |

`TranslateKey` (`0x000ad658`) maps Symbian scan codes as follows. The enum names in the portable
implementation describe the phone keys rather than reusing Dingoo button names.

| Engine key | Portable name | Symbian scan codes |
|---:|---|---|
| 1 | `Asterisk` | `0x2a` |
| 2 | `Hash` | `0x7f` |
| 3–12 | `Number1`–`Number0` | Hex scan range `0x30`–`0x39` (`0x30` maps to key 3, …, `0x35` to key 8, …, `0x39` to key 12) |
| 3–12 | Same number-key aliases | `0x4d,0x52,0x54,0x59,0x46,0x47,0x48,0x56,0x42,0x4e` (`M,R,T,Y,F,G,H,V,B,N` byte values) |
| 13 | `Left` | `0x0e` |
| 14 | `Right` | `0x0f` |
| 15 | `Up` | `0x10` |
| 16 | `Down` | `0x11` |
| 17 | `SoftLeft` | `0xa4` (`EStdKeyDevice0`) |
| 18 | `SoftRight` | `0xa5` (`EStdKeyDevice1`) |
| 19 | `Accept` | `0xa7` (`EStdKeyDevice3`) |
| 0 | `None` | Any other scan code |

The `Number1`–`Number0` names above label engine keys 3–12; they do not assert that scan `0x30` is
ASCII `'1'`. The hex scan values in the table and `TranslateKey` jump table (`0xad680` for scans
`0x0e`–`0xa7`) are exact: key 8 comes from scans `0x35` and `0x47`, and key 19 from `0xa7`.

## State machine

State bits are `DOWN=0x01`, `FIRSTDOWN=0x02`, `PRESS=0x04`, and `CLICK=0x08`; zero is `UP`.

- `Input_Update` (`0x000eed30`) applies `state &= 0xf5` to slots 1–23. It clears only `FIRSTDOWN`
  and `CLICK`; `DOWN` and `PRESS` persist.
- `Input_KeyDown` (`0x000eeda4`) changes a key without `DOWN` to `DOWN|FIRSTDOWN`. While held, it
  increments the repeat counter only if `PRESS` is clear. When the incremented count exceeds five,
  it sets `PRESS` and resets the counter. Once `PRESS` is set, further held-down events do not
  increment the counter.
- `Input_KeyPress` (`0x000eef64`) ORs `PRESS` into the existing state and does not alter the repeat
  counter.
- `Input_KeyUp` (`0x000ef004`) changes `DOWN` to exactly `CLICK`, or a non-down key to exactly `UP`,
  then clears the repeat counter.
- A new down after release replaces the old state with `DOWN|FIRSTDOWN`.

All three event methods ignore key zero. Hardware events are admitted only when the legacy any-key
byte is zero or the key is 17–19; programmatic events bypass this gate. Since none of these methods
sets the any-key byte after construction, it remains zero in the examined build. That byte gates
hardware events; it does not determine the any-key query results. `Input_IsAnyKeyClick` and the
other any-key queries scan the 23 key-state bytes independently. The portable implementation rejects
indices above 23 instead of reproducing the original out-of-bounds write.

The query helpers match the S2D inline definitions: `IsKeyDown` and `IsKeyUp` test `DOWN`;
`IsKeyFirstDown`, `IsKeyPress`, and `IsKeyClick` test their respective bits; `IsKeyDownOrClick`
accepts either `DOWN` or `CLICK`.

## Platform key-event wrapper and Symbian WS repeat timing

`CSymbian3rdAppView` (project `GameView`, RTTI `18CSymbian3rdAppView`) overrides
`CCoeControl::OfferKeyEventL` at ARM primary vtable byte offset `+0x0c` (slot 3; address point
`0x1a51a0`, slot `0x1a51ac` -> `0x137fcc`). `CBase` occupies slots 0–2 (two destructors and
`CBase::Extension_`), and `MObjectProvider` has a separate secondary vtable at `this+4`. It inherits
default `InputCapabilities` (`InputCapabilities` is unoverridden slot 18 returning `ENone`) and does
not override `Draw` or `FocusChanged`. `CSymbian3rdAppUi` (RTTI `16CSymbian3rdAppUi`, derived through
`CAknAppUi`/`CEikAppUi` from `CCoeAppUi`) constructs it in `AppUi_ConstructL` (`0x138198`) after
`CAknAppUi::BaseConstructL` (`0x1381b4`), pushes it with `CCoeAppUi::AddToStackL` at
`ECoeStackPriorityDefault` (0) and `ECoeStackFlagStandard` (0) (`0x138220`), and calls
`SetKeyBlockMode(ENoKeyBlock = 1)` (`0x13822c`). AppUi `HandleKeyEventL` (slot 7) and `InputCapabilities`
are unoverridden import ordinals. `HandleKeyEventL` is the fallback called only when no stack control
consumes the event; the AppUi function at `0x138878` is `CEikAppUi::HandleCommandL` (slot 24, handles
command `0x100` via `Exit`), not a key handler.

`GameView_OfferKeyEvent` (`0x00137fcc`) returns `EKeyWasNotConsumed` (`0`) if the engine pointer at
`this+0x34` is null. Otherwise it uses `TKeyEvent` offsets `iScanCode` (`+4`) and `iRepeats` (`+0xc`),
`TranslateKey` (`0xad658`), and `hardwareEvent=true`, switching on `aType` (`TEventCode` from
`w32std.h`: `EEventNull=0`, `EEventKey=1`, `EEventKeyUp=2`, `EEventKeyDown=3`):

- `2` (`EEventKeyUp`) -> `Input_KeyUp`, returns `EKeyWasConsumed` (`1`).
- `1` (`EEventKey`) -> calls `Input_KeyPress` only when `iRepeats == 1` (`0x138048`–`0x138078`); returns
  `EKeyWasConsumed` (`1`) for **every** `EEventKey`, including `iRepeats == 0` and coalesced `iRepeats >= 2`.
- `3` (`EEventKeyDown`) -> `Input_KeyDown`, returns `EKeyWasConsumed` (`1`).
- Other `aType` values (including `EEventKeyRepeat = 100`, which Symbian `wserv` passes only to its key
  click plug-in and CONE ignores) return `0`.

Nokia Symbian OS v9.3 delivery and auto-repeat behavior (verified in the S60 3rd FP2 SDK `winscw/udeb`
`wserv.exe`, `cone.dll`, `eikcore.dll`, `fepbase.dll`, and `avkon.dll` binaries, plus `.dso` ordinals):

- **Physical press:** `wserv` (`0x41559e` branch) enqueues `EEventKeyDown` (`aType=3`, `iRepeats=0`)
  first (`0x414fb0` builder) and then, if keymap translation produced a nonzero `iKeyCode`, `EEventKey`
  (`aType=1`, `iRepeats=0`). `wserv` auto-repeats only `EEventKey`: `CKeyboardRepeat::RunL` (`0x416720`)
  passes `iRepeats = 1` per timer tick, and driver `TRawEvent::EKeyRepeat` events also build `EEventKey`
  (`0x414e40`). **`EEventKeyDown` is never auto-repeated to clients.** On Symbian hardware,
  `Input_KeyDown` therefore runs once per physical press and its `>5` repeat-counter branch does not
  advance from WS hold events. `PRESS` normally comes from `Input_KeyPress` on `EEventKey`.
- **Coalescing:** `0x4148e0` merges an incoming repeat into an already-queued last `EEventKey` for the
  target window group only when that queued event already has `iRepeats > 0`, adding the new count.
  The initial `EEventKey` has `iRepeats == 0`, so the first repeat can never coalesce into it and
  always reaches `GameView` with `iRepeats == 1`. Later repeats coalesce only when the client has not
  yet consumed an earlier unconsumed repeat. At 6 Hz (166.67 ms interval) and 17 FPS (58.8 ms frame)
  coalescing does not occur in steady state, so each repeat carries `iRepeats == 1` and `Input_KeyPress`
  runs again (idempotent because `PRESS` is sticky). Coalesced `iRepeats >= 2` events are still consumed
  but do not call `Input_KeyPress` (`PRESS` is already latched whenever they arise in practice).
- **Which keys auto-repeat:** WS starts `CKeyboardRepeat` inside the initial `EEventKey` builder only
  when the keymap entry has `EModifierAutorepeatable` (`0x1`) and nonzero translated `iKeyCode`
  (`0x414c64`–`0x414c87`). Non-repeatable keys (such as Nokia softkeys `0xa4`/`0xa5` and modifier keys)
  generate no WS timer `EEventKey` repeats and therefore never set `PRESS` by holding. `EEventKey`
  delivery and WS repeat generation do not depend on `TCoeInputCapabilities` (`ENone` included).
- **Timing defaults and overrides:** the game never calls `RWsSession::SetKeyboardRepeatRate` or any
  window-group repeat setter (no `RWindowGroup`/`RWsSession` thunks exist in the binary, and WS32 imports
  are only `RWindowBase::Size` and `CDirectScreenAccess::NewL`/`StartL`). Bare `wserv` startup sets
  initial delay `300,000` µs and interval `100,000` µs (`0x41356d`–`0x41358e`). Avkon overrides this on
  foreground gain: `CAknAppUiBase::HandleForegroundEventL` (`avkon.dll` ordinal 1328) calls
  `CAknSgcClient::SetKeyboardRepeatRate(0)` -> `RWsSession::SetKeyboardRepeatRate(600000, 166666)`
  (`avkon.dll` VA `0x7dcf9430`/`0x7dcf9497`). During Avkon gameplay the standard non-editor timing is
  therefore **600 ms initial delay before the first `EEventKey` with `iRepeats == 1`, then 166,666 µs
  (~166.67 ms, 6 Hz) intervals**. `KAknKeyboardRepeatInitialDelay` is `600000` and
  `KAknStandardKeyboardRepeatRate` is `166666` (`aknconsts.h`); editor modes use `100000` µs (10 Hz)
  with the same 600 ms initial delay via `CEikEdwin`. Legacy `eikenv.h` constants (`800000`/`50000` µs)
  are not installed by Avkon. `wserv` starts the first repeat timer for `initial_delay` after the
  key-down (`0x4167e0`), not `initial_delay + interval`.
- **CONE / FEP path:** `CCoeEnv::RunL` reads `TWsEvent` and calls `AppUi->HandleWsEventL`. `CAknAppUi` and
  `CEikAppUi` pass key types `1`, `2`, `3` to `CCoeAppUi::HandleWsEventL`, which passes `TWsEvent::Type()`
  verbatim as `aType` and `&TWsEvent::Key()` as `TKeyEvent` to stack controls' `OfferKeyEventL` in stack
  priority order, then calls `HandleKeyEventL` only if all decline. A FEP control on the stack at
  `ECoeStackPriorityFep` (`250`) gets first refusal ahead of `GameView` (`0`); FEP-simulated events
  re-enter via `CCoeEnv::SimulateKeyEventL` preserving `iRepeats`. Runtime FEP interception is
  device-state dependent.

`Input_KeyPress` (`0xeef64`) ORs `PRESS` (`0x4`) into the state without setting `DOWN` or touching the
repeat counter; on native flow `DOWN` was already set by the initial `EEventKeyDown`. `PRESS` stays set
across `Input_Update` until `Input_KeyUp` (which writes `CLICK` `8` and clears repeat count, or `UP` `0`
if not down). Consequently on Symbian hardware `IsKeyPress` is **latched for the remainder of the hold**
once it first becomes true, not pulsing once per repeat.

`Engine_RunFrame` (`0xf2ec4`) calls `Input_Update` at `0xf2fe8` after `S3dVideo_Update` and before
`Engine_LimitFrameRate` (`0xf31bc`), so event flags set before a frame are consumed by that frame's game
logic and `FIRSTDOWN`/`CLICK` are cleared at end of frame. Symbian schedules engine frames through a
`CIdle` active object (`view+0x3c`, priority `-100`): `CSymbian3rdAppView_RunFrame` (`0x137f78`) calls
`User::ResetInactivityTime` and runs `Engine_RunFrame` while `Engine_IsRunning`. The frame limiter
targets **17 FPS** (`StartGameEngineTimer` `0xf2c8c` stores `1000000 / 17 = 58823` µs at `Engine+0x1c`;
both callers pass `fps = 17` at `0x6ed18` and `0x711f8`), sleeping the unsigned remainder with
`Sleep`/`User::After` when elapsed time is nonnegative and below the interval.

## A320 native key polling and long-press timing

A320 MIPS `Input` (`sizeof` 49 bytes at `Engine + 0x8c`, state bytes `+1..+24`, repeat bytes
`+0x19..+0x30`) implements the same state machine and `>5` repeat threshold as ARM: `Input_Update`
`0x80a67c6c` (`& ~0xa`), `Input_KeyDown` `0x80a67c9c` (7th `KeyDown` call from fresh `UP` sets `PRESS`),
`Input_KeyPress` `0x80a67d28` (unreachable from hardware), `Input_KeyUp` `0x80a67d64`.

Hardware input on A320 is a **once-per-frame level poll**, not WS-style repeat events:

- `A320_GameMain` (`0x80a003e8`) calls `_sys_judge_event` (`0x80a0007c`), then
  `A320_KeyMaskTransitionAdapter` (`0x80a000fc`) once at `0x80a004a8`, then `Engine_RunFrame`
  (`0x80a661c8`), once per engine frame. Inside `Engine_RunFrame`, `Input_Update` runs at `0x80a66290`
  after video update and before `Engine_LimitFrameRate` (`0x80a66414`), matching ARM phase order.
- The adapter reads `_kbd_get_status` (`0x80ad68c8` via `0x80a00060`) into `ks` at `0x80b39d00`
  (`pressed` `+0`, `released` `+4`, `status` `+8`), keeping previous status in `oldks` at `0x80b39d0c`.
  For each mapped mask it calls `Input_KeyDown(key, 1)` whenever `(ks.status & mask) != 0` **every held
  frame** (level, not `pressed` edge), and calls `Input_KeyUp(key, 1)` when `ks.status` is clear and
  `oldks.status` has the bit set. At the end (`0x80a003b0`–`0x80a003d4`) it copies `oldks = ks`
  (`oldks.status` is also initialized to 0 before the loop). The adapter has no internal timers or
  counters and never calls `Input_KeyPress`; the only caller of `Input_KeyPress` is
  `ControlMap_ActionKeyPress` (`0x80ab2c60`), which itself has zero callers. `Input_KeyDown` from scripts
  is likewise only reachable through an uncalled-or-specific `GameSI` command (`0x80aa4818` -> `0x80ab2bfc`
  targeting action 5, command index 78 = ID 121 in A320's `GameSI` table); on A320 `Input_KeyDown` for
  gameplay comes from the hardware adapter.
- With `repeatCount` starting at 0, held polls F0..F6 produce `KeyDown` calls 1..7: F0 sets
  `state = DOWN|FIRSTDOWN` (`3`), F1–F5 increment `repeatCount` to `1..5` (`state` after `Input_Update`
  stays `1`), and F6 (7th `KeyDown`) increments `5 -> 6 > 5` to set `PRESS` (`state = 5`) and reset
  `repeatCount` to `0`. Game `Scene_Update` runs after the adapter and sees `PRESS` in F6.
- Target frame rate is **17 FPS**: `StartGameEngineTimer` (`0x80a65fd4`) is called with `fps = 17` and
  stores `1,000,000 / 17 = 58,823` µs at `Engine + 0x1c`, just like ARM (`0xf2c8c`). `PRESS` therefore
  first appears **6 frame intervals (`352.94` ms nominal) after the first held poll**, or **~353–412 ms
  after physical press** allowing 0–1 frame polling latency, before 10 ms `OSTimeGet`/`OSTimeDly` tick
  quantization on A320. It does **not** depend on OS key-repeat delay or OS key-repeat rate.

A320 hardware mask-to-key mapping (all nine blocks in `0x80a000fc`, verified from `lui`/`andi`/sign-test
instructions and `Input_KeyDown`/`Input_KeyUp` call sites):

| Physical mask | S2D mask / button label | Engine key | `KeyDown` `jal` | `KeyUp` `jal` |
|---|---|---:|---:|---:|
| `0x10000000` | `SKEY_LEFT` | 13 (`Left`) | `0x80a00134` | `0x80a0015c` |
| `0x00040000` | `SKEY_RIGHT` | 14 (`Right`) | `0x80a00180` | `0x80a001a8` |
| `0x00100000` | `SKEY_UP` | 15 (`Up`) | `0x80a001cc` | `0x80a001f4` |
| `0x08000000` | `SKEY_DOWN` | 16 (`Down`) | `0x80a00218` | `0x80a00240` |
| `0x00200000` | `SKEY_A_B` | 18 (`SoftRight`) | `0x80a00264` | `0x80a0028c` |
| `0x00010000` | `SKEY_MENU` / `SKEY_ESCAPE` | 17 (`SoftLeft`) | `0x80a002b0` | `0x80a002d8` |
| `0x80000000` | `SKEY_ENTER` (OK / bit 31) | 8 (`Number6`) | `0x80a002f4` | `0x80a00318` |
| `0x00000040` | `64` (Y) | 2 (`Hash`) | `0x80a00338` | `0x80a00360` |
| `0x00000800` | unnamed in S2D header | 2 (`Hash`) | `0x80a00380` | `0x80a003a8` |

Distinct A320 hardware-generated engine keys are `{2, 8, 13, 14, 15, 16, 17, 18}` (not `11`/`12`, and
**not `19`**). Two masks (`0x40` and `0x800`) drive key 2 independently, so releasing one while the other
is held can issue `KeyUp(2)` followed by `KeyDown(2)` in one adapter pass (same independent-per-source
behavior on native ARM scan codes). A320 `ControlMap` (`ControlMap_Ctor` `0x80ab2ad0`) keeps action 5
primary key 19 (`+0x5c`) and secondary key 8 (`+0x3c`, default from ctor; `config.sdt` can overwrite the
secondary array at `+0x28` via `0x80ab3178` when `config.sdt` loads). Therefore on A320 hardware the
physical **`SKEY_ENTER` (`0x80000000`) -> key 8** binding drives action-5 `Press`/`Click`/`Up`. A320
`ControlMap_SetOrientation` (`0x80ab2b70`) ignores its orientation argument and only writes the four
primary direction entries `+0x4c..+0x58`; action 5 bindings are unchanged. `_kbd_get_key` wrapper
`0x80a00038` (with `"kbd_get_key\n"` printf) is dead diagnostic code with zero callers.

## Native gun (musket) long-press consumption

Weapon `3` is the gun/musket (`Player_LoadWeaponAnimations` `0x3a1d4` `aAnimationsGun` branch,
`GameUIDlg_RenderGunHud` `0x60dac`, `Player_GetWeapon` `0x38090` returning sword `+0xd0` int16). Action
`5` has primary key `19` (`ControlMap` `+0x5c`) and secondary key `8` (`+0x3c`) on both platforms
(`config.sdt` can overwrite secondary). All player action-5 `ControlMap` queries pass `primaryOnly=false`,
`respectActionGate=true` (`r2=0, r3=1`); `IsActionPress` (`0x53b98`) and `IsActionClicked` (`0x53dc0`)
OR primary and secondary tests, while `IsActionUp` (`0x53cac`) requires **both** primary and secondary
`DOWN` bits clear (and `primaryOnly=false` and gates enabled).

- **`CStand::Update` (`0x32e50`) and `CRun::Update` (`0x3315c`):** when attacks are enabled
  (`[player+0x800] == 0`) and `GetWeapon() > 0`:
  - `weapon == 4` (ARM-only branch): only `IsActionClicked(5)` -> `PlayerAttackC1` (state 8). A320 omits
    this `weapon == 4` special case.
  - Otherwise `IsActionClicked(5)` -> `PlayerAttackA1` (state 2) is checked first, then `IsActionPress(5)`
    -> `weapon == 3 ? PlayerAttackC1` (state 8) `: PlayerAttackB1` (state 5). Thus for musket a tap that
    releases before `PRESS` sets produces `CLICK` -> melee `AttackA1`, whereas reaching `PRESS` while
    held enters gun charge `AttackC1`. Holding `PRESS` does not require still being in initial `DOWN` —
    `PRESS` implies `DOWN` until release.
- **`CAttackC1` (`Enter` `0x34554`, `Update` `0x34660`):** enters animation slot 5 (`SetAction(5,1,0)`),
  sets `[player+0x7fc]=1`, and for `weapon == 3` with gun level `[player+0x794] == 2` sets animation
  speed `0x1c2`. `Update` checks hurt/death interrupts first; then if `weapon == 3` and
  `IsActionUp(5, 0, 1)` returns to `PlayerStand` (state 0) — releasing fire cancels charge before the
  shot. Otherwise it calls `Player_SelectAttackTarget` and advances to `PlayerAttackC2` (state 9) solely
  on `VisUnit_IsAnimationFinished` (`[player+0x6c] == 1`); there is no `IsKeyDown`/`IsKeyPress` condition.
  A320 `CAttackC1::Update` (`0x80ac95fc`) uses the same flow and drops the `weapon == 3` guard on the
  `IsActionUp` check. `IsActionUp` needs **both** action-5 bindings up, so holding the secondary binding
  keeps charge alive even if the primary key is released.
- **`CAttackC2` / `CAttackC3`:** `CAttackC2::Enter` (`0x347f4`) sets phase `[player+0x7f8]=2`, animation
  slot 6, plays sound 24, and triggers gun fire. Neither `CAttackC2::Update` (`0x348fc`) nor
  `CAttackC3::Update` (`0x34be0`) reads input: `CAttackC2` advances to `CAttackC3` (state 10) on animation
  finished with counter `+0x7e8 == 2`, and `CAttackC3` returns to `CStand` on animation finished. If fire
  is still held (`PRESS` still latched), `CStand` re-enters `CAttackC1` for another charge/fire cycle.
- **Transition frame boundary:** `StateMachine_Player_Update` (`0x3e9ac`) runs `Exit`/`Enter` immediately
  in the frame where `Update` returns the new state, and the new state's `Update` first runs on the
  **next** frame after `Input_Update` has cleared `FIRSTDOWN`/`CLICK`. This prevents a release `CLICK`
  that cancelled `CAttackC1` to `CStand` from also triggering `ActionClick` in `CStand`.

The `Input::KeyDown` `>5` counter is not redundant code: it is the native long-press mechanism on A320's
per-frame level-poll driver, whereas Symbian WS hold events set `PRESS` through `Input_KeyPress` on
`EEventKey`. Both converge on the same sticky `PRESS` bit consumed by `ActionPress(5)`.

## Menu control map

The scene control object has eight secondary bindings at `+0x28` and eight primary bindings at
`+0x48`. `ControlMap_Ctor` (`0x0005339c`) installs the orientation-0 tables directly; it does not
select orientation 1. `ControlMap_SetOrientation` (`0x000534a4`) installs both sets for values 0, 1,
and 2, while every other value leaves the state unchanged. Changing handedness therefore resets
customized secondary bindings as well as the primary directions.

Names below follow the verified engine-key numbering above: for example, key 5 is Number3 and key 11
is Number9, not Number4 and Number0.

| Action | Up | Down | Left | Right |
|---|---:|---:|---:|---:|
| Action number | 1 | 2 | 3 | 4 |
| Orientation 0 primary | Up (15) | Down (16) | Left (13) | Right (14) |
| Orientation 1 primary | Left (13) | Right (14) | Down (16) | Up (15) |
| Orientation 2 primary | Right (14) | Left (13) | Up (15) | Down (16) |
| Orientation 0 secondary | Number3 (5) | Number9 (11) | Number5 (7) | Number7 (9) |
| Orientation 1 secondary | Number5 (7) | Number7 (9) | Number9 (11) | Number3 (5) |
| Orientation 2 secondary | Number7 (9) | Number5 (7) | Number3 (5) | Number9 (11) |

Action 5 defaults to Accept (19) with Number6 (8) as its secondary binding, action 6 to SoftLeft
(17) with Asterisk (1), and action 7 to SoftRight (18) with Number1 (3). These fixed primary bindings
are restored by the native constructor and are not changed by handedness; the secondary action-5
binding is Number6, not an empty slot. The eight words serialized at the start of `config.sdt` are
the secondary bindings, including the unused action-zero slot. `ControlMap_IsActionFirstDown`
(`0x00053970`), `ControlMap_IsActionDown` (`0x00053a84`), `ControlMap_IsActionPress` (`0x00053b98`),
`ControlMap_IsActionUp` (`0x00053cac`), and `ControlMap_IsActionClicked` (`0x00053dc0`) test their
corresponding input bits. Their mode argument selects primary-only or primary-plus-secondary
matching, and the action-gate argument honors the corresponding action-disable word. Native
global/action gate words use zero for enabled and nonzero for disabled; portable `ControlMap`
exposes inverse Boolean values, and native callers are converted at their boundaries.

`ControlMap_SetDisabled` (`0x00053704`) compares the old global word with the zero-extended Boolean.
On a change it calls `Input_ClearKey` on the stored input pointer at `+4`, then stores the new word;
it does not null that pointer. Portable code binds the engine input once with `SetInput`, and its
null guard is a host-safety boundary. GameSI IDs 43–47 expose the five action queries, IDs 48/49
expose any-key DOWN/CLICK, ID 102 writes the four suppression-mask groups, and ID 115 sets global
disabled state. `Input_IsAnyKeyDown` (`0x000ef15c`) and `Input_IsAnyKeyClick` (`0x000ef2a0`) scan
keys 1–23. QTE code uses the primary-binding lookup at `0x00054028`; musket (`weapon == 3`) `AttackC1`
uses the action-5 both-bindings-up cancellation test.

The portable API exposes the native fourth `respectActionGate` argument on all five portable action
queries. `ControlMap_IsActionUp` requires primary UP, secondary UP, and `primaryOnly=false`;
primaryOnly=true always returns false. Its concrete player caller is musket (`weapon == 3`) `AttackC1`,
not QTE (ARM `0x34784`; QTE uses `IsKeyClick` as below). QTE
calls `ControlMap_GetPrimaryBinding` (`0x00054028`)
and passes the resulting key to `Input_IsKeyClick`. Portable `GetPrimaryBinding` implements that behavior.
Generic GameUI direction queries instead use `primaryOnly=true, respectActionGate=false`; secondary
number-key directions and action suppression do not drive those menu movements. Ordinary Back paths
use direct Number9 (11) and/or SoftRight (18) as specified by the concrete dialog, not Number0 (12).
About's in-renderer page Back branches accept only direct Number9, while its separate vtable input
handler accepts SoftRight and returns directly to Main from any page.

Additional native any-key scans are FIRST_DOWN (`0x000ef0f0`), PRESS (`0x000ef1c8`), UP
(`0x000ef234`), and DOWN_OR_CLICK (`0x000ef30c`). ControlMap wraps them at `0x00053108`,
`0x00053168`, `0x00053198`, and `0x000531f8`. All four are exposed through `Input`, alongside the
existing DOWN/CLICK scans. UP deliberately returns true on fresh input and whenever any slot is up;
only all 23 slots being down makes it false. `Input_SetAnyKeyDown` (`0x000eeca0`) is also public as
`SetAnyKeyDown(uint8_t)`: changing the raw byte clears both key-state and repeat arrays, while
assigning the same byte preserves them. The portable field remains a byte, so distinct nonzero
values still cause the native reset.

All six ControlMap any-key wrappers are public. Synthetic action KeyDown/KeyPress/KeyUp methods
correspond to `0x00053754`–`0x000538bc`, and `ControlMap_IsActionDownOrClick` to `0x00053ed4`. Synthetic methods
target primary then secondary with hardware-event=true only while global/action gates are enabled.
`test_input.cpp` covers keys 1–23, every wrapper and gate bypass, both synthetic bindings, and the
ActionUp primary-only/both-up edges. `test_game_player.cpp` covers them during real QTE frames and
drives gun cancellation with distinct primary/secondary keys through `GameEngine::RunFrame`.
`test_sdk_utility.cpp` retains the generic Input slot/reset coverage.

`GameEngine_SetControlOrientation` (`0x000719ac`) stores the orientation, updates the renderer, and
calls `ControlMap_SetOrientation`. Options can reassign secondary bindings while excluding
duplicates. See `../formats/sdt_format.md` for the configuration file and concrete dialogs.

## Portable and SDL implementation

`Reversed_Game/src/soft3d/Input.*` implements the state machine and exact Symbian translation table.
`Engine::GetInput` replaces `InputStub`; the initial menu now reads this state directly rather than
accepting app-specific booleans.

`src/platform/sdl/SdlInput.*` is the only SDL event-mapping layer. Arrows and WASD map to engine
directions, digits to number keys, Q/E to soft keys, Space/Enter/keypad Enter to `Accept`, and M,
`SDLK_ASTERISK` (including Shift+8), and keypad multiply to `Asterisk`. The asterisk therefore opens
the native action-6 map view when gameplay UI allows it. In landscape display, including the default
automatic mode after handedness acceptance, directional keys receive the inverse of the current
control-orientation rotation: for orientation 1, screen up/right/down/left become phone
left/up/right/down; orientation 2 uses the opposite rotation. This cancels the original control
map's rotation and keeps keyboard directions screen-relative. The automatic mode's initial portrait
handedness screen and forced portrait mode pass phone directions through unchanged. Non-directional
bindings are unaffected.

SDL key delivery is an **application/host adapter contract**, not a reproduction of Symbian WS
`TEventCode`/`iRepeats` events or A320 `_kbd_get_status` hardware polling. In SDL3 `SDL_KeyboardEvent.repeat`
is a `bool` (`true` on every repeat `SDL_EVENT_KEY_DOWN`, never a repeat index), and SDL has no
cross-platform repeat timer, delay setting, or `SDL_EnableKeyRepeat`: X11 and Windows inherit host OS
initial repeat delay and rate (Xorg default 660 ms/40 ms, common GNOME/Windows ~500 ms, user-configurable
up to ~1 s or disabled), while SDL 3.2.10 Wayland synthesizes repeats from compositor `repeat_info`
delay/rate using a single repeat slot per keyboard (pressing a second key steals that slot, and `rate=0`
disables repeats). Windows also coalesces multiple `WM_KEYDOWN` repeats into one message, and X11
detectable auto-repeat fallback gaps can let `KeyRelease`/`KeyPress` pairs through.

To avoid inheriting host OS repeat delay and multi-key repeat steering, portable `SdlInput` uses an
A320-style per-frame held-level driver into the unmodified native `Input` state machine:

- `SdlInput` keeps `pressedKeys` (latched engine `Key` per physical scancode on non-repeat
  `SDL_EVENT_KEY_DOWN`) and per-scancode `lastKeyDownFrames` stamps with a `frameCounter`.
- `ProcessEvent` on initial non-repeat `SDL_EVENT_KEY_DOWN` stores `pressedKeys[sc] = key`, records
  `lastKeyDownFrames[sc] = frameCounter`, and calls `input.KeyDown(key, true)` immediately. Immediate
  delivery preserves `FIRSTDOWN` and lets an in-same-frame `KEY_UP` still produce `CLICK`. On
  `SDL_EVENT_KEY_UP` it uses the latched `pressedKeys[sc]` if non-`None` (so Shift or orientation changes
  during a hold do not misroute release), calls `input.KeyUp(key, true)`, and clears `pressedKeys[sc]`.
- `SDL_EVENT_KEY_DOWN` events with `event.key.repeat != 0` are ignored by `ProcessEvent`: they never call
  `Input::KeyPress`, never increment repeat counters via extra `KeyDown` calls, and never overwrite
  latches. Orphan repeats (e.g. after focus loss) therefore cannot create phantom presses.
- `SdlInput::UpdateHeld(Input&)` is called once per engine frame from `Application::Run` after the
  `SDL_PollEvent` drain (and after suspend/frame-advance pause checks) whenever not replaying a movie,
  before movie `WriteInput` and `engine->RunFrame()`. For every scancode with `pressedKeys[sc] != None`
  and `lastKeyDownFrames[sc] != frameCounter`, it calls `input.KeyDown(key, true)` once and stamps the
  current `frameCounter`, then increments `frameCounter`. `Clear()` and focus-loss `ProcessEvent`
  reset `pressedKeys` and `lastKeyDownFrames` (and focus loss also calls `input.ClearKey()`), so held
  keys cannot stick or re-press after focus loss; `StopPlayback` also calls `Clear()` and `ClearKey()`.

Because initial `ProcessEvent` supplies `KeyDown` call 1 on press frame F0 and `UpdateHeld` supplies one
`KeyDown` call per subsequent held frame F1, F2, ..., `Input` reaches `PRESS` on **F6 — the 7th held poll
(6 frame intervals after F0)**, which is **frame-identical to A320's native adapter and `Input_KeyDown`**
(~352.94 ms nominal after F0's poll at 17 FPS, ~353–412 ms from physical press at nominal frame budget,
and independent of actual frame wall-clock duration when frames run faster or slower). `PRESS` then
stays latched on every frame until release with no dependence on host OS repeat delay/rate, OS repeat
enablement, or X11/Wayland repeat steering to another key. Short taps release to `CLICK` before `PRESS`
sets. Native `Input` methods and `Input::Update` are unchanged, preserving P06-B02/B03/B05 parity.

`GameConfig.*` implements the recovered control map and exact config serialization.
`GameEngine::SetControlOrientation` updates both the renderer and control map, matching
`0x000719ac`; the handedness and options dialogs use this combined entry point.
`tests/test_input.cpp` covers all 23 keys and aliases, first-down/click clearing, six-call repeat
threshold, persistent press state, simultaneous keys, lifecycle clearing, deterministic 17 FPS
timing, and opt-in FPS text. `tests/test_sdlinput.cpp` (`soft3d_sdl_input`) covers landscape compensation
rotations, aliases, digits, soft/accept keys, ignored OS `repeat` bursts, exact seventh-poll `PRESS`
onset and sticky hold, release `CLICK`, short/sub-frame taps, Shift/orientation latch retention across
repeats and held `UpdateHeld` calls, two-key independence with OS repeats steered to another key, and
focus-loss/`Clear` behavior. `tests/test_sdl_input_game.cpp` (`game_sdl_input`, built when SDL app target
exists) pushes real SDL events through `SDL_PushEvent`/`SDL_PollEvent` into `SdlInput` and runs real
`GameEngine::RunFrame` frames on real map 2008 with `weapon == 3`: `TestMusketHoldChargeAndShot` verifies
`PlayerStand` through the first six frames and exact `PlayerAttackC1` entry on frame 7, progression to
`PlayerAttackC2` while held, and return to `PlayerStand` without re-entering `C1` after release;
`TestMusketTapUsesClick` verifies secondary (`6` -> `Number6`) and primary (`Space` -> `Accept`) taps
enter `PlayerAttackA1`; `TestChargeWhileMovingWithOsRepeatSteering` verifies charging to `C1` on the
exact hold frame while `W` is held, `W`-directed OS repeat events stream in, and releasing `W` mid-charge
does not cancel `C1` (which still reaches `C2`). `tests/test_menu.cpp` exercises orientation-dependent
navigation and configuration round trips.

For reconstruction diagnostics, `Input::CaptureState` and `RestoreState` expose the exact 49-byte
state (`anyKeyDown`, all 24 key-state slots, and all 24 repeat counters). In live non-replay runs the
application writes that snapshot immediately before each recorded frame after `SdlInput::UpdateHeld`
(and initial `ProcessEvent` deliveries), and restores it during replay while bypassing `SdlInput`, so
movie playback does not depend on host event timing. These are portable debugging APIs, not additional
native Input methods. See `replay_diagnostics.md` for the S3DM stream and manual takeover rules.

## Parity native behavior

These scoped native-behavior records belong to the parity rows in `../status/parity/P06.md`. Dispositions and tests are not repeated here.

| ID | Scoped native behavior and branches |
|---|---|
| <a id="p06-b01"></a>**P06-B01** | Unsigned `(scanCode-0x0e)<=0x99` jump table; exact 19 primary keys and ten aliases; all other signed inputs return zero. |
| <a id="p06-b02"></a>**P06-B02** | Any-key byte starts zero; Clear zeroes exactly 24 state bytes at +1 and 24 repeats at +0x19 without changing gate. Update indices 1–23 uses BIC 0x0a. |
| <a id="p06-b03"></a>**P06-B03** | Common hardware gate; first down=3, held 8-bit repeat increment, unsigned >5 sets PRESS and resets, explicit press ORs 4, release writes exactly 8 or 0 and clears repeat. |
| <a id="p06-b04"></a>**P06-B04** | Raw byte inequality clears both arrays; same byte preserves them; distinct nonzero values still reset. Hardware gate admits 17–19 when gate nonzero; programmatic events bypass. |
| <a id="p06-b05"></a>**P06-B05** | Bit tests and short-circuit Down OR Click; UP is inverse DOWN, not a separate stored flag. |
| <a id="p06-b06"></a>**P06-B06** | Each scans 1–23 and returns immediately on first true. AnyUp is true on fresh input and only false when all 23 are down. |
| <a id="p06-b07"></a>**P06-B07** | Native `aType` is `TEventCode`: 2 (`EEventKeyUp`) releases, 1 (`EEventKey`) with `iRepeats == 1` presses and always consumes, 3 (`EEventKeyDown`) calls `KeyDown` once per physical press (never WS-auto-repeated), all with `hardwareEvent=true`. SDL has a desktop host adapter mapping and intentionally drives per-frame held `KeyDown` polling (`UpdateHeld`) plus event `KeyUp` instead of WS `EEventKey` `iRepeats` delivery. |
| <a id="p06-b08"></a>**P06-B08** | Native release uses the same translated scan-code identity as down. Former SDL host code recomputed identity from current Shift/orientation, leaving a different key down. |
| <a id="p06-b09"></a>**P06-B09** | Native clock returns low 32 microseconds; sleep receives unsigned remainder. Host monotonic clocks truncate to uint32 and use host microsecond sleep without a second limiter. |
