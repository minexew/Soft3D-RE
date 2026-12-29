# Symbian 3rd audio and software sound mixing

**Covers:** Symbian 3rd audio and software sound mixing.
**Read when:** working on this format, subsystem, analysis, or its native evidence.
**Read instead:** `../README.md` for navigation; `../conventions.md` for shared evidence and status rules.


## Scope and reliability

This document covers `SymbianBin/out.bin` (`out.bin` in Ghidra), whose image base is zero. Function
names below have been applied to that program. Names ending in `AudioManager`, `AudioPlayer`, and
`SoundInstance` describe behavior inferred from call graphs and field use; they are not RTTI names.
`AudioData`, `s3dAudioDevice`, `CMixerThread`, `CMixerActive`, and `MMdaAudioOutputStreamCallback`
do have RTTI records.

Ghidra has `Audio`/`SoftwareMixer` function tags, concrete `AudioVoiceState`, `s3dAudioDevice`,
`AudioPlayer`, `AudioManager`, `SoundInstance`, `SoundInstanceVector`, and `CMixerThread` structure
types, and `AudioRecovery`, `AudioVoiceStateLayout`, `AudioManagerLayout`, `SoundInstanceLayout`,
and `AudioThreadLayout` property maps containing the recovered facts and offsets. The principal
forwarding routines, manager methods, thread operations, parameters, and decompiler locals have also
been renamed or typed. Voice-control prototypes use the device base; `CMixerThread::state` points to
the embedded state at device `+0x04`.

## RTTI and vtables

| Class | RTTI / inheritance | Vtable start | Recovered slots |
|---|---|---:|---|
| `AudioData` | `Resource` | `0x0015f948` | `AudioData_Dtor` `0x00114a30`, `AudioData_DeletingDtor` `0x00114ab0`, inherited `SetEngine`, `LoadSauResource` `0x00114b30` |
| `s3dAudioDevice` | external `CBase` | `0x0014d118` | `AudioDevice_Dtor` `0x000a4f68`, `AudioDevice_DeletingDtor` `0x000a501c` |
| `CMixerThread` | external base plus `MMdaAudioOutputStreamCallback` at `+0x04` | `0x0014d150`, secondary `0x0014d170` | destructors `0x000a3bbc`/`0x000a3ddc`; callbacks below |
| `CMixerActive` | external `CActive` | `0x0014d130` | destructors `0x000a62e8`/`0x000a6290`, `MixerActive_Start` `0x000a4c10`, `MixerActive_RunL` `0x000a4c88` |

Many vtable function words are odd while their target bytes are ARM instructions at the
corresponding even address. These are not Thumb functions. The missing functions were created at the
even addresses without changing the vtable data.

The `CMixerThread` secondary-vtable callbacks adjust `this` by `-4` and forward to the main object:

| Address | Function | Target after adjustment |
|---:|---|---|
| `0x000a5958` | `MixerThread_MaoscBufferCopied` | `HandleStreamBufferCopied` `0x000a48e4` |
| `0x000a5960` | `MixerThread_MaoscOpenComplete` | `HandleStreamOpenComplete` `0x000a4978` |
| `0x000a5968` | `MixerThread_MaoscPlayError` | `HandleStreamPlayError` `0x000a4a4c` |

## SAU loading and decoding

`AudioData` is allocated as `0x134` bytes. In addition to its `Resource` base:

| Offset | Type | Meaning |
|---:|---|---|
| `+0x12c` | `uint32_t` | Decoded PCM sample count; assigned `sauByteCount * 2`. |
| `+0x130` | `int16_t *` | Decoded mono PCM buffer. |

`LoadSauResource(audioData, entryName, filePak)`:

1. Selects the entry in `s3dFilePak` and obtains its size by seeking to its end and calling `Tell`.
2. Reads the complete SAU payload into a temporary allocation.
3. Sets `pcmSampleCount = sauByteCount * 2`.
4. Allocates and zeroes `pcmSampleCount * 2` bytes, exactly two bytes per decoded sample.
5. Calls `DecodeSauAdpcm` and releases the compressed allocation.
6. Returns the FilePak selection error, or `4` on allocation failure, otherwise zero.

`DecodeSauAdpcm` at `0x00114ce0` is a headerless mono ADPCM decoder:

- four-bit codes are consumed from little-endian 32-bit words, eight codes per word;
- predictor and step index start at zero;
- the index-adjustment table is `g_anSauAdpcmIndexAdjustments` at `0x0015fa68` (eight signed
  32-bit entries), and the step table is `g_anSauAdpcmStepTable` at `0x0015fa88` (89 signed 32-bit
  entries). The words at `0x00114ec8` and `0x00114ecc` are literal-pool pointers to the step and
  index tables respectively, not table data;
- step index is clamped to `0..88` and predictor to signed 16-bit range;
- output is native little-endian signed 16-bit mono PCM.

Each compressed byte produces two PCM samples, so the stored value is a sample count rather than a
byte count. The allocation is exactly large enough for the decoded samples; there is no extra
decoded-data tail. No sample rate or channel count is stored by this loader.

The original overlapping 32-bit reload can request four bytes with fewer than four bytes remaining
in the compressed allocation. The portable decoder copies the remaining bytes into a
zero-initialized word instead of reading past the buffer; the bits consumed by the final samples are
unchanged. `ui_selectitem.sau` (1,010 bytes) exercises this boundary in the real menu path, and a
one-byte synthetic case covers it directly. Native execution over the shipped bytes gives whole-PCM
FNV-1a `900e2604` for `ui_selectitem.sau` (2,020 samples, final sample 10) and `25cab805` for
`7DaysPiano03.sau` (1,884,578 samples); the archive-backed portable test checks both hashes.

Menu sound indices use a separate table, not the three names in `str.sdt`: index 0 is reserved and
empty, while indices 1–8 are `ui_select`, `ui_selectitem`, `ui_confirm`, `ui_cancel`, `ui_item`,
`ui_false`, `ui_paper`, and `t_lock_open`. `GameEngine` binds this table before constructing the
menu dialogs. The full game table has 143 slots: 142 named entries plus the reserved slot.

A320 replaces the representation and ordered content. Its initializer at `0x80a7d3a0` uses 0x40-byte
narrow slots and 145 name copies versus 142 on ARM: it inserts `e_wind01` before `ui_select`, adds
`c_ken_heart01..03` after `ui_paper`, and omits ARM's empty slot immediately after `c_sam_fade`.
Consequently `ui_select` is index 2 and `t_lock_open` index 12 on A320. Slot zero remains reserved,
and the indexed consumer at `0x80a4b5c0` scales by `0x40` instead of ARM's `0x80`.

`GetAudioDataPcmSampleCount` (`0x001145c8`) returns `+0x12c`; `GetAudioDataPcmBuffer` (`0x001145f0`)
returns `+0x130`.

The S2D SDK's `AudioData::DecoderVer` uses the same step/index tables and predictor algorithm,
confirming shared ancestry. It consumes the high nibble first, whereas the examined Soft3D SAU build
consumes the low nibble first. WAR is the same format with high-nibble-first order; because each
runtime has hardcoded order and no runtime swap, this was probably selected by a compile-time option
rather than representing a Soft2D/Soft3D format change. S2D's eight-channel `AudioPlayer` also
expands into the 16-voice Soft3D mixer. See `../analysis/s2dsdk_correlation.md`.

The reconstruction defaults to SAU order. Configure with `-DSOFT3D_AUDIO_REVERSE_NIBBLE_ORDER=ON` to
build its decoder for WAR order; the option is compile-time and adds no runtime format detection.

## High-level audio manager

The object constructed by `AudioManager_Ctor` (`0x00112fe0`) is `0x9c` bytes. Its confirmed fields
are:

| Offset | Type | Meaning |
|---:|---|---|
| `+0x00` | pointer | Optional table of 64-UTF-16-unit sound names used by indexed overloads. |
| `+0x04` | `AudioPlayer *` | Four-byte platform-player wrapper. |
| `+0x08`, `+0x0c` | `int32_t` | Music and effect levels. |
| `+0x10`, `+0x14` | fixed `int32_t` | Current music-fade level and per-update increment. |
| `+0x18`, `+0x1c` | `int32_t` | Remaining and originally requested fade updates. |
| `+0x20` | `int32_t` | Nonzero for fade-in, zero for fade-out. |
| `+0x24` | 12 bytes | Zero-initialized; not assigned a speculative meaning. |
| `+0x30` | `s3dResManager *` | Resource owner. |
| `+0x34` | `AudioData *` | Current music resource, non-owning. |
| `+0x38` | 16-byte vector | Dynamic `SoundInstance *` list. |
| `+0x48` | `SoundInstance *[16]` | Per-update positional scheduling array. |
| `+0x88` | `s3dLog` | Embedded logger. |

Primary entry points:

| Address | Function | Observed behavior |
|---:|---|---|
| `0x00113504` | `AudioManager_Update` | Runs device recovery, updates/retires instances, rebuilds the schedule, and advances music fades. |
| `0x00113820` | `AudioManager_PlayMusic` | Loads an SAU at cache level 3 and starts it on voice 0; optionally begins a fade. |
| `0x00113950` | `AudioManager_PlaySoundByName` | Loads an SAU and allocates the first free voice from 1 through 15. |
| `0x00113b84` | `AudioManager_PlaySoundData` | Starts an existing `AudioData` object on the first free effect voice. |
| `0x00113c68` | `AudioManager_StopMusic` | Stops voice 0 immediately or starts a fade-out. |
| `0x00113cc4` | `AudioManager_StopAllSounds` | Stops all 16 voices, clears instances/scheduling, and clears the music pointer. |
| `0x00113d3c` | `AudioManager_SetGlobalVolume` | Values below 2 set music/effect levels to zero; higher values reset both to 255. |
| `0x00113ddc` | `AudioManager_SetMusicVolume` | Clamps to `0..255` and updates voice 0 when master volume is greater than 1. |
| `0x00113e5c` | `AudioManager_SetEffectsVolume` | Clamps to `0..255` and updates voices 1 through 15. |
| `0x00113f00` | `AudioManager_SetVoiceVolume` | Updates one voice when master volume is greater than 1. |
| `0x00113f78` | `AudioManager_StartMusicFade` | Initializes fixed-point fade state and direction. |

Recovered helpers are `AudioManager_PlayMusicByIndex` `0x00113780`, `AudioManager_PlaySoundByIndex`
`0x001137d4`, `AudioManager_IsVoiceFinished` `0x00114108`, `AudioManager_AddSoundInstance`
`0x00114138`, `AudioManager_CreateSoundInstance` `0x001141b0`,
`AudioManager_LoadSoundInstanceByIndex` `0x001142a4`, `AudioManager_SetListenerPosition`
`0x0011437c`, `AudioManager_RemoveSoundInstance` `0x001143e8`, `AudioManager_ClearSoundInstances`
`0x001144fc`, and `AudioManager_StopVoice` `0x00031ccc`. The list append helpers return the new
zero-based index. Removal reindexes every following instance.

`AudioManager_SetSoundNameTable` (`0x00071ae4`) stores the indexed table base. `GameEngine_Init`
passes `GameEngine + 0x82a8` (`0x0006ed00`–`0x0006ed10`), while `InitializeSoundResourceNames`
writes the first name at `+0x8328`. `AudioManager_PlaySoundByIndex` then uses `tableBase + nameIndex
* 0x80`. This proves that index 0 is an empty reserved slot, not `ui_select`; `a_getitem` and
`a_gunlevelup` are indices 141 and 142 respectively.

All named sound loads use directory `.\audio\`, resource type 0, and cache level 3. Music uses the
music enable/level field; effects and positional instances use the effects field. A full 16-voice
device therefore leaves no free effect voice, but voice 0 remains reserved for music.

ARM `AudioManager_PlaySoundByName` (`0x00113950`) tests effects volume at `0x00113974..0x00113988`
and returns -1 before resource loading when it is zero. A320 `0x80a4b694` omits that pre-load guard:
it still loads the resource and can return a voice with zero volume. This is a confirmed caller-visible
guard delta, not evidence that the volume field is unused.

### Scene environment channels and listener

The game owns two additional 0x4c-byte randomized environment channels (`Scene_AddEnvironmentSound`
`0x0002f3d0` and `Scene_ClearEnvironmentChannel` `0x0002f590`). Each holds four `AudioData *` slots,
base/random delays, elapsed/next-delay counters, and a voice. Delay and resource selection use the
manager's wrapping LCG: `state = state * 0x343fd + 0x269ec3`, result `(state >> 16) & 0x7fff`. A
delay is selected with `Random() % (randomDelay << 7) >> 7` when the range is nonzero; playback
selects `Random() % (resourceCount << 7) >> 7`. Active voices block further countdown until
finished, while clearing a channel does not stop its current voice. Scene listener selection chooses
player position by default or game-controller position when enabled. Exact update ordering and field
offsets are in `../game/symbian3rd_camera.md`.

Native `AudioManager_PlaySoundData` (`0x00113b84`) returns -1 for zero effects volume, null data, or
an exhausted voice pool. The scene stores that result and tests only `voice != 0` before calling
`AudioManager_IsVoiceFinished` (`0x00114108`). `IsAudioVoiceFinished` (`0x000a5e78`) then reads
`this + 0x154 + (voice << 2)` without checking the index. Thus -1 causes a native out-of-bounds read,
not a defined completion result. Portable scene code deliberately queries only `voice > 0`, retains
the failure sentinel, and leaves valid-voice scheduling unchanged. The production regression forces
zero-volume allocation failure and advances through the next scheduling cycle under default and
ASan/UBSan builds.

### Music fades and end heuristic

Fade durations are counts of **engine audio updates**, not milliseconds. `fadeCurrent` is a 16.16
value. Fade-in starts at zero and uses:

```text
fadeStep = FixedDivide(0x00ff0000, fadeFrames << 16)
```

Fade-out starts at `0x00ff0000` and deliberately uses the 32-bit bit pattern `0xff010000` as its
numerator. As signed fixed point this is `-0x00ff0000` (-255 in 16.16), so `FixedDivide` produces a
negative step; it is not an unsigned +65281 numerator. Each update adds the signed step with 32-bit
wrapping, sends `fadeCurrent >> 16` to voice 0, and decrements `fadeRemaining` when nonzero. The
voice-volume conversion described below quantizes these levels. Both fade denominators use the
native 32-bit `fadeRemaining << 16` before `FixedDivide`. A two-frame fade-out produces voice-volume
readings 256, 224, 0, 256, 256 over its initial state and four updates; the last two values are the
native wrap/continuation quirk after the countdown has reached zero.

When a fade-in has exhausted its countdown on a non-looping song, the manager computes:

```text
fadeStart = musicSampleCount - fadeDuration * 16000
```

Once voice position reaches that threshold, it starts a fade-out of the original duration and clears
`musicData`. If `fadeStart <= 0`, the update returns without advancing the fade. A requested
fade-out does **not** itself stop voice 0 when its countdown reaches zero; this original behavior is
retained in the reconstruction.

## `AudioPlayer` forwarding layer

The manager owns a four-byte wrapper corresponding to S2D's `AudioPlayer`. Its only field is an
`s3dAudioDevice *`. `AudioPlayer_Ctor` is `0x000a524c`, `AudioPlayer_Dtor` `0x000a52f0`, and
`AudioPlayer_Init` `0x000a5364`; initialization allocates the `0x1ec`-byte device and starts its
mixer thread.

| Address | Function | Forwarded operation |
|---:|---|---|
| `0x000a540c` | `AudioPlayer_Play` | Start PCM voice |
| `0x000a545c` | `AudioPlayer_Stop` | Stop voice |
| `0x000a548c` | `StopAllAudioVoices` | Stop all 16 voices |
| `0x000a54dc` | `AudioPlayer_GetState` | Finished/free flag |
| `0x000a550c` | `AudioPlayer_SetVoiceLooping` | Set loop flag |
| `0x000a5544` | `AudioPlayer_GetVoiceLooping` | Get loop flag |
| `0x000a5574` | `AudioPlayer_SetVoiceVolume` | Set voice volume |
| `0x000a55ac` | `AudioPlayer_GetVoiceVolume` | Get voice volume |
| `0x000a55dc` | `AudioPlayer_SetMasterVolume` | Set master level |
| `0x000a560c` | `AudioPlayer_SetVoiceVolumeMode` | Select direct/shift representation |
| `0x000a5644` | `AudioPlayer_GetMasterVolume` | Get master level |
| `0x000a566c` | `AudioPlayer_Pause` | Device pause |
| `0x000a5694` | `AudioPlayer_Resume` | Device resume |
| `0x000a56bc` | `AudioPlayer_Update` | Device error recovery |
| `0x000a56e4` | `AudioPlayer_GetVoicePosition` | Current sample position |

The direct-volume-mode setter and voice-volume getter have no callers in this game build. The other
operations establish the actual manager-to-device boundary.

## Voice state and exact software mixing

The low-level voice-state block is embedded in `s3dAudioDevice` beginning at device offset `+0x04`.
`CMixerThread` keeps a pointer to this state at its own `+0x40`. All arrays below have 16 entries
and offsets are relative to the state block.

| State offset | Type | Meaning |
|---:|---|---|
| `+0x00` | `int32_t` | Master left-shift amount, initially 7; the manager changes it to 8 with level 255. |
| `+0x04` | `uint8_t` | Command-pending/wakeup flag. |
| `+0x08` | `int32_t` | Device command: 0 resume/open, 1 pause/close, 2 shutdown. |
| `+0x0c` | `CMixerThread *` | Mixer-thread object. |
| `+0x10` | `int16_t *[16]` | PCM source pointers. |
| `+0x50` | `uint32_t[16]` | PCM sample counts. |
| `+0x90` | `uint32_t[16]` | Current sample positions. |
| `+0xd0` | `int32_t[16]` | Direct volume or left-shift amount, depending on volume mode. |
| `+0x110` | `uint32_t[16]` | Loop flags. |
| `+0x150` | `uint32_t[16]` | Finished/free flags; 1 means available. |
| `+0x190` | `uint32_t[16]` | Volume modes; exactly 1 selects direct multiplication. |
| `+0x1d0` | `RSemaphore` | Thread-completion synchronization. |
| `+0x1d4` | `RMutex` | Shared voice-state lock. |
| `+0x1d8` | `int32_t` | Last stream error/status. |
| `+0x1dc` | `int32_t` | Error-recovery countdown. |
| `+0x1e0` | `RThread` | Mixer thread handle. |
| `+0x1e4` | `uint8_t` | Active/resumed flag. |

Recovered operations:

| Address | Function | Behavior |
|---:|---|---|
| `0x000a5c04` | `StartAudioVoice` | Assigns source/end, clears position and finished flag, sets loop and initial volume. |
| `0x000a5da0` | `StopAudioVoice` | Clears source/end/position, marks finished, and resets to shift-volume mode. |
| `0x000a5e78` | `IsAudioVoiceFinished` | Returns the finished/free flag. |
| `0x000a5eb8` | `SetAudioVoiceLooping` | Writes the loop flag under the state mutex. |
| `0x000a5f14` | `GetAudioVoiceLooping` | Reads the loop flag. |
| `0x000a5f54` | `SetAudioVoiceVolume` | Updates direct volume or shift according to volume mode. |
| `0x000a604c` | `GetAudioVoiceVolume` | Returns direct volume, or shift multiplied by 32. |
| `0x000a6174` | `SetAudioVoiceVolumeMode` | Selects direct versus shift volume representation. |
| `0x000a5154` | `GetAudioVoicePosition` | Returns the current sample position. |
| `0x000a60dc` | `SetAudioMasterVolume` | Converts a level to the master left shift. |
| `0x000a61d0` | `GetAudioMasterVolume` | Returns `1 << masterShift`. |

Shift conversion is not an arbitrary right-shift attenuation. Both voice and master setters
increment the input and find its highest set bit, starting at bit 8:

```text
shift = floor(log2(volume + 1))
```

For the normal `0..255` range this yields 0 through 8. The mixer skips voices whose stored volume is
zero. Direct mode clamps to `0..255`; shift mode clamps to `0..8`.

`MixAudioVoices` (`0x000a4220`) performs, under the state mutex:

1. Clear 400 signed 32-bit accumulators (`0x640` bytes).
2. For each active voice, accumulate mono signed 16-bit samples using either `sample * directVolume`
   or `sample << voiceShift`.
3. After reading the sample at the end of a source, either wrap to position zero or clear the
   source/count, mark finished, clear position and volume mode, and stop mixing that voice for the
   rest of the block. On non-looping completion, the native then unconditionally stores the local
   post-increment position back into the position field. The observable completed position is
   therefore `sampleCount`, not zero. A nonnull zero-count source reads one sample and finishes at
   position 1. `StopAudioVoice` is separate: it leaves position zero and preserves the loop flag.
4. Release the state mutex and convert each accumulator using the original arithmetic-shift
   sequence:

   ```text
   converted = ((accumulator >> 8) << min(masterShift, 8)) >> 8
   output = Clamp(converted, -32768, 32767)
   ```

5. Submit the resulting 800-byte descriptor through the stream object at mixer-thread offset
   `+0x10`.

At master level 255 (`masterShift = 8`), this is equivalent to an arithmetic `accumulator >> 8`;
retaining both shifts matters for lower master levels and negative samples. Accumulation is 32-bit
wrapping arithmetic. There is no stereo panning or resampling in this loop.

## Symbian thread, stream, and recovery

`s3dAudioDevice` creates an `RThread` named `Audio` with a `0x2000`-byte stack, minimum heap
`0x100`, maximum heap `0x10000`, priority `0x1e`, and the voice-state block as its argument.
`MixerThread_Entry` (`0x000a349c`) constructs the `0x5c`-byte `CMixerThread`, installs an active
scheduler, and runs it until the shutdown command.

`MixerThread_ConstructL` (`0x000a3758`) configures `TMdaAudioDataSettings` at mixer offset `+0x14`:

- `iSampleRate = 0x100`, `ESampleRate16000Hz` in the S60 SDK;
- `iChannels = 0x02000000`, `EChannelsMono`;
- 400 signed 32-bit accumulation elements and 400 signed 16-bit output elements.

One submission is therefore 400 / 16000 = **25 ms**. `MixerThread_OpenStream` (`0x000a4090`) closes
any old stream, sleeps 1000 units in the original code, creates `CMdaAudioOutputStream`, and opens
it with these settings. Open/play callbacks call the mixer and submit the next buffer.
`HandleStreamBufferCopied` additionally reconciles each finished flag with whether its source
pointer is null.

`CMixerActive` is a custom active object used to deliver device commands into the mixer thread.
`AudioDevice_SetCommand` (`0x000a50d0`) stores the command and wakes the thread. Command 0
opens/resumes, command 1 closes/pauses, and command 2 stops the active scheduler.
`AudioDevice_Pause` and `AudioDevice_Resume` only issue a command when the active flag changes; they
do not stop or reset individual voices.

Stream errors set the status and start a countdown of 90 engine updates.
`AudioDevice_UpdateErrorRecovery` (`0x000a5194`) pauses/closes the stream when the countdown reaches
45 and resumes/reopens it at zero. `AudioManager_Update` invokes this recovery once per engine
frame.

## Positional sound and scheduling

The `0x38`-byte sound-instance object constructed by `SoundInstance_Ctor` (`0x00116d04`) has these
fields:

| Offset | Type | Meaning |
|---:|---|---|
| `+0x00` | `AudioManager *` | Owning manager. |
| `+0x04` | 3 × fixed `int32_t` | Source position. |
| `+0x10` | `int32_t` | Calculated volume. |
| `+0x14` | `int32_t` | Assigned voice, or `-1`. |
| `+0x18` | 3 × fixed `int32_t` | Listener position. |
| `+0x24` | fixed `int32_t` | Cached distance, also used for priority. |
| `+0x28` | `uint32_t` | Loop flag. |
| `+0x2c` | `AudioData *` | Sound resource. |
| `+0x30` | `uint32_t` | Manager-ownership/deletion flag; not an audible-active flag. |
| `+0x34` | `int32_t` | Index in the manager's instance list. |

`SoundInstance_Initialize` sets manager/resource/loop/ownership and resets distance and volume.
Manager-created instances use ownership 1; scene-owned instances use 0 and are removed from the list
without being deleted. `SetSoundInstancePosition` (`0x001170b0`) and
`SetSoundInstanceListenerPosition` (`0x001171b8`) copy three fixed-point coordinates.

`CalculateFixedPointDistance` (`0x00129824`) computes Euclidean distance with 16.16 arithmetic. It
uses the sum of absolute components to select an even right-shift normalization when that sum
exceeds `0xb50000`, multiplies the normalized squares, uses the engine's rounded fixed-point square
root, and left-shifts the result back.

`CalculateSpatialSoundVolume` (`0x00116fec`) performs:

```text
distance = Distance(listenerPosition, sourcePosition)
volume = 285 - (FixedMultiply(distance, 0x38000) >> 16)
volume = Clamp(volume, 0, 255)
```

`0x38000` is 3.5 in 16.16 fixed point. Therefore attenuation is `285 - 3.5 * distance` in the
engine's position units; it is **not** division by 3.5 and has no stereo component.
`UpdateSoundInstanceVolume` (`0x00116e74`) sends the result to an assigned voice.

Each manager update clears the 16-slot schedule and reinserts instances.
`AudioManager_ScheduleSoundInstance` (`0x0011338c`) uses the first empty slot for nonzero-volume
instances. A closer instance replaces a more distant occupant and recursively reschedules the
displaced instance if it was active. Instances that cannot be scheduled are stopped but remain in
the manager list. `ActivateSoundInstance` (`0x00116ec4`) acquires an effect voice when necessary,
while `StopSoundInstance` (`0x00116f94`) releases the voice and sets both voice and list index to
`-1`.

`SoundInstance_Reset` (`0x00117108`) is public. It clears volume, voice, loop flag, data pointer,
distance, and list index, setting voice/list index to `-1`. It does **not** write the owner, source
position, listener position, or ownership flag at `+0x30`, and does not stop a previously assigned
voice. Disassembly confirms that ownership is preserved. `test_sdk_utility.cpp` covers exact public
state, preserved position-derived distance, stop/reset/reuse, and reset of a manager-owned instance
followed by normal owning cleanup.

## Portable reconstruction and SDL3 boundary

The reconstruction now implements the recovered pipeline in:

- `src/soft3d/AudioData.*`: SAU/WAR decoding and PCM ownership;
- `src/soft3d/AudioDevice.*`: voice state, exact 400-sample mixer, mutex protection, worker
  lifecycle, and error recovery;
- `src/soft3d/AudioManager.*`: music/effect controls, fades, resource loading, voice allocation, and
  positional scheduling;
- `src/soft3d/SoundInstance.*`: fixed-point distance, attenuation, activation, and ownership
  behavior;
- `src/platform/dummy/DummyAudioBackend.*`: recording backend for deterministic and threaded tests;
- `src/platform/sdl/SdlAudioBackend.*`: SDL stream/device lifecycle and PCM submission.

`AudioBackend` is the platform boundary corresponding to the device stream, not to SDL's voice
mixer. `s3dAudioDevice` retains a worker analogous to `CMixerThread`; SDL receives completed **mono
signed-16-bit 16 kHz** PCM through `SDL_PutAudioStreamData`. SDL's stream handles device-format
conversion only. Pause/resume closes and recreates the SDL stream, matching the original command
semantics rather than resetting voices. A null backend leaves the manager and manually driven
`MixBlock` usable for tests and silent builds.

On Windows, the SDL backend detects WASAPI and starts its stream paused. It queries the actual device
period and queues the source-equivalent of one device period plus one 400-sample mixing block,
rounded up to whole mixing blocks, before resuming playback. This produces a 50 ms target for device
periods up to 25 ms and a 75 ms target for a 32 ms period, adding only real mixed PCM and no synthetic
samples or extra logical mixes. A failed device-period query uses the 75 ms fallback. Clearing WASAPI
output for suppression also pauses the stream; later submissions repeat the same prebuffer before
playback resumes. Linux and non-WASAPI Windows drivers retain immediate resume and clear behavior.
This host-only policy does not change voice positions, completion, or the S3DM logical audio timeline.

S3DM version 2 movie recording/replay selects a separate frame-driven device policy. No worker is
created; each active engine update synchronously mixes 400-sample blocks to the cumulative target
`frames * 16000 / 17`. This prevents host audio timing from changing voice completion, environment
RNG consumption, or QTE outcomes during fast-forward. SDL output remains available, while movie
`--no-audio` uses dummy output with identical logical audio state. Ordinary runs retain the worker.

Application fast-forward suppresses backend submission while continuing every logical mix. Entering
and leaving fast-forward clears queued backend PCM; SDL uses `SDL_ClearAudioStream`. Voices completed
while suppressed retire normally, and voices still active at normal pacing resume from their current
logical positions. This output policy does not change the S3DM version 2 format. See
`replay_diagnostics.md`; version 1 movies are incompatible because they lack frame-driven audio.

`tests/test_audio.cpp` checks exact direct and shift arithmetic, negative rounding, saturation,
looping and completion, mode reset, voice allocation, the two native PCM hashes above, the
one-byte/final-word decoder boundary, fade-in/out quantization and wrap continuation,
global-volume gating, fixed-point distances, positional muting, threaded pause/resume, frame-driven
sample counts/completion/pause/resume, output suppression with exact resumed tails, backend start
failure, and the complete 90/45/0 recovery cycle. `tests/test_sdlaudio.cpp` checks immediate playback
on ordinary drivers and WASAPI's adaptive paused prebuffer, minimum block count, and
pause/clear/rebuffer cycle. A native mixer differential checks first samples
889, -499, 16385, -16382 and FNV-1a `03c55681`, plus completed positions 4/4/0/1 for direct, shift,
zero-volume, and zero-count voices. A near/far scheduler case verifies closer activation on voice 2
while the displaced active instance remains on voice 1, followed by zero-volume schedule rebuild
and stop. The audio suite also passes under AddressSanitizer and
UndefinedBehaviorSanitizer. CTest runs the SDL app with dummy video and audio drivers so the actual
SDL stream lifecycle is exercised headlessly.

Extreme distance normalization has one unresolved boundary: a first-component delta of
`INT32_MAX` leaves native `CalculateFixedPointDistance` in its threshold-doubling loop after one
million emulated instructions, so no return value is claimed. Ordinary, negative, normalization-
threshold, and `INT32_MIN` cases return and match; the native UNVERIFIED bookmark is at `0x129938`.

## Parity native behavior

These scoped native-behavior records belong to the parity rows in `../status/parity/P05.md`. Dispositions and tests are not repeated here.

| ID | Scoped native behavior and branches |
|---|---|
| <a id="p05-d01"></a>**P05-D01** | Count=compressedBytes*2; temporary compressed allocation, PCM allocation of count*2 bytes and zeroing; decode/free order, selection and allocation statuses. Destructor frees PCM and clears native pointer. |
| <a id="p05-d02"></a>**P05-D02** | Eight low-first nibbles per little-endian word, predictor/index start zero, ASR arithmetic, index clamp 0..88 and signed-16 saturation. Input advances on alternating nibble groups exactly as portable. |
| <a id="p05-d03"></a>**P05-D03** | Examined Soft3D uses low nibble first; WAR host variant changes only bitOffset^4 code selection. |
