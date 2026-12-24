# B06 part 1 ARM/A320 presentation validation report (25 rows)

## Scope and evidence

All manifest pairs were checked against cached native ARM/A320 instructions using the established worksheet and all twelve MIPS gates. No new decompile round trips were required (zero per pair, limit three). Inline/raw identities remain comment-only; no functions were created.

No Ghidra program, active documentation, portable source, or shared-ledger edits were made. Every verdict has `owner=A3`, `status=validated`, and `actions_applied=[]`.

## Counts

| Result | Count |
|---|---:|
| Validated rows | 25 |
| SAME | 12 |
| DELTA | 10 |
| REWRITE | 3 |
| UNRESOLVED | 0 |
| Correspondence CONFIRMED | 25 |
| Direction `n/a` / `unknown` | 12 / 13 |
| Portable impact `none` / `version-delta` | 12 / 13 |
| ARM-document claims CONFIRMED | 25 |

## Validated findings

| ID | Class | Finding |
|---|---|---|
| XBB-474 | SAME | RunFrame binds the back buffer then runs conditional PreUpdate, UpdateFrame, conditional SubmitRenderables, conditional PrepareRender, RenderFrame, conditional PostUpdate, nonnull-audio Update, video Update, input Update and LimitFrameRate. It has no null-back-buffer or video-status early return. |
| XBB-475 | SAME | UpdateFrame clears seven render queues then calls Engine_SuspendEmpty and dispatches virtual Update at vtable+0x2c. It is a direct nonvirtual helper, not a vtable slot. |
| XBB-476 | SAME | RenderFrame calls ResumeEmpty, sorts queues 0,1,3,4,5,6, renders scene then overlay, dispatches PostRender +0x38, conditionally presents, then calls DrawFPS +0x3c. GameEngine's DrawFPS override 0x80a9fa8c is empty, producing no output. |
| XBB-477 | SAME | Renderer Present loads the embedded Raster and tail-calls Raster_Present with no additional state or guard. |
| XBB-478 | SAME | Raster Present gets pixels from currentTexture and invokes activeShader through vtable+0x08 with source pixels and backBuffer, without active-shader/texture/pixel/back-buffer null guards. |
| XBB-479 | DELTA | SelectShader gives a nonnull custom shader directly to active, otherwise selects FogShader when fog is enabled and BasicShader otherwise, then calls SetEnabled with persistent orientation +0x3288. A320's callee ignores that argument and stores zero instead of ARM's zero-to-one normalization. |
| XBB-480 | DELTA | SetFogEnabled stores fogEnabled and selects BasicShader for zero or FogShader for nonzero, then reapplies orientation through the setter. A320 writes enabled=0 rather than ARM's zero-to-one normalization. |
| XBB-481 | DELTA | SetShaderEnabled stores supplied orientation at +0x3288 and calls active-shader SetEnabled. A320's setter ignores that value and stores enabled=0; ARM writes the argument then maps zero to one and retains nonzero. |
| XBB-482 | SAME | Engine_Start acts only when running==0: starts video, acquires/binds back buffer, binds ScreenBlitter to current texture, sets running=1, clears input and emits the platform timer event. Platform lifecycle internals remain A4 scope. |
| XBB-483 | SAME | Engine_Suspend acts only when running!=0: stops video, pauses audio only when nonnull, clears running and emits the platform event. Engine and GameEngine place this body at vtable+0x1c. |
| XBB-484 | DELTA | A320 Engine_Resume has no running!=0 branch and starts video unconditionally, then rebinds back buffer/blitter, sets running=1 and resumes audio. ARM instead acts only when running!=0. |
| XBB-485 | SAME | StartGameEngineTimer logs target rate, stores targetFps at +0x14 and unsigned 1000000/targetFps at +0x1c. Target 17 yields 58823 microseconds. Target zero reaches external division behavior, which remains UNVERIFIED. |
| XBB-486 | SAME | LimitFrameRate stores current tick, computes wrapped elapsed=current-previous, skips sleep for signed-negative elapsed, compares unsigned elapsed with interval, sleeps only the remainder, then refreshes previous tick. |
| XBB-487 | DELTA | BasicShader construction installs vtable, obtains width/height/aspect from descriptor and sets enabled=0 on A320 rather than enabled=1 on ARM. The 0x14-byte base retains aspect ratio. Independent duplicate 0x80a21810 is instruction-identical. |
| XBB-488 | DELTA | BasicShader_SetEnabled on A320 is a single sw zero,+0x10 body that ignores its argument. ARM writes the argument then normalizes zero to one and retains nonzero. |
| XBB-489 | REWRITE | A320 BasicShader_Render computes width*height then linearly loads each 32-bit source and stores its low RGB565 halfword to 16-bit destination. It has no enabled/orientation test or RGB expansion. ARM expands 0x00RRGGBB and uses enabled-one versus other orientation traversals. |
| XBB-490 | DELTA | FogShader construction calls BasicShader then installs Fog vtable, clears attenuation/color pointers, sets range start=0x10000/end=0x8c0000, allocates 0x20000 color bytes and builds attenuation then colors. A320 inherits BasicShader enabled=0 instead of ARM's one. Independent duplicate 0x80a2187c repeats the body. |
| XBB-491 | SAME | BuildAttenuationTable derives full-fog/start reciprocal depths from end-start, clamps full depth to 0xffff, and only for positive count frees old attenuation, allocates round-up-four bytes and stores clamped attenuation bytes. Nonpositive count preserves old storage. External reciprocal zero-divisor behavior remains UNVERIFIED. |
| XBB-492 | SAME | BuildColorTable generates all 16^4 RGB565 entries with four nested 0..15 loops, packs weighted colors and writes two bytes at ((intensity<<12)|(r<<8)|(g<<4)|b)*2 into the 0x20000 allocation. Claims use generation instructions rather than runtime hashes. |
| XBB-493 | REWRITE | A320 FogShader_Render applies depth zero/full-fog/start tests and attenuation/color-table lookup, then stores linear RGB565 halfwords. It has no orientation or 0x00RRGGBB expansion. ARM retains/fogs source colors then applies Basic expansion and two orientation traversals. |
| XBB-494 | DELTA | MotionBlurShader construction calls BasicShader, installs vtable and allocates width*height*4 history at +0x14 without initializing resetHistory +0x18 or history. A320 inherits enabled=0 instead of ARM's one. Initial history remains indeterminate until reset is established. |
| XBB-495 | DELTA | The independent MotionBlurShader duplicate repeats base/vtable/history allocation and lack of reset/history initialization, with no direct callers. A320 inherits enabled=0 rather than ARM's one. |
| XBB-496 | SAME | MotionBlurShader_ResetHistory sets resetHistory +0x18 to one so the next active render first copies destination into history. It does not access the history pointer directly. |
| XBB-497 | REWRITE | A320 MotionBlurShader_Render computes current/4 + previous*7/8 per channel, clamps at 255, writes expanded 0x00RRGGBB history and linear RGB565 destination, and never reads resetHistory. ARM first copies destination into history when reset is requested and then applies the same blend and oriented output. |
| XBB-498 | DELTA | GrayShader construction in Scene_Ctor calls BasicShader then installs Gray vtable 0x80ae55c0 and adds no other fields. A320 base enabled=0 rather than ARM's one. |

## Scope boundaries and verification

External zero-divisor behavior, allocation failure, invalid memory and malformed dimensions remain UNVERIFIED and were not converted into semantic deltas. A4 retains LCD/VID/OS/input/timing mappings; those platform bodies are not reclassified as core render rewrites. State/Creature and later blitter descriptor scopes remain outside this manifest.

The audit checks ordered manifest IDs and addresses, exact ordered 15-field rows, owner/status/empty actions, all evidence paths, class/confidence/direction/impact/document counts, worksheets, all twelve MIPS gates per row, zero new decompile rounds, duplicate and inline/raw identities, and dual instruction evidence for every DELTA/REWRITE row. All checks pass.

Outputs:

- `.agent_work/outbox/A3/B06_part1_verdicts.jsonl`
- `.agent_work/outbox/A3/B06_part1_doc_verdicts.jsonl`
- `.agent_work/outbox/A3/B06_part1_worksheets/` (25 JSON files)
- `.agent_work/outbox/A3/B06_part1_report.md`
