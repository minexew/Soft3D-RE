# Automated revalidation parity handoffs

Historical snapshot of the active parity ledger at the completion of Phase B. Paths, counts, and
open-item statements are preserved as they were at that point. Current coverage and unresolved rows
are in `../../status/parity/INDEX.md`; current human state is in
`../../status/human_validation.md`.

## Final position

- **Phase B / Session 21 (P21): scoped audit and validation complete.** Thirty-two rows classify
  seven corrections, sixteen matched groups, seven intentional host/safety differences and two
  unresolved extreme/original-device items. P21-A through P21-C are complete.
- Canonical entries, native instruction evidence, root causes and safety boundaries:
  [`../../status/parity/P21.md`](../../status/parity/P21.md). Earlier completed scopes remain indexed in
  [`../../status/parity/INDEX.md`](../../status/parity/INDEX.md).
- Fresh validation matrix: [`../../status/human_validation.md`](../../status/human_validation.md#recorded-reproduction-baseline).
  Default/STDIO/host-math/WAR/ASan-UBSan pass 46/46, core 38/38, applicable English 24/24, and Python
  6/6 SOJ plus 8/8 S3DTEX. P16-A/P16-B and earlier open rows remain separate from P21 closure.
- P20-B08/B09, P20-C08 and the frame-181 lamp capture remain indexed as open rendering work; P16's
  independently pending scopes also remain separate.

## Session 21 P21-C verified state

- Both native debug-console constructor/destructor pairs were independently audited and match within
  each pair despite having no callers. Update grammar, empty-suffix AddItem(0), day/event behavior,
  map bounds/conversion, and black/cursor/red render order match the portable body.
- Failed map selection remains an intentional host guard: native ignores it and proceeds, while
  portable returns false and suppresses the transition. IDs 100/7000 and nonexistent 6999 have
  directed coverage, alongside every cheat family and the default-disabled state.
- Opt-in SceneHost integration, deterministic initial fields and debug-transition cleanup remain
  explicit host additions. Native prototypes, duplicate plates, comments and tags are saved/read back.

## Session 21 P21-A verified state

- Native fade-out uses signed Fixed `0xff010000` (-255), not a positive 64-bit numerator. Portable
  now uses native `FixedDivide` for both fade directions and preserves the wrapped duration product;
  exact fade-out volumes 256,224,0,256,256 pass, including continuation after countdown zero.
- Native non-looping mixer completion writes back the local post-increment position after clearing
  the field. Completed voices report sampleCount and zero-count reports 1, not zero. Portable and
  the former incorrect expectation are corrected; the 400-sample native differential has FNV-1a
  `03c55681` and completed positions 4/4/0/1.
- Native whole-PCM hashes `900e2604` (`ui_selectitem`) and `25cab805` (`7DaysPiano03`) match the
  archive-backed decoder. Direct/shift/zero-volume/zero-count mixing, scheduler displacement,
  distance thresholds, explicit-stop loop retention, environment order and the 90/45/0 recovery
  cycle are classified. No additional completion-zero consumer survived the systemic sweep.
- Ghidra's false 8-byte `UpdateSoundInstanceVolume` and offcut fragment were replaced by one full
  80-byte body with 20 instructions, prototype, comments and tags, all read back and saved.
- P21-A13 remains UNVERIFIED for INT32_MAX distance normalization: native stays in its threshold
  loop after one million instructions. Ordinary/threshold/INT32_MIN cases match; no result is claimed.

## Session 21 P21-B verified state

- Native writes a 248-byte `7days.bin` record after local authorization success and failure-screen
  exit, then reloads it during startup. Portable omitted all three save triggers and the reader;
  fresh-engine Day-2 authorization/save/load now passes without OfflineAuthorized.
- Native ARM/DES writer output has FNV-1a `bd86df91` for the directed fixture. Native reader restores
  words 0–8 and rejects a corrupted schedule digest without mutation. Portable matches the fixture,
  digest order, truncation/identity rejection and real continuation.
- Session reset retains the session schedule; request MD5 uses the first raw 256-byte identity
  buffer. Code-101 registration payload creation accepts zero-length data once and is suppressed by
  an existing payload. Portable corrected all three behaviors; 14 native MD5 boundary vectors pass.
- Replay now captures/restores `7days.bin` with an eight-file allowlist. Systemic sweep found no
  additional session-schedule resets, payload handlers, identity adapters, or persistence allowlists.
- Ghidra corrections were saved/read back with no unsaved changes. Original-phone descriptors and a
  real record remain UNVERIFIED at P21-B11; the maintainer's original-profile retest remains pending.

## Session 20 P20-C verified state

- Native Ink thresholds are mode 1 red, mode 2 blue and mode 3 green at 255. Portable and the former
  inaccurate test swapped mode 1/2; nine native RGB-excess cases now verify exact completion and
  neighbor colors for every mode.
- MotionBlur, Gray and Fade native matrices match both orientations; Blind and Twist native words/
  persistent state also match. Existing terminal, history, reset, wrap and Ghost-amplitude tests pass.
- Native constructor-indeterminate fields, invalid dimensions and null bindings remain explicit host
  safety boundaries. Zero-count Fade still reaches imported `__aeabi_idivmod`; P20-C08 records the
  Symbian capture/recovery action and bookmark at `0x000e3584`.
- Ghidra P20-C corrections replaced the stale Ink plate, added exact threshold comments, updated three
  signatures, tagged scoped duplicates/effects and saved/read back with no unsaved changes.
- Default/core/STDIO/host-math/WAR/English suites and P20 ASan/UBSan suites pass on the final source;
  the complete fresh matrix and unrelated sanitizer failures are recorded in `human_validation.md`.

## Session 20 P20-B verified state

- Textured faces without lightmaps now follow both native null branches: absent global data emits
  palette zero; a missing face block with global data emits brightest palette 31. Additional styles
  stop at the first zero instead of processing later entries.
- BSP direction, depth and lightmap-ray expressions now use native single-shift accumulation. The
  directed sheared-view case distinguishes native depth16 `0x92f9` from old per-product `0x92f8`.
- Native Unicorn lightmap blocks verify decreasing/mixed/uniform hashes `94271669`, `998c39c0` and
  `7f1ccac5`. Blood splats and ordinary PVS/traversal match over valid inputs; malformed accesses
  remain explicit safety boundaries.
- All 152 shipped SBPs were cross-checked: every PVS directory is valid, all 34,761 textured faces
  have lightmaps, and no additional-style gaps occur. New null/gap tests therefore own synthetic cases.
- Ghidra P20-B plates, five prototypes, `session20` tags and two UNVERIFIED bookmarks were saved and
  read back with no unsaved changes.
- P20-B08 dynamic-light face masks/cache contributions remain UNVERIFIED; next run a one-face/
  one-light native harness. P20-B09 fog's fifth clip plane remains UNVERIFIED; next capture all six
  native clip planes and the first divergent node. Neither was guess-patched.

## Session 20 P20-A verified state

- Texture enablement is independent of the texture pointer. Native construction disables it;
  `Raster_SetTexture` does not set it, and renderer preparation derives it from UV availability plus
  a nonnull texture. Portable direct/routed paths now preserve that distinction.
- Flat detail selectors 4/29/54/79 alias native flat 50/50 bodies. Selector 85's signed depth test and
  conditional palette-index OR are reproduced, including its nonpositive-intensity raw-texel palette
  quirk. Generic negative-intensity out-of-range palette reads remain an explicit safety boundary.
- `TestNativeSelectorPixels` checks exact native-derived words for every descriptor plus transparent,
  detail-alpha and depth boundaries. The base native/portable differential has zero mismatches.
- Ghidra P20-A plates, table comments, six prototypes, an UNVERIFIED frame-181 bookmark and `session20`
  tags were saved and read back; change token reports no unsaved changes.
- The original-versus-portable frame-181 lamp size/height mismatch remains UNVERIFIED. Next capture
  the original frame and compare its first differing projected vertex, clip mask and emitted span.

## Session 19 verified state

- Object visibility/queue mode is independent of render callback selection. Missing-model failure
  clears the model; successful same-count reload retains native material, pause and secondary-bound
  state. Raw animation loop/pause words, null-conditional time and wrapping endpoint behavior match
  the native instruction stream and Unicorn boundary execution.
- Normal rendering preserves the final material's depth-write state. Runtime material blend/depth
  ownership, stream-specific far planes, both stream-index shifts and invalid-stream-palette culling
  now follow their native paths.
- Projection and camera depth use native per-product truncation. Sprite submission uses only
  view-projection homogeneous W and ignores the model matrix. Native renderer defaults and empty
  vertex-buffer count initialization are restored.
- STX parsing, Texture resize/reset/load, TextureTarget tiling, render queues, Lensflare, Billboards,
  FakeShadow and GunFire retain their verified valid-input behavior and explicit host safety guards.
  No valid-input P19-B texture correction was needed.
- Ghidra corrections include `VisUnit_GetDepthBias`, `Texture_GetFixedWidth/Height`,
  `ScreenDescriptor_GetAspectRatio` and `Renderer_SetLightParameters`; scoped names, prototypes,
  comments and `session19` tags were saved and read back with no unsaved changes.
- The shifted-zero-divisor case remains canonical
  [P04-S15](../../status/parity/P04.md#p04-s15), bookmarked UNVERIFIED at native `0x000afce8`. Next capture its
  Symbian/imported-runtime result; the portable guard is not evidence of native behavior.

No whole-game parity, original-emulator frame sweep or human continuous completion is implied by this
scoped closure. See P19's coverage statement and residual actions before selecting dependent work.
