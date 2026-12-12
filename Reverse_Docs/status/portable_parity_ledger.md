# Persistent portable parity ledger

**Covers:** resumable session pointer and latest verified parity state.
**Read when:** resuming a correctness pass; canonical findings remain in `parity/` scope files.

## Current position

- **Phase B / Session 19 (P19): complete.** P19-A through P19-C are classified at grouped-function
  granularity: 37 rows, comprising 15 corrections, 10 matches and 12 intentional portable safety
  differences.
- Canonical entries, native instruction evidence, root causes, dispositions, systemic sweeps and
  residual actions: [`parity/P19.md`](parity/P19.md).
- All-scope routing and open items: [`parity/INDEX.md`](parity/INDEX.md).
- Fresh validation matrix: [`human_validation.md`](human_validation.md#recorded-reproduction-baseline).
- Next roadmap scope: **Phase B / Session 20 (P20)** — rasterizer, BSP rendering and presentation
  shaders. P16's independently pending scopes remain indexed separately.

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
