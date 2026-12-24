# A4 bounded P4 follow-up

Scope: read-only resolution of the former `0x80a06be0` identity question and the A320 16-bit channel-
encoding question. No Ghidra program, `Reverse_Docs`/`Reversed_Game` file, ledger, or previous A4 artifact
was modified. All new MCP queries used `program=/7days_a320.bin`; MIPS instructions below include the
relevant delay slots.

## Verdicts

| Item | Result | Confidence | Replacement proposal |
|---|---|---|---|
| `0x80a06be0`, formerly XBB-141 UNRESOLVED | **`AudioPlayer_Resume`, an original empty shared body** | **CONFIRMED** | XBB-141 becomes PLATFORM with ARM interface anchor `0x000a5694` |
| A320 two-byte pixel encoding | **RGB565: R[15:11], G[10:5], B[4:0]** | **CONFIRMED** | Evidence updates to XBB-181 and XBB-186; classification remains PLATFORM |

The follow-up JSONL contains replacements for those three existing XBB IDs only.

## 1. XBB-141 is `AudioPlayer_Resume`

### Adjacent S2D and A320 method order

The S2D SDK symbol table in `.agent_work/a320/A4_s2d_symbols.txt` places these methods in this order:

| S2D offset | Method |
|---:|---|
| `0x718` | `AudioPlayer::Stop(int)` |
| `0x778` | `AudioPlayer::StopAll()` |
| `0x800` | `AudioPlayer::Pause()` |
| `0x808` | `AudioPlayer::Resume()` |
| `0x810` | `AudioPlayer::GetState(int)` |

The corresponding A320 sequence is:

| A320 address | Body and role |
|---:|---|
| `0x80a06ae8` | Stop one voice |
| `0x80a06b4c` | Stop all voices |
| `0x80a06bd8` | Empty body called by Engine Suspend: **Pause** |
| `0x80a06be0` | Empty body called by Engine Resume: **Resume** |
| `0x80a06be8` | Returns 1 for a null device, otherwise the indexed `+0x144` state: **GetState** |

`A4_s2d_lifecycle.asm` proves that SDK Pause and Resume are each exactly `jr ra; nop`. The A320
 disassembly in `A4_followup_lifecycle_native.json` proves the same two instructions at `0x80a06bd8` and
`0x80a06be0`. `A4_followup_audio_sequence.json` supplies the following GetState semantics, independently
supporting the method-order match.

### Containing Engine vtable chain

The base Engine vtable address point is `0x80ae4188`. Its lifecycle entries are:

| Vtable location | Slot | Target |
|---:|---:|---:|
| `0x80ae41a4` | `+0x1c` | `0x80a660ec` — Suspend/Stop |
| `0x80ae41a8` | `+0x20` | `0x80a66140` — Resume |

The derived GameEngine vtable also references `0x80a66140` at `0x80ae7538`. These values are in
`A4_followup_lifecycle_native.json` and `A4_followup_suspend_native.json`. The slot order agrees with the
S2D `Engine` declarations of virtual `Stop` followed by virtual `Resume` in
`Other/S2DSDK/sdk/inc/s2d/engine/inc/s2dengine_engine.h` and with the ARM `Engine_Suspend`/`Engine_Resume`
interface documented in `Reverse_Docs/engine/symbian3rd_video.md`.

### Exact call and delay-slot evidence

At the end of A320 `0x80a66140`:

```text
0x80a661a8  lw  v0,0x88(s1)       # AudioManager pointer
0x80a661ac  jal 0x80a06be0
0x80a661b0  _lw a0,0x4(v0)        # delay slot: AudioPlayer *this
```

The A320 Suspend body at `0x80a660ec` has the corresponding Pause sequence:

```text
0x80a66118  lw  v0,0x88(s0)
0x80a6611c  beq v0,zero,0x80a6612c
0x80a66120  _nop                  # branch delay slot
0x80a66124  jal 0x80a06bd8
0x80a66128  _lw a0,0x4(v0)        # call delay slot: AudioPlayer *this
0x80a6612c  sw  zero,0x8(s0)
```

Thus Resume receives the AudioPlayer wrapper through the engine's audio manager at `+0x88` and wrapper
pointer at `+4`; it is not a phone-services call. The Suspend body calls the adjacent empty Pause body
with the same wrapper type and then clears running.

The S2D relocation records in `A4_s2d_engine_relocations.txt` make the SDK lifecycle explicit:

```text
0x600  R_MIPS_26  s2d::vidptr(s2d::VID*)
0x610  R_MIPS_26  s2d::vidstart(s2d::VID*)
0x620  R_MIPS_26  s2d::AudioPlayer::Resume()
```

Its Stop path similarly resolves `vidstop` and `AudioPlayer::Pause`. The archive-wide objdump invocation
returned status 1 on `.pdr` relocation reads, but produced the complete relevant `.text` records; that
status and the records are preserved in the cache. A320 performs its video start/acquisition in the other
order before making the same final audio-wrapper call. That ordering is platform implementation detail,
not a different identity for the empty body.

### Alternatives considered

- **Empty shared `AudioPlayer::Resume` body: confirmed.** It matches the exact SDK empty implementation,
  adjacent Pause/Resume/GetState order, argument type, and Engine vtable/caller chain.
- **Tail thunk: rejected.** `0x80a06be0` has no callee or tail target; it is `jr ra; nop`, and Ghidra does
  not mark it as a thunk.
- **Inlined device-resume implementation: rejected as the target identity.** The call receives the
  AudioPlayer wrapper. A device-level operation may be inlined elsewhere, but that does not change this
  empty wrapper's identity.
- **Phone-service or unrelated lifecycle stub: rejected.** The `+0x88`/`+4` AudioPlayer argument and the
  matching Pause path discriminate against this alternative.
- **Missing platform implementation: rejected.** The S2D SDK independently ships the same intentional
  empty Resume body. This is an original no-op at the A320 AudioPlayer wrapper.

### Dual-side and portable interface

ARM `Engine_Resume` is `0x000f2e20`, and ARM `AudioPlayer_Resume` is `0x000a5694`; see
`Reverse_Docs/engine/symbian3rd_video.md` and `symbian3rd_audio.md`. They are interface anchors, not a
claim that the ARM and A320 implementations have identical instructions.

The portable path is `soft3d::AudioManager::Resume` in `Reversed_Game/src/soft3d/AudioManager.cpp`, which
forwards to `soft3d::s3dAudioDevice::Resume` in `AudioDevice.cpp`. The A320 empty wrapper should remain an
`original no-op` disposition at that native interface; it does not require disabling the host audio
backend's resume operation.

## 2. A320 pixels are RGB565

This conclusion comes from direct A320 masks, shifts, packing, and 16-bit accesses. It does not rely on
the portable 32-bit contract or on S2D lineage.

### Direct A320 pack body

`0x80a0cf98` in `A4_followup_color_bodies.json` contains:

```text
0x80a0cf9c  sll  a1,a1,0x8
0x80a0cfa0  andi a1,a1,0xf800
0x80a0cfa4  sll  a2,a2,0x3
0x80a0cfa8  andi a2,a2,0x7e0
0x80a0cfac  or   a1,a1,a2
0x80a0cfb0  srl  a3,a3,0x3
0x80a0cfb4  or   a2,a1,a3
```

For byte-sized red, green, and blue inputs this is:

```c
packed = ((red & 0xf8) << 8) |
         ((green & 0xfc) << 3) |
         (blue >> 3);
```

Equivalently:

```c
packed = ((red >> 3) << 11) |
         ((green >> 2) << 5) |
         (blue >> 3);
```

That is exactly five red bits at 15–11, six green bits at 10–5, and five blue bits at 4–0.

### Independent A320 unpack/blend/repack body

`0x80a0f0bc` independently uses 16-bit `lhu`/`sh` accesses and all three RGB565 masks:

```text
0x80a0f16c  andi a0,a0,0xf800
0x80a0f170  sll  a0,a0,0xa
0x80a0f178  andi v0,v1,0x7e0
0x80a0f17c  sll  v0,v0,0x5
0x80a0f184  andi v1,v1,0x1f
```

The destination path repeats those masks at `0x80a0f190`, `0x80a0f19c`, and `0x80a0f1a8`. Repacking then
uses:

```text
0x80a0f1c0  srl  v1,a2,0xf
0x80a0f1c4  andi v1,v1,0xf800
0x80a0f1c8  srl  v0,a2,0xa
0x80a0f1cc  andi v0,v0,0x7e0
0x80a0f1d4  andi v0,a2,0x3e0
0x80a0f1d8  sra  v0,v0,0x5
0x80a0f1e0  sh   v1,0x0(a1)
```

The mask set `0xf800 | 0x07e0 | 0x001f` and these shifts cannot describe RGB555: the green field is six
bits and red starts at bit 11. The direct 16-bit stores also tie the layout to actual A320 color pixels.

### SDK corroboration only

The independently preserved S2D `Pixel` declaration stores `m_rgb` in `u16` for RGB444/RGB555/RGB565, and
`s2dbase_pixel.inl` gives the RGB565 constructor formula `((_r>>3)<<11) | ((_g>>2)<<5) | (_b>>3)`. See
`.agent_work/a320/A4_s2dbase_pixel_h_utf8.txt` and `A4_s2dbase_pixel_inl_utf8.txt`. This exactly matches
the A320 instruction-level formula, but the confirmation rests on the two A320 bodies above.

### Replacement effect

- **XBB-181 (`0x80a0a1d0`)**: the constructor's two-byte-per-pixel allocation is now confirmed as an
  RGB565 back buffer.
- **XBB-186 (`0x80a0a3d4`)**: the presentation copy is now confirmed to copy RGB565 pixels to the LCD.
- Both rows remain PLATFORM with their existing ARM interface anchors. No core pixel-conversion change is
  proposed.

## Evidence cache index

- `.agent_work/a320/A4_followup_lifecycle_native.json` — Pause/Resume disassembly, callers, xrefs, base
  vtable bytes, and lifecycle function inventory.
- `.agent_work/a320/A4_followup_suspend_native.json` — Suspend disassembly/decompilation and derived
  vtable bytes.
- `.agent_work/a320/A4_followup_audio_sequence.json` — A320 GetState body following Resume.
- `.agent_work/a320/A4_s2d_symbols.txt` — SDK symbol table used for the adjacent method order.
- `.agent_work/a320/A4_s2d_lifecycle.asm` — SDK Engine Start/Stop/Resume and AudioPlayer Pause/Resume
  disassembly.
- `.agent_work/a320/A4_s2d_engine_relocations.txt` — relocation-exact SDK video/audio call targets.
- `.agent_work/a320/A4_s2dbase_audio_utf8.h` and `A4_s2dbase_video_utf8.h` — readable caches of the SDK
  audio and video interfaces.
- `.agent_work/a320/A4_followup_color_searches.json` — bounded A320 color-mask instruction searches.
- `.agent_work/a320/A4_followup_color_bodies.json` — direct A320 pack/blend disassembly, decompilation,
  callers, and xrefs.
- `.agent_work/a320/A4_s2dbase_common_h_utf8.txt`,
  `.agent_work/a320/A4_s2dbase_pixel_h_utf8.txt`, and
  `.agent_work/a320/A4_s2dbase_pixel_inl_utf8.txt` — readable SDK pixel declaration/formula caches.

The converted text caches leave the preservation originals untouched.
