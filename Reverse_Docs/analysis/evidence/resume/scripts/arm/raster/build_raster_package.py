#!/usr/bin/env python3
import json
import sys
from collections import Counter
from pathlib import Path

ROOT = Path(__file__).resolve().parent
OUT = ROOT.parent.parent / "outbox" / "A1"

INFO = {
    "000b0454": ("Renderer::Constructor", "renderer", "Installs vtable 0x0015b608 (Dtor/DeletingDtor/SetEngine), identity model/view, perspective 0x400/aspect/near 0x10000/far 0x8c0000, cull 2, lighting and ambient-only 0, material scale 0x8000, and zero object/animated/minimum intensities. Allocates Raster 0x1e6c, frame Texture 0x58, queue 0x378, and 2048 0x34-byte clip records.", "vtable and 0x34-stride clip-cache initialization; perspective constants 0x400,0x10000,0x8c0000 and cull 2", "CONFIRMED"),
    "000b106c": ("Renderer::DrawSequential", "renderer", "Reads primitive types 4/5/6 as list/strip/fan. Transforms 3N vertices for lists and N+2 otherwise into 0x34-byte records, toggles strip second/third order on odd triangles, and retains the first fan vertex. Diagnostics do not introduce an early return in this body.", "primitive comparisons 4/5/6, 0x34 record stride, and alternating strip pointer swap", "CONFIRMED"),
    "000b1404": ("Renderer::DrawIndexed", "renderer", "Transforms the full vertex count starting at firstVertex, reads 16-bit indices through IndexBuffer_GetIndex, and uses them directly as 0x34-record indices without a native range guard. List/strip/fan iteration and odd-strip swapping match the sequential shape.", "16-bit index getter, direct index*0x34 addressing, and full-vertex transform loop", "CONFIRMED"),
    "000b1c38": ("Renderer::DrawIndexedTextured", "renderer", "Combines primary and optional secondary format words, clears normal bit 0x02 whenever color bit 0x08 is present, reads both streams with independent offsets, and transforms through Renderer_TransformVertexStreams. Indexed list/strip/fan selection remains 0x34-record based.", "format OR followed by AND 0xfffffffd at 0x000b1d58; two stream reads and 0x34 records", "CONFIRMED"),
    "000b5144": ("Renderer::PrepareDrawState", "renderer", "Texture enable requires UV bit 0x04 and a nonnull texture. Lighting requires normals, no vertex color, and the lighting flag; ambient-only bypasses the inverse-model path, otherwise the global direction is inverse-3x3 transformed, negated, and normalized. Non-palette state computes model*viewProjection at object +0x154; lighting base sums object+animated+ambient.", "independent texture-enable byte, normal/color/lighting condition, and Matrix4_Invert3x3 plus Plane_SetFromPointNormal calls", "CONFIRMED"),
    "00050e4c": ("Renderer::UpdateViewProjection", "renderer", "Copies view to object +0x94, multiplies it by projection +0xd4 in native operand order, stores viewProjection at +0x114, and rebuilds clip planes. It does not recompute model-view state.", "Matrix4_Copy +0x94/+0x114, Matrix4_Multiply with +0xd4, then Renderer_BuildClipPlanes", "CONFIRMED"),
    "000b3bb4": ("Renderer::ProjectPoint", "projection", "Uses viewProjection only, with separate fixed multiplies/adds for rows 0/1 and homogeneous W from row 3 (m3,m7,m11,m15). Rejects W<0x10000, computes 0x1000000/W, applies viewport fixed half sizes and adjusted centers, and returns reciprocal depth >>8. There is no model multiply or far rejection.", "row-3 W at state +0x110/+0x120/+0x130/+0x140; 0x1000000 numerator and adjusted-center fields", "CONFIRMED"),
    "000b5988": ("Renderer::ProjectVertex", "projection", "Tests clip-record cache flags bit 0 at +0x00, sets it, and calls Viewport_ProjectVertex only when the bit was clear. Previously projected records are left unchanged.", "LDRH/TST bit 1, ORR bit 1, conditional Viewport_ProjectVertex call", "CONFIRMED"),
    "000d77a8": ("Viewport::ProjectVertex", "projection", "Normalizes signed camera Z through the reciprocal table, including the MOVS value<<1 wrap path and sign negation. Stores reciprocal depth at clip +0x0c separately from camera Z +0x10. SMULL projection uses integer half sizes +0x10/+0x14 and unadjusted fixed halves +0x18/+0x1c, with +0xffff before ASR16; Y is subtracted before rounding.", "normalization masks and MOVS at 0x000d7818; SMULL X/Y at 0x000d786c/0x000d7898 and +0xffff rounding", "CONFIRMED"),
    "000b4a6c": ("Renderer::CheckTriangleWinding", "renderer", "Computes wrapped area=(y0-y1)*(x0-x2)-(x0-x1)*(y0-y2) from screen +0x14/+0x18, rejects coincident first/second or first/third vertices and zero area, and stores nonzero area at Raster +0x1f4. Returns 1 for rejection: mode 1 rejects negative, mode 2 positive, mode 0 accepts both.", "32-bit MUL/RSB area at 0x000b4b34..0x000b4b44, area store +0x1f4, signed mode branches", "CONFIRMED"),
    "000b4be8": ("Renderer::ComputeVertexLighting", "lighting", "Caches lighting with bit 0x02. Computes the normal dot with one SMULL plus two SMLAL operations and one extraction, then multiplies the directional scale. Adds only a positive directional term to the base, clamps to the minimum, writes (0x10000-base)*0x1f00 when base<1.0 and zero otherwise at clip +0x30.", "SMULL/SMLAL at 0x000b4c5c..0x000b4c64, conditional ADDGT and 0x1f00 multiply", "CONFIRMED"),
    "000b5490": ("Plane::SetFromPointNormal", "lighting", "Transforms the source direction at light-parameters +0x10 through the supplied inverse matrix, negates and normalizes it into +0x00, then multiplies the scale at +0x1c by the material scale and stores the effective directional multiplier at +0x0c.", "TransformDirection/Negate/Normalize call order and scale load +0x1c/store +0x0c", "CONFIRMED"),
    "000b446c": ("Renderer::RenderSprite", "sprite", "Uncalled direct sprite submission uses viewProjection without the model matrix and rejects W<=0x10000 or W>=0x8c0000. A null source rectangle reads the full current texture. It computes 0x1000000/W, uses adjusted centers, forms destination edges without rounding, stores packed depth (reciprocal>>8)<<16 and intensity color>>8, then calls Texture_PrepareScaledDraw.", "strict boundary tests and 0x1000000 numerator; Raster +0x1f8..+0x21c source/destination/depth records", "CONFIRMED"),
    "000b2d54": ("Renderer::ClipAndRasterizeTriangle", "clipping", "Rejects any invalid-palette flag 0x40, shared clip flags, or any far flag 0x20. Without near clipping it projects and culls the original triangle before screen clipping; near clipping defers winding to the first three output vertices, and later fan triangles are not independently culled. Direct setup converts intensity with ASR16 before Raster_PrepareTriangle.", "clip-flag masks, call order ProjectVertex/CheckTriangleWinding, and support caller's one-time near-cull path", "CONFIRMED"),
    "000b20d4": ("Renderer::TransformVertex", "transform", "Ordinary/indexed transform uses signed 64-bit dot accumulation. Palette indices are raw serialized words selecting 0x40-byte matrices without a bounds check; palette camera Z uses full row 3, non-palette Z row 2. Side bits are 1/2/8/4, near 0x10 for Z<1.0 and far 0x20 only for Z>0xa00000. Mode 3 generates UV from model normal halves plus 0x8000 and fixed texture dimensions.", "0xa00000 compare at 0x000b22b4, raw palette*0x40, and mode-3 SMULL/SMLAL sequence", "CONFIRMED"),
    "000b23e0": ("Renderer::TransformVertexStreams", "transform", "Two-stream transform uses separate FixedMultiply/FixedAdd operations and far limit 0x8c0000. A nonnull palette with index>=count sets clip flag 0x40 and returns; valid palette Z uses row 3. It merges position/normal/UV/color, with mode-3 UV generated from model-space normal halves and fixed texture dimensions.", "palette-count guard and 0x40 early exit; 0x8c0000 far compare and separate fixed-operation chain", "CONFIRMED"),
    "000d5f2c": ("Renderer::ClipNearEdge", "clipping", "Computes factor=(0x10000-previousZ)/(nextZ-previousZ), interpolates camera X/Y, UV, and intensity, forces Z=0x10000, and stores constant inverse depth 0x1000000 at +0x0c. Screen X/Y use clipper scales +0x20/+0x24 and adjusted centers +0x28/+0x2c with Fixed_ToIntCeil rounding.", "0x1000000 constant store and distinct near-clipper offsets; Fixed_ToIntCeil calls after fixed interpolation", "CONFIRMED"),
    "000d5504": ("Renderer::ClipPolygonEdge", "clipping", "Iterates previous/current 0x34-byte records under planeMask, emits crossings and inside vertices, and dispatches the callback directly or through clipper tables using descriptorFlags. It clears then recomputes screen bits 1/2/4/8 from clipper bounds. Support caller 0x000d6268 executes near,left,right,bottom,top (0x10,1,2,8,4), contradicting the doc's top/bottom order.", "0x34-stride previous/current loop and callback selection; caller masks at 0x000d660c/0x000d6718/0x000d6824/0x000d6930", "CONFIRMED"),
    "000d75e0": ("Viewport::SetBounds", "projection", "Stores left/top and computes right=left+width and bottom=top+height. Integer halves use unsigned >>1 at +0x10/+0x14; fixed halves are those integers <<16 at +0x18/+0x1c; adjusted centers at +0x20/+0x24 are origin+half-0x8000.", "integer/fixed half stores and two explicit 0x8000 subtractions", "CONFIRMED"),
    "000c98c8": ("Raster::Constructor", "raster", "Installs vtable 0x0015b978 (Dtor/DeletingDtor/SetEngine), initializes eight 0x34-byte clip records, clears texture/detail pointers and state, sets depth test/write, and explicitly clears independent texture-enable byte +0x1e4d. Initializes edge functions and allocates BasicShader 0x14 and FogShader 0x38.", "vtable and STRB zero at +0x1e4d; depth-state bytes and eight 0x34-stride ClipVertex_Ctor calls", "CONFIRMED"),
    "000ca194": ("Raster::SetTexture", "texture", "Stores texture pointer +0x1a6c and, when nonnull, caches maxU=(width-1)<<16 at +0x1db4, maxV=(height-1)<<16 at +0x1db8, and width shift at +0x1dbc. It never writes texture-enable +0x1e4d; null leaves prior cached values in place.", "three cached addressing fields and absence of a +0x1e4d store", "CONFIRMED"),
    "000b5918": ("Raster::SetTextureEnabled", "raster", "Writes the supplied byte directly to independent texture-enable +0x1e4d and performs no texture-pointer or UV checks.", "single STRB at 0x000b5944 to +0x1e4d", "CONFIRMED"),
    "000ca29c": ("Raster::PrepareTriangle", "raster", "Adds the precomputed depth-bias word +0x1e58 to reciprocal-depth +0x10/+0x28/+0x40, then clamps integer palette-intensity +0x1c/+0x34/+0x4c to at least 0x200; these are not reciprocal-depth clamp addresses. Selector=50*depthWrite+25*depthTest plus texture/key/shading groups and detail 4 or blend 1..3, then loads the descriptor target/auxiliary. Optional area recomputation uses the original vertices.", "bias and intensity-clamp offsets at 0x000ca2cc..0x000ca388; selector arithmetic and table load +index*8", "CONFIRMED"),
    "000ca600": ("Raster::SelectEdgeOrder", "raster", "Uses original signed area at +0x1f4 to choose negative/positive edge-table bases, then selects entries from Y-order swaps and dedicated flat-top/flat-bottom cases. Table offsets range 0x00..0x160 in 0x20 units with special cases 0x40/0xa0/0x100/0x120/0x140/0x160.", "original-area sign branch and Y-equality/order switch producing specialized edge-table offsets", "CONFIRMED"),
    "000cba40": ("Raster::PrepareClippedPolygon", "raster", "For each 0x34-byte polygon record, adds depth bias +0x1e58 to reciprocal-depth at record +0x0c and clamps fixed palette intensity at record +0x30 to at least 0x200 before polygon rasterization. Repeats the same selector formula, detail precedence, and descriptor load as PrepareTriangle, then calls SelectPolygonExtrema and RasterizePolygon.", "record-stride 0x34 loops, bias at base+0x60 and intensity clamp at base+0x84, selector table load", "CONFIRMED"),
    "000cbd38": ("Raster::SelectPolygonExtrema", "raster", "Scans 0x34-byte polygon records for minimum/maximum screen Y, retaining first and last equal extrema. Uses original area sign at +0x1f4 and screen-X tie ordering to assign the four circular edge endpoints at +0x1a8c/+0x1a90/+0x1a94/+0x1a98.", "Y min/max and equal-extrema loops plus area-sign-dependent endpoint assignments", "CONFIRMED"),
    "000cc24c": ("Raster::RasterizePolygon", "raster", "Walks both circular polygon edges in area-dependent directions with wraparound, builds 0x18-byte scan records, and uses sentinel -99999 (0xfffe7961) for unfinished right-X links. Computes target addresses as (width*Y+X)*4, calls SetupEdge/EmitScanline, and dispatches the selected descriptor directly or through a clipper callback table.", "0x18 scan-record stride and sentinel stores; two circular edge loops and descriptor callback dispatch", "CONFIRMED"),
    "000cdcb8": ("Raster::ComputeAttributeDeltas", "raster", "Normalizes original signed area through the reciprocal table with shift 18-normalization and conditional negation. Computes affine X/Y deltas for reciprocal depth, U, V, and intensity: depth/UV differences use ASR6 and final ASR6, intensity uses ASR4 and final ASR8. Stores X deltas +0x1dd8..+0x1de4 and Y deltas +0x1de8..+0x1df4; there is no per-pixel perspective divide.", "reciprocal-table load and RSBNE at 0x000cdd38..0x000cdd44; eight delta stores and fixed shift network", "CONFIRMED"),
    "000ce170": ("Raster::SetupEdge", "raster", "Initializes edge error to -1, converts X/Y deltas to 16.16, calls ComputeEdgeStep for the integer step and nonnegative error step, and stores integer edge height at +0x1dcc. Valid callers supply positive height.", "error=-1 at +0x1dc4, two delta<<16 conversions, and ComputeEdgeStep output fields", "CONFIRMED"),
    "000c93ac": ("Raster::ComputeEdgeStep", "raster", "Computes floor division and a nonnegative remainder. For negative X delta it divides the negated numerator, negates the quotient, and when the remainder is nonzero decrements the step and replaces the remainder with height-remainder. Positive deltas use quotient/remainder directly.", "negative-delta RSB path and remainder adjustment at 0x000c9510..0x000c954c", "CONFIRMED"),
    "000ce27c": ("Raster_EmitScanline", "raster", "Emits 0x18-byte records containing rightX,destination,depth,U,V,intensity and clamps negative scan intensity to zero. After emission it adds errorStep: nonnegative error uses the base X step and subtracts height; negative error uses step+1. The do/while emits once before decrementing its row count; zero-count full-loop termination is UNVERIFIED.", "negative-intensity clamp at 0x000ce378..0x000ce394 and BLT to step+1 at 0x000ce404/0x000ce56c", "CONFIRMED"),
    "000b60c8": ("Raster::InnerLoop05_TextureCopy", "selector", "Descriptor slot 5. Computes sourceOffset=(((V&maxV)<<widthShift)+(U&maxU))>>16 as one whole sum, reads the serialized texel without vertical inversion, looks up palette level 15, and writes only destination RGB565, preserving depth. Positive counts exclude the right edge and nonpositive counts emit nothing.", "whole-sum LSR at 0x000b6284 and palette argument 0xf at 0x000b62b4; two-byte RGB store", "CONFIRMED"),
    "000b5d98": ("Raster::InnerLoop02_FlatBlend50", "selector", "Descriptor slots 2 and 4 alias this body. Without depth test or write it blends flat RGB565 50/50 through ScreenBlitter_Blend50Rgb565 and advances four-byte destinations, preserving the old high halfword. Slot 4 therefore blends flat detail state without sampling a detail texture.", "descriptor aliases 2/4 and direct Blend50 calls at 0x000b5ef0; no depth-word construction", "CONFIRMED"),
    "000ba10c": ("Raster::InnerLoop27_DepthFlatBlend50", "selector", "Descriptor slots 27 and 29 alias this depth-test-only body. It blends RGB only when unsigned oldPixel<=reciprocalDepth<<8, using an unmasked shift rather than the masked write-depth formula, and preserves old depth. Count and destination advance remain right-exclusive.", "LSL #8 at 0x000ba26c and unsigned BCC skip at 0x000ba280; Blend50 writes only RGB", "CONFIRMED"),
    "000beb58": ("Raster::InnerLoop52_WriteFlatBlend50", "selector", "Descriptor slots 52 and 54 alias this write-only body. With no comparison it blends old RGB with flat color and writes the full pixel as ((depth&0x00ffffff)>>8)<<16 | blendedRGB.", "masked packed-depth construction at 0x000beca8..0x000becb4 and full-word store", "CONFIRMED"),
    "000c36f4": ("Raster::InnerLoop77_TestWriteFlatBlend50", "selector", "Descriptor slots 77 and 79 alias this test+write body. It uses unsigned oldPixel<=maskedDepthWord, then blends RGB and writes depthWord|blendedRGB. Failed comparisons leave the entire old pixel unchanged.", "masked depth at 0x000c3850..0x000c385c, unsigned BCC at 0x000c3870, conditional full-word store", "CONFIRMED"),
    "000c3b24": ("Raster::InnerLoop80_TestWriteTextureCopy", "selector", "Optimized descriptor 80 uses signed oldPixel<=maskedDepthWord, unlike generic unsigned tests. It computes the same whole-sum texture offset, selects unshaded palette level 15 with (index<<5)|0xf, and writes the full depth/color word. The loop emits exactly the positive count.", "signed BGT skip at 0x000c3c10, 0xffffff00 mask, whole-sum texel load and palette OR 0xf", "CONFIRMED"),
    "000c4a18": ("Raster::InnerLoop85_TestWriteLitTextureCopy", "selector", "Optimized descriptor 85 uses signed oldPixel<=maskedDepthWord. For intensity>0 it uses (index<<5)|(intensity>>8), including a shifted level of zero; for intensity<=0 it leaves the serialized texel byte as the palette halfword index. It then writes the full depth/color word.", "MOVGT/ORRGT at 0x000c4b2c/0x000c4b30 and signed BGT depth skip at 0x000c4b08", "CONFIRMED"),
    "000b6f2c": ("Raster::InnerLoop10_LitTextureCopy", "selector", "Descriptor slot 10 uses the whole-sum texture offset and passes arithmetic intensity ASR8 directly to Texture_GetPaletteEntry without a sign guard, then writes only RGB. The normal emitter clamps negative scan intensity to zero; malformed direct-call negative palette addressing and its memory result are UNVERIFIED.", "ASR #8 at 0x000b7120 before palette lookup; two-byte RGB store and positive-count loop", "CONFIRMED"),
    "000b7b34": ("Raster::InnerLoop14_LitTextureDetail", "selector", "Descriptor slot 14 samples primary and detail bytes at the same whole-sum offset, performs the lit palette lookup first, then calls ScreenBlitter_BlendSecondaryAlpha on destination RGB with detail alpha. Detail alpha takes precedence over ordinary blend selection; high depth is preserved.", "primary/detail loads at 0x000b7d28/0x000b7d3c followed by palette lookup then BlendSecondaryAlpha", "CONFIRMED"),
    "000c8024": ("Texture::GetPaletteEntry", "texture", "Reads a little-endian halfword from texture palette allocation +0x54 at ((textureIndex<<5)|intensity)*2 using a two-byte memcpy. It performs no intensity mask, clamp, or allocation bounds check; invalid direct-call addressing is UNVERIFIED.", "LSL #5, ORR intensity, LSL #1, palette load +0x54, and memcpy length 2", "CONFIRMED"),
    "000c80bc": ("ScreenBlitter::BlendSecondaryAlpha", "blitter", "Alpha 0/1 leaves destination RGB unchanged, alpha 2..30 computes oldColor*32+(newColor-oldColor)*alpha with packed RGB565 expansion and wrapping arithmetic, and alpha 31..255 copies source RGB. The helper does not touch depth; outer write-enabled selectors may still update depth when RGB is preserved.", "unsigned alpha branches at 0x000c80e0/0x000c80f0 and packed multiply/interpolation at 0x000c8244..0x000c8294", "CONFIRMED"),
    "000cec48": ("Texture::PrepareScaledDraw", "scaled", "Computes 16.16 source/destination X and Y ratios with FixedDivide, clips left/right/top/bottom in that order, adjusts source edges with fixed multiplication and ASR16 truncation, and forms the target pointer from current pixels+(width*Y+X)*4. Initial bounds checks do not establish all malformed rectangle or zero-size outcomes; those remain UNVERIFIED.", "scale stores +0x1dac/+0x1db0 and four clipping/source-adjustment paths; target pointer +0x1da8", "CONFIRMED"),
    "000ce6b8": ("Texture::FillColor16", "blitter", "Writes RGB565 low halfwords at four-byte target pixels and preserves high/depth data with no clipping. Its do/while performs one store even when count=0; negative-count full-loop termination and invalid-address results are UNVERIFIED.", "STRH at 0x000ce728 precedes decrement/test at 0x000ce73c..0x000ce74c", "CONFIRMED"),
    "000ce804": ("Texture::FillColor32", "blitter", "Writes complete 32-bit target pixels with no clipping. Its do/while performs one store even when count=0; negative-count full-loop termination and invalid-address results are UNVERIFIED.", "full-word STR at 0x000ce874 precedes decrement/test at 0x000ce888..0x000ce898", "CONFIRMED"),
    "000ee7f8": ("Lensflare::Render", "effects", "Renderable vtable slot 2 at 0x0015d290. Projects the source, requires integer coordinates inside the target and storedDepth<=low32(projectedDepth+100), then draws up to five enabled elements toward the exact integer screen center. Sets blitter mode 1 before the loop and restores 0; element textures are centered by integer halves.", "vtable slot and bounds/depth check; five-iteration loop and blend mode 1/0 calls", "CONFIRMED"),
    "000eeb08": ("Raster::GetDepth", "effects", "Returns the high 16-bit halfword from current packed pixels at (width*y+x)*4+2 through Renderer_GetDepth. It performs no coordinate or allocation bounds check; invalid-address behavior is UNVERIFIED.", "LDRH +2 at 0x000eeb70 and width*Y+X address calculation", "CONFIRMED"),
    "001127c8": ("BillboardGroup::Render", "effects", "Renderable vtable slot 2 at 0x0015f6d8. Rejects only XZ facing dot<0, so zero is accepted. Copies the camera roll matrix, overwrites translation with the billboard position, emits (-w,-h),(-w,+h),(+w,-h),(+w,+h) as a two-triangle strip, and restores blend 0, cull 2, lighting 1.", "FixedGreater(0,dot) rejection, four vertex writes, DrawSequential(5,0,2), and vtable slot", "CONFIRMED"),
    "000f1328": ("FakeShadow::Render", "effects", "Renderable vtable slot 2 at 0x0015d5e0. Multiplies primary and secondary matrices, draws the 12-vertex fan as ten unlit triangles with no texture, cull 0, depth writes off, and depth bias 0x12c0000, then restores cull 2, zero bias, depth writes on, and lighting on.", "0x12c0000 constant, DrawSequential(6,0,10), and state-restoration calls", "CONFIRMED"),
    "000ce8a4": ("Texture::PrepareClippedDraw", "scaled", "Uncalled internal setup clips source and destination edges by integer units without scale ratios, then prepares primary/detail source byte pointers at pixels+(width*sourceY+sourceX) and the four-byte target pointer. It does not draw pixels and has no direct callers.", "four integer clipping paths, source pointers +0x1da0/+0x1da4, and target pointer +0x1da8", "CONFIRMED"),
}

EXTRA_REFS = {
    "000b106c": [".agent_work/arm/raster/strings_renderer.json", ".agent_work/arm/raster/renderer_string_xrefs.json"],
    "000b1404": [".agent_work/arm/raster/strings_renderer.json", ".agent_work/arm/raster/renderer_string_xrefs.json"],
    "000b1c38": [".agent_work/arm/raster/strings_renderer.json", ".agent_work/arm/raster/renderer_string_xrefs.json"],
    "000b0454": [".agent_work/arm/raster/rtti_vtable_slots.json", ".agent_work/arm/raster/rtti_vtable_memory.json", ".agent_work/arm/raster/strings_rtti.json", ".agent_work/arm/raster/rtti_string_xrefs.json"],
    "000d77a8": [".agent_work/arm/raster/reciprocal_table_prefix.json"],
    "000d5504": [".agent_work/arm/raster/000d6268.c", ".agent_work/arm/raster/000d6268.asm", ".agent_work/arm/raster/clip_callback_descriptors.json", ".agent_work/arm/raster/000d59ac.c", ".agent_work/arm/raster/000d59ac.asm", ".agent_work/arm/raster/000d5b0c.c", ".agent_work/arm/raster/000d5b0c.asm", ".agent_work/arm/raster/000d5c6c.c", ".agent_work/arm/raster/000d5c6c.asm", ".agent_work/arm/raster/000d5dcc.c", ".agent_work/arm/raster/000d5dcc.asm"],
    "000c98c8": [".agent_work/arm/raster/rtti_vtable_slots.json", ".agent_work/arm/raster/rtti_vtable_memory.json", ".agent_work/arm/raster/strings_rtti.json", ".agent_work/arm/raster/rtti_string_xrefs.json"],
    "000ca29c": [".agent_work/arm/raster/descriptor_table_0x0015b650.json", ".agent_work/arm/raster/descriptor_table_0x0015b650.bin", ".agent_work/arm/raster/descriptor_table_xrefs.json", ".agent_work/arm/raster/000b58ec.c", ".agent_work/arm/raster/000b58ec.asm"],
    "000cba40": [".agent_work/arm/raster/descriptor_table_0x0015b650.json", ".agent_work/arm/raster/descriptor_table_xrefs.json", ".agent_work/arm/raster/000d6268.c", ".agent_work/arm/raster/000d6268.asm"],
    "000cdcb8": [".agent_work/arm/raster/reciprocal_table_prefix.json"],
    "000b60c8": [".agent_work/arm/raster/descriptor_table_0x0015b650.json", ".agent_work/arm/raster/descriptor_table_0x0015b650.bin"],
    "000b5d98": [".agent_work/arm/raster/descriptor_table_0x0015b650.json", ".agent_work/arm/raster/descriptor_table_0x0015b650.bin"],
    "000ba10c": [".agent_work/arm/raster/descriptor_table_0x0015b650.json", ".agent_work/arm/raster/descriptor_table_0x0015b650.bin"],
    "000beb58": [".agent_work/arm/raster/descriptor_table_0x0015b650.json", ".agent_work/arm/raster/descriptor_table_0x0015b650.bin"],
    "000c36f4": [".agent_work/arm/raster/descriptor_table_0x0015b650.json", ".agent_work/arm/raster/descriptor_table_0x0015b650.bin"],
    "000c3b24": [".agent_work/arm/raster/descriptor_table_0x0015b650.json", ".agent_work/arm/raster/descriptor_table_0x0015b650.bin"],
    "000c4a18": [".agent_work/arm/raster/descriptor_table_0x0015b650.json", ".agent_work/arm/raster/descriptor_table_0x0015b650.bin"],
    "000b6f2c": [".agent_work/arm/raster/descriptor_table_0x0015b650.json", ".agent_work/arm/raster/000ce27c.asm"],
    "000b7b34": [".agent_work/arm/raster/descriptor_table_0x0015b650.json", ".agent_work/arm/raster/000c80bc.asm"],
    "000ee7f8": [".agent_work/arm/raster/rtti_vtable_slots.json", ".agent_work/arm/raster/rtti_vtable_memory.json", ".agent_work/arm/raster/000ee634.c", ".agent_work/arm/raster/000ee634.asm"],
    "001127c8": [".agent_work/arm/raster/rtti_vtable_slots.json", ".agent_work/arm/raster/rtti_vtable_memory.json", ".agent_work/arm/raster/001120d0.c", ".agent_work/arm/raster/001120d0.asm"],
    "000f1328": [".agent_work/arm/raster/rtti_vtable_slots.json", ".agent_work/arm/raster/rtti_vtable_memory.json", ".agent_work/arm/raster/000f0624.c", ".agent_work/arm/raster/000f0624.asm"],
}

TITLES = {
    "renderer": "Renderer entry points and state",
    "projection": "Projection and viewport",
    "lighting": "Lighting",
    "sprite": "Sprite submission",
    "clipping": "Clipping",
    "transform": "Vertex transformation",
    "raster": "Raster setup and walking",
    "texture": "Texture state and addressing",
    "selector": "Representative scanline selectors",
    "blitter": "Blitters and fills",
    "scaled": "Scaled/clipped draw setup",
    "effects": "Direct effect call sites",
}


def load_records(count):
    suffix = f".checkpoint-{count:03d}" if count < 50 else ""
    path = ROOT / f"collection_summary{suffix}.json"
    return json.loads(path.read_text())


def make_record(native, number, count):
    address = native["address"]
    class_method, subsystem, behavior, anchor, confidence = INFO[address]
    callers = ", ".join(f"{item['name']}(0x{item['address']})" for item in native["callers"]) or "none direct"
    callees = ", ".join(f"{item['name']}(0x{item['address']})" for item in native["callees"]) or "none"
    xref_name = "xrefs_to.json"
    refs = [
        f".agent_work/arm/raster/{address}.c",
        f".agent_work/arm/raster/{address}.asm",
        f".agent_work/arm/raster/{xref_name}",
    ] + EXTRA_REFS.get(address, [])
    anchors = [anchor, f"resolved call neighborhood ({len(native['callers'])} callers/{len(native['callees'])} callees)"]
    notes = (
        f"native_signature={native['signature']}; body_end=0x{native['body_end']}; "
        f"instructions={native['instruction_count']}; callers={callers}; callees={callees}. {behavior} "
        f"Anchor: {anchor}."
    )
    return {
        "id": f"A1-RAS-{number:03d}",
        "arm_addr": f"0x{address}",
        "mips_addr": None,
        "class_method": class_method,
        "proposed_name": native["name"],
        "subsystem": subsystem,
        "match": {"confidence": confidence, "anchors": anchors},
        "class": "UNRESOLVED",
        "direction": "n/a",
        "evidence_refs": refs,
        "portable_impact": "none",
        "actions_applied": [],
        "status": "arm-curated",
        "owner": "A1",
        "notes": notes,
        "_behavior": behavior,
        "_confidence": confidence,
        "_signature": native["signature"],
    }


def public(record):
    return {key: value for key, value in record.items() if not key.startswith("_")}


def global_notes(count):
    lines = [
        "## Global native anchors",
        "",
        "- Descriptor table `0x0015b650`: 100 two-word descriptors, 800 bytes, SHA-256 `004d54fc35112703e470b8f0b39059219ff358469195f4e84a78de97881021c8`, 96 unique targets, and zero in every auxiliary word. Aliases are 2/4, 27/29, 52/54, and 77/79. Full bytes and all slot targets are cached in `descriptor_table_0x0015b650.json` and `.bin`; target lookup used signatures only, not bulk decompilation.",
        "- RTTI/vtables: Renderer `0x0015b608` and Raster `0x0015b978` hold Dtor, DeletingDtor, and SetEngine. Lensflare `0x0015d288`, FakeShadow `0x0015d5d8`, and BillboardGroup `0x0015f6d0` hold Dtor, DeletingDtor, Render at slots 0/1/2. Their typeinfo links terminate at Renderable `0x0013c898`; Renderable slot 2 is non-function sentinel `0x000000bd`. Evidence: `rtti_vtable_slots.json`, `rtti_vtable_memory.json`, and `renderable_slot2_lookup.json`.",
        "- Screen clipping support at `0x000d6268` calls near, left, right, bottom, top (`0x10,1,2,8,4`) at `0x000d633c`, `0x000d660c`, `0x000d6718`, `0x000d6824`, and `0x000d6930`. `Reverse_Docs/engine/symbian3rd_raster.md` currently says left/right/top/bottom; ARM establishes bottom before top. The four callbacks use reciprocal-table interpolation, +0x8000 only for screen X/Y, and fixed multiplication without that rounding for inverse depth/UV/intensity.",
        "- The `0x200` clamp in PrepareTriangle targets integer palette intensity +0x1c/+0x34/+0x4c, not reciprocal depth +0x10/+0x28/+0x40. PrepareClippedPolygon clamps fixed intensity at record +0x30 before conversion. This is path-specific evidence and a documentation discrepancy, not a portable change proposal.",
        "- Raster_EmitScanline uses base step for nonnegative error and step+1 for negative error, subtracting height only in the nonnegative branch. The existing prose has the step assignment reversed. It also clamps negative scan intensity to zero; generic direct-selector negative palette outcomes remain UNVERIFIED.",
        "- Flat test-only 27/29 compares unsigned oldPixel<=reciprocalDepth<<8 without the 24-bit mask. Generic write and test/write bodies use the masked packed-depth word; optimized 80/85 use signed comparison against that masked word. These paths are not interchangeable.",
        "- Representative texture bodies apply >>16 to the whole `(Vrow+U)` sum. Unshaded palette level is 15; generic lit loops use arithmetic intensity>>8 without a sign guard, while optimized 85 predicates both operations on intensity>0. Detail sampling follows the primary palette lookup and calls BlendSecondaryAlpha on destination RGB before any outer depth write.",
        "- FillColor16/32 execute one store at count zero. Their negative-count termination and invalid-address results, Raster_EmitScanline zero-row termination, and malformed direct-selector memory behavior remain UNVERIFIED where the instructions do not establish them.",
        "- Native scope is 50 bodies: 45 core plan targets, four direct effect follow-ups, and Texture_PrepareClippedDraw to complete the denominator. LCD/VID/CRT, BSP perspective spans, and the remaining 91 selector slots are outside the core claims. Layouts here are ARM-derived only and are not assumptions for MIPS.",
        "",
    ]
    return lines


def write_package(records, count):
    suffix = f".checkpoint-{count:03d}" if count < 50 else ""
    base = OUT / f"arm_raster_claims{suffix}.jsonl"
    base.write_text("".join(json.dumps(public(record), separators=(",", ":")) + "\n" for record in records))
    index_lines = ["address\tname\tsignature\tkind/anchors\tcache_path"]
    for record in records:
        address = record["arm_addr"][2:]
        index_lines.append("\t".join([
            record["arm_addr"], record["proposed_name"], record["_signature"],
            "; ".join(record["match"]["anchors"]),
            f".agent_work/arm/raster/{address}.c;.agent_work/arm/raster/{address}.asm",
        ]))
    (OUT / f"arm_raster_index{suffix}.tsv").write_text("\n".join(index_lines) + "\n")
    counts = Counter(record["_confidence"] for record in records)
    md = [
        "# A1 B04 ARM raster/renderer claim package",
        "",
        f"Scope: {len(records)} ARM bodies from `/7days.bin` (`out.bin`), ARM:LE:32:v5t little-endian, corrected native offsets. Confidence: " + ", ".join(f"{key}={value}" for key, value in sorted(counts.items())) + ".",
        "",
        "All rows retain `mips_addr=null`, `class=UNRESOLVED`, `direction=n/a`, `status=arm-curated`, and `owner=A1`. Exact signatures and complete caller/callee lists are in JSONL notes; primary C/asm paths are in the index. No native edit or pair classification was made.",
        "",
    ] + global_notes(count) + ["## Body claims", ""]
    current = None
    for record in records:
        if record["subsystem"] != current:
            current = record["subsystem"]
            md.extend([f"### {TITLES[current]}", ""])
        md.append(f"- **{record['id']} · {record['arm_addr']} · {record['_confidence']} — {record['class_method']}**  ")
        md.append(f"  Existing `{record['proposed_name']}`; native `{record['_signature']}`.  ")
        md.append(f"  {record['_behavior']}  ")
        md.append(f"  Anchors: {'; '.join(record['match']['anchors'])}. Evidence: `{record['evidence_refs'][0]}`, `{record['evidence_refs'][1]}`.")
        md.append("")
    (OUT / f"arm_raster_claims{suffix}.md").write_text("\n".join(md), encoding="utf-8")
    if count == 50:
        for extension in ("jsonl", "md"):
            (OUT / f"arm_raster_claims.checkpoint-050.{extension}").write_text((OUT / f"arm_raster_claims.{extension}").read_text())
        (OUT / "arm_raster_index.checkpoint-050.tsv").write_text((OUT / "arm_raster_index.tsv").read_text())


def main():
    count = int(sys.argv[1]) if len(sys.argv) > 1 else 25
    if count not in (25, 50):
        raise SystemExit("usage: build_raster_package.py [25|50]")
    natives = load_records(count)
    records = [make_record(native, index, count) for index, native in enumerate(natives, 1)]
    write_package(records, count)
    print(f"wrote {len(records)} raster claims")


if __name__ == "__main__":
    main()
