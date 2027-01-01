# Symbian 3rd full scene save/load and deterministic persistence

**Covers:** Symbian 3rd full scene save/load and deterministic persistence.
**Read when:** working on this format, subsystem, analysis, or its native evidence.
**Read instead:** `../README.md` for navigation; `../conventions.md` for shared evidence and status rules.


## Scope and implementation

Native addressing follows `../conventions.md`.

The game layer implements the complete `slot%d.sav` scene stream and `spt\\slot%d.sav` script
sidecar in `Reversed_Game/src/game/SaveGame.cpp`. `Scene::SaveSaveSlot` and `Scene::LoadSaveSlot`
are the production entry points used by the save menu and `GameEngine::LoadSaveSlot`;
`MyGameUnitMgr::SaveState` and `LoadUnitState` own manager content and typed unit records. `LoadDlg`
continues to read only the 44-byte header for display.

Typed stream integers and vectors are big-endian unless identified as raw regions below. Wide strings use a
big-endian signed 16-bit byte count followed by raw `char16_t` bytes (little-endian code units on
little-endian hosts) without a terminator. The 44-byte header words are little-endian; the two
`0x2800`-byte event blocks and the 16-byte game-item packed model names are raw bytes. Native manager
timer, door, waypoint, and game-item records are raw little-endian memory blocks; portable accesses their
numeric words through explicit little-endian helpers. Manager group counts/headers, enemy spawn vectors
and scalars, and the 100 runtime words remain big-endian. `OutputFileStream` writes a trailing sentinel
whose native contents are uninitialized. Portable writes a zero sentinel, and portable loading accepts
any sentinel byte; the sidecar does not use that stream format.

## Forty-four-byte slot header

The header is eleven little-endian 32-bit words. `GameEngine_SaveSaveSlot` (`0x000715d0`) fills it
before `Scene_SaveSave` (`0x0002ff34`) writes the body.

| Offset | Contents |
|---:|---|
| `0x00` | Day. |
| `0x04` | Map. |
| `0x08` | Six little-endian 16-bit local timestamp fields: year, zero-based month, day, hour, minute, second. |
| `0x14` | Monotonically increasing save number, copied from a global counter after increment. This is what the slot UI draws; it is **not** play time. |
| `0x18` | Present flag, written as one. |
| `0x1c` | Item-use count. |
| `0x20` | Kill count. |
| `0x24` | Play time in seconds. |
| `0x28` | Death count. |

Loading a slot resets the player and restores the last four header statistics before the body is
read. Saving snapshots the day-start item-use/kill counters, updates the header, and then writes the
body. Portable `SaveSlotInfo::GetSaveNumber()` reads word 5 and `GetPlayTime()` reads word 9

## Scene body order

`Scene_SaveSave` and `Scene_LoadSave` (`0x0002f864`) agree on the following order after the header:

1. Big-endian `int32 day` and `int32 map`.
2. Current music resource filename as a wide string, or an empty string.
3. For each of two environment channels: big-endian base delay, random delay, and resource count,
   followed by that many resource filenames. Elapsed time, next delay, and voice are transient;
   loading resets them to `0`, `-1`, and `0`.
4. The scene event block at native `0x1afc`, exactly `0x2800` raw bytes.
5. The day-start snapshot at native `0x42fc`, exactly `0x2800` raw bytes.
6. GameUI gun-HUD enable at native `GameUIDlg+0x4b0`, as one big-endian word. Other GameUI modal
   state is transient.
7. The complete `Player_SaveState` record.
8. `MyGameUnitMgr_SaveState` content and unit records, continuing until the stream sentinel/EOF.
9. The separately written script archive.

The body reader `Scene_LoadSave` itself loads day-specific GameUI/font resources, restores
music/environment state, prepares concrete enemy pools before loading the player, and only then loads
manager/unit state, reloading the script sidecar and returning. It does not set map progress or
transition fields. Native `GameEngine_LoadSaveSlot` (`0x0007143c`) resets player from header statistics,
scripts and camera, queues `Scene+0x998` (`0x7158c`), runs `InitializeGameState(this,1,1)` (`0x71598`),
and reseeds manager RNG (`0x715c0`) at scheduling time without decoding or validating the body.
`Scene_Update` (`0x2d3c8`–`0x2d4c4`) later unloads the old level (`Scene_UnloadLevel` `0x2d3e8`; complete
body `0x0002c700`–`0x0002c87b`, fallthrough `0x2c808`), clears black, sets `mapProgress = 0` and
`transitionTimer = 0`, calls `Scene_LoadSave` at `0x2d438` and ignores its return (`0x2d43c`–`0x2d444`),
then calls `Scene_BeginMapLoad` (`0x2d44c`), sets `transitionStage = 1`, and calls
`SetLoadMapParams(0, restoredPos, restoredForward, 0)` (`0x2d4c0`) before branching to `0x2e62c` with
`transitionTimer` still 0. Native unload teardown clears the old music pointer and resets environment
scheduling. `Scene_LoadSave` calls `AudioManager_PlayMusic` even for an empty saved name (`0x0002fb54`–
`0x0002fb70`); portable skips that call after equivalent teardown, so no stale track survives. Portable
instead calls `Scene::LoadSaveSlot` synchronously from `GameEngine::LoadSaveSlot` (no production writer
sets `saveSlotPending` nonzero), pre-zeroes door params before `BeginMapLoad`, calls `RestoreDayAndMap`
after unit load (no native counterpart in this path), and resets RNG at the end of `LoadSaveSlot` —
divergences tracked in [P18-S27](../status/parity/P18.md#p18-s27) and
[P18-S31](../status/parity/P18.md#p18-s31). Map-owned camera and light triggers are excluded from the
unit writer and reconstructed from BSP entity data. Restore finalization skips ordinary table-driven
item/enemy spawning.

The portable implementation checks every fixed-section read, string, environment count, and sidecar
result. Missing or truncated files and invalid days fail instead of continuing with partially read
state. The `spt` directory is created for portable output.

## Manager content

The native manager writer (`0x00047cdc`) emits:

1. `0x100` bytes at manager `0x19c`: 32 `ScriptTimerRecord` values `{start,current}` as 64 little-endian
   32-bit words in a raw native block. Both words initialize to `-1`; start writes `{0,0}`, stop restores
   `{-1,-1}`, elapsed is `current-start`, and each unpaused native update increments `current` when
   `start` is zero. GameSI IDs 93–95 expose these operations.
2. `0x1000` bytes at manager `0x2500c`: 1024 little-endian 32-bit door-state words in a raw native block.
3. Big-endian `int32` enemy-info group count, then each group as big-endian `int16 mapId` and `int16
   recordCount`.
4. For each enemy spawn: two big-endian vectors, then big-endian `int16 active`, `enemyType`,
   `unitId`, and `waypointCount`, followed by raw 0x1c-byte waypoint records `{Vec3 position, int32
   waitTime, Vec3 direction}` with little-endian 32-bit words.
5. Big-endian `int32` gameitem group count, then big-endian `int16 mapId` and `int16 recordCount`,
   followed by raw 0x60-byte `GameItemSpawnRecord` records with little-endian `itemId`/`pickupTextId`,
   16 raw `packedModelName` bytes, and little-endian position, axis, and bounds words.
6. One hundred big-endian 32-bit item runtime-state words.
7. Unit records in bucket order 0 through 7, excluding map-owned buckets 6 and 7 and entries whose
   unit ID is `-1`.

Portable uses explicit little-endian helpers for the four native raw regions so its bytes match on any
host. `TestManagerRoundTrip` checks exact manager-relative offsets: raw word `0x01020304` emits
`04 03 02 01`, group map `0x0102` emits `01 02`, and runtime word `0x12345678` emits `12 34 56 78`.
A mixed-endian load followed by a second save reproduces the complete payload.

### Overbroad-BE portable save recovery

Portable builds beginning at `04c9847` incorrectly wrote the four native raw regions as big-endian:
the 64 timer words, 1024 door-state words, every waypoint's seven words, and each game-item record's
`itemId`, `pickupTextId`, and 18 position/axis/bounds words (skipping the 16-byte `packedModelName`).
True ARM saves and earlier portable saves already use native little-endian bytes in these regions.

`Tools/fix_save_endianness.py` reverses only those 32-bit words, preserving file size, header, packed
names, runtime words, unit records, arbitrary trailing sentinel, and `spt/` sidecars. It parses the
scene/player prefix and group tables to locate every field and validates structure against loader
bounds. By default (`--direction auto`) it scores LE versus BE plausibility, converts overbroad-BE
payloads to native LE, and skips already-native files. An ambiguous non-neutral score tie is refused
unless `--direction be-to-le` is given. Use `le-to-be` only to produce compatibility output for the
broken intermediate builds. In-place runs write `<name>.sav.bak` backups; `--dry-run`, `--no-backup`,
and `-o OUT` are supported. Pass slot files or persistence directories; directories contribute only
top-level `slot*.sav` files, never `spt/`:

```sh
python3 Tools/fix_save_endianness.py /path/to/save-directory
```

The manager loader resets ordinary buckets and the serialized 32-record block, replaces both data
tables transactionally after validation, resets the embedded StayBox cursor, and restores all
content before unit reconstruction. Item runtime word `i` is native manager `0x159d8 + i*0x264`.
Word 1, at manager `0x15c3c`, is also the live health-pack count: `Player_AddItem` increments that
same address at `0x0003c3e0`–`0x0003c408`, and the manager writer/reader serializes it with the 100
runtime words. Player `0xb30` is only the day-start health-pack snapshot; `Player_LoadState` does
not restore the live count. Portable `MyGameUnitMgr::GetHealthPackCount` and `SetHealthPackCount`
therefore access `GameContent::items[1].runtimeState` when an engine context exists. This keeps
acquisition, use, UI quantity, fresh-process loading, and second saves on the native canonical word.
Manager reset itself leaves the count unchanged, matching native reset behavior.

Portable bounds checks limit enemy-info groups to the 64 embedded native groups and 32 records per
group. The native constructor initializes 64 0x484-byte groups. Dynamic gameitem groups and nested counts are checked against remaining input
before allocation.

## Typed unit reconstruction

The original `MyGameUnitMgr_LoadUnitState` (`0x00048314`) consumes the big-endian type word first;
each derived loader begins with unit ID. Its native switch covers:

| Type | Reconstructed object | Bucket/owner |
|---:|---|---|
| `0` | Base collision `GameUnit` | 1 |
| `4` | Generic `Things` | 2 |
| `0x1b` | `EventTrigger` | 4 |
| `0x1c` | `Breakable` | 2 |
| `0x1d` | `Pushable` | 2 |
| `0x1e` | `Pickable` | 2 |
| `0x1f` | `Trap` | 5 |
| `0x21` | `ActTrigger` | 4 |
| `0x22` | `DoorTrigger` | 4 |
| `0x23` | `HideTrigger` | 4 |
| `0x25` | `PickTrigger` | 4 |
| `0x26` | Next embedded StayBox | Manager array, not a pool |
| `0x27` | `ItemTrigger` | 4 |
| `0x28` | `TalkTrigger` | 4 |

PickTrigger appends a big-endian linked-thing ID after its own state. A null pointer writes zero, but
the native reader calls `FindUnit` for every serialized value: an existing bucket-2 unit with ID zero is
linked, while a missing ID (including `-1`) returns null. Portable follows that lookup and continues
with a null link when no unit exists. It rejects a wrongly typed match as a memory-safety boundary.
Record `0x26` never represents an enemy.

Native writers can also emit live pooled-enemy records whose configured unit types are
`0x0a`–`0x1a`, one for each of the 17 pool types. The native reconstruction switch has no cases for
them. Portable loading accepts these writer-generated records, parses the common enemy extension to
identify its concrete enemy type, selects a free slot from that concrete pool, and replays the
record into it. Spawn-table position/waypoint links are restored where a matching unit ID exists. No
generic runtime enemy adapter is used.

The native manager writer does not iterate the embedded StayBox array even though its reader has
case `0x26`. Portable writing emits active, non-`-1` StayBoxes after ordinary bucket records so
saves round-trip them. These enemy and StayBox additions are deliberate portable completion fixes
for native writer/reader asymmetries, not claims that the original switch contains those cases.
Portable scene files containing live enemy records are likewise incompatible with the native reader;
a native-compatible export or auxiliary enemy sidecar requires a separate persistence policy.

## Determinism and portable corrections

Two native orderings prevent immediate second-save byte equality and are corrected deliberately in
the portable implementation:

- Bucket insertion is head-first. Loading records with immediate insertion reverses every bucket.
  Portable reconstruction holds owned units and non-owning pooled-enemy references, then inserts
  each in reverse serialized order. This preserves list order and makes the next save identical.
- `Player_LoadState` resets the player, reapplies weapon resources, and resets the state machine
  after reading visual state. Those resets can clear serialized animation time. Portable code
  replays the saved visual record after the native reset sequence so the final object/animation
  state matches the bytes just loaded.

A save number and timestamp naturally change in a new header. Determinism therefore compares scene
bytes from offset `0x2c` onward and compares the complete script sidecar. Tests cover both immediate
second saves and repeated 40-frame continuations from the same original slot on every day with the
same injected zero seed. They also destroy and reconstruct the engine to prove that four inventory
health packs survive through item runtime word 1. Environment scheduling cursors, voices, camera transition
state, and other fields absent from the native schema are reset rather than serialized.

Native day loading reseeds the manager from the platform clock in `Scene_LoadDay` (`bl` at `0x2c590`)
and slot scheduling reseeds in `GameEngine_LoadSaveSlot` (`bl` at `0x715c0`), both through
`MyGameUnitMgr_ResetRandomSeed` (`0x00043e38`), which also clears manager pause `+0x194`. Native slot
reseed therefore runs before body decoding and even when body decode later fails; portable currently
reseeds at the end of `Scene::LoadSaveSlot` (`P18-S31`). Portable replay records seed checkpoints at
`Scene::LoadDay` and `Scene::LoadSaveSlot`; it cannot restore only one initial seed.
Movie startup embeds the current config and all existing slot/sidecar files, then redirects the
engine to a retained, isolated replay persistence directory. See `../engine/replay_diagnostics.md`.

The portable `InputStream` additionally remembers read failures for checked scene reconstruction.
This does not change its native cursor/sentinel layout or public result codes. Direct
`InputDataStream` construction retains the legacy rule that the last supplied byte is a sentinel;
`SetData` adds its own sentinel.

## Verification

Verification: [`test_game_save.cpp`](../../Reversed_Game/tests/test_game_save.cpp); native evidence and dispositions: [P18](../status/parity/P18.md); current matrix: [recorded baseline](../status/human_validation.md#recorded-reproduction-baseline).
