# SDT data tables, generic dialogs, and ScreenBlitter

**Covers:** SDT data tables, generic dialogs, and ScreenBlitter.
**Read when:** working on this format, subsystem, analysis, or its native evidence.
**Read instead:** `../README.md` for navigation; `../conventions.md` for shared evidence and status rules.


## Scope

The Symbian 3rd build uses SDT as an extension for several unrelated data tables, not as proof of
one universal container. This document covers the two UI tables parsed by `DialogManager` and their
consumers:

- `str.sdt`: texture and sound resource-name lists;
- `state.sdt`: dialog visuals, states, animation keys, behavior flags, and secondary-texture
  references.

The reference data is `Reversed_Game/src/resources/res.spk`, using the Chinese SPK path layout. The
UI resources themselves include the English labels seen in the handedness screen.

Recovered parser entry points are `LoadStrSdtResource` (`0x000f4ecc`) / `ParseStrSdtTable`
(`0x000f50a0`) and `LoadStateSdtResource` (`0x000f65e0`) / `ParseStateSdtTable` (`0x000f5570`). All
multibyte integer fields below are little-endian unless explicitly noted otherwise.

## `str.sdt`

```text
u32 textureNameCount
u32 reserved0
TextureName textureNames[textureNameCount]
u32 soundNameCount
TextureName soundNames[soundNameCount]
```

The reference file has 136 initial texture names, `reserved0 = 5`, and three sound names: `aaa`,
`sound`, and `5stday`. The parser begins the first name at byte offset 8 and never reads the second
word afterward. No other consumer of that word exists in this build, so its confirmed role is only
**reserved/ignored**; assigning it a version, count, or cache-level meaning would be speculation.

Each name record occupies exactly 24 bytes:

```text
u16be textLength
char  text[textLength]
u8    padding[22 - textLength]
```

The byte-swapped length is intentional: the ARM parser combines the first two bytes rather than
reading a native little-endian `u16`. Text is ASCII and converted to UTF-16 by the original loader.
The real resource names are at most 22 bytes.

After the texture records, `ParseStrSdtTable` reads `soundNameCount` and allocates `soundNameCount << 7`
bytes at `DialogManager +0x2c`. Each sound name occupies one 0x80-byte wide-character slot. The indexed
wrapper at `0x000f5460` can pass those names to `AudioManager_PlaySoundByName`, but has no native callers.
The loader/parser is void and performs no input-length, status, count, or trailing-byte validation; the
portable checked statuses must not be projected onto it.

`DialogManager_InternTextureName` (`0x000f6838`) scans existing names backward and returns the last
matching index when possible. Otherwise it appends a name and obtains a type-3 `TextureRes` at cache
level 1 through `ResManager_GetResource`. The directory is language-dependent (`ui` or `uien`).
State-table visual records refer to these resources by their zero-based texture-name index.

### A320 compact `str.sdt` variant

The canonical A320 build uses a different texture-only grammar, confirmed in loader `0x80a634c0` and its
inlined parser at `0x80a63590`:

```text
u32le textureNameCount
TextureName textureNames[textureNameCount]   // first record starts at input+4
// No sound count or sound-record trailer is consumed by this parser.
```

Records retain the 0x18-byte layout and big-endian length, but temporary names are narrow (`length+1`
bytes with a trailing NUL) rather than UTF-16. The standalone-file parser at `0x80a636ac` repeats the
compact form. There is no reserved-word read, post-texture sound-count read, sound-table allocation, or
DialogManager sound-table store. There is also no explicit `soundCount = 0` store: absence of the parsed
trailer does not establish a numeric zero count. The shipped A320 entry is 3,076 bytes, exactly
`4 + 128 * 24`, with no trailing sound records. A320 selection failure falls through to seek/read/parse,
whereas ARM logs and returns from its selection-failure branch; both loaders are void.

A320 `DialogManager +0x2c` is initialized to screen height (240 through the startup descriptor chain),
not an ARM-style sound pointer. Its intern record is 0x24 bytes with narrow storage; the ARM length-30
and null-resource guards are absent. Ordinary indexed sounds instead use the GameState table described
in `../engine/symbian3rd_audio.md`. No DialogManager-specific indexed wrapper has been established on
A320; the alternate-table wrapper is a different consumer and must not be reused for that role.

The current portable checked parser implements the Symbian grammar. It does not auto-detect this compact
variant, so its `S3D_FORMAT` rejection of the A320 resource is a host compatibility result, not a native
A320 status. A versioned compact parser requires an explicit compatibility decision and native-derived
regression; the default ARM/Symbian grammar remains unchanged.

## `state.sdt`

### Overall hierarchy and real-data inventory

```text
u32 declaredVisualTotal
u32 dialogCount
Dialog dialogs[dialogCount]
```

The first word is stored at manager offset `+0x5c`. It is not used to size any allocation and has no
later consumer in this build. The name `declaredVisualTotal` describes its relationship to the data
without claiming an unobserved cache policy. The reference value is 390, equal to both the total
number of visual records and the total number of state elements.

The real file contains seven dialogs, 30 states, 390 visuals, 390 elements, and 923 animation keys:

| Dialog | Visuals | States | Elements | Keys |
|---:|---:|---:|---:|---:|
| 0 | 78 | 10 | 78 | 98 |
| 1 | 78 | 4 | 78 | 247 |
| 2 | 15 | 1 | 15 | 29 |
| 3 | 13 | 3 | 13 | 47 |
| 4 | 1 | 1 | 1 | 2 |
| 5 | 51 | 1 | 51 | 97 |
| 6 | 154 | 10 | 154 | 403 |

There are 218 elements with behavior zero and 172 with behavior one. Five elements request secondary
textures. Every shipped key uses blit mode zero and `extra = -1`; the other modes and exact-key
`extra` values are nevertheless supported by the original code and are covered by synthetic tests.

Each dialog is serialized as:

```text
u32 visualCount
Visual visuals[visualCount]
u32 stateCount
State states[stateCount]
```

A visual record is three words:

```text
u32 resourceNameIndex
s32 initialX
s32 initialY
```

The parser constructs a 0x34-byte runtime visual record and initializes its source rectangle from
the texture dimensions. State elements address visuals by their zero-based position in this array,
not directly by resource-name index.

A state begins with:

```text
u32 stateId
u32 elementCount
Element elements[elementCount]
```

State selection uses the state's array index. `stateId` is a separate data value and must not be
substituted for that index.

### Elements and secondary textures

Every element has a four-word header:

```text
u32 visualIndex
s32 animationKeyCount
u32 behavior
u32 secondaryTextureSelector
AnimationKey keys[max(animationKeyCount, 0)]
```

`animationKeyCount = -1` is valid and represents an empty entry. It must not be treated as a huge
unsigned allocation.

The base `Dialog` applies and renders only elements whose behavior word is zero. Nonzero elements
are handled by derived dialog classes. This word is **not a string index**. Text is drawn separately
through `StringManager` by those derived classes.

A nonzero secondary selector instructs the parser to format `<primary-resource-name>_alp`, intern
that texture name, and replace the selector with the resulting resource index. The real file
produces two additional resources, bringing the interned total from 136 to 138:

- `fengmian_kuang_alp`, used twice;
- `tongjishuzi_alp`, used three times.

`Dialog_RenderElement` installs the primary texture and optional secondary texture, calls the scaled
blitter, clears the secondary texture, and restores blit mode zero. Secondary textures must have the
same dimensions as the primary and must not have palette type bits `0xc0`; otherwise the blitter
disables them.

### Animation keys

Each key is 13 signed 32-bit words (52 bytes). Ghidra's `SdtAnimationKey` uses these names:

| Word | Field | Meaning |
|---:|---|---|
| 0 | `time` | Time/frame selector. |
| 1, 2 | `x`, `y` | Destination left and top. |
| 3, 4 | `width`, `height` | Destination width/height numerator factors. |
| 5 | `blitMode` | Screen-blitter mode, 0 through 5. |
| 6, 7 | `sourceX`, `sourceY` | Source left and top. |
| 8, 9 | `sourceWidth`, `sourceHeight` | Source rectangle width and height. |
| 10, 11 | `widthDivisor`, `heightDivisor` | Destination width/height divisors. |
| 12 | `extra` | Copied on exact keys; forced to `-1` during interpolation. No rendering consumer has been identified. |

Runtime key and visual fields are read as signed 16-bit values even though serialization uses 32-bit
words. The blit mode is sign-extended into a 32-bit runtime field.

For an ordinary image element, the source rectangle is:

```text
source = [sourceX, sourceY, sourceX + sourceWidth, sourceY + sourceHeight]
```

and the destination rectangle is:

```text
left   = x
top    = y
right  = x + sourceWidth * width / widthDivisor
bottom = y + sourceHeight * height / heightDivisor
```

Coordinates use right/bottom-exclusive rectangles and signed division truncating toward zero.

### State selection and interpolation

`Dialog_SetStateTime` (`0x000fb49c`) stores the time and calls `Dialog_SelectState` (`0x000faff4`).
`Dialog_SelectState` first calls `Dialog_ApplyState` (`0x000f8748`) for every behavior-zero element,
then calls `Dialog_RenderElement` (`0x000fac78`) for those elements. `DialogManager_Update`
traverses its circular dialog list and updates only active dialogs.

`Dialog_SetElementTime` (`0x000f9258`) scans keys in serialized order:

- an exact time match copies every field and makes the visual visible;
- a time before the first key hides the visual and returns zero;
- a time after the last key, or an empty key list, hides the visual and returns one;
- between two keys it linearly interpolates `x`, `y`, `width`, `height`, and all four
  source-rectangle fields, using signed 16-bit intermediate arithmetic and division truncating
  toward zero.

Between keys, `blitMode`, `widthDivisor`, and `heightDivisor` come from the **previous** key, while
`extra` is reset to `-1`. Interpolation does not use the next key's mode or divisors.

This must not be confused with `Dialog_GetElementFieldAtTime` (`0x000f8e34`), whose fifth argument
is a field **word offset**. Between keys, that generic accessor first reads the previous key's
selected value as signed 16-bit. If that value is 5, it returns 5 and leaves the visual's hidden flag
unchanged. Otherwise it interpolates the selected field, including blit mode, and clears hidden.
Before the first key it returns zero and hides; after the last key or for an empty list it returns
-1 and hides. Exact matches return the selected value. Thus `Dialog_GetElementBlitMode`
(`0x000f8de8`, field 5) can interpolate 3 and 5 to 4; it does not implement SetElementTime's
previous-mode rule. Public X/Y wrappers (`0x000f8af0`/`0x000f8bb0`) separately convert a hidden
result to `-9999`.

`Dialog_GetElementWidth`/`GetElementHeight` (`0x000f8c70`/`0x000f8d2c`) use the same generic field
accessor and return one when the selected visual is hidden. `Dialog_GetStateEndTime`
(`0x000fb0e0`) starts at signed 16-bit `-1` and takes the maximum last-key time only across
behavior-zero elements through `Dialog_GetElementEndTime` (`0x000fb1ec`); behavior-one/manual
elements do not extend the state. Portable empty-key and bounds guards are deliberate safety
boundaries.

`Dialog_RenderNumber` (`0x000fa6f0`) applies wrapping `AbsFixed(value)` and accepts a signed result
`<= 100000`, so `INT32_MIN` passes. It formats the original signed value, draws digits backward, and
returns `textLength * sourceWidth` from key 1, including a minus sign in the length even though the
negative nondigit skips drawing. `GameUIDlg_DrawSmallNumber` (`0x0005faac`) and
`LoadDlg_DrawSaveNumber` (`0x0004b2b8`) use the corresponding `<= 10000` test and nine-pixel width.
Portable number buffers hold 12 UTF-16 elements to avoid host overflow at `INT32_MIN`; nondigit and
invalid-source accesses are not emulated. Mutable width/height and source-height accessors,
`Dialog_SetIndex`, and element-current-time access are also covered.

`Dialog_RenderElementAtTime` (`0x000fa6a0`) combines element-time selection and rendering.

`Dialog_BlitVisualInRect` (`0x000f8248`) and `Dialog_BlitVisualAtPoint` (`0x000f8344`) perform
direct scaled and unscaled blits of a selected visual through the manager's existing
`ScreenBlitter`, applying the dialog origin and visual blend mode. Empty rectangles and missing
resources return false. `Dialog_SetVisualResource` (`0x000fbc2c`) grows the visual array when
necessary, interns the requested texture, and resets its rectangle from the actual texture
dimensions. The portable implementation adds null/bounds checks; `tests/test_ui.cpp` exercises exact
scaled and unscaled output, hidden-element sizes, mutable keys, and runtime times.

### Generic dialog and screen-geometry APIs

`Dialog_SetLinkedDialog` (`0x000f8430`) writes this dialog's next pointer and the target's previous
pointer; null selects self. It does not repair the old target or complete a bidirectional pair, and
the portable links are non-owning. `Dialog_AddElement` (`0x000f8508`) fills the first negative-ID
entry in a fixed 20-element, six-word table and silently ignores a full table. The native fields
have no consumers in this build, so the portable `DialogElementTemplate` retains neutral
`value0`/`id`/`value2`… names rather than assigning invented semantics. `Dialog_SetBlendMode`
(`0x000f8690`) stores the independent dialog blend word at `+0x10`; it is not the per-key SDT blit
mode. The former native `Dialog_GetBlendMode` label at `0x00051128` was also wrong: that body returns
DialogManager `+0x0c`, which Dialog callers pass to ScreenBlitter methods, and is now named
`DialogManager_GetScreenBlitter`. It is unrelated to portable `Dialog::GetBlendMode`.

`Dialog_SetStateKeyFromElement` (`0x000f8834`) reads a source
element's interpolated X/Y at a supplied time and writes a target key with blit mode zero before
rendering it. Hidden sources produce `-9999`. The shared `Dialog_SetKeyAndRender` (`0x000fa910`)
passes the target key index both to the key setters and as `Dialog_RenderElementAtTime`'s time
argument; key index and render time are therefore coupled. `Dialog_ApplyInterpolatedState`
(`0x000f88b4`) instead reads the source element's current time, copies its position into the target,
advances the source time as signed 16-bit, and resets it to zero after the final key.
`Dialog_SetCurrentVisual` (`0x000fbd7c`) lazily allocates one visual and copies the supplied value
on every call; portable `unique_ptr` ownership replaces manual deletion. `Dialog_EmptyHookB`
(`0x000fb554`) remains an original no-op.

`S3dPoint` and `ScreenRect` are now public value types in `ScreenBlitter.hpp`. Recovered
`ScreenRect` operations include zero/edge/point-plus-size construction, assignment, left/top-only
SDT adapters, all five offset sign variants, extent-preserving moves, equality, empty/zero tests,
inclusive point containment, dimensions, union (`Include`), and intersection (`Clamp`). Point
containment includes right and bottom even though blit rectangles exclude them. Empty means wrapping
signed width or height is nonpositive; inverted and disjoint results are not normalized.
`ScreenRect_AssignSdtPosition` (`0x000dac38`) reads source words
`+8/+12`, which under the existing `SdtAnimationKey` adapter are **`y` and `width`**, not `x/y`; no
native caller establishes another source type. `tests/test_sdk_utility.cpp` covers these operations,
exact interpolated pixels, table capacity, repeated calls, and source independence.

## ScreenBlitter

`ScreenBlitter_BlitUnscaled` (`0x000d49c8`) and `ScreenBlitter_BlitScaled`
(`0x000d4cb0`) share a 26-entry mode table. `ScreenBlitter_SelectMode` (`0x000d53c0`) chooses:

- entries 0–11: six unscaled modes, opaque then color-key variants;
- entries 12–23: the same six scaled modes, opaque then color-key variants;
- entry 24: unscaled secondary-alpha blending;
- entry 25: scaled secondary-alpha blending.

Primary sources are palettized, and `ScreenBlitter_GetPaletteColor` (`0x000d3e1c`) reads
little-endian RGB565 entries. Target pixels retain RGB565 in the low 16 bits and depth/high data in
the high 16 bits. Mode zero replaces the high bits with `0x7fff0000`; other modes OR that value into
the existing high bits.

| Mode | RGB565 operation | Helpers |
|---:|---|---|
| 0 | Copy source. | `ScreenBlitter_*Copy*` |
| 1 | Per-channel saturating addition. | `ScreenBlitter_AddRgb565` (`0x000d3ea4`) |
| 2 | Per-channel subtraction clamped to zero. | `ScreenBlitter_SubtractRgb565` (`0x000d4044`) |
| 3 | 75% destination + 25% source, using masked shifts. | `ScreenBlitter_Blend75Dst25Src` (`0x000c7d38`) |
| 4 | 50% destination + 50% source, using masked shifts. | `ScreenBlitter_Blend50Rgb565` (`0x000c7e44`) |
| 5 | 25% destination + 75% source, using masked shifts. | `ScreenBlitter_Blend25Dst75Src` (`0x000c7f18`) |

The weighted modes intentionally discard low channel bits before shifting; they are not
floating-point or rounded blends. Native helpers take destination/source pointers and mutate the
destination; they do not return a blended scalar. A Unicorn differential executed 1,872 exact cases
across add/subtract, all weighted modes, and secondary alpha with independent expected arithmetic;
all matched portable. Native source-transparency state selects the opaque/key variant, rather than
imposing a separate mode-0 transparency rule. Pointer prototypes and native plates are saved in
Ghidra.

Color-key variants skip pixels whose palette index equals the source transparent index. The key
variants exist independently for every mode and for scaled/unscaled drawing.

### Clipping and scaling

Unscaled blits advance source left/top when destination x/y is negative, then clip source
right/bottom against the target. Scaled blits compute 16.16 source/destination ratios and clip in
this order:

1. destination right against target width, reducing source right;
2. negative destination left, advancing source left;
3. destination bottom against target height, reducing source bottom;
4. negative destination top, advancing source top.

Each scaled row starts with fixed x equal to zero. Fixed y starts at the clipped source top in 16.16
form. Sampling uses `fixedX >> 16` and `fixedY >> 16` with nearest-neighbor truncation. The portable
implementation adds source-bound guards for malformed rectangles; valid original input follows the
same arithmetic.

`ScreenBlitter_Clear` (`0x000d48f8`) writes RGB565 with zero high bits from the last pixel down
through index 1. Its original loop leaves **pixel 0 unchanged**, and the portable implementation
preserves that boundary behavior.

`ScreenBlitter_FillRect` (`0x000d51bc`) receives its initial high word as the fifth, stack-passed
argument. Representative calls at `0x0005e470`–`0x0005e48c` and `0x0003045c`–`0x00030474` supply
`0x6fff0000`; fill mode 0 therefore writes `0x6fff0000 | color`, not `0x7fff0000 | color`. The
function restores the blitter's high state to `0x7fff0000` at `0x000d53a8`–`0x000d53b4`. Portable
exact-pixel coverage checks both the fill value and clipping. This distinct fill path does not
change the `0x7fff0000` high word used by ordinary mode-0 blits. Unavailable GameUI maps call the
same fill with mode 4 (`0x0005b9c8` and `0x0005b028`), averaging each old RGB565 pixel with the fill
color; portable `FillRect` accepts that mode explicitly while retaining mode 0 as the default.

### Secondary alpha textures

`ScreenBlitter_BlendSecondaryAlpha` (`0x000c80bc`) applies the secondary byte as a 0–32 alpha value:

- 0 or 1: keep the destination color;
- 2 through 30: interpolate 5/6/5 channels as `destination + (source - destination) * alpha / 32`;
- 31 or greater: copy source RGB565.

The ARM helper packs the three channels into one 32-bit value and performs the interpolation with
wrapping 32-bit subtraction/multiplication (`rsb`, `mul`, and `add`). The intermediate subtraction
can wrap, but the final `destination * 32 + (source - destination) * alpha` is an in-range weighted
sum, so that wrap cancels. Extraction uses red `>> 15` at `0x000c8274`, green `>> 10` at
`0x000c8280`, and blue `>> 5` at `0x000c8290`.
With the shipped logo/alpha resources and destination `0x18c4`, black source, and alpha 2, the
correct ARM and portable result is `0x10a3`, darkening the backdrop; the former `0x00b3` blue fringe
was a portable extraction bug, not original behavior. `tests/test_ui.cpp` covers this real resource
sample and exact result.

The unscaled secondary loop only touches pixels with alpha greater than one. The scaled loop ORs the
destination high bits before applying the blend even when alpha is zero or one. It also contains an
original bug: it compares the integer fixed-x offset with the transparent color instead of comparing
the sampled source index. The portable code preserves that bug and covers it with an exact-pixel
test.

## StringManager text integration

Text is not encoded in the element behavior word. Derived dialogs query key rectangles and
separately invoke `StringManager`. In addition to the existing point/anchor drawing, the recovered
generic APIs are:

- `StringManager_DrawStringRangeInRectByIndex` (`0x000df828`);
- `StringManager_DrawStringAtPointByIndex` (`0x000dffcc`);
- `StringManager_DrawStringInRectByIndex` (`0x000e0058`);
- `StringManager_DrawStringInRectWithAnchorByIndex` (`0x000e00dc`);
- `StringManager_DrawStringInRect` (`0x000e0804`);
- `StringManager_DrawStringAtPoint` (`0x000e0ed4`).

The portable `Font` now implements `CountCodesOnWidth`, `CountTextWidthRange`, and line counting.
`StringManager` implements unanchored and horizontally anchored rectangle drawing, ranged drawing,
color control codes 1/2, line-break code 0, and space code 3. Horizontal anchor bits 2 and 4 select
right and center alignment; vertical rectangle-anchor bits are not applied by the original helper.
Language-2 text uses word-aware line measurement, while other languages use the simpler character
loop. Range drawing uses inclusive `endLine - startLine + 1` accounting for language 2 and ignores
the end-line counter in the other-language branch, matching the original control flow.

## Initial handedness state

`MainUIDlg` is the first dialog in the manager. Its initial game-state code calls:

```c
Dialog_SetStateTime(this, 7, selection);
```

Thus the first screen is **state array index 7**, whose stored `stateId` is 2. It contains five
behavior-zero elements:

| Element | Visual | Resource | Key time | Destination |
|---:|---:|---|---:|---|
| 0 | 44 | `black` | 0 and 1 | `(0,0)`, scaled to 320×240 from 1×1. |
| 1 | 45 | `left_shouji_01` | 0 | `(106,63)`, 55×116. |
| 2 | 46 | `Return_shouji_01` | 1 | `(106,63)`, 55×116. |
| 3 | 47 | `left_01` | 0 | `(219,54)`, 13×142. |
| 4 | 48 | `right_01` | 1 | `(219,54)`, 13×142. |

The two phone resources are mirrored variants. `left_01` and `right_01` contain the same combined
“Left Hand / Right Hand” bitmap with different palettes; they are not SBN-rendered strings. The
selected palette highlights one label.

The internal framebuffer is 320×240. The original `BasicShader_Render` (`0x000aec98`) maps source
`(x,y)` to linear destination index:

```text
destinationIndex = height * (width - 1 - x) + y
                 = 240 * (319 - x) + y
```

This produces the 240×320 portrait image in which the phone and labels appear horizontal. The SDL
app's default automatic display presents this initial dialog directly in portrait with unrotated
directional input. After acceptance it reconfigures to landscape, reverses the active orientation's
shader mapping before upload, and applies the matching SDL input compensation. Explicit
`--orientation portrait` and `--orientation landscape` modes force one presentation throughout.

The original renders the current selection before reading directional clicks, so a changed palette
appears on the following frame. Direction actions use click, not merely down. Acceptance stores
control orientation 1 or 2 through `GameEngine_SetControlOrientation` (`0x000719ac`), then advances
into the logo/loading states documented below.

## Startup modes and the sound-enable prompt

RTTI identifies the first dialog as `MainUIDlg`, not `GameMenu`; `GameMenu` was a convenient but
incorrect name used by earlier notes. `MainUIDlg_Ctor` is `0x0004e9c0`, `MainUIDlg_Init` is
`0x0004eca0`, and `MainUIDlg_Update` is `0x0004f0cc`.

After handedness, `MainUIDlg` uses these modes:

| Mode | Behavior |
|---:|---|
| 1 | Publisher logo in state 9; leaves after animation completion or more than 12 frames. |
| 100 | Soft3D logo in state 0, with manual advancement of behavior-one elements 8 and 9. |
| 2 | Disclaimer in state 1, then loads three save-slot headers. |
| 3 | Sound-enable prompt, described below. |
| 4 | Authorization/registration flow. Its platform services remain outside the portable engine boundary. |
| 5 | Seven-entry main menu in state 5. |
| 6 | Exit confirmation; Accept/Number6 plays UI sound 3, saves `config.sdt`, and shuts down; cancel returns to mode 5. |
| 7 | Extra notice in state 1 with manual element 3. |
| 8 | New-game weapon/outfit selection, gated by the three final config flags. |

Mode 8's vertical option changes play UI sound 1 both before and after incrementing/decrementing the
selection (`0x0004ff0c`/`0x0004ff38` and `0x0004ff88`/`0x0004ffb4`). Exit acceptance plays UI sound
3 at `0x0004fbec`, then calls `MainUIDlg_SaveConfigAndShutdown` (`0x000506b4`). Its virtual slot resolves through GameEngine vtable `0x00141888 + 0x18`
to `GameEngine_SaveConfigSdt` (`0x0006f6a4`), immediately followed by `Engine_Shutdown`; it never
returns to the menu.

Mode 3 is the screen shown immediately before the main menu. It is not a
separate dialog class: it is `MainUIDlg` state 3 with six elements. The base-rendered resources are
`beijing_01`, `activate`, `yes`, `no`, and `tishi_a`; `tishi_b` is behavior one.

Left/up selects **Yes**, while right/down selects **No**. Each change plays UI sound index 1.
Acceptance with Accept, Number6, or either soft key:

1. stops music and all sounds;
2. sets global volume to 0 for No or 255 for Yes;
3. resets the main-menu selection and advances directly to mode 5;
4. loads the menu BSP/SPL backdrop if it is not active;
5. loops `e_wind01`.

The prompt's state selection is 1 for No and 0 for Yes. As in handedness, the current visual is
drawn before processing that frame's direction click.

## Concrete dialog mapping and behavior

Construction order and SDT indices match exactly. `ParseStateSdtTable` populates objects already
registered with `DialogManager`; it does not create replacements. A missing derived dialog stops the
native parse path. `DialogManager_AddDialog` (`0x000f54b0`) assigns sequential signed-halfword
indices and maintains circular next/previous links; `DialogManager_GetDialogByIndex` (`0x000f6ab8`)
searches those stored indices rather than assuming host vector positions.

| Index | RTTI class | Important entries |
|---:|---|---|
| 0 | `MainUIDlg` | Ctor `0x0004e9c0`, update `0x0004f0cc`. |
| 1 | `OptionDlg` | Ctor `0x00049c6c`, update `0x00049ec0`, controls `0x0004a760`. |
| 2 | `AboutDlg` | Ctor `0x0004b5c0`, update `0x0004bbc8`, model preparation `0x0004b78c`. |
| 3 | `HelpDlg` | Ctor `0x0004d460`, update `0x0004d650`, credits `0x0004dd84`, input `0x0004dfd0`. |
| 4 | `PlayDlg` | Ctor `0x0004e34c`, update `0x0004e65c`, input `0x0004e5a8`. |
| 5 | `LoadDlg` | Ctor `0x0004ad4c`, update `0x0004af0c`, save-number drawing `0x0004b2b8`. |
| 6 | `GameUIDlg` | Ctor `0x00055130`, initialization `0x00055360`, update `0x000566cc`. |

`Dialog_UpdateAndRender` (`0x000f8480`) invokes the derived vtable `+0x14` render/state handler
first and vtable `+0x10` input/update handler second. `DialogManager_DispatchInput` (`0x000f6c44`)
walks active dialogs in reverse list order and stops at the first handler returning nonzero.
Non-game `GameEngine_PreUpdate` dispatches the first clicked key in this priority order: Up, Left,
Down, Right, soft left, soft right, Accept, then Number1 through Number0.

- `OptionDlg` has main, control-binding, handedness, and confirmation pages. Its constructor selects
  orientation choice 1; activation resets only the main-page selection. Volume uses the highest set
  bit of `masterVolume + 1`, clamped to levels 0–8, and writes `1 << level`. Sound 1 plays before the
  global-volume write, so increasing from mute is silent while decreasing to mute is audible.
  Vibration toggles on either horizontal action; the native getter normalizes its word to 0/1 first.
  Binding changes skip keys already assigned to another action, with Option's sound after mutation.
  Handedness directions play sound 1 even when the choice does not change. Confirmation plays sound 3
  before applying the orientation. Option Back directly activates Main/selects entry 1 rather than
  forcing Main's mode or running the global dialog activation loop.
- `AboutDlg` is the extras viewer. It browses unlocked models with 16-frame transitions and
  fixed-point zoom, and browses documents/photos in one circular sequence: documents ascend/descend
  first, then photos. Document text uses the recovered StringManager range APIs; photos use
  `photo_200%d` for 1–9 and `photo_20%d` afterward from fixed `.\\ui\\`, even for language 2. All
  four in-renderer Back branches test direct Number9 (11) only. A separate vtable input handler at
  `0x0004d2d4` accepts SoftRight from any page and returns directly to Main without forcing its mode.
  Initial document selection clears scroll and line count; an already-unlocked starting document
  skips `CountTextLines`, so it cannot initially scroll. Moving away and back computes its line count.
  Horizontal navigation has no fixed iteration cap: it stops at the original entry, falls back to the
  same category when the other is empty, and still plays sound 7. Only document destinations reset
  scroll; photo destinations preserve it. For valid positive counts, native signed guards are
  equivalent to `min(scroll+1,max(0,textLines-linesPerPage))`; Up clamps to zero and drawing ends at
  `scroll+linesPerPage`. Tests cover long documents, an empty-photo no-op cycle, model transitions,
  and clear-only frames.
- `HelpDlg` draws 140 credit strings at indices 450–589, scrolling two pixels per frame. Ordinary
  credits loop after the animation; they do not automatically open statistics. Ordinary credits
  select the default shader. Completion credits start a black 16-frame fade-out at dialog time 954,
  then explicitly complete the Scene fade on natural completion; input can skip to statistics
  without that call. Statistics use SDT state 2, number element 1, and coordinate element 4.
  Hours/minutes/seconds use signed 32-bit division with wrapping remainder arithmetic. Overtime is
  `(elapsed-18000)/900` only above 18000. Wrapping score is
  `deaths + secrets - itemUses/2 - kills/3 - overtime - files + 60`; rank image times are 0/1/2 at
  scores >=90/80/70 and 3 otherwise. The separate `CalcRank` remains an original no-op. The
  completion entry and audio order are documented in `../game/symbian3rd_gameui.md`. Both exits
  directly activate Main and set its selection without forcing the Main mode. The input that moves
  completion credits to statistics falls through to the base handler and returns 0; actual exits
  return 1.
- `PlayDlg` advances state 0 every frame and deactivates at completion unless reserved word `+0x278`
  is nonzero. That word is constructed as zero, but no producer has been identified; the portable
  omission remains explicitly unverified. Accept or Number6 skips directly to new-game startup.
  Every type-1/8 input returns 1, including unrelated keys; only Accept/Number6 starts the game. The
  uncalled setter at `0x0004e6b8` writes the reserved
  `S3dPoint` at `+0x248/+0x24c`, not new-game weapon/outfit options. No native caller or point
  consumer exists, so the portable class intentionally omits it. Actual weapon/outfit selections are
  MainUIDlg fields `+0x290/+0x294`.
- `LoadDlg` shows three slots and renders empty records or day/save-number information from header
  word 5, not play time. Acceptance calls `GameEngine_DoesSaveSlotExist` (`0x00071934`): a missing
  file plays UI sound 6; an existing file enters the load path and deactivates Load regardless of
  the native load result. Portable now supplies save number through `LoadDlg::DrawSaveNumber`;
  direct render/present tests prove that play-time-only changes leave pixels unchanged and a
  save-number change alters them. Portable `GameEngine::DoesSaveSlotExist` now performs the actual
  open/close existence query, and the existing-file branch intentionally ignores the load result.
  Real-frame coverage checks missing-file retention, existing-file failed-load deactivation, and a
  successful retry. Load Back directly activates Main and selects entry 0 before deactivating itself;
  it does not force Main's mode or globally deactivate every dialog.
- `GameUIDlg` owns the large in-game table. Its menu modes are 0/11 transitions, 1 pause, 2
  inventory, 3 map, 4 files, 5 options, 6 examine, 7 controls, 8 return-to-menu confirmation, 9 exit
  confirmation, 10 item action, 12 completion/unlock/save followed by post-game Help
  credits/statistics, 13 in-game save, and 14 combination. Initialization acquires the
  prompt/QTE/story/door texture set. Its save menu also reads header word 5. The concrete
  map/HUD/model/item consumers live through `game::GameUiController`; see
  `../game/symbian3rd_gameui.md`.

## `config.sdt`

`config.sdt` is an external file opened through `s3dIO`, not an SPK entry and not a `state.sdt`
hierarchy. `GameEngine_LoadConfigSdt` is `0x0006f39c`; `GameEngine_SaveConfigSdt` is `0x0006f6a4`.
The fixed little-endian layout is 1,252 bytes:

| Offset | Size | Meaning |
|---:|---:|---|
| `0x000` | 32 | Eight secondary-control binding words. |
| `0x020` | 4 | Master-volume word. |
| `0x024` | 4 | Vibration-enabled word. |
| `0x028` | 400 | One hundred unlocked-model words. |
| `0x1b8` | 400 | One hundred unlocked-document words. |
| `0x348` | 400 | One hundred unlocked-photo words. |
| `0x4d8` | 4 | Extra weapon 0 unlock. |
| `0x4dc` | 4 | Extra weapon 1 unlock. |
| `0x4e0` | 4 | New-game options/completion flag. |

The original loader reads the entire file without a layout-size guard. The portable parser requires
at least 1,252 bytes and ignores trailing data. Saving refreshes the volume from the audio device
before writing. Native loads only the secondary-control table; the active primary/orientation table
is not serialized, and loading config does not populate or modify slot-header caches. Tests cover a
completed-profile process restart, custom secondary bindings with primary preservation, missing-file
state preservation, and all three slot caches. The unlock arrays contain persistence flags only;
model names, text indices, item definitions, and other episode content do not belong to this file.
The separate encrypted-filename registration record remains outside this ordinary config layout.

The three `str.sdt` sound names are not the menu sound table used by
`AudioManager_PlaySoundByIndex`. Index 0 is reserved and empty; indices 1–8 resolve to `ui_select`,
`ui_selectitem`, `ui_confirm`, `ui_cancel`, `ui_item`, `ui_false`, `ui_paper`, and `t_lock_open`.
All 143 slots are supplied through `game::GameData`; see `../game/game_data_tables.md`.

Each save slot starts with a separate 44-byte little-endian header. Its confirmed fields are day at
`0x00`, map at `0x04`, six 16-bit local timestamp fields at `0x08`, save number at `0x14`, present
flag at `0x18`, item-use/kill counts at `0x1c`/`0x20`, play time at `0x24`, and deaths at `0x28`.
The slot UI displays the save number at `0x14`, not play time. The complete big-endian scene body
and `spt\\slot%d.sav` script sidecar are documented in `../game/symbian3rd_savegame.md`; header
display remains distinct from full scene loading.

## Other SDT families and scope

The extension is also used by unrelated game-data tables. `LoadItemDataSdt` (`0x00045d98`) reads 67
52-byte item records and 65 12-byte text records from `.\common\itemdata.sdt`, exactly matching its
4,272-byte size. `LoadGameItemSdt` (`0x00046288`) reads
numbered `gameitem` groups with eight-byte headers and 0x60-byte records. `LoadEnemyInfoSdt`
(`0x00046750`) reads numbered `einfo` groups with nested
0x1c-byte records. These are not variants of the UI hierarchy and must not be parsed with
`ParseStateSdtTable`; their complete layouts and portable implementation are in
`../game/game_data_tables.md`.

`message.sdt` is a 512-byte license/message blob read into two 256-byte buffers, not a string table.
`domain.sdt` is a 36-byte opaque service record consumed by license/network work. `config.sdt` is
the separate menu/configuration file documented above.

`CalcRank` at `0x000669fc` is intentionally empty in this build; do not invent a rank algorithm.
Full game-data layouts, GameUI/progression gaps, and license consumers are inventoried in
`../game/symbian3rd_game.md`. Generic menu configuration and concrete dialog flow are implemented by
the portable UI/menu runtime; game-specific consumers remain in `src/game`.

## Portable ownership

`UiManager.*` owns the portable DialogManager parsers and storage; RTTI identifies Renderable as primary
base and s3dBase as secondary. Virtual order is `Render`, `Update(context)`, `SetEngine`; `Render` calls
`Update(0)`, and the secondary vtable uses an adjustment thunk. `Dialog.*`, `MenuDialogs.*`,
`GameUIDlg.*`, and `GameConfig.*` own their corresponding dialog, menu, configuration, and serialization
behavior. `GameEngine` constructs all seven classes before parsing `state.sdt` and binds UI audio names.
## Verification

Verification: [`test_ui.cpp`](../../Reversed_Game/tests/test_ui.cpp), [`test_sdk_utility.cpp`](../../Reversed_Game/tests/test_sdk_utility.cpp), [`test_input.cpp`](../../Reversed_Game/tests/test_input.cpp), [`test_menu.cpp`](../../Reversed_Game/tests/test_menu.cpp), [`test_game_data.cpp`](../../Reversed_Game/tests/test_game_data.cpp), [`test_game_ui.cpp`](../../Reversed_Game/tests/test_game_ui.cpp), [`test_game_enemy.cpp`](../../Reversed_Game/tests/test_game_enemy.cpp), [`test_bsprender.cpp`](../../Reversed_Game/tests/test_bsprender.cpp), [`test_game_scene.cpp`](../../Reversed_Game/tests/test_game_scene.cpp), [`test_game_camera.cpp`](../../Reversed_Game/tests/test_game_camera.cpp); native evidence and dispositions: [P16](../status/parity/P16.md); current matrix: [recorded baseline](../status/human_validation.md#recorded-reproduction-baseline).

## Parity native behavior

These scoped native-behavior records belong to the parity rows in `../status/parity/P16.md`. Dispositions and tests are not repeated here.

| ID | Scoped native behavior and branches |
|---|---|
| <a id="p16-a01"></a>**P16-A01** | Arg5 selects a field word. Between keys, previous selected signed-halfword 5 returns 5 without changing hidden; every other previous value is interpolated, including mode field 5, and clears hidden. This differs from SetElementTime's previous-mode/divisor rule. Hidden public X/Y becomes -9999. |
| <a id="p16-a02"></a>**P16-A02** | Signed-halfword result starts at -1; only behavior-zero elements contribute their last-key time through GetElementEndTime. Behavior-one/manual elements are excluded. |
| <a id="p16-a03"></a>**P16-A03** | `0xfa710` calls AbsFixed; `cmp`/`ble` at `0xfa720/0xfa724` accepts signed <=100000, including unchanged INT32_MIN. Backward digit loop; negative nondigit skips drawing but stays in length; return length×key-1 sourceWidth. |
| <a id="p16-a04"></a>**P16-A04** | Wrapping absolute and signed <=10000; nine-pixel source/destination step; length includes '-'. INT32_MIN passes the signed bound. |
| <a id="p16-a05"></a>**P16-A05** | `0x4b2d8` AbsFixed, `0x4b2e8/0x4b2ec` signed <=10000, then forward nine-pixel digit drawing and length×9 return. Sole caller supplies header word 5. |
| <a id="p16-a11"></a>**P16-A11** | Fifth stack argument is initial high word. Calls `0x5e470–0x5e48c` and `0x3045c–0x30474` supply 0x6fff0000; fill mode 0 writes that OR color. Exit restores blitter high state 0x7fff0000. |
| <a id="p16-a12"></a>**P16-A12** | Sequential signed-halfword indices and circular next/previous links are maintained independently of host vector position. |
| <a id="p16-a13"></a>**P16-A13** | Circular search compares stored dialog index; vector position is not authoritative. |
| <a id="p16-a14"></a>**P16-A14** | Parser consumes preregistered derived dialogs. Missing object stops the native parse path; it does not create a generic replacement. First word remains stored declared total, not an allocation size. |
| <a id="p16-a15"></a>**P16-A15** | Backward name scan returns the last existing duplicate; only missing names append/load type-3 cache-1 resources. |
| <a id="p16-a16"></a>**P16-A16** | `ldr r3,[r0,#0xc]` returns manager blitter. Dialog callers load manager from Dialog+0x34 before the call and then issue ScreenBlitter calls. It is not Dialog+0x10 blend mode. |
| <a id="p16-a17"></a>**P16-A17** | Native pointer helpers mutate destination RGB565; saturating add/subtract and masked weighted blends match portable. Transparency byte selects opaque/key variants; secondary validity/dimensions match. Negative-origin clipping and fixed-ratio scaled clipping match. No blanket mode-0 transparency divergence exists. |
| <a id="p16-a19"></a>**P16-A19** | Fifty pairs were reviewed: 33 normalized instruction matches, eight manually established valid-input equivalents, and nine wrappers or genuinely different routines. Four-byte resource-pointer and 52-byte `DialogVisual` vectors both have size/capacity/growth/data at 0/4/8/12, but different element semantics. `StoreIndexedWordAt72` remains uncalled and is not `ControlMap_SetActionDisabled`. |
| <a id="p16-a20"></a>**P16-A20** | Every table's six words were byte-verified. UpdateAndRender invokes +0x14 then +0x10 and ignores both results; HandleInput is dispatched separately. Base HandleInput returns0 despite its redundant active query; +0x0c is an empty void body; base Update returns1. XBB-582 confirms SetActive stores a changed byte before one +0x0c call and leaves unchanged state without a call; all seven concrete vtables inherit the same empty target, so portable adds no activation hook. [Mapping evidence](../analysis/evidence/outbox/A3/P5_XBB582_mapping.md). |
