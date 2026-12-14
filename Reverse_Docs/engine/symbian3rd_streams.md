# Symbian 3rd streams and generic state serialization

**Covers:** Symbian 3rd streams and generic state serialization.
**Read when:** working on this format, subsystem, analysis, or its native evidence.
**Read instead:** `../README.md` for navigation; `../conventions.md` for shared evidence and status rules.


## Scope

The binary contains a small polymorphic stream hierarchy used by save files and by the
verification/network code. The portable implementation covers its non-platform-specific behavior,
generic unit and script state records, narrow-path IO, and standalone RAM diagnostics. The game
layer builds the complete episode scene/slot schema on these primitives; see
`../game/symbian3rd_savegame.md`.

The RTTI hierarchy and native sizes are:

| Class | Base | Size | Additional fields |
|---|---|---:|---|
| `Stream` | — | `0x10` | vptr, owned buffer `+0x04`, stored size `+0x08`, cursor `+0x0c` |
| `InputStream` | `Stream` | `0x10` | none |
| `InputDataStream` | `InputStream` | `0x10` | none |
| `InputFileStream` | `InputDataStream` | `0x10` | none; the whole file is buffered during construction |
| `OutputStream` | `Stream` | `0x14` | capacity `+0x10` |
| `OutputDataStream` | `OutputStream` | `0x14` | none |
| `OutputFileStream` | `OutputDataStream` | `0x1c` | `s3dIO *+0x14`, open flag `+0x18` |

All vtables contain only ordinary and deleting destructors. Read/write/seek operations are
nonvirtual.

## Stored-size and cursor rules

The implementation uses a trailing sentinel byte in its size accounting:

- `Stream_GetSize` (`0x0011773c`) returns `size - 1`, not `size`.
- `Stream_IsEnd` (`0x001177b8`) tests `position >= size - 1`.
- `Stream_IsValid` (`0x00117768`) returns true for a non-null buffer **or** `size == 0`. Empty and
  missing-file streams therefore report valid.
- `Stream_Seek` (`0x001177f8`) accepts only destinations `0 <= destination < size`. Invalid origins
  return `S3D_PARAM` (2); out-of-range seeks return `S3D_ACCESS` (5).
- Raw reads require `position + bytes < size`, otherwise they return `S3D_ACCESS` without advancing.
- Output writes require `position + bytes < capacity`, growing until it holds. After writing, stored
  size becomes at least `position + 1`.
- `OutputStream_Clear` resets size and cursor but retains allocation. Assignment/append helpers copy
  the other stream's **stored** size, including its sentinel. Append sets cursor to `size - 1`
  unconditionally: two empty streams therefore retain size zero and cursor `-1`. Appending nonempty
  data to an empty destination makes native copy one byte before its allocation; the portable guard
  starts that payload at zero instead.

The raw `Stream` constructor at `0x001174b8` stores the supplied byte count directly, making the
last supplied byte a sentinel. `InputStream_SetData` (`0x00117a94`) instead stores `bytes + 1`, so
all supplied bytes are readable. `InputFileStream` stores the file length directly, likewise making
the last file byte a sentinel.

Typed integers are **big-endian**. Raw blocks and UTF-16 payloads retain native little-endian byte
order. Fixed-point values use the same big-endian word representation as signed 32-bit integers.
Vector helpers stop at the first error.

## Input methods

| Address | Function | Behavior |
|---:|---|---|
| `0x001179fc` | `InputStream_Read` | Raw block read with the sentinel bounds rule. |
| `0x00117c44` | `InputStream_ReadBool` | One byte, converted to zero/nonzero. |
| `0x00117cd8` | `InputStream_ReadByte` | One raw byte. |
| `0x00117d60` | `InputStream_ReadInt16BE` | Big-endian signed 16-bit word. |
| `0x00117e18` | `InputStream_ReadInt32BE` | Big-endian signed 32-bit word. |
| `0x00117f18` | `InputStream_ReadWideString` | Big-endian signed byte count followed by raw UTF-16 code units. |
| `0x0011800c` | `InputStream_ReadFixedBE` | Big-endian 16.16 fixed-point word. |
| `0x0011810c` | `InputStream_ReadVec2BE` | Two fixed-point words. |
| `0x00118190` | `InputStream_ReadVec3BE` | Three fixed-point words. |
| `0x00118244` | `InputStream_ReadVec4BE` | Four fixed-point words. |
| `0x00118328` | `InputStream_ReadBoundsBE` | Minimum and maximum vectors. |

The wide-string reader compares its byte count directly with the destination's **character**
capacity, rejects negative lengths, and zeroes the entire destination before copying. It does not
append a terminator as part of the serialized representation. The original fails to bounds-check the
payload copy; the portable implementation returns `S3D_ACCESS` instead of reading beyond the buffer.

`InputFileStream_Ctor` (`0x0011851c`, duplicate `0x001183ac`) opens `rb`, obtains the length,
allocates that many bytes, reads the file, and closes it immediately. Both bodies store a tell failure
of `-1` into the stored size before closing, so `GetSize` returns `-2`. Open failure retains size zero,
so `IsValid` is true and `GetSize` is `-1`. The ARM base constructor chain does not initialize the
buffer or cursor in either failure state; their concrete values and subsequent reads/seeks are
stack-state dependent. A320 also stores tell `-1`, but its base explicitly zeroes buffer and cursor,
which is a confirmed implementation delta.

## Output methods

| Address | Function | Behavior |
|---:|---|---|
| `0x00118a2c` | `OutputStream_Write` | Raw block write with growth and sentinel-size maintenance. |
| `0x00118b08` | `OutputStream_Reserve` | New capacity is old capacity plus twice the requested count; if unchanged, add one. |
| `0x00118be4` | `OutputStream_Clear` | Reset size and cursor. |
| `0x00118c18` | `OutputStream_Assign` | Clear and write the other stored size. |
| `0x00118ccc` | `OutputStream_Append` | Set cursor to `size - 1` and write the other stored size. |
| `0x00118d18` | `OutputStream_WriteBool` | One boolean byte. |
| `0x00118de8` | `OutputStream_WriteByte` | One raw byte. |
| `0x00118eb8` | `OutputStream_WriteInt16BE` | Big-endian signed 16-bit word. |
| `0x00118fcc` | `OutputStream_WriteInt32BE` | Big-endian signed 32-bit word. |
| `0x00119150` | `OutputStream_WriteWideString` | Big-endian int16 UTF-16 byte count, then raw code units without a terminator. |
| `0x001191e8` | `OutputStream_WriteFixedBE` | Big-endian 16.16 fixed-point word. |
| `0x0011936c` | `OutputStream_WriteVec2BE` | Two fixed-point words. |
| `0x00119400` | `OutputStream_WriteVec3BE` | Three fixed-point words. |
| `0x001194cc` | `OutputStream_WriteVec4BE` | Four fixed-point words. |
| `0x001195d0` | `OutputStream_WriteBoundsBE` | Minimum and maximum vectors. |

Null wide-string input returns `S3D_PARAM`. The byte count is narrowed to signed 16 bits by the
original; portable code rejects overlong strings instead of turning that into a negative block copy.
After a successful header write, native discards the payload `OutputStream_Write` result and returns
zero. A320 propagates payload reserve errors instead, in addition to using little-endian lengths and
narrow strings. Allocation growth is checked before replacing the old buffer, avoiding the original
null-copy/leak-on-failure behavior.

`OutputFileStream_Ctor` (`0x001197c8`, duplicate `0x00119654`) opens `wb`, truncating an existing
file. It allocates the IO owner before opening, but open failure invokes its deleting destructor and
nulls the pointer at `+0x14`; A320 does the same. `OutputFileStream_Flush` (`0x00119cc4`) tests only
that pointer, not the open flag at `+0x18`. Failed-open Flush therefore returns 3 without attempting
a write. Non-null Flush writes the buffer at its **stored size**, including the trailing sentinel,
ignores the underlying write result, and returns zero. Portable code checks the open flag and also
returns `S3D_FILE` (3), so its failed-open status matches native while its deterministic cleanup is a
safety boundary. Destruction closes the owner but does not implicitly flush. The original sentinel
contents are uninitialized; portable buffers are zero-initialized for deterministic output.

## `GameUnit` state

`GameUnit_SaveState` (`0x000267a0`) writes 18 big-endian words, 72 bytes:

1. unit type;
2. unit id;
3. visibility;
4. position vector;
5. local minimum and maximum;
6. collision minimum and maximum.

`GameUnit_LoadState` (`0x00026334`) starts at the id, not the type. The unit manager reads the type
first to instantiate the appropriate derived class. Collision-enabled is neither saved nor loaded.
Standalone callers must reproduce that type-first contract rather than calling the loader at offset
zero.

`PhysicUnit`, `Things`, and `Creature` reuse `VisUnit` slots `+0x28/+0x2c`; they do not add
independent base-state records.

## `VisUnit` state

`VisUnit_SaveState` (`0x000263b8`) first writes the 72-byte `GameUnit` record, then:

- cache level and object count;
- for a nonempty group, model filename/directory from object zero and an 88-byte record per object:
  - Z, X, Y axes;
  - depth bias and object intensity;
  - render mode;
  - frustum-culled, lighting-enabled, ambient-only, and external-transform bytes;
  - pause, time, direction, loop, and speed words;
  - material-zero minimum, maximum, current intensity, and intensity speed;
- shadow-enabled and shadow-transform-dirty bytes;
- shadow-object presence and, when present, its model filename;
- animation presence and, when present, animation filename/directory;
- animation-finished and positional-audio words.

An empty group therefore produces a 92-byte record including `GameUnit`, or 88 bytes after the
separately consumed type word.

`VisUnit_LoadState` (`0x00025eac`) reloads models/materials and restores each record. After applying
a shared animation, it restores the **last** object's five playback words to every object. This
behavior is intentional in the reconstruction. The ARM routine passes the saved text pointers
directly to the `SetAnimation` vtable slot, which expects an `Animation *`; portable code resolves
the saved name/directory through `ResourceAnimation` instead of treating text as a pointer.

The native `Object` field at `+0x64` is render mode. The bytes at `+0x68`–`+0x6b` are
frustum-culled, lighting-enabled, ambient-only, and external-transform-enabled; the external matrix
pointer follows at `+0x6c`. The external-transform byte also disables material culling in the render
path, so there is no separate native culling byte. The portable record preserves this exact order.

The corrected 0x48-byte `ObjectMaterial` layout places U/V at `+0x2c/+0x30`,
minimum/maximum/current/speed at `+0x34/+0x38/+0x3c/+0x40`, and resource manager at `+0x44`. Earlier
Ghidra layouts shifted the intensity names one word and omitted the manager.

## `SimpleScript` archive state

Script archives are a separate little-endian format, not the big-endian stream format.
`SimpleScript_GetArchiveSize` (`0x00135804`) starts at `0x440`:

| Region | Serialized form |
|---|---|
| Script name | 32 UTF-16 code units, 64 bytes |
| Shared variables | 256 little-endian words, 1024 bytes |
| Scope-0 values | Aligned value records |
| Globals | Aligned value records |
| Each task | Four words followed by aligned local values |

A value record is a little-endian payload-size word followed by raw payload and zero padding, with
total size `(payloadSize + 7) & ~3`. Numeric payloads are normally four bytes. String payloads
contain UTF-16 code units including a terminator, but their stored size is retained after
`ClearData`; reset does not shrink a previously longer string record. The four task words are task
state, current-command ordinal, called-task index, and called-command ordinal. Zero ordinals encode
null pointers, and entry and primary command lists have independent zero-based ordinal counters.

Scope 0 is the separate array at native `SimpleScript +0x34b4`; it is not the current function's
locals. Scope 1 is globals. Scope-2 references resolve to the owning command's function locals while
loading and remain with that function during `runTask`; they are not dynamic caller locals.

`SimpleScript_SaveArchive` (`0x00135560`) writes this layout directly through `s3dIO`.
`SimpleScript_LoadArchive` (`0x00135268`) reloads the named SST from the resource archive before
restoring values and ordinals, then enters state 4 (`Running`). The original ordinal lookup has a
recursion bug; portable restoration performs a real tree search and rejects truncated, inconsistent,
or trailing records instead of overrunning them.

`ScriptValue_WriteState`, `ReadState`, and `GetSerializedSize` are at `0x001371fc`, `0x001372a0`,
and `0x001373a8`.

## Small utilities and diagnostics

- `OpenIoFileNarrow` (`0x000ab308`), `OpenIoFileNarrowWithFlags` (`0x000aacdc`), and
  `ReopenIoFileNarrow` (`0x000ab464`) now have public portable narrow-path overloads. Conversion
  widens each unsigned byte to one UTF-16 code unit through `ConvertAsciiToWide` (`0x000975a4`). The
  SDL application uses this shared helper instead of its own widening loop.
- `WriteIoFile` (`0x000ab974`) writes a raw byte count and returns 0 on success and -1 on failure,
  not a byte count.
- `NarrowStringLength` and `WideStringLength` are at `0x00097680` and `0x00098b7c`;
  `ResolveGamePath` is at `0x000ab068`; `FillMemory` is at `0x000a76dc`. Its ARM wrappers establish
  the parameter order `FillMemory(destination, value, bytes)`, forwarding to
  `memset(destination, value, bytes)` and returning `destination`; it remains excluded as standard
  memory support.
- `MemTotal` (`0x000a77ec`) and `MemRemain` (`0x000a7840`) remain standalone diagnostics, not
  methods of the empty `s3dMemInfo` shell. Linux uses `sysinfo`, Windows uses
  `GlobalMemoryStatusEx`, and both return total/free bytes or -1. The portable signature uses 64-bit
  values to avoid overflow on modern hosts; the original returns signed 32-bit values.

## Portable ownership and safety

`Stream.*`, `Units.*`, `SimpleScript.*`, `s3dIO.*`, host `Memory.cpp`, and `s3dMemory.hpp` own their
corresponding portable implementations. The game layer's sticky read-error query supports checked scene
reconstruction without changing native size/cursor semantics.
## Verification

Verification: [`test_stream.cpp`](../../Reversed_Game/tests/test_stream.cpp), [`test_script.cpp`](../../Reversed_Game/tests/test_script.cpp); native evidence and dispositions: [P05](../status/parity/P05.md); current matrix: [recorded baseline](../status/human_validation.md#recorded-reproduction-baseline).

## Parity native behavior

These scoped native-behavior records belong to the parity rows in `../status/parity/P05.md`. Dispositions and tests are not repeated here.

| ID | Scoped native behavior and branches |
|---|---|
| <a id="p05-b01"></a>**P05-B01** | Default zeroes buffer/size/cursor; sized/from-memory constructors allocate only for positive size. Sized native construction clears four bytes, not the whole allocation; from-memory leaves cursor uninitialized. |
| <a id="p05-b02"></a>**P05-B02** | GetSize=size-1; IsEnd uses signed position>=size-1; valid means buffer!=null OR size==0. Seek origins 0/1/2 and strict destination<size. Raw read requires position+bytes<size; SetData stores bytes+1. |
| <a id="p05-b03"></a>**P05-B03** | Big-endian integers, raw little-endian UTF-16 payload, first-error propagation, output sentinel maintenance. Native WriteBool writes its incoming byte directly. WriteWideString discards payload-write errors after header success; A320 propagates them and uses LE/narrow strings. |
| <a id="p05-b04"></a>**P05-B04** | Signed byte count compared directly with character capacity; destination zeroed by capacity*2; zero count succeeds; payload copied without a serialized terminator. |
| <a id="p05-b05"></a>**P05-B05** | Both bodies resolve/open rb, seek end, store file length as stored size, allocate/read whole file and close immediately; last file byte is sentinel. Open failure has size zero/GetSize -1/IsValid true but uninitialized ARM buffer/cursor; Tell failure retains size -1/GetSize -2. A320 zeroes buffer/cursor. |
| <a id="p05-b06"></a>**P05-B06** | Grow while position+bytes>=capacity; new capacity=old+2*bytes, or +1 when unchanged; after write size=max(size,position+1). Clear retains allocation. |
| <a id="p05-b07"></a>**P05-B07** | Assign clears then writes other's **stored** size. Append sets cursor=size-1 before that write. Empty+empty Append leaves size=0, cursor=-1, capacity=0; nonempty append to empty underflows native destination by one byte. |
| <a id="p05-b08"></a>**P05-B08** | Constructors allocate IO before wb open, then delete/null it on open failure; open flag is +0x18. Flush checks only IO pointer +0x14, so failed-open returns 3 without writing. Non-null Flush writes stored size including sentinel, ignores write result, and returns 0. Destructor does not flush. |
| <a id="p05-b09"></a>**P05-B09** | Native standalone queries return signed 32-bit total/free physical memory or -1; no methods are added to the empty shells. |
