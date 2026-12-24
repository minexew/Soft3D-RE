# B06 ARM/A320 ScreenBlitter validation report (13 rows)

## Scope and evidence

All 13 manifest pairs were checked against cached native ARM/A320 instructions using the established worksheet and all twelve MIPS gates. No forced decompile round trips were required (zero per pair, limit three). Raw descriptor bodies and the inline secondary-alpha helper remain comment-only; no functions were created.

No Ghidra program, active documentation, portable source, or shared-ledger edits were made. Every verdict has `owner=A3`, `status=validated`, and `actions_applied=[]`.

## Counts

| Result | Count |
|---|---:|
| Validated rows | 13 |
| SAME | 12 |
| REWRITE | 1 |
| DELTA | 0 |
| UNRESOLVED | 0 |
| Correspondence CONFIRMED | 13 |
| Direction `n/a` / `unknown` | 12 / 1 |
| Portable impact `none` / `version-delta` | 12 / 1 |
| ARM-document claims CONFIRMED | 13 |

## Validated findings

| ID | Class | Finding |
|---|---|---|
| XBB-523 | SAME | BlitUnscaled requires source texture +0x10, accepts a null rectangle as the full texture, and clips X then Y. Negative destination coordinates advance sourceLeft/sourceTop by subtracting the negative coordinate and clamp destination to zero; positive remaining extent is required before right/bottom overflow trims the source. It stores the adjusted rectangle, target +0x20, primary +0x28 and optional secondary +0x24 before SelectMode(0) and indirect dispatch. |
| XBB-524 | REWRITE | BlitScaled retains full-texture defaults, right/left/bottom/top clipping with fixed-scaled source-edge adjustment, in-place destination updates, pointer preparation and SelectMode(1) dispatch. ARM computes 16.16 source/destination ratios with FixedDivide; A320 instead uses soft-float integer-to-float conversion, multiplication by float 2^-16, division, multiplication by float 2^16, and float-to-signed-integer conversion before storing scaleX/scaleY. |
| XBB-525 | SAME | SelectMode normalizes transparent-enabled byte +0x18 to 0/1. Without a secondary texture it uses mode+6*transparent, selecting descriptors from +0x5c+8*index unscaled or +0xbc+8*index scaled. With a secondary it bypasses mode/key selection and copies descriptor 24 from +0x11c/+0x120 or descriptor 25 from +0x124/+0x128. Every path stores active target +0x12c and auxiliary +0x130. |
| XBB-526 | SAME | Clear packs RGB bytes to RGB565, forms count=width*height and starts at pixels+count*4-4 with counter count-1. For every positive count it writes a zero-extended RGB565 value with full 32-bit stores from index count-1 down through index 1, preserving pixel 0. |
| XBB-527 | SAME | Descriptor 0 UnscaledCopy uses prepared source width/height, primary +0x28 and target +0x20 without further clipping. Each source byte indexes a 16-bit palette entry; target receives a full 32-bit pixelHigh|RGB565 word with no transparent test. Per row target advances targetWidth*4 and primary advances source texture width. |
| XBB-528 | SAME | Descriptor 1 UnscaledAdd uses the prepared rectangle and pointers without another clip or key test. It first ORs the 32-bit target with pixelHigh, then reads source index/palette and independently saturates blue/green/red destination+source channels to 0x1f/0x7e0/f800, writing the RGB565 result with a halfword store. |
| XBB-529 | SAME | Descriptor 2 UnscaledSubtract ORs target with pixelHigh before source palette lookup, subtracts each RGB565 channel independently, retains only nonnegative in-range results and zeroes other channels, and stores the result with a halfword. |
| XBB-530 | SAME | Descriptor 3 UnscaledBlend75Dst25Src ORs pixelHigh, obtains the palette color and computes low16(((dst&0xf7de)>>1)+((dst&0xe79c)>>2)+((src&0xe79c)>>2)) with masked channel arithmetic, then stores a halfword. It implements 75% destination+25% source without saturation. |
| XBB-531 | SAME | Descriptor 4 UnscaledBlend50 ORs pixelHigh, obtains the palette color and computes low16(((dst&0xf7de)>>1)+((src&0xf7de)>>1)) without a saturation stage, then stores a halfword. |
| XBB-532 | SAME | Descriptor 5 UnscaledBlend25Dst75Src ORs pixelHigh, obtains the palette color and computes low16(((dst&0xe79c)>>2)+((src&0xf7de)>>1)+((src&0xe79c)>>2)) with masked arithmetic, implementing 25% destination+75% source, then stores a halfword. |
| XBB-533 | SAME | Descriptor 24 UnscaledSecondary uses prepared width/height and pointers without further clipping. Palette lookup occurs before secondary alpha load on every pixel, including alpha 0/1. Alpha<=1 skips pixelHigh OR and blending; alpha>1 first ORs target with pixelHigh, then applies secondary-alpha blending. Each row advances target by targetWidth*4 and both source streams by sourceWidth. |
| XBB-534 | SAME | Descriptor 25 ScaledSecondary uses prepared destination dimensions and nearest sampling. fixedY starts at sourceTop<<16 and fixedX at zero each row. Per pixel it compares fixedX>>16 with transparent byte +0x19 before loading the sampled index, preserving the native fixed-X key bug. On an unequal comparison it performs palette lookup, ORs pixelHigh even for alpha 0/1, samples secondary and blends. fixedX adds scaleX; each row advances target and fixedY, rebuilding primary/secondary from sourceLeft+sourceY*sourceWidth. |
| XBB-535 | SAME | BlendSecondaryAlpha mutates only destination RGB565: unsigned alpha 0/1 returns without a destination write, alpha>=31 copies the 16-bit source, and alpha 2..30 computes oldColor*32+(newColor-oldColor)*alpha with wrapping 32-bit arithmetic and packs low16(((value&0x7c000000)>>15)|((value&0x1f8000)>>10)|((value&0x3e0)>>5)). The A320 helper is inline in ScaledSecondary at 0x80a0f2d4, with an independent expansion in UnscaledSecondary after its outer alpha>1 gate. |

## Required semantic adjudication

- **BlitUnscaled:** negative X/Y subtracts the negative coordinate from sourceLeft/sourceTop and clamps destination to zero before right/bottom trimming. Adjusted source, target, primary and optional secondary are established before SelectMode(0) and dispatch.

- **BlitScaled:** the sole REWRITE is ratio arithmetic. ARM uses FixedDivide; A320 uses soft-float conversion, division by source/destination ratio, 2^-16 and 2^16 scaling and signed-integer conversion. Right/left/bottom/top clipping and source-edge updates, destination/source field stores, SelectMode(1), and dispatch remain aligned.

- **SelectMode:** transparency is normalized to 0/1, normal descriptors use mode+6*transparent with a 12-slot scaled bias, secondary paths select 24/25, and every path writes target +0x12c and auxiliary +0x130.

- **Clear:** positive counts write full 32-bit zero-extended RGB565 words from count-1 through index 1; pixel 0 is preserved.

- **Unscaled arithmetic:** Copy uses full 32-bit output. Add saturates channels independently, Subtract clamps underflow to zero, and 75/50/25 blends use the recovered masked shifts. Add/Subtract/blend paths OR pixelHigh with a 32-bit store and write RGB565 halfwords. Source indices are bytes; target/primary row strides match.

- **Secondary paths:** UnscaledSecondary performs palette lookup before alpha, gating high OR and blending to alpha>1. ScaledSecondary compares fixedX>>16 with key +0x19 before sampled-index and palette loads, and ORs pixelHigh before alpha even for 0/1. BlendSecondaryAlpha has no write for alpha 0/1, copies for alpha>=31, and interpolates alpha 2..30 with wrapping 32-bit arithmetic and a halfword result.

## Scope boundaries and verification

Zero/negative counts and dimensions, zero scale divisors, overflowed coordinates, out-of-range palette/fixed samples, malformed rectangles and invalid memory remain UNVERIFIED and were not converted into pair deltas.

The audit checks ordered manifest IDs and addresses, exact ordered 15-field rows, owner/status/empty actions, all evidence paths, class/confidence/direction/impact/document counts, 13 worksheets, all twelve MIPS gates per row, zero forced decompile rounds, raw/inline identities, and dual instruction evidence for the REWRITE row. All checks pass.

Outputs:

- `.agent_work/outbox/A3/B06_blitter_verdicts.jsonl`
- `.agent_work/outbox/A3/B06_blitter_doc_verdicts.jsonl`
- `.agent_work/outbox/A3/B06_blitter_worksheets/` (13 JSON files)
- `.agent_work/outbox/A3/B06_blitter_report.md`
