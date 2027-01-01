# Symbian3rd license, verification, device services, and vibration

**Covers:** Symbian3rd license, verification, device services, and vibration.
**Read when:** working on this format, subsystem, analysis, or its native evidence.
**Read instead:** `../README.md` for navigation; `../conventions.md` for shared evidence and status rules.


## Scope and evidence

This document covers the game-owned license state machine and its platform consumers in the ARMv5
Symbian3rd build. The behavioral authority is the current `out.bin`, which is a **cracked build**.
Observed crack behavior is preserved separately from inferred pre-crack behavior; no unmodified
binary is available to prove the original instruction at the crack site.

Portable protocol/game code is in `Reversed_Game/src/game/License.*`. Platform interfaces are in
`src/platform/PlatformServices.hpp`, deterministic backends in
`src/platform/dummy/DummyServices.hpp`, shared host test services in
`src/platform/TestServices.hpp`, and SDL haptics in `src/platform/sdl/SdlVibrationBackend.*`. The
recovered DES block implementation and its 512-word SP table are in `License.cpp` and
`DesSpTable.inc`; the code carries Eric Young's libdes attribution.

## Suspected license-check crack

The helper at corrected native/Ghidra offset `0x0000d52c` (`void(int* words, int requestedSlot,
int* result)`, out-param `result` in `r2`) scans a 16-word verification array. Its second argument
is stored but never read:

```c
int index = 0;
while (index < 16 && words[index] == 1) {
    ++index;
}
*result = index == 9 ? 1 : -index;
```

The decisive instruction is corrected offset `0x0000d590`: `cmp r3,#9`. Every scene and
door caller supplies a slot argument, and the surrounding loop makes `index == requestedSlot` the
plausible parameterized form. The hard-coded 9 is therefore treated as a suspected crack
modification, **not** as proven original behavior. There is no evidence that `index ==
requestedSlot` was the instruction in the retail binary; that form is an inference from the call
pattern.

The reconstruction preserves the observed helper as the default `LicenseCheckPolicy::CrackedBinary`.
`Parameterized` exists for comparison tests, and `OfflineAuthorized` is an explicit host/test-only
policy. Neither alternative is the default.

The same helper also makes every `result == 0` branch in `MyClientSession_HandleResponse`
unreachable: its only possible results are 1 and nonpositive scan indices. Those branches are
preserved as native control flow and are not described as successful activation paths.

## Authorization state and gates

`License_SetVerificationWord` (`0x0000d5c0`) writes 1 to the selected array word. Response records
select that index from the server. `DoorTrigger_Update` checks **unit ID 10056**, computed by
`mov r3,#0x2740; add r3,r3,#8` at `0x00076204`–`0x00076208`, and invokes
`Scene_BeginAuthorization` when the slot-7 result is below 1. The shipped `day1/ep2009.sst` creates
this door (and the distinct 10057 return door); map 2009 itself has no serialized door record. This does not
establish additional hooks in demo, retail, or uncracked variants, whose bytes are not available.

Scene phases use distinct slots:

| Consumer | Slot | Native behavior when unauthorized |
|---|---:|---|
| `Scene_Update` | 7 | Begins authorization and skips world update. |
| `Scene_PostUpdate` | 9 | Begins authorization and skips post-update. |
| `Scene_PrepareRender` | 12 | Begins authorization and skips world render preparation. |
| `Scene_SubmitRenderables` | 14 | Begins authorization and draws the authorization screen instead. |
| `DoorTrigger_Update`, ID 10056 | 7 | Begins authorization and clears interaction input. |

Days after day 1 enter the gate when the check fails and authorization is not active. Day-1 scene
phases otherwise continue normally. Scene `0x6b04` is the authorization-active flag and `0x6b08` is
the registration state.

`MainUIDlg_Update` calls `GameEngine_LoadPlayerAndLicenseData` (`0x6f9b8`–`0x6fa1c`) at `0x4f4bc`
during the logo transition, then selects main-menu mode 2 (`0x4f4c0`–`0x4f4cc`). The helper calls
`MyClientSession_InitializeTransportAndIdentity(GE+0x10700, 1)` at `0x6f9e4` (refreshing phone identity
and initial schedule), stores GameEngine at `session+0x0c` (`0x6f9ec`–`0x6f9f8`), and calls
`GameEngine_LoadRegistrationData` (`0x6fe50`) via `bl` at **`0x6fa00`** (`0x6f9fc` loads `this` into
`r0`), before `Scene_CreatePlayer` at `0x6fa0c`. Native therefore loads the record **once** after logos
into GameEngine-owned verification words; it does not reload per scene frame or per scene map.

Portable loads once per `Scene` instance in `Scene::Initialize` (`Scene.cpp`, guarded by `initialized`)
rather than at the logo transition; local SMS success also saves at `0x30bf0` and state-5 Back saves
partial state at `0x30da8` through `License::SaveRegistrationData`. A fresh-engine Day-2 save/load
retains the nine filled verification words and suppresses subsequent gates through the original check
without `OfflineAuthorized`. Unpatched differences in load-caller placement and local save schedule
argument are tracked at [P21-B08](../status/parity/P21.md#p21-b08) and
[P21-B15](../status/parity/P21.md#p21-b15); save-trigger ownership is at P21-B07 through P21-B09; raw
serial/model identity capture remains at [P21-B11](../status/parity/P21.md#p21-b11).

`OfflineAuthorized` is deliberately different from the recovered protocol: it returns 1 for every
query. It is used by existing later-day combat/map tests so they can test their intended subsystem
without turning the application default into an unconditional-success shortcut.

## Client and transport classes

The portable boundary preserves protocol behavior without reproducing Symbian active objects:

- `ClientSession` owns the selected `SessionDevice` and request/response streams.
- `MyClientSession` adds device identity, initial/session DES schedules, the verification bitmap,
  and game result consumers.
- `SessionDevice`, `HttpSession`, `TCPSession`, `CSocketReader`, and `CSocketWriter` implement
  connection, socket reader/writer, cancellation, and asynchronous completion in the original. These
  remain platform details; portable code uses `NetworkSession`.
- `CIMEI` uses `CTelephony::GetPhoneId` into two 256-byte identity buffers. Portable code uses
  `DeviceIdentityProvider`.
- `CSmsSessionObserver` uses `RSendAs`/`RSendAsMessage` and reports 0 pending, 1 completed, 2
  failed. Portable code uses `SmsSession` with the same status values.
- `CPhoneObserver` watches telephony state for lifecycle handling; it is not a vibration backend and
  does not contain license semantics that belong in the portable game layer.

The game constructs TCP transport in this build. HTTP and TCP share the generic session interface,
but the portable reconstruction does not claim a live implementation of either. A host can inject a
recorded or real `NetworkSession`; the default is an explicit unsupported network result.

## Cryptography and packet records

The protocol uses Eric Young's libdes DES implementation with a raw 128-byte schedule (32
little-endian 32-bit words, used directly as round subkey words — **not** run through a DES key
expansion step) and MD5 digests. `DesSpTable.inc` is the native 512-word SP table at native address
`0x13a4f0` (raw file offset `0x1324f0`); all 512 words are identical. `DesDecryptBlock` (`0x00009900`)
and `DesEncryptBlock` (`0x0000b66c`) have signature `(input, output, schedule)` and consume fifteen
schedule pairs (words 0–29, offsets `0`–`0x74`), in reverse 14–0 order for decryption (first pair loads
offsets `0x70`/`0x74` at `0x9b38`–`0x9b6c`) and forward 0–14 order for encryption, with alternating
destination words. Their rotate/mask entry and exit networks (`ror #4` Feistel input at `0x99d4` and
`0xb758`), output ordering, and OR-combined SP terms are preserved exactly.

Multi-block wrappers `DesDecryptBlocks` (`0x0000d408`) and `DesEncryptBlocks` (`0x0000d49c`) take
`(input, bytes, output, outBytes, schedule)` with `schedule` as fifth stack argument (loaded from
`[r11,#0x4]` at `0xd4ec` in the encrypt wrapper) and pass each 8-byte block straight to `0x9900`/`0xb66c`;
they write processed byte count to `*outBytes` (`0xd510`–`0xd520` stores pointer difference) and do no
padding themselves. Request zero padding is done by callers. Independent native ARM execution in
Unicorn on the relocated `out.bin` image matched portable `CryptDesBlock` on random, zero, and initial
schedules in both directions and on wrappers at 8, 16, 24, 32, 64, and 128 bytes (with `*outBytes` equal
to byte count and exact roundtrips); 14 `CalculateMd5Digest` (`0x8390`) vectors at lengths 0–1024 also
matched MD5. Combined with the native writer/reader differentials and supplied `7days.bin`/`7days_re.bin`
decodes above, DES and MD5 are confirmed matches, not the cause of keyfile rejection.

The initial schedule is zero-filled except its first 16 bytes:

```text
64 69 6e 67 6f 6f 67 61 6d 65 0f 37 64 61 79 73
 d  i  n  g  o  o  g  a  m  e     7  d  a  y  s
```

Response code 100 carries a new 128-byte session schedule encrypted with the initial schedule.
Subsequent records use the session schedule. `message.sdt` contains exactly two 256-byte encrypted
message buffers. `GameEngine_Init` reads them from `common/message.sdt`, with an external-file
fallback and failure result 3 when neither source is available. `Scene_SendAuthorizationSms`
decrypts both buffers and passes them as recipient/body to the SMS service. Their opaque bytes are
not treated as SDT text tables.

`domain.sdt` is a 36-byte shipped record. No `domain.sdt` string or consumer exists in this ARM
build. It is therefore retained as a real fixture but not assigned an invented runtime role.

### Requests

All integer fields in protocol records are big-endian; DES block data and schedules use the native
libdes byte layout.

- Service request: `uint16 0`, 64 zero-padded bytes containing `com.dingoo.server.VerifyService`,
  one zero byte, then the same 64-byte service field. Plaintext is 131 bytes. The body after the
  two-byte type is zero-padded to 136 bytes and DES-encrypted with the initial schedule. The outer
  packet is `uint16 length=138`, `uint16 type=0`, and the 136-byte ciphertext, totaling 140 bytes.
- Code-100 follow-up: `uint16 1`, `uint16 1`, and the 16-byte MD5 of the 256-byte device-identity
  buffer. Its framed packet is 28 bytes with outer length 26.
- Verification request: `uint16 2`, `uint16 operation`, MD5(text), MD5(identity buffer), encrypted
  with the session schedule.

For every request, the first two plaintext bytes remain unencrypted in the packet. Only the
following bytes are DES-encrypted, padded with zeros to an eight-byte boundary. The outer length
includes those two bytes plus the encrypted body.

### Responses

The response's first two bytes are an unencrypted big-endian code; the remaining bytes are
DES-encrypted with the initial schedule before code 100 and the session schedule afterward.

- Code 100: at least 128 plaintext bytes, copied as the new session schedule, followed by the
  code-100 follow-up request.
- Code 101: `int32 operation`, `int32 verificationIndex`, then optional opaque payload. When the
  registration texture is absent, every nonzero-check operation path creates and persists that
  texture even for a zero-length payload; the native receive buffer starts as `0x7f`. An existing
  texture suppresses later payload creation and record writes. Portable exposes the first payload
  to a handler, pads/truncates it to the native 24-byte record field with `0x7f`, and applies the
  same one-time guard instead of pretending that STX parsing succeeded.

Operation 1 updates the initial menu result when `menuRegistered` is false; otherwise it updates
scene registration. Operation 2 updates scene registration. Native result states are 2 and 4, with
state 6 on the special operation-2 path. The random anti-cheat result branches that compare against
zero are unreachable with the recovered helper, as noted above. `MyClientSession_ResetSession`
(`0x0000e874`) clears the session-key-received flag and rewrites the initial schedule, but leaves
the 128-byte session schedule intact; portable preserves that native retention quirk.

### Registration record

`GameEngine_SaveRegistrationData` (`0x0006fa28`, prototype `void(GameEngine*, uint* schedule, void*
stxData)`) writes a 248-byte record using `wb+`:

| Offset | Size | Field |
|---:|---:|---|
| `0x00` | 128 | Caller-supplied `r1` schedule bytes. |
| `0x80` | 16 | Plaintext `MD5(schedule)` of that same `r1` schedule. |
| `0x90` | 16 | Schedule-encrypted identity MD5 (16 bytes). |
| `0xa0` | 24 | Schedule-encrypted `stxData` payload (24 bytes). |
| `0xb8` | 64 | Schedule-encrypted 16 little-endian verification words. |

Every MD5 and DES encryption in the writer uses the caller's `r1` schedule (`[r11-0x1c]`); the writer
never selects a schedule internally. Only the filename decrypt uses a fixed schedule: the 16-byte
stack ciphertext (`a6 f2 28 ... d1`) is decrypted with the initial schedule at `GameEngine+0x10948`
(`session+0x248`, embedded session at `GameEngine+0x10700`) at `0x6fae0`–`0x6faf4` to `7days.bin`.

All five native writer call sites select `r1` explicitly. Local SMS success (`0x30bf0`, setup at
`0x30bd4`–`0x30bec`) and state-5 Back (`0x30da8`) pass the **initial** schedule `GameEngine+0x10948` with
the synthetic 24-byte STX header `01 91 ff ff 01` + `01` at byte 8 and 15 zero bytes. Server code-101
saves pass the **session** schedule `session+0x2c8` with the decrypted receive payload: `0xdfc8`
(operation 2), `0xe190` (operation 1 with `menuRegistered != 0`), and `0xe374` (operation 1 with
`menuRegistered == 0`); `r0` is `[session+0x0c]` = GameEngine and `r2` is the stack STX buffer. Current
portable `License::SaveRegistrationData` always uses `sessionKeySchedule`, so its local saves match
the native writer body only when the session schedule is selected and differ from native local
callers' initial schedule (tracked open at [P21-B15](../status/parity/P21.md#p21-b15); unchanged in
this UI-scoped pass). The native writer body itself matches portable byte-for-byte when given the same
schedule argument.

Native writer and reader both build the same 1,024-byte identity digest input: zero-fill `0x400` bytes,
copy the 256 raw bytes of GameEngine `+0x10748` to offset `0`, the 256 raw bytes of `+0x10848` to offset
`0x200` (`0x6fb7c` and `0x6ff90` `add r0, r3, #0x200`), and copy UTF-16LE `DingooGames2006 7days` plus
NUL (44 bytes at `0x141748`) to `0x320` (`0x6fba4` and `0x6ffb4` `add r0, r3, #0x320`), then hash all
`0x400` bytes (`CalculateMd5Digest` `0x8390`). Portable `RegistrationIdentityDigest` uses this same
layout. `DeviceIdentityProvider::GetDeviceIdentityBuffers` accepts both raw 256-byte buffers; its
default host fallback writes ASCII `001001000000007` into both slots, which is deterministic host
policy rather than native descriptor contents.

`GameEngine_LoadRegistrationData` (`0x0006fe50`, `rb`) reads the stored 128-byte schedule into a stack
buffer (`r11-0x71c`) and decrypts fields with that **stored file schedule**, not with a required
initial schedule and not installing it into live `session+0x2c8` (`MyClientSession_Ctor` `0xd860`
leaves `session+0x2c8` uninitialized and `MyClientSession_ResetSession` retains it; portable
zero-initializes once at construction and retains thereafter). It computes the current 1024-byte
identity MD5, then compares **identity MD5 first** at `0x700a8` (`memcmpWrapper` with `r2 = 0x10` at
`0x700a4`; Ghidra's `&DataAbort` length in decompile is an artifact) and branches on mismatch at
`0x700b0` to close/skip (`0x70260`), then compares schedule MD5 second at `0x700d4` with `r2 = 0x10`
and `bne` at `0x700dc`. Only when both pass does it read the 24-byte STX and 64-byte verification
fields, decrypt them with the stored schedule, and copy 64 raw bytes to `*[GameEngine+0x10e48]`
(`0x70238`–`0x7025c`). On a full 248-byte file, either digest mismatch consumes 160 bytes and leaves
verification words and existing registration texture unchanged; trailing bytes past 248 are ignored.
Native ignores `ReadIoFile` results, so truncated files hash stale stack contents and produce
nondeterministic words; portable rejects short reads and unavailable host identity without mutating
verification as an intentional host safety boundary.

Native reader texture side effect: on digest success it allocates a new `0x184` `TextureRes` and stores
it at `GameEngine+0x11258` (`pRegistrationTexture` in Ghidra) **without deleting a prior pointer on that
path** (`0x7015c`–`0x701a4`) and calls `ParseStxTexture` (`0x701d8`). The writer deletes any old `GE+0x11258`, allocates a replacement,
and parses plaintext `stxData` (`0x6fe14`) **regardless of whether opening `7days.bin` succeeded**
(`0x6fd0c` onward). Portable models non-null `GE+0x11258` through `registrationPayloadPresent` (set on
local save even on open failure, set before the server `payloadHandler`, and set on successful load),
which correctly suppresses later server payload saves; native also renders that texture in
`GameUIDlg_Update` when `*(*(GameUIDlg+0x3b0)+0x38) > 1` (`0x567bc`–`0x567cc`), binding
`(*(*(GameUIDlg+0x38c)+0x11258)) + 0x12c` and blitting at `(0,0)` (`0x567f0`/`0x56804`), a visual side
effect portable does not recreate.

Two real 248-byte artifacts now anchor native reader/writer checks. The supplied emulator ARM record
`7days.bin` has FNV-1a `876c7176` and SHA-256
`ad207bbe4642ace5d25df053bb7fafe5fe08d08f94f4bcdf644db2c2eae1dac7`: stored schedule is the initial
schedule `64 69 6e 67 6f 6f 67 61 6d 65 0f 37 64 61 79 73` + 112 zeros (matching `0x30bf0`'s initial
schedule argument), decrypted identity MD5 is `f5c4729424aedaf32bff4c4106bfd4c3`, payload is the
synthetic STX header, and verification words are nine `1`s at indices 0–8 then seven `0`s. The supplied
reconstruction record `7days_re.bin` has FNV-1a `bd86df91` and SHA-256
`3ea7bf29f65ca329d187fec48ac1b65410613f9fad808af1efbf702ab349aea3`: stored schedule is 128 zeros,
decrypted identity MD5 is `bd5b6ac1de80ea654d00aae23732e88f` (1024-byte digest of ASCII
`001001000000007` duplicated in both slots), with identical payload and verification words.

Native ARM emulation in Unicorn on the relocated `out.bin` image executed `0x6fa28` and `0x6fe50`
directly. Calling the native writer with a zero schedule and ASCII host buffers reproduces
`7days_re.bin` byte-for-byte (`bd86df91`); calling it with the initial schedule and the same ASCII host
buffers yields FNV-1a `f85405d8` (SHA-256
`7f582ab333ef992afc2b108cb83d7a52cf61f36a09a78efbadf3fe7639970dff`). The native reader **accepts**
`7days_re.bin` (restores words 0–8 and parses STX) when GameEngine `+0x10748`/`+0x10848` hold those same
ASCII host buffers, and **rejects** it at `0x700b0` when they hold UTF-16LE identity strings — leaving
verification untouched and skipping STX parse. Thus a zero stored schedule does not cause native
rejection, DES is not divergent, and the emulator rejection of `7days_re.bin` is the identity digest
mismatch (`bd5b6a…` host ASCII vs emulator serial/model identity, which produced `f5c472…`). Portable
`LoadRegistrationData` likewise rejects `7days.bin` under default host identity. Exact raw serial/model
256-byte buffers that hash to `f5c472…` remain uncaptured (external emulator filesystem), so raw-buffer
interchange stays UNVERIFIED at [P21-B11](../status/parity/P21.md#p21-b11).

`game_license` covers the native zero-schedule writer fixture `bd86df91` (writer body invoked with zero
schedule and deterministic host buffers, not the native local-SMS caller's schedule choice), both
digest rejection paths, short-read safety, identity mismatch, and fresh-engine Day-2
authorization/save/load continuation. Native writer/reader differential runs above use ARM
instructions directly; the local caller schedule difference remains tracked at P21-B15.

## Main-menu authorization

`MainUIDlg` mode 4 calls `MainUIDlg_DrawAuthorization` (`0x000507f4`). It loads `ui/shouquan.stx`,
draws it centered horizontally and five pixels above the bottom, and places secondary-font text
inside its margins. Substates and text IDs are:

| State | Text ID | Behavior |
|---:|---:|---|
| 0 | 400 | Back resets the session and selects state 2. |
| 1 | 401 | Accept starts a connection; back selects state 2. |
| 2 | 402 | Accept leaves for the main menu. |
| 3 | 404 | Accept retries; back selects state 2. |
| 4 | 405 | Accept leaves for the main menu. |

After the sound prompt, native `MainUIDlg_Update` advances from mode 3 directly to main-menu mode 5;
it does not enter authorization mode 4. Mode 4 remains reachable only through the explicit
authorization path. Backing out of state 0 reaches state 2 and then the main menu without inventing
a license-success result. Unsupported connection attempts select state 4.
`MainUIDlg::ShowAuthorization` provides an explicit host/test entry point for the recovered screen.
Authorization text uses `0xffff` white, matching `PackRgb565(255,255,255)` in the native renderer.

## Scene authorization

`Scene_BeginAuthorization` (`0x30dd0`) sets `Scene+0x6b04` active = 1 and `+0x6b08` registration
state = 1. Native engine width/height stay 320×240 even when presentation is portrait-oriented.

State 1 draws string 410 in `{10, 10, W-10, H-10}` with rect anchor 0 and soft-key labels 1/2 at
`(2, H-16)` and `(W-30, H-16)` anchor 0 (point objects at `r11-0x4c` and `r11-0x54`). Native Accept
tests `Input_IsKeyClick` `0x13` (`Accept`) and `0x11` (`SoftLeft`) at `0x30584`–`0x305ac` and on accept
sets state 2, calls `Scene_SendAuthorizationSms` (`0x305c8`), sets attempts `[Scene+0x6b64] = 1`
(`0x6b0c` embedded `VisString` object with length at `+0x6b10` cleared by `0x320c4`), and writes
`[Scene+0x6b60] = CheckVerification(0)` via `0xd52c` out-param then adds 9 (`0x305d8`–`0x30640`).
Native Back in states 1 and 5 tests `0xb` (`Number9`) and `0x12` (`SoftRight`) (`0x30644`–`0x3066c`,
`0x30cc4`–`0x30cec`). Back from state 1 returns to the main menu without saving.

Current portable `Scene::DrawAuthorization` matches state-1 labels and accept path except for two
unpatched key differences (deferred under maintainer UI-only code scope, tracked at
[P21-B14](../status/parity/P21.md#p21-b14)): its state-1 branch also accepts `Number6`, and its shared
`back()` helper checks `Number0` instead of native `Number9`. Portable `leftHint`/`rightHint` are
mutable `Point` lvalues like native's stack points; native also mutates them and never reads them after
the draw.

State 2 (`0x3067c`–`0x3095c`) fills the full screen with `0xffff` white and draws string 411 in
`textRect` with rect anchor 4, then chains four point draws on one `S3dPoint` at `r11-0x5c`/`r11-0x58`
initially `(85, 120)` (`left + ((right-left) asr 2)`, `top + ((bottom-top) asr 1)`). Native saves
`point.y` to `[r11-0x68]` before string 413 and restores **only** `point.y` after each point draw,
letting `point.x` carry the in-place cursor advance from `StringManager_DrawStringAtPoint`
(`0xe0ed4`):

1. String 413 (`Number of messages sent `, 24 codes, width 167 including a 7 px trailing space) at
   anchor `0x41`: `ApplyPointAnchor` shifts y by `-(maxHeight >> 1)` to 112 (17 px maxHeight) and no x
   offset; glyph loop advances `point.x` from 85 to 252. Caller restores `point.y = 120`, leaving
   `point.x = 252`.
2. Attempt count (`[Scene+0x6b64]`, `VisString_AppendNumber` `0xde72c`) at anchor `0x44`: `0x44` sets
   horizontal center (`- (width >> 1)`) and vertical center, then draws and advances. For attempt `1`
   (digit code 57, width 7), glyph origin x is `252 - 3 = 249` (ink `[250, 253)` on real font) and
   cursor ends at `x = 256`, y = 112. Caller restores `point.y = 120` and adds `point.x += 4` to 260.
3. String 415 (`/`, code 81 local glyph width 3) at anchor `0x44` via ByIndex `0xdffcc`: glyph origin
   `260 - 1 = 259` (ink `[259, 262)`), cursor ends at `x = 262`. Caller restores y to 120 and adds
   `point.x += 4` to 266.
4. Denominator (`[Scene+0x6b60]` = initial `CheckVerification(0) + 9`, **not** decremented with the SMS
   timeout) at anchor `0x44`: for denominator `9` (code 65, width 7), glyph origin `266 - 3 = 263`
   (ink `[264, 269)`), cursor ends at `x = 270`, then native restores `point.y = 120` at `0x30954`–`0x30958`.

Label 413's glyph ink ends at x=245 (its last ink interval is `[242, 245)` before the 7 px trailing
space `[245, 252)`), so native `1/9` glyph ink spans are separated with no overlap. For attempts `10`
(codes 57 and 56, total width 14) native cursor positions are `(252,112)` → `(259,112)` → `(265,112)` →
`(273,112)` and ink spans are digits `[246,249)`/`[253,258)`, `/` `[262,265)`, and `9` `[267,272)` —
again matching native spacing without overlap (the label-to-`10` gap is original native geometry).
Rules for `ApplyPointAnchor`, point mutation, and color slot handling are in
[`sbn_format.md`](../formats/sbn_format.md#point-text-drawing). Portable `Scene::DrawAuthorization`
now chains the same non-const `center` point with `savedCenterY` restoration and `+4` steps at the same
places, and `StringManager::DrawString` point overloads propagate cursor changes; native ARM Unicorn
point-draw differential matched this chain on every cursor step and all 320×240 pixels.

After drawing state 2, native decrements `Scene+0x6b5c` timeout by 1 and selects state 5 if the new
value is `< 0` (`0x3095c`–`0x309ac`); progress text has therefore already been drawn onto that frame
even when state becomes 5. Otherwise it decrypts both 256-byte `message.sdt` buffers with the initial
schedule `GE+0x10948` and calls `SmsSession_GetStatus` (`0xae970`, returns observer `+0x30`). Status 1
checks slot 0 through `0xd52c` out-param: result `<= 0` (`< 1`) increments attempts and calls
`SetVerificationWord(-result)` (`0xd5c0`); if the second check returns 1 it selects state 4, saves
`7days.bin` at `0x30bf0` (passing **initial** schedule `GE+0x10948` and synthetic 24-byte STX) and clears
active; otherwise it calls `Scene_SendAuthorizationSms` again (`0x30c10`). Status 2 selects state 5.

`Scene_SendAuthorizationSms` (`0x30e14`) resets `Scene+0x6b5c` timeout to `0xb40` (2880) at
`0x30e34`–`0x30e44` on **every** send — both initial send and retries — so native gives each SMS
attempt a fresh 2880-frame budget. Current portable `License` sets `sceneTimeout = 2880` only in
`BeginSceneAuthorization` and does not reset it before retry `sms->Send` (left unchanged in this pass,
tracked at [P21-B14](../status/parity/P21.md#p21-b14)). Both native and portable ignore `sms->Send` /
send call results. Native local success and state-5 Back saves pass initial schedule `GE+0x10948`
(`0x30bf0`, `0x30da8`); current portable local saves pass `sessionKeySchedule` instead (tracked at
[P21-B15](../status/parity/P21.md#p21-b15), and does not itself block a reader with matching identity).
State 5 draws string 414 in rect anchor 4 and on Back saves the current (possibly partial) bitmap before
clearing active and returning to menu. Both local native payloads are the same 24-byte synthetic STX
header `01 91 ff ff 01 00 00 00 01` followed by 15 zero bytes. A server-driven state 4 does not itself
clear active; local state-2 success does.

The portable host SMS stub completes sends deterministically on Linux and Windows without claiming
to use a modem. With the default cracked helper, successful completion takes nine state-2 updates
and reaches attempts 10 while filling words 0–8. With the parameterized comparison helper, an
initially empty bitmap completes on the first update.

## Device identity and vibration policy

Native registration identity buffers are filled once during startup through `CTelephony::GetPhoneId`,
not `GetSubscriberId`. `GameEngine_LoadPlayerAndLicenseData` calls
`MyClientSession_InitializeTransportAndIdentity(session = GameEngine+0x10700, useTcp = 1)` at `0x6f9e4`
(`bl 0xe744`); that helper calls `CIMEI_GetPhoneIdStatic(session+0x48, session+0x148)` (`0xe75c`–`0xe770`)
so the two 256-byte destinations are `GameEngine+0x10748` and `GameEngine+0x10848`. Both were zeroed at
construction by `MyClientSession_Ctor` (`0xd8d0`–`0xd8f4`).

`CIMEI_GetPhoneId` (`0xa3258`) stores its first output argument at `this+0x170` (`0xa3294`, the serial
destination) and second at `this+0x174` (`0xa32a0`, the model destination), constructs a `TPtr8` of
length/max `0x148` (`TPtr8_CtorPhoneId` `0xa33fc` with `r2 = 0x148` at `0xa3424`) over `TPhoneIdV1` at
`this+0x20`, calls `CTelephony::GetPhoneId` through PLT `0x139f0c` (`0xa32d0`; `Etel3rdParty` ordinal 55,
`_ZNK10CTelephony10GetPhoneIdER14TRequestStatusR5TDes8`), activates at `0xa32d8` and waits synchronously
in `CIMEI_WaitForCompletion` (`0xa30d4` at `0xa32e0`). SDK `etel3rdparty.h` and byte offsets give exact
`TPhoneIdV1` layout (`0x148` bytes = 4-byte `TEtelISVType` base plus three 108-byte `TBuf<50>` records,
each an 8-byte `TDesC16` header plus 100 data bytes): `iManufacturer` at CIMEI `+0x24`, `iModel` at
`+0x90`, and `iSerialNumber` at `+0xfc`. No `GetSubscriberId` call exists in this path.

`CIMEI_RunL` (`0xa3110`) copies only when `iStatus == KErrNone` (0). It calls `0xa2664`
(`TRequestStatus_IsEqual`), which returns **1 iff** `*(this+4) == r1` (`cmp` at `0xa2688`, `movne r3,#0`,
`moveq r3,#1` at `0xa268c`–`0xa2694`), then `cmp r0,#0` and `beq 0xa3220` at `0xa3140`–`0xa3144` skip the
copy block when `r0 == 0`, i.e. when `iStatus != 0`. Thus success status 0 falls through to both
`memcpy`s and nonzero error status skips them, leaving the constructor-zeroed buffers. When copying:

- `0xa3150`–`0xa317c` copies `TDesC16_ByteLength(this+0xfc)` bytes from `TDesC16::Ptr(this+0xfc)` into
  `*(this+0x170)` (`session+0x48` = `GE+0x10748`): `iSerialNumber` (serial/IMEI) raw UTF-16LE bytes.
- `0xa3180`–`0xa31ac` copies `TDesC16_ByteLength(this+0x90)` bytes from `TDesC16::Ptr(this+0x90)` into
  `*(this+0x174)` (`session+0x148` = `GE+0x10848`): `iModel` (phone model, **not IMSI**) raw UTF-16LE
  bytes. Both strings are logged with the same `Imsi: %s` format (`0xf298`), which is only a label.
- `TDesC16_ByteLength` (`0xa33a8`) is `TDesC16_Length << 1` (byte length). The trailing `strh` NUL write
  at `0xa31cc`–`0xa31e4` targets `second_dest + 2*ByteLength` (byte offset `4*charCount`), not
  `ByteLength`; with constructor-zeroed buffers, bytes between `ByteLength` and `4*charCount` are
  already zero, so the misplaced NUL normally changes no digest byte.

Portable `DeviceIdentityProvider` separates `GetDeviceIdentity(std::string&)` from raw
`GetDeviceIdentityBuffers(first, second)`. The default `TestDeviceIdentityProvider` returns explicit
test IMEI `001001000000007` from `GetDeviceIdentity` (which passes Luhn), while the default
`GetDeviceIdentityBuffers` implementation copies those ASCII bytes into **both** 256-byte raw slots
and zero-pads. That default host policy produces identity digest `bd5b6a…` instead of native's
UTF-16LE `iSerialNumber` + `iModel` digest, which is why host-generated records and emulator-generated
records are not interchangeable by default. Protocol request MD5s (code-100 follow-up and verification
requests) hash the first raw 256-byte buffer (`session+0x48` / `registrationIdentity[0]`); portable uses
`registrationIdentity[0]` for those requests, matching that path. Portable refreshes `registrationIdentity`
through the provider on `ConnectSession`, `LoadRegistrationData`, and `SaveRegistrationData`; native
captures the buffers during startup `0xe744` and reuses them thereafter. Default network remains
unsupported. Tests inject deterministic identity, network, and SMS backends for success, malformed
response, failure, pending, cancellation, missing-capability cases, and distinct raw descriptor
contents.

Native `GameEngine_SetVibrationEnabled` and `GameEngine_IsVibrationEnabled` write/read the
configuration word at manager `0x2d4`; no native vibration call or HWRM import was found in this
binary. The same word also gates common-enemy blood-lightmap commit at `0x00073da4`–`0x00073dcc`.
The manager constructor initializes it to 1 at `0x0003fd50`, and loaded-state binding restores it
from Scene `+0x2c` at `0x0002bfc8`. The reconstruction does not invent original vibration events. It
provides an explicit `Vibrate(duration)` host API, disabled by the same configuration flag, with an
unsupported result when no device exists.

SDL3 3.2.10 haptics are available in the build environment. `SdlVibrationBackend` initializes
`SDL_INIT_HAPTIC`, opens the first device supporting `SDL_InitHapticRumble`, and uses
`SDL_PlayHapticRumble`. It reports unsupported when no such device exists and stops rumble when
disabled. Deterministic dummy pulses are recorded only when supported and enabled.

## Current license regression baselines

In `game_license` (`TestEngineAuthorizationFlow` in `Reversed_Game/tests/test_game_license.cpp`):
prompt hash on stage 1 is `0xd893fa55`. In that test `progressHash` also reads `0xd893fa55` because it
calls `HashFrame()` immediately after `Click(Accept)` without an intervening `RunFrame()`, so it hashes
the still-displayed stage-1 framebuffer rather than a state-2 draw. On the failure path with
`UnsupportedSmsSession`, the frame after `Click` + `RunFrame()` has already run state-2 drawing and then
set stage to 5 (`0x30950` before SMS status branch). Its framebuffer hash is **`0x52a2258d`**, derived
from native state-2 draw origins `(85,112)` (413), `(249,112)` (attempt `1`), `(259,112)` (`/`) and
`(263,112)` (`9`) on real SBN font widths (`0x30744`–`0x30954`, verified by native ARM Unicorn pixel
execution). Running one more `RunFrame()` draws the actual state-5 screen and hashes to **`0xae67eecd`**
(asserted directly). Menu failure hash is `0x4f70a5fd` (unchanged). The direct
menu test clears the framebuffer before mode 4 because mode 4 preserves the prior startup background.

Both local keyfiles now anchor the persistence differentials: emulator ARM `7days.bin` (FNV-1a
`876c7176`, SHA-256 `ad207bbe…`) and reconstruction `7days_re.bin` (FNV-1a `bd86df91`, SHA-256
`3ea7bf29…`). Original phone serial/model raw 256-byte buffers remain uncaptured on the external
emulator profile, so raw-buffer interchange stays open at P21-B11; local schedule caller and load
caller placement differences stay open at P21-B15 and P21-B08. Matrix state: see the
[recorded baseline](../status/human_validation.md#recorded-reproduction-baseline).
## Verification

Verification: [`test_game_license.cpp`](../../Reversed_Game/tests/test_game_license.cpp); native evidence and dispositions: [P21](../status/parity/P21.md); current matrix: [recorded baseline](../status/human_validation.md#recorded-reproduction-baseline).
