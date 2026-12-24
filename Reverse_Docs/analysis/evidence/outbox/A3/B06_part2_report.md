# B06 part 2 ARM/A320 presentation validation report (24 rows)

## Scope and evidence

All manifest pairs were checked against cached native ARM/A320 instructions using the established worksheet and all twelve MIPS gates. No new decompile round trips were required (zero per pair, limit three). Inline/raw identities remain comment-only; no functions were created.

No Ghidra program, active documentation, portable source, or shared-ledger edits were made. Every verdict has `owner=A3`, `status=validated`, and `actions_applied=[]`.

## Counts

| Result | Count |
|---|---:|
| Validated rows | 24 |
| SAME | 11 |
| DELTA | 7 |
| REWRITE | 6 |
| UNRESOLVED | 0 |
| Correspondence CONFIRMED | 24 |
| Direction `n/a` / `unknown` | 11 / 13 |
| Portable impact `none` / `version-delta` | 11 / 13 |
| ARM-document claims CONFIRMED | 24 |

## Validated findings

| ID | Class | Finding |
|---|---|---|
| XBB-499 | REWRITE | A320 GrayShader_Render copies the low RGB565 halfword for depth 0x6fff and 0x7fff bypasses; every other pixel uses b=pixel&0x1f and linearly stores (b<<11)|(b<<3)|b as a 16-bit result. ARM expands both bypass and blue-derived grayscale to oriented 0x00RRGGBB output. |
| XBB-500 | DELTA | FadeShader construction calls BasicShader, installs the Fade vtable, clears frame/frameCount/active/completed and constructs color +0x2c, leaving renderer +0x14, fadeOut +0x28 and mode +0x30 for later binding/start. A320 inherits enabled=0 rather than ARM's one. |
| XBB-501 | DELTA | The independent FadeShader constructor duplicate repeats the primary base/vtable/state/color initialization and has no direct callers. A320 inherits enabled=0 instead of ARM's one and repeats the primary A320 body at 0x80a71064. |
| XBB-502 | SAME | FadeShader_SetRenderer stores the supplied renderer at +0x14 and performs no other access. The A320 operation is inlined in Scene_BindEngineServices immediately after virtual scene initialization, establishing the pointer left indeterminate by construction. |
| XBB-503 | SAME | FadeShader_StartFade stores frameCount, fadeOut, color and mode, clears frame/completed, sets active=1 and unconditionally selects this shader through renderer +0x14. It has no renderer-null or frameCount-zero guard. The standalone A320 body is distinct from the later inlined renderer selection at 0x80a71120 covered by XBB-479. |
| XBB-504 | SAME | FadeShader_IsCompleted returns completed +0x24 normalized to a Boolean, with zero false and every nonzero value true. It neither inspects active nor changes fade state. |
| XBB-505 | SAME | FadeShader_IsActive returns active +0x20 normalized to a Boolean without altering state. A mode-zero terminal render can therefore report active and completed together. |
| XBB-506 | SAME | FadeShader_Complete sets completed=1 and active=0. Only fade-in (fadeOut==0) selects a null custom shader through renderer +0x14 to restore the fog-dependent default; fade-out retains the custom selection although subsequent renders are inactive. |
| XBB-507 | REWRITE | FadeShader_Render preserves inactive return, frame/frameCount transitions, alpha=frame*31/frameCount and fade-in 32-alpha substitution, with normal terminal factors 31/1. Only depth 0x6fff bypasses; alpha<=1 preserves source and alpha>=31 selects target, while 2..30 uses packed interpolation. A320 emits linear RGB565 through endpoint branches rather than ARM's oriented expanded output. |
| XBB-508 | DELTA | InkShader construction builds BasicShader and the secondary base, installs primary/secondary vtables, clears active/completed/engine/previousDestination and constructs timer +0x2c, leaving mode +0x28 uninitialized. A320 inherits enabled=0 rather than ARM's one. |
| XBB-509 | DELTA | The independent InkShader constructor duplicate repeats primary base/secondary/vtable/timer/state initialization, leaves mode uninitialized and has no direct callers. A320 inherits enabled=0 instead of ARM's one. ARM's additional cleanup path remains external unwind behavior. |
| XBB-510 | SAME | InkShader_Reset clears active +0x1c and completed +0x20 only. It does not reenable engine hooks, clear mode or reset previousDestination. |
| XBB-511 | DELTA | StartInk acts only for nonnull engine while inactive: clears completed, stores engine +0x24 and mode +0x28, disables submit then prepare, and sets active=1. ARM additionally stores initialHistory +0x38; A320 omits that store. The reserved third argument remains ignored and the A320 object's inherited enabled field is zero from XBB-508. |
| XBB-512 | SAME | InkShader_StopInk, when engine is nonnull, reenables submit then prepare, sets completed=1 and clears active. It does not alter pre-update/post-update or previousDestination. |
| XBB-513 | REWRITE | InkShader_Render preserves inactive return, per-render completed initialization, mode-selected channel thresholds/ink colors, interior four-neighbor traversal and completion hook behavior. A320 reads the current destination instead of substituting/swapping previous history and writes linear RGB565 neighbors; ARM alternates previous destination history and returns expanded-color neighbors. |
| XBB-514 | SAME | InkShader_IsCompleted returns completed +0x20 normalized to a Boolean and performs no state transition or hook update. Scene_PostUpdate calls the A320 accessor directly. |
| XBB-515 | SAME | InkShader_IsActive returns active +0x1c normalized to a Boolean without altering effect state or engine hooks. Scene_PostUpdate has two direct A320 call sites. |
| XBB-516 | SAME | InkShader_SetEngine establishes engine linkage for timer base +0x2c and secondary base +0x14. Normalizing the base helpers, A320 directly stores the engine at +0x30 and +0x18; it does not write render field +0x24. Secondary-vtable thunk 0x80ae576c subtracts 0x14 and tail-calls this body. |
| XBB-517 | REWRITE | SubtractInk independently subtracts packed ink from blue/green/red and clamps underflow to zero. A320 performs RGB565-channel subtraction and stores a halfword neighbor; ARM returns an expanded 0x00RRGGBB result using blue ink*8, green ink>>3 and red ink>>8. |
| XBB-518 | DELTA | BlindShader construction calls BasicShader, installs the Blind vtable and adds no fields. The A320 operation is inlined into Scene_Ctor and inherits enabled=0 rather than ARM's one. |
| XBB-519 | REWRITE | BlindShader_Render uses scale=1/(height-1), fixed multiplication, integer truncation and explicit eight-bit masking before RGB565 packing. A320 attenuates by Y only and writes linear RGB565; ARM chooses outer Y for orientation one and inner X otherwise while retaining the height-1 denominator and oriented halfword traversal. |
| XBB-520 | DELTA | TwistShader construction calls BasicShader, installs the Twist vtable and sets amplitude=2, offset=0 and velocity=1. The A320 operation is inlined into Scene_Ctor and inherits enabled=0 rather than ARM's one; the three Twist fields match. |
| XBB-521 | REWRITE | TwistShader_Render starts local row step +1 regardless of persistent velocity sign, advances/flips it at amplitude boundaries, clamps sampleX, then advances persistent offset by velocity and flips velocity at either amplitude boundary. A320 stores selected source samples as linear RGB565; ARM expands them to 0x00RRGGBB and follows orientation. |
| XBB-522 | SAME | ScreenBlitter construction of the 0x134-byte object initializes dimensions, target/source/secondary state, transparent flag/mode, scales/color and pixelHigh=0x7fff0000, then installs all 26 two-word descriptors at +0x5c..+0x12b. Active target +0x12c and auxiliary +0x130 remain for SelectMode. Both tables have 26 zero auxiliary words; platform-specific target addresses explain their different raw hashes. |

## Reused XBB-312 Twist expansion verdict

XBB-312 remains the previously validated **DELTA** with `direction=unknown`, `portable_impact=version-delta`, `status=validated`, and `owner=A3`. It is summarized here without a new analysis, verdict, worksheet, or change to the 24-row counts.

ARM `0x000e4990` expands RGB565 as `(pixel & 0xf800) << 8 | (pixel & 0x07e0) << 5 | (pixel & 0x001f) << 3`. A320 `0x80a71a18..0x80a71a1c` loads a 32-bit source entry and stores its low 16 bits unchanged. Inline/raw identity remains comment-only.

Reused evidence:

- `.agent_work/outbox/A3/ABS_verdicts.jsonl`
- `.agent_work/outbox/A3/ABS_worksheets/XBB-312.json`
- `.agent_work/outbox/A3/ABS_report.md`
- `.agent_work/a320/A3_XBB-312_80a71a18.asm.json`
- `.agent_work/outbox/A3/B06_reused_verdicts.jsonl`

## ScreenBlitter standalone body and descriptors

XBB-522 uses the complete 684-byte A320 constructor body at `0x80a0ccec`, containing 171 instructions, rather than treating its eight-byte prefix as the whole body. Both native constructors copy all 26 ordered two-word descriptors, and every auxiliary word is zero.

The raw 208-byte table SHA-256 values are `b52a223551734f178d9906579f3d788c901548e50b5bfa7de76ab7bdb4324de9` on ARM and `b0bec97ffffe0ac48f1b56527186e5b86b0e94fbbb7b0f1ad60647e29d741285` on A320. Their target addresses are platform-specific; after address normalization, the descriptor/auxiliary structure is SAME.


## Scope boundaries and verification

External zero-divisor behavior, allocation failure, invalid memory and malformed dimensions remain UNVERIFIED and were not converted into semantic deltas. A4 retains LCD/VID/OS/input/timing mappings; those platform bodies are not reclassified as core render rewrites. State/Creature and later blitter descriptor scopes remain outside this manifest.

The audit checks ordered manifest IDs and addresses, exact ordered 15-field rows, owner/status/empty actions, all evidence paths, class/confidence/direction/impact/document counts, worksheets, all twelve MIPS gates per row, zero new decompile rounds, duplicate and inline/raw identities, and dual instruction evidence for every DELTA/REWRITE row. All checks pass.

Outputs:

- `.agent_work/outbox/A3/B06_part2_verdicts.jsonl`
- `.agent_work/outbox/A3/B06_part2_doc_verdicts.jsonl`
- `.agent_work/outbox/A3/B06_part2_worksheets/` (24 JSON files)
- `.agent_work/outbox/A3/B06_part2_report.md`
