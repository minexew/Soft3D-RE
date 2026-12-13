# 7 Days: Salvation — Dingoo A320 entry-point analysis

**Covers:** Dingoo A320 CCDL container, extracted MIPS image, SPK archive, and startup chain.
**Read when:** importing `Raw_Binaries/7days_a320.bin` into Ghidra or analyzing the A320 port.
**Read instead:** `symbian3rd_entry_point_analysis.md` for the Symbian E32Image; `../README.md` for navigation.

## Source build and extracted artifacts

The canonical A320 source is `7Days_b20081217.app` from
`Releases/Dingoo A320/7DS (build 2008-12-17 19-23-16, English).7z`. Its SHA-256 is
`55425dc7b35437b17b6a0c3941db25465d89d40e8ef4cd6f35952dc182f2e502`.

Both A320 releases in the repository are labeled English. The December 17 build was selected because it
is the later revision: its SPK contains the same 162 SST scripts as December 5, updates 38 common
payloads, removes 21 old entries, and adds two audio-related tool/document entries. The scripts are
organized under `day1` through `day5`; asset presence alone does not establish playthrough completeness.

| Artifact | Size | SHA-256 |
|---|---:|---|
| `Raw_Binaries/7days_a320.bin` | `0x139ce0` (1,285,344) | `040ef60443cf937f3bd73f403593251a25d91aeb0021df9be69faeaa86123234` |
| `Raw_Binaries/7days_a320.spk` | `0x323e7eb` (52,684,779) | `5266e08db5325151c1b5b8f06d727a90814ad2ac0e64302b35b2e1df0f1340f3` |

The companion `7Days_b20081217_HK-fix.app` has a byte-identical SPK. Its MIPS image differs at only 24
bytes: the function at `0x80ad6efc` is replaced by `li v0,1; jr ra; nop; nop`. The extracted binary
uses the regular, unpatched build.

## CCDL container layout

All integer fields are little-endian. The file starts with `CCDL`, version `0x00010000`, and four
section-descriptor slots at `0x20`. Each slot is `0x20` bytes: a four-byte tag, type, file offset, size,
and four extra words. The fourth slot is zero. Date and time strings at `0x10` identify the build.

| Section | Type | APP offset | Size | Purpose |
|---|---:|---:|---:|---|
| `IMPT` | 8 | `0x000000a0` | `0x888` | 72 operating-system imports and their string pool |
| `EXPT` | 9 | `0x00000930` | `0x40` | `getext` and `AppMain` exports |
| `RAWD` | 1 | `0x00000970` | `0x139ce0` | Fixed-address MIPS code and data image |

The RAWD descriptor's extra words are:

| Descriptor offset | Value | Meaning |
|---:|---:|---|
| `0x70` | `0` | Reserved/unidentified |
| `0x74` | `0x80ad6a20` | Container entry point |
| `0x78` | `0x80a00000` | Raw image load base |
| `0x7c` | `0x144270` | Total in-memory image size, including zero-fill |

RAWD ends at APP offset `0x13a650`. Bytes through `0x14ffff` are `0xff` alignment fill and are not part
of the extracted MIPS image.

The SPK starts at **`0x150000`** and continues through end-of-file. It is appended data, not an ERPT
section. It uses the 64-byte-path SPK layout: a little-endian 16-bit count of 3,216, followed by 68-byte
records containing a NUL-padded path and an absolute archive-relative payload offset. The table ends at
SPK offset `0x35642`, exactly the first payload offset. Names are sorted and payload offsets are
nondecreasing.

The historical ranges in `Tools/hex_splitter.py` end the SPK at `0x323c762`, which is the final entry's
payload offset rather than the archive end. The final `0x2089` bytes belong to
`.\\uien\\zm_zhaopian_a.stx`; its parsed STX data occupies `0x2088` bytes and is followed by one `0xff`
fill byte. `7days_a320.spk` preserves the complete appended region through EOF.

## Import and export tables

IMPT and EXPT share a simple layout:

```c
struct SymbolHeader {                 // 16 bytes
    uint32_t count;
    uint32_t reserved[3];
};

struct SymbolRecord {                 // 16 bytes
    uint32_t nameOffset;              // relative to the string pool after all records
    uint32_t reserved;
    uint32_t flags;                   // 0x00020000 in every record in this APP
    uint32_t address;                 // absolute A320 virtual address
};
```

For IMPT, records occupy APP offsets `0xb0`–`0x52f`, and the string pool starts at `0x530`. For EXPT,
records occupy `0x940`–`0x95f`, and strings start at `0x960`.

`a320_imports.tsv` maps all 72 import names to their absolute addresses and raw-file offsets. Calls in
the MIPS image target these eight-byte stubs directly. Their shipped bytes are `lw zero,1(zero); nop`;
the Dingoo loader resolves them, so the stub bodies are placeholders rather than operating-system
implementations. Naming these addresses in Ghidra immediately identifies C runtime, file, LCD, input,
audio, timing, and task calls.

Exports are:

| Address | Raw file offset | Name |
|---:|---:|---|
| `0x80ad6b04` | `0x000d6b04` | `getext` |
| `0x80ad6b1c` | `0x000d6b1c` | `AppMain` |

## Ghidra import

Use these settings for a fresh raw import of `Raw_Binaries/7days_a320.bin`:

```text
Language:   MIPS:LE:32:default
Image base: 0x80A00000
Entry:      0x80AD6A20 (file offset 0x000D6A20)
Raw size:   0x00139CE0
BSS start:  0x80B39CE0
BSS size:   0x0000A590
Memory end: 0x80B44270 (exclusive)
```

The address mapping is simply:

```text
virtual address = 0x80a00000 + raw file offset
raw file offset = virtual address - 0x80a00000
```

Create an uninitialized block for `0x80b39ce0`–`0x80b44270` to represent BSS. Create and disassemble the
entry point in ordinary MIPS32 mode, label the two exports, and apply the names from
`a320_imports.tsv`. The image is fixed-address and needs no relocation pass. Do not import the CCDL
header, the `0xff` alignment region, or the SPK into the MIPS address space.

## Startup chain

| Address | Raw file offset | Purpose |
|---:|---:|---|
| `0x80ad6a20` | `0x000d6a20` | CCDL RAWD entry; runtime allocation and BSS initialization/finalization |
| `0x80ad6b1c` | `0x000d6b1c` | Exported `AppMain` application dispatcher |
| `0x80a003e8` | `0x000003e8` | Game body called by `AppMain`; establishes the 320×240 engine and main loop |

At `0x80ad6a20`, selector `a1 == 0` performs initialization. The code clears words from `0x80b39ce0` to
`0x80b44270`, exactly matching `load_base + raw_size` through `load_base + memory_size`. This instruction
sequence independently validates the load base, raw size, BSS start, and total memory size. It then calls
the imported `malloc` stub at `0x80ad6808` for `0x25800` bytes and clears that allocation. Selector
`a1 == 1` releases the allocation through the imported `free` stub.

`AppMain` preserves its incoming `a0`, calls `0x80ad6efc` with zero until it returns 1 or ten attempts
have elapsed, and then calls `0x80a003e8` with the preserved argument. A zero result after the attempts
leads to an infinite loop. The HK patch changes this preliminary routine's result; the game body itself
is unchanged.

The game body at `0x80a003e8` constructs a local video descriptor with width 320 and height 240,
initializes the engine object at `0x80b43d30`, invokes its initialization virtual method, and runs the
main update/render loop before virtual shutdown and deletion. This is the A320 boundary between
platform startup and game/engine analysis.
