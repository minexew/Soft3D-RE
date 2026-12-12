# Persistent portable parity ledger

**Covers:** resumable session pointer and latest verified parity state.
**Read when:** resuming a correctness pass; canonical findings remain in `parity/` scope files.

## Current position

- **Phase B / Session 20 (P20): scoped audit complete.** Twenty-six rows classify seven corrections,
  nine matched groups, seven intentional portable safety differences and three unresolved native
  integration/runtime items. All 100 scanline selectors and all six presentation effects have directed
  native-derived coverage.
- Canonical entries, native instruction evidence, root causes and safety boundaries:
  [`parity/P20.md`](parity/P20.md).
- All-scope routing and open items: [`parity/INDEX.md`](parity/INDEX.md).
- Fresh validation matrix: [`human_validation.md`](human_validation.md#recorded-reproduction-baseline).
- Next roadmap scope: **Phase B / Session 21 (P21)** — audio, license policy and platform services.
  P20-B08/B09, P20-C08 and the frame-181 lamp capture remain indexed as open rendering work; P16's
  independently pending scopes also remain separate.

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
  [P04-S15](parity/P04.md#p04-s15), bookmarked UNVERIFIED at native `0x000afce8`. Next capture its
  Symbian/imported-runtime result; the portable guard is not evidence of native behavior.

No whole-game parity, original-emulator frame sweep or human continuous completion is implied by this
scoped closure. See P19's coverage statement and residual actions before selecting dependent work.
