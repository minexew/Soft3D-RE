# Reconstruction replay movies and runtime tracing

**Covers:** Reconstruction replay movies and runtime tracing.
**Read when:** working on this format, subsystem, analysis, or its native evidence.
**Read instead:** `../README.md` for navigation; `../conventions.md` for shared evidence and status rules.


## Scope

The SDL application can record and replay **Soft3D-RE movies**. This is an invented diagnostic
feature of the portable reconstruction, not a recovered Dingoo/Soft3D feature and not part of the
original Soft3D resource-format family. The `.s3m` extension means **Soft3D movie** here; it is not
Scream Tracker 3 audio and is intentionally paired with the distinct four-byte `S3DM` magic.

The implementation follows the usual emulator-movie model: deterministic startup state plus a
frame-indexed input log. It does not store rendered video or audio. A movie is a compact debugging
artifact for a compatible reconstruction, not proof of native parity, a general-purpose savestate,
or a stable interchange format for other engines.

## Recording and playback

Record from immediate new-game startup:

```sh
./build/seven_days --new-game --record blocker.s3m --trace blocker.trace
```

Record starting by loading slot 2, or record from the initial menu by omitting both start options:

```sh
./build/seven_days --load-slot 2 --record from-save.s3m
./build/seven_days --record menu-path.s3m
```

Replay and optionally start paused or fast-forward:

```sh
./build/seven_days --play blocker.s3m
./build/seven_days --play blocker.s3m --frame-advance
./build/seven_days --play blocker.s3m --fast-forward-to 1200
./build/seven_days --play blocker.s3m --fast-forward-to-end
```

Playback takes new-game options or the save slot from the movie; do not also pass `--new-game` or
`--load-slot`. `--fast-forward-to N` disables the frame limiter until N movie frames have completed,
then restores normal pacing. `--fast-forward-to-end` runs without the limiter until the end marker
or crash tail. Fast-forward suppresses audible output and discards queued PCM at both transitions;
logical audio continues advancing. `--frames N` still limits total frames executed by that application
invocation, including a manual frame after playback ends.

Recording and trace creation use exclusive file creation and never overwrite an existing artifact.
Choose a new path for each run. Movie files are unbuffered and flushed after every record. The input
snapshot is written **before** its engine frame, so a process crash leaves the input that reproduces
the failing frame. A presentation failure deliberately closes without an end marker.

### Controls

| Key | Application action |
|---|---|
| Tab (held) | Temporarily disable frame limiting and suppress audible output; releasing restores both. |
| F6 | Toggle frame-advance mode between paused and running. |
| F7 | Execute one frame while paused, then pause again. |
| F8 | Stop recording, or interrupt replay and take manual control. |
| Escape | Quit the application shell as before. |

These keys are application commands and are not injected into Soft3D input. Movie completion also
leaves the engine running and returns manual control. Recorded key state and SDL key latches are
cleared on that transition so a held movie key cannot remain stuck.

## Initial state and persistence isolation

Every recording embeds the current serialized `config.sdt`, an existing `7days.bin` registration
record, and every existing `slot1.sav` through `slot3.sav`, with their `spt/slotN.sav` script
sidecars when present. This keeps later Day-2+ license gates and replay persistence isolated from
the host profile. Embedding all slots, rather
than only the starting slot, preserves later menu/header reads, save-number selection, and a load
performed later in the recording. A save-anchored movie must contain its starting scene save and
sidecar.

Before configuration is loaded, playback extracts those files into a unique empty directory and
points `GameEngine::SetPersistenceDirectory` there. Save-anchored startup, for both `--load-slot`
and save-mode playback, refreshes all three display headers before calling `LoadSaveSlot`. Normal
menu initialization establishes the same cache before native `GameEngine_LoadSaveSlot` consumes it;
that native wrapper does not perform another refresh. The normal working-directory saves are
neither read nor overwritten during replay. By default the directory is created under the host
temporary directory. `--replay-directory PATH` selects an explicit absent or empty directory
instead.

The replay directory is **retained** after movie completion, interruption, and application exit.
This also isolates saves made after taking manual control. They are not copied back automatically;
inspect or copy them deliberately if they are worth keeping. The application prints the retained
path at startup.

## RNG checkpoints and determinism boundary

Native `MyGameUnitMgr_ResetRandomSeed` at `0x00043e38` reads the platform clock, writes the 32-bit
state, and clears the manager pause flag. It has exactly two native callers:

- `Scene_LoadDay` (`0x0002c3e0`, call at `0x0002c590`), reached for new games and day transitions;
- `GameEngine_LoadSaveSlot` (`0x0007143c`, call at `0x000715c0`), while **scheduling** a slot restore by
  setting `Scene+0x998`, before `Scene_Update` decodes the body via `Scene_LoadSave` at `0x2d438`. It is
  not gated on save-body success (`Scene_Update` ignores the `Scene_LoadSave` return at `0x2d43c`–
  `0x2d444`); portable currently resets at the end of `Scene::LoadSaveSlot` (`P18-S31`).

The shared LCG is `state = state * 0x343fd + 0x269ec3` modulo 2^32, with the result
`(state >> 16) & 0x7fff` (`Random_Next`, `0x0009a29c`). Consequently, one seed only at movie start
would be insufficient. The header restores the initial state, and every subsequent call to the
portable seed source emits or consumes a seed record on the current movie frame. The default
non-movie source remains `Engine::GetCurrentTime()`.

### Frame-driven logical audio

Native and ordinary portable audio mix 400 samples per 25 ms submission on a separate worker. Voice
completion is visible to environment scheduling and can therefore change when the shared game RNG is
advanced. Wall-clock audio is not a deterministic movie input, especially during fast-forward.

Version 2 consequently requires frame-driven logical audio. `s3dAudioDevice` does not start its worker
in this mode. Each active `AudioManager::Update` advances a frame counter and synchronously mixes
400-sample blocks until reaching `frames * 16000 / 17` total target samples. Pause/resume retains
voice state, and stream-error recovery retains its existing frame-counted policy. SDL can still emit
the resulting PCM; `--no-audio` selects dummy output while preserving the same logical mixer and
voice-completion state. Ordinary non-movie runs keep the worker-driven implementation.

Fast-forward changes only host presentation. The device still advances its frame/sample counters and
mixes every block, but suppresses backend submission. Entering and leaving fast-forward discards
queued backend PCM, using `SDL_ClearAudioStream` for SDL output. Windows/WASAPI additionally pauses
and prebuffers subsequent already-mixed PCM under the
[SDL host policy](symbian3rd_audio.md#portable-reconstruction-and-sdl3-boundary).
One-shots completed during fast-forward therefore cannot play later, while active music, loops, and
effects resume at their current logical positions without pitch shifting. This policy leaves the
version 2 logical timeline and movie format unchanged.

S3DM version 1 did not capture or control this dependency and is **incompatible** with version 2.
There is no legacy fallback: the reader rejects version 1 before playback, and version 2 requires the
frame-driven-audio synchronization bit. Record a new movie instead of editing an old header, because
an old recording's host-timed audio history cannot be reconstructed from its input stream.

The reader gathers all records for a frame before executing it. Thus a startup seed may precede the
first input record, while a reset caused during a frame may follow that frame's input record. A
missing seed, an unused recorded seed, duplicate input, missing input, out-of-order records, unknown
record types, or partial records is an error. These checks turn a synchronization failure into a
specific diagnostic instead of silently continuing.

The header also contains the resource archive's byte size and SHA-256, a configure-time build
identifier, and synchronization flags for the SPK path layout, host trigonometry, and SAU/WAR nibble
order. Resource or synchronization-flag mismatches are rejected. A different build identifier is
reported as a warning because code changes can affect determinism even with identical resources.

Movies do not capture arbitrary process memory, a debugger session, window-manager events, host
clock history, or arbitrary external file providers. They rely on compatible code and resource
behavior. Save timestamps and other files created during replay affect only the isolated replay
copy. No original-game determinism or original audiovisual equivalence is inferred from a portable
replay passing.

## S3DM version 2 binary format

All integer fields are explicitly little-endian. Strings and embedded data are not aligned or
padded. The reader consumes the header and records sequentially; it needs only one record of
lookahead and never needs a table of contents or a final file-size patch.

### Header

```text
char    magic[4]                 = "S3DM" (53 33 44 4d)
u16le   version                  = 2
u16le   headerFlags              = 0
u8      startMode                = 0 boot, 1 new game, 2 save
u8      startSlot                = 0, or 1..3 for save mode
u16le   reserved                 = 0
u32le   initialRandomState
s32le   newGameWeapon
s32le   newGameOutfit
u32le   synchronizationFlags
u64le   resourceArchiveSize
u8      resourceSha256[32]
u32le   buildIdentifierLength
char    buildIdentifier[buildIdentifierLength]
u32le   embeddedFileCount
EmbeddedFile embeddedFiles[embeddedFileCount]
```

Synchronization flag bits are bit 0 for English 32-byte SPK paths, bit 1 for host trigonometry, bit
2 for reversed WAR audio nibble order, and bit 3 for frame-driven logical audio. Bit 3 is mandatory
in version 2; other bits are rejected. The build identifier is UTF-8-compatible text, at most 4096
bytes; CMake uses `SOFT3D_BUILD_ID` when supplied, otherwise the configure-time
`git describe --always --dirty` result or `unknown`.

Each embedded file is:

```text
u16le   relativePathLength
char    relativePath[relativePathLength]  // ASCII, '/' as separator
u64le   byteCount
u8      bytes[byteCount]
```

Version 2 accepts only `config.sdt`, `7days.bin`, `slotN.sav`, and `spt/slotN.sav` for N=1..3. This
allowlist prevents traversal and unrelated host-file replacement. `config.sdt` is required;
`7days.bin` is embedded when present. There can be at most eight files, each at most 64 MiB and
totaling at most 128 MiB. The recorder writes the current
1,252-byte configuration serialization rather than trusting a concurrently changing source file.

### Records

Every record starts with:

```text
u8      type
u32le   frame
```

Frames are zero-based, nondecreasing, and local to the movie. Type 1 is an input checkpoint:

```text
u8      anyKeyDown
u8      keyStates[24]
u8      repeatCounts[24]
```

The 49-byte payload is exactly `Input::CaptureState`, including the unused key slot zero. With the
five-byte record prefix, an input record occupies 54 bytes. Recording captures after SDL events have
been translated and immediately before `RunFrame`, so desktop event timing and key-repeat delivery
do not have to be reproduced. Playback calls `Input::RestoreState` and suppresses ordinary live game
input until manual takeover.

Type 2 is a seed checkpoint with one `u32le seed` payload, occupying nine bytes total. Multiple seed
records may occur in one frame and are consumed in stream order.

Type `0xff` is the five-byte end record. Its frame is the first unrecorded frame, equal to the number
of successfully recorded frames in an ordinary recording. It must be the final bytes in the file.
At that frame the application stops replay, clears input, and offers manual control without stopping
the engine.

EOF at a record boundary **without** an end record is accepted as a crash tail and reported as such.
EOF inside a header or record is malformed and rejected. A clean end therefore differs from both a
crash capture and a damaged file.

## Trace output

`--trace PATH` works with ordinary play, recording, and replay. It creates an unbuffered UTF-8 text
stream with tab-separated fields. Resource paths are recovered low-byte text; embedded tabs and
newlines are replaced by spaces. The event vocabulary is:

```text
frame    <frame>  begin
frame    <frame>  end  ok=<0|1>
scene    frame=N phase=init|post day=D map=M map_file=F script=S progress=P
         transition=T next_map=M next_episode=E day1_fallback=<0|1>
player   frame=N state=OLD->NEW
script   frame=N name=S task=T command=C ordinal=O
unit     frame=N event=add|remove destroy=<0|1> bucket=B id=I type=T
```

Scene lines are emitted on episode/map/transition changes and useful loading-progress boundaries,
not for every incidental progress increment. Player lines are emitted when the post-frame state
changes. Script lines are emitted at the actual `SimpleScript::ExecuteCommand` boundary; task `-1`
is the initializer, and other tasks use their function index. Unit lines correspond to manager
add/remove operations, with `destroy` distinguishing actual deletion from unlinking a pooled unit.

Clean trace shutdown appends one line per unique script/task/command/ordinal tuple:

```text
coverage script=S task=T command=C ordinal=O calls=N first_frame=F last_frame=L
coverage-total records=N
```

These records supply dynamic command coverage alongside the static GameSI inventory. They do not
retroactively prove that every shipped conditional has been exercised; a per-episode coverage audit
still has to compare traces with the static records. Tracing is null-by-default, and the movie test
compares an uninstrumented baseline with a traced recording to guard against simulation side effects.

## Source ownership

The SDL-independent binary codec is in `Reversed_Game/src/app/Movie.*`; SDL orchestration and controls
are in `Application.*` and `main.cpp`, and text output is in `Trace.*`. Engine additions are input
snapshots, optional seed/limiter policies, a null-by-default `TraceSink`, and opt-in frame-driven audio.
Script and manager instrumentation emits only when that sink is installed.
## Verification

Verification: `seven_days_movie`, `seven_days_movie_smoke`; native evidence and dispositions: [replay](../status/parity/replay.md); current matrix: [recorded baseline](../status/human_validation.md#recorded-reproduction-baseline).

## Parity native behavior

These scoped native-behavior records belong to the parity rows in `../status/parity/PA.md`. Dispositions and tests are not repeated here.

| ID | Scoped native behavior and branches |
|---|---|
| <a id="pa-rng01"></a>**PA-RNG01** | Native reseeds the wrapping 32-bit LCG from the clock on both day load and successful save load, not only at process startup. Portable default still reads the same host clock; an optional movie source records/restores the seed without changing reset position or pause clearing. |
| <a id="pa-audio01"></a>**PA-AUDIO01** | QTE draws only use `Random_Next`; they do not reseed. A supplied v1 movie completed with audio disabled but requested an unexpected restart seed at frame 15845 with SDL audio. Host-timed voice completion changes environment RNG consumption. |
