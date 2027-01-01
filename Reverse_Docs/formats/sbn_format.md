# SBN font and string format

**Covers:** SBN font and string format.
**Read when:** working on this format, subsystem, analysis, or its native evidence.
**Read instead:** `../README.md` for navigation; `../conventions.md` for shared evidence and status rules.


## Scope

SBN stores bitmap glyphs plus coded text strings. This document covers the Symbian 3rd (S60v3)
**32-bit encoding**: `basefont.sbn` with the shared base glyphs, and `system.sbn` with per-language
local glyphs and the string table. The GA330 build uses the same 32-bit layout; the Win32 build uses
a different 7-bit encoding parsed by `Tools/sbn.py` (`-m win32`) and is not covered here.

All multibyte integer fields are little-endian. The reference data is the Chinese
`Reversed_Game/src/resources/res.spk` archive.

## File layout

Base font (`basefont.sbn`):

```text
u32 maxHeight
u32 baseGlyphCount
Glyph baseGlyphs[baseGlyphCount]
```

Additional local font and strings (`system.sbn`):

```text
u32 localGlyphCount
Glyph localGlyphs[localGlyphCount]
u32 stringCount
String strings[stringCount]
```

Glyph:

```text
u32 width
u32 height
u32 dataByteCount
u8  data[dataByteCount]
```

String:

```text
u32 codeCount
u32 codes[codeCount]
```

The reference Chinese archive has 64 base glyphs in `basefont.sbn` (1764 bytes), and 18 local glyphs
plus 581 strings in `system.sbn`. After each glyph, the original cursor advances by `dataByteCount &
~3`, not by a rounded-up size. All glyph sizes in these files are already multiples of four, so the
two rules agree on the observed data.

For languages other than 2, `ParseBaseFontData` adds 2 to `maxHeight`.

## Character codes

Codes below 3 have zero metrics. Code 3 is blank: its height comes from base glyph 0, but its width
comes from base glyph 3 (the record at base + 0x24), not from glyph 0. Codes 4 and above select base
glyph `code - 4`, then local glyph `code - 4 - baseGlyphCount`.

`VisString_AppendText` (`0x000de3f8`) maps characters to codes as follows:

| Input | Code |
|---|---|
| `a`-`z` | 4-29 |
| `A`-`Z` | 30-55 |
| `0`-`9` | 56-65 |
| `-` | 66 |
| below `-` | blank (code 3) |
| `.` and above | 67 |

`VisString` control codes in string data:

| Code | Meaning |
|---:|---|
| 0 | Newline. |
| 1 | Set color; followed by a `0x00RRGGBB` word. |
| 2 | Restore color. |
| 3 | Blank/space. |

`VisString_CtorCapacity` (`0x000ddee8`) and its true duplicate at `0x000dde70` fill the requested
length with blank code 3, not zero or newline. Native `VisString_Clear` (`0x000de39c`, duplicate
`0x000de340`) frees storage but leaves stale length/capacity fields; `VisString_SetString`
(`0x000e19b0`) directly stores the supplied buffer pointer and length without copying characters.
Portable `std::vector` ownership deliberately copies SetString input and fully resets Clear rather
than reproducing dangling pointers or stale-state reuse. Valid capacity construction retains the
native code-3 contents.

The punctuation tail observed by the older parser notes (and `Tools/sbn.py`) is `67 = …`, `69 = ?`,
`70 = '`, `71 = !`; other unassigned codes render as blank. The ARM mapping above is simpler than
that table: it sends every character from `.` upward to code 67.

## Recovered parser and loader entry points

| Address | Symbol | Recovered behavior |
|---:|---|---|
| `0x000dd370` | `ParseSbnFontData` | Parses `system.sbn` local glyphs and string table. |
| `0x000dd5ac` | `ParseBaseFontData` | Parses `basefont.sbn`; adds 2 to `maxHeight` for languages other than 2. |
| `0x000defdc` | `LoadBaseFontResource` | Loads the base font resource. |
| `0x000df514` | `LoadSbnFontResource` | Loads an SBN font/string resource from the active FilePak. |
| `0x000df2c0` | `StringManager_LoadSbnFontFromFile` | Uncalled in this binary; loads the same layout through standalone `s3dIO` file access. |
| `0x000de3f8` | `VisString_AppendText` | Maps input characters to glyph codes per the table above. |
| `0x000de72c` | `VisString_AppendNumber` | Appends decimal digit codes. |
| `0x000e11a4` | `StringManager_DrawChar` | Draws one glyph into the framebuffer. |

## Glyph drawing

`StringManager_DrawChar` (`0x000e11a4`) treats glyph data as packed row-major bits, least-significant bit
first within each byte. A set bit writes `color | 0x7fff0000` into the 32-bit RGB565/depth framebuffer,
with clipping against `StringManager+0x20` target pixels, `+0x24` `targetWidth`, and `+0x28` `targetHeight`.
Point anchors use mask `0x02` for right, `0x04` for horizontal center, `0x20` for bottom, and `0x40` for
vertical center.

`StringManager_DrawChar` does not mutate its `point` argument (`0xe11a4`–`0xe11e8`). For negative glyph
`x`/`y` origins, native pre-adjusts its row pointer and bit offset (`0xe12c8`–`0xe1380`) before its inner
loop (`0xe13d0`–`0xe1448`), which can emit a small number of left-edge spill pixels for glyphs starting
left of x=0; portable `DrawChar` instead clips each pixel with `targetX < 0` / `targetY < 0`. This is a
`DrawChar` negative-origin boundary, separate from `StringManager` cursor advance: point-draw cursor
traces are identical either way.

## Point text drawing

`StringManager_DrawStringAtPoint` (`0x000e0ed4`) and `StringManager_DrawStringAtPointByIndex`
(`0x000dffcc`) take `S3dPoint* point` as the fifth argument (stack `[sp]` on entry). The ByIndex wrapper
resolves `StringManager_GetString` and forwards the caller's `S3dPoint*` unchanged at `0xe0010`–`0xe0014`.
`StringManager_DrawStringAtPoint` mutates the caller's point **in place**; it never writes back to a
rectangle because rectangles use a local point copy instead.

1. `StringManager_ApplyPointAnchor` (`0x000e14e0`, called at `0xe0f64`) adjusts `point` before drawing:
   - Skip leading code-3 words to find `start` (`0xe1524`–`0xe154c`); native scan is unbounded, portable
     bounds it at `text->GetLength()` as a host safety guard.
   - Horizontal, exclusive precedence: mask `0x04` sets `point->x -= CountTextWidth(text, start) asr 1`
     (`0xe158c` signed arithmetic shift); else mask `0x02` sets `point->x -= CountTextWidth`. Masks `0x01`
     and `0x10` are not read here, so anchors such as `0x41` and `0x11` apply no horizontal pre-shift.
   - Vertical, exclusive precedence: mask `0x40` sets `point->y -= Font_GetMaxHeight >> 1` (`0xe1614`);
     else mask `0x20` sets `point->y -= Font_GetMaxHeight` (`0xdc57c` reads `font+0x14`, 17 for language 0).
   - `point->y` remains anchor-adjusted after `StringManager_DrawStringAtPoint` returns. Callers that
     chain draws at one baseline restore y themselves (for example `Scene_DrawAuthorization` restores
     saved y at `0x307a8`, `0x30840`, `0x308b0` and adds 4 to the advanced `x` at `0x30848`–`0x30850` and
     `0x308b8`–`0x308c0`). `GameUIDlg_RenderDialog` dual text uses anchor `0x11` (no x or y pre-shift),
     so y is already unchanged and it only adds 8 to the advanced `x` (`0x5e960`–`0x5e968`).
2. The code loop (`0xe0f68`–`0xe1198`) updates `*point` and colors as follows. Color is a 16-bit RGB565
   value; code-1 payload words are `0x00RRGGBB` packed through `PackRgb565Void` (`0x61d0c`).

| Code | Native point-draw behavior | Advance |
|---:|---|---|
| 0 | No draw (`0xe0fa8`–`0xe0fb0` jumps to loop step `0xe118c`). | No `point->x` advance. |
| 1 | Save current color into the single saved-color slot (`[r11-0x3c]`, memcpy at `0xe0fe8`), then pack next code `0x00RRGGBB` into current color (`0xe1048`). The slot starts as the initial `color` (`0xe0f50`) and is overwritten on every code 1 — it is one slot, not a stack. | None. |
| 2 | Restore current color from the saved-color slot (`0xe106c`–`0xe1080`), so after two color changes code 2 returns to the second-to-last color rather than the initial color. | None. |
| 3 | Blank/space: no glyph draw; add `Font_GetCharWidth(3)` to `point->x` (`0xe10a0`–`0xe10c0`). | Advances by space width. |
| >=4 | `StringManager_DrawChar` at `0xe1138`, then add `Font_GetCharWidth(code)` to `point->x` (`0xe113c`–`0xe116c`). Advance also runs after the last character. | Advances by glyph width. |

After code 3 or code `>=4` advances, native returns early when `targetWidth` (`this+0x24`) is less than
`point->x` (`0xe10c4`–`0xe10dc` and `0xe1170`–`0xe1188`); the early return still leaves the advanced
cursor in `*point`. Leading blanks therefore affect `point->x` during drawing even though
`ApplyPointAnchor` excluded them from the anchor width measurement.

A320 MIPS `0x80a756e0` independently confirms the same model: it stores advanced x back through the
caller's point pointer at `0x80a75888`–`0x80a75890`, checks `targetWidth` after advancing
(`0x80a75894`–`0x80a7589c`), and uses saved-current color on code 1 (`0x80a75780` `move s7,s4`) and restore
on code 2 (`0x80a757d0` delay-slot `move s4,s7`), with anchor helper `0x80a75b8c`.

Sibling rectangle/range loops (`DrawStringInRect` `0x000e0804`, `DrawStringInRectWithAnchorByIndex`
`0x000e00dc`, `DrawStringRangeInRectByIndex` `0x000df828`) also save current color on code 1 and restore
that slot on code 2 (for example `0xdfa9c`–`0xdfaac` and `0xdfb28`), advance lines by `Font_GetMaxHeight`,
copy the rect into a local point, and never write back to the caller's `S3dRect`. `ApplyRectAnchor`
(`0x000e1668`) writes only `point.x`: mask `0x04` centers with `left + ((right - left) >> 1) - (width >> 1)`
and mask `0x02` right-aligns with `right - width`, using `CountTextWidthRange(text, start, start +
CountCodesOnWidth(text, start, rectWidth))` (`0xe1700`–`0xe1724`). Plain/anchored rectangle drawing stops
when `rect.bottom < newY` (`ble` continues at `0xe04b0`/`0xe07f8`); range drawing stops on
`rect.bottom <= newY` and ignores `endLine` outside language 2.

## Dialog text caller geometry

Native caller geometry below uses `StringManager` draw rules from the preceding sections. Addresses
are `out.bin` offsets in `GameUIDlg_RenderDialog` (`0x0005e570`) unless noted; parity row is
[P17-U04](../status/parity/P17.md#p17-u04) and dialog behavior overview is
[`symbian3rd_gameui.md`](../game/symbian3rd_gameui.md#dialogs).

Resource/font bindings (verified via `GameUIDlg_Initialize` literals `0x557d8`–`0x558d0`, font loaders
in `GameEngine_Init` `0x6ee0c`/`0x6ef2c`/`0x6ef60`, and `Scene_BindLoadedGameState` `0x2bf5c`–`0x2bf68`):

- Texture slots: `+0x324` = `juqing_01` (`UiStoryEvent`, 320×42), `+0x328` = `juqing_02` (`UiStoryChoice`,
  320×56), `+0x32c` = `juqing_03` (`UiStoryTimed`, 320×42), `+0x330` = `touxiang_02` (`UiPortrait`,
  35×39). These match portable `LoadResources` names for `UiStoryEvent`/`UiStoryChoice`/`UiStoryTimed`/
  `UiPortrait`. `nPortraitTextWidth` (`+0x3c4`) = `W - portraitWidth - 16` and `nSimpleTextWidth`
  (`+0x3c8`) = `W - 16` (`0x56124`–`0x5616c`), matching portable getters.
- `pBaseFont` (`GameUIDlg+0x388`, struct field at byte 904) is `*(GameEngine+0xca38)` = `baseFont`
  (`basefont.sbn` loaded in `GameEngine_Init` at `0x6ee0c` plus per-day `dayN.sbn` via `Scene_LoadDay`
  `0x2c500`; portable `GetBaseFont()`). The second manager `*(GameEngine+0xca3c)` = `secondaryFont`
  (`basefont.sbn` at `0x6ef2c` plus `system.sbn` at `0x6ef60`/`0x6ef80`; portable `GetSecondaryFont()`).

Per-branch native draw parameters and geometry (`W`/`H` are 320/240, with 320×240 values in parentheses
using shipped textures):

| Branch / call site | Manager, color, anchor, mode | Native rectangle or point geometry |
|---|---|---|
| Kind 0 range (`0x5e5e4`–`0x5e758`, call `0xdf828` at `0x5e758`) | `pBaseFont`, `PackRgb565(255,255,255)` = `0xffff`, no anchor arg, `start = nDialogTextLine` (`+0x360`), `end = start + 1` | Rect `r11-0x34`: `left` init **0** (`0x5e5e4`), then `GetTextureWidth` on portrait `+0x330` (`0x5e6ac`) added at `0x5e6b4` and `+8` at `0x5e6b8` → net `left = portraitW + 8` (43); `right = left + [this+0x3c4]` (`0x5e6c4`–`0x5e6d0`) = `left + 269` = 312 (`W-8`); `top = (H - height(juqing_01)) + 8` (206), `bottom = H - 8` (232). Blits background at `(0, H-bgH)` and portrait at `(3, H-portraitH)` (`0x5e654`, `0x5e69c`). |
| Kind 3 / default 4 range (`0x5f1b4`, `0x5f370`) | `pBaseFont`, `0xffff`, `start`/`end` same as kind 0 | Rect `r11-0x6c`: `left` init `0` (`0x5f09c`/`0x5f258`) then `+= 8` (`0x5f110`/`0x5f2d0`) → net `8`; `right = left + [this+0x3c8]` (`nSimpleTextWidth`); `top = (H - height(juqing_01)) + 8`, `bottom = H - 8`. |
| Kind 2 range (`0x5ef6c`–`0x5f084`) | `pBaseFont`, `PackRgb565(249,231,0)` (`0x5f01c`–`0x5f028`), `start`/`end` same | Rect `r11-0x6c`: net `left = 8`, `right = 8 + [this+0x3c8]`, `top = (H - height(slot +0x32c juqing_03)) + 8`, `bottom = H - 8`. |
| Kind 1 common (`0x5e7c4`–`0x5e848`) | `0xdf828`/`0xdffcc`/`0xe00dc` manager per branch below | Blits `apStoryTextures[1]` (`+0x328` `juqing_02` h56) at `(0, H - choiceH)` (`0x5e7d8`–`0x5e808`), but sets dual-text point `y` (`[r11-0x38]`) from `GetTextureHeight` on `+0x324` (`juqing_01` h42) at `0x5e830`–`0x5e848`: `pointY = (H - juqing_01.height) + 5` (= **203**). |
| Kind 1 single (`secondary == -1`, `0x5e9cc`–`0x5ea90`, `0xe00dc` at `0x5ea90`) | `pBaseFont` (`0x5ea80`), `0xffff`, rect anchor `4` | Rect `r11-0x5c` (`[sp]` at `0x5ea58`): `left = 0x10` (16), `right = W - 0x10` (`0x5e9dc`–`0x5e9f0`), `top = (H - GetHeight([this+0x328] juqing_02)) + 3` (`0x5e9f4`–`0x5ea14`, =187), `bottom = top + (GetHeight(juqing_02) asr 1)` (`0x5ea18`–`0x5ea34`, =187+28=215). At lang-0 `Font_GetMaxHeight` = 17, wrap checks continue while `newY <= bottom` and hit `newY` 204 then 221, so bottom 205 vs 215 clips identically. |
| Kind 1 dual (`secondary != -1`, `0x5e85c`–`0x5e9c4`) | Secondary `+0x35c`: `GetString`/`CountTextWidth`/`0xdffcc` all on `*(pGameEngine+0xca3c)` (`0x5e878`/`0x5e89c`/`0x5e95c`), `PackRgb565(0,255,0)` green, point anchor `0x11`. Primary `+0x348`: all on `pBaseFont` (`0x5e8b4`/`0x5e8cc`/`0x5e9c4`), `0xffff`, anchor `0x11`. | Initial `point.x = (((W - secW) - titleW) - 8) asr #1` signed arithmetic shift (`0x5e8d4`–`0x5e8f0`, floors toward -inf on negative odd sums); `point.y` = `pointY` (203). `0x11` applies no x or y anchor shift and draw leaves `point.y` unchanged while advancing `point.x`; caller adds `+8` to advanced `point.x` (`0x5e960`–`0x5e968`) and draws primary on that continuing cursor. |
| Options (`0x5eaa0`–`0x5eda0`, point call `0x5eda0`) | `0xdffcc` on `pBaseFont` (`0x5ed90`), white `0xffff`, anchor `0x14` = 20 (`0x5ed9c`) | `point.y = H - GetTextHeight(pBaseFont) - 6` (`0x5eab0`); `quarter = (W-20) asr 2` (`0x5eac0`), `base = (quarter >> 1) + 10` (`0x5eacc`–`0x5ead4`); position table for counts 1/2/3/other matches portable. Highlight rect (`0x5ec2c`–`0x5ed28`): `top = y-1`, `left = posX-1-(w asr 1)`, `right = left+w`, `bottom = top + textHeight - 1` = `y + textHeight - 2` (null option `w=0x32` and `bottom = top+0x11`), color `PackRgb565(0,155,218)` = RGB565 `0x4db` (same as `(0,155,219)`). |

Portable `GameUiController::RenderDialog` and `GameUIDlg::SetDialogString` follow these native branches
after text-layout correction (kind-0 `left` assigned `portraitWidth + 8` rather than accumulated onto
8; kind-1 single explicit rect; dual `GetSecondaryFont()` vs `GetBaseFont()` split, `juqing_01`
`pointY`, signed `>> 1` centering, shared mutable point). Host safety differences retained: null texture
pointers keep portable fallback rect/height values where native dereferences loaded textures directly;
`SetDialogString` guards indices other than 0..4 where native overwrites subsequent fields. Remaining
unpatched minor host difference: null option string highlight bottom uses portable height formula
rather than native fixed `top+0x11` box, only when an option `GetString` returns null.

## Soft2D SDK correlation

`Font_CountCodesOnWidth` (`0x000dd828`) uses unsigned start/length guards. Language 2 accumulates
whole blank-delimited words and removes the last word after overflow. Other languages skip the
code-1 payload and code 2, return `position-start+1` at line-break code 0, and otherwise return
`position-start-1`; that trailing subtraction is original behavior. `Font_CountLines`
(`0x000ddb04`) repeatedly consumes nonzero width-fitting results. Width-range summation clamps its
end to the text length and skips code 1 plus its payload. These loops and
`StringManager_DrawStringRangeInRectByIndex` (`0x000df828`) were re-read against ARM and match the
portable guards, range limits, color controls, and bottom clipping; null/invalid host inputs remain
checked safety boundaries.

The S2D `Font` accessors use the same 12-byte glyph records (width at +0, height at +4, data at +8)
and the same character-code mapping. Soft3D adds a `0x14`-byte `s3dBase`/`s3dIO` prefix to the
`Font` and `StringManager` layouts. The constructor at `0x000de9ec` is `StringManager_Ctor`, not
`BaseFont_ctor`; `Font_Ctor` is at `0x000dc7f8`. See `../analysis/s2dsdk_correlation.md` for offsets
and accessor addresses.

The initial handedness labels are STX palette images, not SBN text. See `sdt_format.md` for their
state-table records.

## Portable implementation and safety

`Font.*` owns parsing and drawing. Native base loading returns Boolean success; portable
`StringManager::LoadBaseFont` is a checked `result` adapter with input-size validation, not a native ABI
claim. Archive and standalone-file loading share `StringManager::ParseSbnFont`.

`StringManager::DrawString` point overloads come in `Point&` and `Point&&` forms for both string-index and
`VisString*` input (`src/soft3d/Font.hpp`, `src/soft3d/Font.cpp`). The `Point&` overloads propagate
`ApplyAnchor` and per-character cursor advances to the caller, matching native `S3dPoint*` mutation and
the saved-current color slot on codes 1/2. `Point&&` overloads delegate to the `Point&` overload and
discard the final cursor, matching callers that pass temporary points and never read the cursor back.
Because `Rect` has default member initializers, keeping only `Point&` would silently bind bare `{x, y}` to
a `Rect` overload; `Point&` plus `Point&&` instead makes bare `{x, y}` a compile-time ambiguity, so point
temporaries use explicit `Point{...}` and rectangle calls use four-element braces or `Rect`.

`StringManager` keeps native valid-input point-loop pixels and advances: `GetCharWidth` returns 0 for code
0 and `DrawChar` skips codes `<=3`, so the shared advance branch matches native code 0 and code 3 cursor
movement. Host safety guards remain on trailing code 1 (`index + 1 < GetLength()`) and the leading-blank
scan in `ApplyAnchor`. Native `DrawChar` negative-origin spill pixels described above are clipped by
portable `DrawChar`.
## Verification

Verification: [`test_font.cpp`](../../Reversed_Game/tests/test_font.cpp); native evidence and dispositions: [P16](../status/parity/P16.md); current matrix: [recorded baseline](../status/human_validation.md#recorded-reproduction-baseline).

## Parity native behavior

These scoped native-behavior records belong to the parity rows in `../status/parity/P16.md`. Dispositions and tests are not repeated here.

| ID | Scoped native behavior and branches |
|---|---|
| <a id="p16-a06"></a>**P16-A06** | Requested length is filled with code 3 (blank), not zero/newline. |
| <a id="p16-a07"></a>**P16-A07** | Independent instruction read confirms the same blank-code-3 construction; it is a true duplicate, not a divergent variant. |
| <a id="p16-a08"></a>**P16-A08** | Native frees storage but leaves stale length/capacity. |
| <a id="p16-a09"></a>**P16-A09** | True duplicate of native free-with-stale-metadata behavior. |
| <a id="p16-a10"></a>**P16-A10** | Native directly stores supplied buffer pointer/length; no character copy. |
| <a id="p16-a18"></a>**P16-A18** | Unsigned start/end guards, code-1 payload and code-2/0/3 handling match. Non-English width fitting returns position-start-1 on ordinary exit and +1 on code0. Language2 uses whole blank-delimited words and reverts the last word on overflow. Range uses end>start when end>=0, native line accounting and bottom clipping; non-language2 branch ignores the end counter. |
| <a id="p16-a21"></a>**P16-A21** | `StringManager_DrawStringAtPoint` (`0xe0ed4`), `StringManager_DrawStringAtPointByIndex` (`0xdffcc`) and `StringManager_ApplyPointAnchor` (`0xe14e0`): mutable `S3dPoint*` (fifth arg stack `[sp]`) receives anchor offsets and in-place cursor advances (codes 3 and >=4; code 0 no-op); `point.y` left anchor-adjusted on return; code 1 saves current color into single slot before applying packed `0x00RRGGBB`, code 2 restores slot (initial color seeded at entry); early return when `targetWidth < point->x` after advance keeps advanced cursor. ByIndex forwards same `S3dPoint*` unchanged (`0xe0010`–`0xe0014`). Callers chaining from mutated cursor: `Scene_DrawAuthorization` state 2 and `GameUIDlg_RenderDialog` dual text (latter also mixes `secondaryFont` for secondary ID with `baseFont` for primary and `asr #1` centering). A320 `0x80a756e0` corroborates point mutation and color slot. |
