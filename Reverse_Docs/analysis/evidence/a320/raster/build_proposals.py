#!/usr/bin/env python3
import hashlib
import json
import re
import struct
from collections import Counter
from pathlib import Path

ROOT = Path(__file__).resolve().parents[3]
OUT = ROOT / ".agent_work/outbox/A2"
RAS = ".agent_work/a320/raster"
ARM = ".agent_work/arm/raster"
SCHEMA = ["id", "arm_addr", "mips_addr", "class_method", "proposed_name", "subsystem",
          "match", "class", "direction", "evidence_refs", "portable_impact",
          "actions_applied", "status", "owner", "notes"]
rows = []


def native_arm(address):
    stem = address[2:]
    return [f"{ARM}/{stem}.c", f"{ARM}/{stem}.asm"]


def add(method, arm_addr, mips_addr, name, subsystem, cls, anchors, mips_refs, notes,
        confidence="CONFIRMED", arm_refs=None, impact=None):
    if arm_refs is None:
        arm_refs = native_arm(arm_addr)
    evidence = list(arm_refs) + [ref if ref.startswith((".agent_work/", "Reverse_Docs/"))
                                 else f"{RAS}/{ref}" for ref in mips_refs]
    if impact is None:
        impact = "none" if cls in ("SAME", "UNRESOLVED") else "version-delta"
    row = {
        "id": f"A2-RAS-{len(rows) + 1:03d}",
        "arm_addr": arm_addr,
        "mips_addr": mips_addr,
        "class_method": method,
        "proposed_name": name,
        "subsystem": subsystem,
        "match": {"confidence": confidence, "anchors": anchors},
        "class": cls,
        "direction": "n/a" if cls == "SAME" else "unknown",
        "evidence_refs": evidence,
        "portable_impact": impact,
        "actions_applied": [],
        "status": "proposed",
        "owner": "A2",
        "notes": notes,
    }
    rows.append(row)


def inline(text):
    return text + " Inline correspondence only; any future writeback is comment-only at the stated site, not a standalone-function rename."


add("Renderer::Constructor", "0x000b0454", "0x80a1b074", "Renderer_ctor", "renderer", "SAME",
    ["Both constructors install the renderer vtable and initialize 0x34-byte clip records",
     "Both set perspective 0x400/0x10000/0x8c0000, call Viewport_SetBounds, and allocate the raster state"],
    ["renderer_candidates_a.json"], "The called MIPS constructor is selected; 0x80a1abb0 is a byte-equivalent uncalled duplicate. MIPS offsets come from its own stores.")
add("Renderer::DrawSequential", "0x000b106c", "0x80a1b7bc", "Renderer_DrawSequential", "renderer", "SAME",
    ["Primitive list/strip/fan handling and 0x34-record indexing match",
     "PrepareDrawState, TransformVertex, ClipAndRasterizeTriangle call order and odd-strip swap match"],
    ["renderer_candidates_a.json", "core_call_xrefs.json"], "Three direct MIPS callers distinguish BillboardGroup, FakeShadow, and GunFire follow-ups.")
add("Renderer::DrawIndexed", "0x000b1404", "0x80a1ba44", "Renderer_DrawIndexed", "renderer", "SAME",
    ["16-bit index loads index 0x34-byte transformed records",
     "Full-vertex transform loop and indexed list/strip/fan traversal match"],
    ["renderer_candidates_a.json"], "MIPS vertex/index bounds behavior was read from its own loads and loop counters.")
add("Renderer::DrawIndexedTextured", "0x000b1c38", "0x80a1bfe8", "Renderer_DrawIndexedTextured", "renderer", "SAME",
    ["Primary/secondary format OR clears normal bit 0x02 when color bit 0x08 is present",
     "Two streams feed TransformVertexStreams and the same 0x34-record triangle path"],
    ["renderer_candidates_a.json"], "The five-argument body 0x80a1bfe8 is selected; 0x80a1bd08 is the four-argument sequential-stream sibling.")
add("Renderer::PrepareDrawState", "0x000b5144", "0x80ae22cc", "Renderer_PrepareDrawState", "renderer", "SAME",
    ["Texture enable requires UV bit 0x04 and a nonnull texture; lighting follows normal/color/lighting state",
     "Matrix composition, inverse-3x3 lighting path, direction negation/normalization, and intensity sum match"],
    ["lighting_viewport_prepare.json"], "Plane_SetFromPointNormal is inlined in this body at 0x80ae242c.")
add("Renderer::UpdateViewProjection", "0x00050e4c", "0x80a5cf7c", "Renderer_UpdateViewProjection_Inlined", "projection", "SAME",
    ["MIPS copies the camera view to renderer +0x94, multiplies with projection +0xd4, and stores +0x114",
     "The following 0x80a0f7a0 call rebuilds clip planes before the camera angle-update code"],
    ["camera_update_disasm_80a5cf48.json", "camera_candidates.json"], inline("The inlined sequence runs at 0x80a5cf7c..0x80a5d0a0 inside 0x80a5cf48."))
add("Renderer::ProjectPoint", "0x000b3bb4", "0x80a1f760", "Renderer_ProjectPoint", "projection", "SAME",
    ["Rows 0/1 and homogeneous row 3 are used without a model multiply; W below 0x10000 is rejected",
     "Reciprocal numerator 0x1000000, adjusted viewport centers, and reciprocal-depth >>8 match"],
    ["near_billboard_projection_candidates.json", "clipping_effects_candidates.json"], "The Lensflare caller 0x80a681ec independently anchors this projection body.")
add("Renderer::ProjectVertex", "0x000b5988", "0x80a1e188", "Renderer_ProjectVertex_Inlined", "projection", "SAME",
    ["Cache flag bit 0 is tested and set before a conditional Viewport_ProjectVertex call",
     "The first inlined site calls 0x80a22ac4 at 0x80a1e1a4 with viewport renderer+0x194 in its delay-slot setup"],
    ["clip_raster_disasm_80a1e0e0.json"], inline("Equivalent folded sites occur for the other two vertices and near-cull path; this row cites the first direct no-clip path."))
add("Viewport::ProjectVertex", "0x000d77a8", "0x80a22ac4", "Viewport_ProjectVertex", "projection", "DELTA",
    ["Both produce screen X/Y and inverse depth from the same 0x34-byte clip record",
     "ARM uses the reciprocal table and unadjusted fixed halves +0x18/+0x1c; MIPS divides directly and adds adjusted centers +0x20/+0x24"],
    ["lighting_viewport_prepare.json", "camera_candidates.json"], "MIPS computes (0x40000000/(cameraZ>>2))<<8 and uses adjusted centers, introducing a -0x8000 center delta per axis. Direction is unknown.")
add("Renderer::CheckTriangleWinding", "0x000b4a6c", "0x80a21574", "Renderer_CheckTriangleWinding", "renderer", "SAME",
    ["Screen +0x14/+0x18 area expression and wrapped 32-bit products match",
     "Area store, degenerate rejection, and cull-mode sign branches match"],
    ["renderer_candidates_a.json", "clipping_effects_candidates.json"], "The clipped-polygon caller uses the same body after near clipping.")
add("Renderer::ComputeVertexLighting", "0x000b4be8", "0x80a2161c", "Renderer_ComputeVertexLighting", "lighting", "REWRITE",
    ["Both cache flag bit 0x02, add only positive directional light, clamp the base, and derive intensity with 0x1f00",
     "ARM accumulates its normal dot in one SMULL/SMLAL chain; MIPS outlines it to 0x80a44204 with separate fixed-product truncation"],
    ["lighting_viewport_prepare.json"], "Identity and state behavior are confirmed; arithmetic follows the separately mapped MIPS DotVec3 rewrite. Direction is unknown.")
add("Plane::SetFromPointNormal", "0x000b5490", "0x80ae242c", "Plane_SetFromPointNormal_Inlined", "lighting", "SAME",
    ["TransformDirection at 0x80a46940 is followed by negation and 0x80a43d38 normalization",
     "The resulting scale multiply and effective directional state store match the ARM helper"],
    ["lighting_viewport_prepare.json"], inline("The sequence is folded into Renderer_PrepareDrawState; 0x80ae22cc is not renamed for this helper."))
add("Renderer::RenderSprite", "0x000b446c", "0x80a20cc0", "Renderer_RenderSprite", "sprite", "SAME",
    ["View-projection sprite setup uses strict near/far bounds and numerator 0x1000000",
     "Source/destination/depth records lead to the same scaled-draw preparation body"],
    ["renderer_candidates_a.json", "early_candidates_b.json"], "The direct body has no direct MIPS callers, so the match rests on its state records and callee relationship rather than an invented call graph.")
add("Renderer::ClipAndRasterizeTriangle", "0x000b2d54", "0x80a1e0e0", "Renderer_ClipAndRasterizeTriangle", "clipping", "SAME",
    ["Invalid-palette 0x40, shared clip flags, and far flag 0x20 rejection match",
     "Projection, winding, lighting, direct raster setup, and clipped-polygon branches preserve the ARM order"],
    ["clip_raster_disasm_80a1e0e0.json", "renderer_candidates_a.json"], "MIPS inlines project/texture-enable wrappers; delay-slot argument setup was included in the control-flow reading.")
add("Renderer::TransformVertex", "0x000b20d4", "0x80a1c304", "Renderer_TransformVertex", "transform", "DELTA",
    ["Raw palette indices select 0x40-byte matrices and generate the same clip-flag bits",
     "ARM compares far Z against 0xa00000; the corresponding MIPS body uses 0x8c0000"],
    ["renderer_candidates_a.json"], "The path-specific far threshold is 0x8c0000 on MIPS rather than ARM's ordinary-transform 0xa00000. Direction is unknown.")
add("Renderer::TransformVertexStreams", "0x000b23e0", "0x80a1d214", "Renderer_TransformVertexStreams", "transform", "SAME",
    ["Palette-count failure sets flag 0x40 and valid palette Z uses row 3",
     "Two-stream merge, mode-3 UV generation, and far threshold 0x8c0000 match"],
    ["renderer_candidates_a.json"], "This two-stream 0x8c0000 threshold must not be confused with the ARM ordinary-transform 0xa00000 path.")
add("Renderer::ClipNearEdge", "0x000d5f2c", "0x80a0ba5c", "Renderer_ClipNearEdge", "clipping", "REWRITE",
    ["Both interpolate at (0x10000-previousZ)/(nextZ-previousZ), force Z=0x10000, and store inverse depth 0x1000000",
     "Both project with clipper scales +0x20/+0x24 and adjusted centers +0x28/+0x2c"],
    ["near_billboard_projection_candidates.json", "clipping_effects_candidates.json"], "The near callback is descriptor target 0x80a0ba5c, not the generic 0x80a0a5e0 polygon-edge loop. MIPS uses conversion/division and limb-multiply implementations; direction is unknown.")
add("Renderer::ClipPolygonEdge", "0x000d5504", "0x80a0a5e0", "Renderer_ClipPolygonEdge", "clipping", "SAME",
    ["Seven arguments select plane mask, count, callback, and descriptor flags",
     "Previous/current 0x34-byte traversal, crossing emission, inside copies, and screen-bit recomputation match"],
    ["clipping_effects_candidates.json"], "Near, left, right, bottom, top callbacks are supplied by 0x80a0bec8 in that order.")
add("Viewport::SetBounds", "0x000d75e0", "0x80a22a50", "Viewport_SetBounds", "projection", "SAME",
    ["Integer/fixed halves occupy +0x10/+0x14 and +0x18/+0x1c",
     "Adjusted centers at +0x20/+0x24 each subtract exactly 0x8000"],
    ["lighting_viewport_prepare.json", "core_call_xrefs.json"], "Five direct callers include the renderer and camera constructors plus Camera_SetViewport.")
add("Raster::Constructor", "0x000c98c8", "0x80a10718", "Raster_Ctor", "raster", "SAME",
    ["Vtable installation, eight 0x34-byte clip records, depth-state bytes, and texture-enable clear match",
     "Edge-function and shader initialization plus frame texture setup match"],
    ["early_candidates_a.json", "texture_enable_sb_0x364d.json"], "The called constructor is selected; 0x80a105a8 is its duplicate. MIPS raster size and offsets are independently derived.")
add("Raster::SetTexture", "0x000ca194", "0x80a10a50", "Raster_SetTexture", "texture", "SAME",
    ["Texture pointer and cached (width-1)<<16, (height-1)<<16, and width shift match",
     "Null textures leave cached addressing fields untouched and do not set the independent enable byte"],
    ["early_candidates_b.json"], "Six callers include all three direct sequential-render effect candidates.")
add("Raster::SetTextureEnabled", "0x000b5918", "0x80a1e2c4", "Raster_SetTextureEnabled_Inlined", "raster", "SAME",
    ["ARM's sole semantic action is a byte store to texture-enable +0x1e4d",
     "MIPS sb at 0x80a1e2c4 stores the renderer texture-enable byte to raster +0x364d"],
    ["texture_enable_sb_0x364d.json", "clip_raster_disasm_80a1e0e0.json"], inline("The complete sb+0x364d scan also found the two constructor clears and the near-path store at 0x80a1e6f0; 0x80a21840 is not this operation."))
add("Raster::PrepareTriangle", "0x000ca29c", "0x80a10aa8", "Raster_PrepareTriangle", "raster", "SAME",
    ["Depth bias, 0x200 intensity clamps, and optional area recomputation match",
     "Selector arithmetic and target/auxiliary loads use the same 100 two-word descriptor shape"],
    ["early_candidates_b.json", "descriptor_table_0x80aeb330.json"], "The table address is recovered from addiu -0x4cd0 at 0x80a10bb0 after LUI composition.")
add("Raster::SelectEdgeOrder", "0x000ca600", "0x80a10c3c", "Raster_SelectEdgeOrder", "raster", "SAME",
    ["Signed original area selects the edge-table base",
     "Y-order and flat-edge cases produce the same 0x20-stride specialized entries"],
    ["early_candidates_b.json"], "MIPS comparisons were interpreted using their actual branches rather than ARM condition flags.")
add("Raster::PrepareClippedPolygon", "0x000cba40", "0x80a11388", "Raster_PrepareClippedPolygon", "raster", "SAME",
    ["Each 0x34-byte polygon record receives depth bias and a 0x200 intensity floor",
     "The same selector formula precedes calls to SelectPolygonExtrema and RasterizePolygon"],
    ["early_candidates_b.json"], "Its callees are 0x80a114f8 and 0x80a11734, distinguishing polygon from triangle rasterization.")
add("Raster::SelectPolygonExtrema", "0x000cbd38", "0x80a114f8", "Raster_SelectPolygonExtrema", "raster", "SAME",
    ["Y extrema and equal-Y tie handling scan 0x34-byte polygon records",
     "Signed area selects the corresponding edge-index outputs"],
    ["early_candidates_b.json"], "This is the leaf called by PrepareClippedPolygon before 0x80a11734.")
add("Raster::RasterizePolygon", "0x000cc24c", "0x80a11734", "Raster_RasterizePolygon", "raster", "SAME",
    ["Polygon edge indices wrap at the recorded vertex count and emit 0x18-byte scan records",
     "SetupEdge and EmitScanline calls match the polygon walker role"],
    ["early_candidates_b.json", "core_call_xrefs.json"], "0x80a11734 is the polygon walker; 0x80a10cfc is the separate triangle walker called by PrepareTriangle.")
add("Raster::ComputeAttributeDeltas", "0x000cdcb8", "0x80a1200c", "Raster_ComputeAttributeDeltas", "raster", "REWRITE",
    ["Both derive reciprocal-depth, U, V, and intensity gradients from the same triangle fields",
     "ARM normalizes through the reciprocal table and 64-bit products; MIPS divides 0x10000000 by area and uses 32-bit determinant/limb arithmetic"],
    ["early_candidates_b.json", "near_billboard_projection_candidates.json"], "The role and destination fields match, but the reciprocal and intermediate arithmetic implementation is a rewrite. Direction is unknown.")
add("Raster::SetupEdge", "0x000ce170", "0x80a129d4", "Raster_SetupEdge", "raster", "SAME",
    ["Five-argument edge setup computes deltas and initializes the edge error state",
     "ComputeEdgeStep receives the same raster fields from both triangle and polygon walkers"],
    ["early_candidates_b.json", "core_call_xrefs.json"], "The 0x18-byte scan-record stride is re-derived from MIPS stores.")
add("Raster::ComputeEdgeStep", "0x000c93ac", "0x80a10368", "Raster_ComputeEdgeStep", "raster", "SAME",
    ["Edge X step and subpixel correction use the same fixed-point inputs and outputs",
     "Zero-height handling and integer/fixed extraction match after normalizing division helpers"],
    ["early_candidates_a.json"], "Called by 0x80a129d4 for both triangle and polygon edge setup.")
add("Raster::EmitScanline", "0x000ce27c", "0x80a12a38", "Raster_EmitScanline", "raster", "SAME",
    ["Six-word scan records are emitted with 0x18-byte advancement",
     "Bresenham edge steps update framebuffer, reciprocal depth, UV, and intensity with negative-intensity clamping"],
    ["early_candidates_b.json", "core_call_xrefs.json"], "The selector loop consumes these records until its native sentinel.")
add("Raster::InnerLoop05_TextureCopy", "0x000b60c8", "0x80a13480", "Raster_InnerLoop05_TextureCopy", "selector", "SAME",
    ["Selector 5 resolves directly to 0x80a13480 in the A320 descriptor table",
     "Texture offset uses the whole U/V sum and palette addressing (index<<6)|0x1e, equivalent to intensity 15"],
    ["dryrun_80a13480.json", "descriptor_table_0x80aeb330.json"], "Undefined target bytes were inspected with disassemble_bytes dry_run=true; no native body was created.")
add("Raster::InnerLoop02_FlatBlend50", "0x000b5d98", "0x80a1330c", "Raster_InnerLoop02_FlatBlend50", "selector", "SAME",
    ["Selectors 2 and 4 independently resolve to the same 0x80a1330c target",
     "Flat-color RGB565 half-blend and scan traversal match the ARM alias target"],
    ["dryrun_80a1330c.json", "descriptor_table_0x80aeb330.json"], "Alias identity comes from two descriptor slots plus body inspection, not inference from other aliases.")
add("Raster::InnerLoop27_DepthFlatBlend50", "0x000ba10c", "0x80a14f08", "Raster_InnerLoop27_DepthFlatBlend50", "selector", "SAME",
    ["Selectors 27 and 29 independently resolve to 0x80a14f08",
     "Depth test, RGB565 flat half-blend, and scan advancement match"],
    ["dryrun_80a14f08.json", "descriptor_table_0x80aeb330.json"], "The shared target is confirmed independently of the 2/4 alias pair.")
add("Raster::InnerLoop52_WriteFlatBlend50", "0x000beb58", "0x80a16dd4", "Raster_InnerLoop52_WriteFlatBlend50", "selector", "SAME",
    ["Selectors 52 and 54 independently resolve to 0x80a16dd4",
     "Depth write plus flat RGB565 half-blend matches the ARM target"],
    ["dryrun_80a16dd4.json", "descriptor_table_0x80aeb330.json"], "The shared target is confirmed independently of the other alias pairs.")
add("Raster::InnerLoop77_TestWriteFlatBlend50", "0x000c36f4", "0x80a18d20", "Raster_InnerLoop77_TestWriteFlatBlend50", "selector", "SAME",
    ["Selectors 77 and 79 independently resolve to 0x80a18d20",
     "Depth test/write and flat RGB565 half-blend preserve the ARM behavior"],
    ["dryrun_80a18d20.json", "descriptor_table_0x80aeb330.json"], "The shared target is confirmed independently of the optimized selectors 80/85.")
add("Raster::InnerLoop80_TestWriteTextureCopy", "0x000c3b24", "0x80a18ee0", "Raster_InnerLoop80_TestWriteTextureCopy", "selector", "DELTA",
    ["Selector 80 resolves to 0x80a18ee0 and preserves the unlit texture-copy role",
     "ARM uses a signed depth comparison; MIPS uses unsigned sltu at 0x80a18f74"],
    ["dryrun_80a18ee0.json", "descriptor_table_0x80aeb330.json"], "The signed-to-unsigned depth-test change is an exact branch delta, not a register-allocation difference. Direction is unknown.")
add("Raster::InnerLoop85_TestWriteLitTextureCopy", "0x000c4a18", "0x80a195c4", "Raster_InnerLoop85_TestWriteLitTextureCopy", "selector", "DELTA",
    ["Selector 85 resolves to 0x80a195c4 and preserves lit texture copy with depth test/write",
     "MIPS uses unsigned sltu at 0x80a19658 and performs the intensity shift/OR without ARM's positive-intensity guard"],
    ["dryrun_80a195c4.json", "descriptor_table_0x80aeb330.json"], "Two exact semantic deltas are visible in the optimized body. Direction is unknown.")
add("Raster::InnerLoop10_LitTextureCopy", "0x000b6f2c", "0x80a13a6c", "Raster_InnerLoop10_LitTextureCopy", "selector", "SAME",
    ["Selector 10 resolves to 0x80a13a6c",
     "Lit palette lookup and texture-copy scan behavior match, including the unguarded arithmetic intensity shift"],
    ["dryrun_80a13a6c.json", "descriptor_table_0x80aeb330.json"], "This generic body is distinct from optimized selector 85's additional unsigned depth comparison and guard removal.")
add("Raster::InnerLoop14_LitTextureDetail", "0x000b7b34", "0x80a13f04", "Raster_InnerLoop14_LitTextureDetail", "selector", "SAME",
    ["Selector 14 resolves to 0x80a13f04 with primary/detail texture streams",
     "Lit palette lookup, alpha thresholds, and RGB565 secondary interpolation match"],
    ["selector14_disasm_80a13f04.json", "clipping_effects_candidates.json", "descriptor_table_0x80aeb330.json"], "The MIPS body inlines both Texture_GetPaletteEntry and ScreenBlitter_BlendSecondaryAlpha.")
add("Texture::GetPaletteEntry", "0x000c8024", "0x80a13fcc", "Texture_GetPaletteEntry_Inlined", "texture", "SAME",
    ["ARM computes ((index<<5)|intensity)*2 before adding texture palette +0x54",
     "MIPS selector 14 performs sra intensity,8; sll index,5; or; sll offset,1; palette load at 0x80a13fcc..0x80a13fe4"],
    ["selector14_disasm_80a13f04.json", "dryrun_80a13480.json"], inline("Selector 5 specializes the same expression to (index<<6)|0x1e at 0x80a1352c; no standalone helper rename is proposed."))
add("ScreenBlitter::BlendSecondaryAlpha", "0x000c80bc", "0x80a13fec", "ScreenBlitter_BlendSecondaryAlpha_Inlined", "texture", "SAME",
    ["Alpha <=1 leaves destination unchanged and alpha >=31 copies the source texel",
     "Intermediate alpha uses ((source-expanded - destination-expanded)*alpha + destination-expanded*32), then RGB565 masks"],
    ["selector14_disasm_80a13f04.json", "clipping_effects_candidates.json"], inline("The inlined sequence starts at 0x80a13fec and performs the RGB565 expansion/interpolation/repacking at 0x80a14008..0x80a1407c."))
add("Texture::PrepareScaledDraw", "0x000cec48", "0x80a12da0", "Texture_PrepareScaledDraw", "sprite", "SAME",
    ["Both derive X/Y scale ratios from source and destination extents",
     "Negative/oversized destination clipping adjusts source bounds and stores the packed framebuffer pointer"],
    ["early_candidates_b.json", "camera_candidates.json"], "The MIPS body is called by RenderSprite 0x80a20cc0 and uses soft-float conversion helpers classified separately as RUNTIME.")
add("Texture::FillColor16", "0x000ce6b8", "0x80a12bd8", "Texture_FillColor16", "texture", "SAME",
    ["Framebuffer addressing is (y*width+x)*4+pixelBase+2",
     "The loop writes the supplied high 16-bit word once per pixel"],
    ["near_billboard_projection_candidates.json"], "This is the high-half depth fill, not an inferred 32-bit host-pixel operation.")
add("Texture::FillColor32", "0x000ce804", "0x80a12c14", "Texture_FillColor32", "texture", "SAME",
    ["Framebuffer addressing is (y*width+x)*4+pixelBase",
     "The loop writes the supplied packed 32-bit depth/color word once per pixel"],
    ["near_billboard_projection_candidates.json"], "The native packed word is preserved; no portable presentation-channel inference is used.")
add("Lensflare::Render", "0x000ee7f8", "0x80a681ec", "Lensflare_Render", "effects", "SAME",
    ["ProjectPoint success, integer screen bounds, and storedDepth <= projectedDepth+100 gate drawing",
     "Five elements interpolate toward the unadjusted integer screen center and use additive blit mode 1"],
    ["clipping_effects_candidates.json", "raster_getdepth_inline_80a68278.json"], "The MIPS body calls 0x80a1f760 and inlines the packed-depth read at 0x80a682a4.")
add("Raster::GetDepth", "0x000eeb08", "0x80a682a4", "Raster_GetDepth_Inlined", "effects", "SAME",
    ["ARM indexes (y*width+x)*4 and returns the high 16-bit half of the packed framebuffer word",
     "MIPS Lensflare repeats that index sequence at 0x80a68288..0x80a682a0 and executes lhu +2 at 0x80a682a4"],
    ["raster_getdepth_inline_80a68278.json", "depth_lhu_0x2.json", "clipping_effects_candidates.json"], inline("This row identifies the exact Lensflare inline read, not the unrelated 0x80a10a1c presentation helper."))
add("BillboardGroup::Render", "0x001127c8", "0x80a4c17c", "BillboardGroup_Render", "effects", "SAME",
    ["Camera-forward XZ visibility test accepts dot products >=0",
     "Four roll-aligned strip vertices at each translated record render two textured triangles and restore blend/cull/lighting"],
    ["near_billboard_projection_candidates.json", "core_call_xrefs.json"], "The three DrawSequential callers separate this body from FakeShadow and GunFire.")
add("FakeShadow::Render", "0x000f1328", "0x80a6716c", "FakeShadow_Render", "effects", "SAME",
    ["Primary/secondary matrix product and twelve-vertex fan draw ten unlit triangles",
     "No texture, cull 0, depth writes off, stored depth bias 0x12c00, and state restoration match"],
    ["clipping_effects_candidates.json", "core_call_xrefs.json", ".agent_work/arm/raster/depth_bias_setters.json"], "ARM's API bias 0x12c0000 is shifted right eight by Raster_SetDepthBias, matching the direct MIPS stored value 0x12c00.")
add("Camera::SetViewport", "0x000fd41c", "0x80a5d708", "Camera_SetViewport", "projection", "SAME",
    ["Both store left/top/width/height in camera viewport-bound fields",
     "Both call Viewport_SetBounds on the embedded viewport and leave renderer application to separate wrapper behavior"],
    ["camera_candidates.json", "core_call_xrefs.json"], "Propagation into renderer state is not part of either body; constructor propagation was checked separately to avoid assigning it here.",
    arm_refs=[".agent_work/a320/raster/arm_camera_set_viewport.json"])

assert len(rows) == 50
arm_table = json.loads((ROOT / ARM / "descriptor_table_0x0015b650.json").read_text())
raw = (ROOT / "Raw_Binaries/7days_a320.bin").read_bytes()
base = 0x80A00000
address = 0x80AEB330
data = raw[address - base:address - base + 800]
assert len(data) == 800
assert hashlib.sha256(data).hexdigest() == "215531450a90d7bca2173dd16905f9f52bbb50cfc49db2bd37357412d4b5e805"
assert hashlib.sha256(raw).hexdigest() == "040ef60443cf937f3bd73f403593251a25d91aeb0021df9be69faeaa86123234"
descriptors = []
for selector in range(100):
    target, auxiliary = struct.unpack_from("<II", data, selector * 8)
    descriptors.append({"selector": selector, "descriptor_offset": f"0x{selector * 8:02x}",
                        "target": f"0x{target:08x}", "auxiliary": f"0x{auxiliary:08x}"})
a320_table = {
    "program": "/7days_a320.bin", "table_address": "0x80aeb330",
    "descriptor_count": 100, "words_per_descriptor": 2, "byte_length": 800,
    "sha256": hashlib.sha256(data).hexdigest(), "raw_hex": data.hex(),
    "unique_target_count": len({d["target"] for d in descriptors}),
    "source": "Raw_Binaries/7days_a320.bin at VA 0x80a00000 plus file offset; canonical image hash checked",
    "descriptors": descriptors,
}
assert a320_table["unique_target_count"] == 96
(ROOT / RAS / "descriptor_table_0x80aeb330.json").write_text(json.dumps(a320_table, indent=2) + "\n")
(ROOT / RAS / "descriptor_table_0x80aeb330.bin").write_bytes(data)

checked = {
    2: (0x80A1330C, "Raster_InnerLoop02_FlatBlend50", "dryrun_80a1330c.json"),
    4: (0x80A1330C, "Raster_InnerLoop02_FlatBlend50", "dryrun_80a1330c.json"),
    5: (0x80A13480, "Raster_InnerLoop05_TextureCopy", "dryrun_80a13480.json"),
    10: (0x80A13A6C, "Raster_InnerLoop10_LitTextureCopy", "dryrun_80a13a6c.json"),
    14: (0x80A13F04, "Raster_InnerLoop14_LitTextureDetail", "selector14_disasm_80a13f04.json"),
    27: (0x80A14F08, "Raster_InnerLoop27_DepthFlatBlend50", "dryrun_80a14f08.json"),
    29: (0x80A14F08, "Raster_InnerLoop27_DepthFlatBlend50", "dryrun_80a14f08.json"),
    52: (0x80A16DD4, "Raster_InnerLoop52_WriteFlatBlend50", "dryrun_80a16dd4.json"),
    54: (0x80A16DD4, "Raster_InnerLoop52_WriteFlatBlend50", "dryrun_80a16dd4.json"),
    77: (0x80A18D20, "Raster_InnerLoop77_TestWriteFlatBlend50", "dryrun_80a18d20.json"),
    79: (0x80A18D20, "Raster_InnerLoop77_TestWriteFlatBlend50", "dryrun_80a18d20.json"),
    80: (0x80A18EE0, "Raster_InnerLoop80_TestWriteTextureCopy", "dryrun_80a18ee0.json"),
    85: (0x80A195C4, "Raster_InnerLoop85_TestWriteLitTextureCopy", "dryrun_80a195c4.json"),
}
header = ["selector", "arm_table_addr", "arm_table_sha256", "arm_target", "arm_auxiliary",
          "arm_target_name", "a320_table_addr", "a320_table_sha256", "a320_target",
          "a320_auxiliary", "a320_candidate_name", "verification", "evidence_refs"]
tsv = ["\t".join(header)]
for selector, (arm_desc, mips_desc) in enumerate(zip(arm_table["descriptors"], descriptors)):
    if selector in checked:
        target, name, proof = checked[selector]
        assert int(mips_desc["target"], 16) == target
        verification = "INDEPENDENTLY_CHECKED"
        evidence = f"{RAS}/{proof};{RAS}/descriptor_table_0x80aeb330.json;{ARM}/descriptor_table_0x0015b650.json"
    else:
        name = ""
        verification = "DESCRIPTOR_ONLY"
        evidence = f"{RAS}/descriptor_table_0x80aeb330.json;{ARM}/descriptor_table_0x0015b650.json"
    arm_name = arm_desc.get("target_name") or ""
    tsv.append("\t".join([
        str(selector), arm_table["table_address"], arm_table["sha256"], arm_desc["target"],
        arm_desc["auxiliary"], arm_name, a320_table["table_address"], a320_table["sha256"],
        mips_desc["target"], mips_desc["auxiliary"], name, verification, evidence,
    ]))
(ROOT / RAS / "selector_table.tsv").write_text("\n".join(tsv) + "\n")

OUT.mkdir(parents=True, exist_ok=True)
for row in rows:
    assert list(row) == SCHEMA
    assert re.fullmatch(r"0x[0-9a-f]{8}", row["arm_addr"])
    assert row["mips_addr"] is None or re.fullmatch(r"0x[0-9a-f]{8}", row["mips_addr"])
    assert row["match"]["confidence"] in ("CONFIRMED", "PROBABLE", "SPECULATIVE")
    assert row["class"] in ("SAME", "ABI-COSMETIC", "DELTA", "REWRITE", "ARM-ONLY", "MIPS-ONLY",
                             "PLATFORM", "RUNTIME", "UNRESOLVED")
    assert (row["direction"] == "n/a") == (row["class"] == "SAME")
    assert row["evidence_refs"] and all((ROOT / ref).is_file() for ref in row["evidence_refs"]), row["id"]
    assert row["status"] == "proposed" and row["owner"] == "A2" and row["actions_applied"] == []
    if row["class"] == "UNRESOLVED":
        assert "NEXT STEP:" in row["notes"]
    if "_Inlined" in row["proposed_name"]:
        assert "comment-only" in row["notes"]
assert [r["id"] for r in rows] == [f"A2-RAS-{i:03d}" for i in range(1, 51)]
assert len({r["arm_addr"] for r in rows}) == 50

for count in (25, 50):
    path = OUT / f"mips_raster_matches.checkpoint-{count:03d}.jsonl"
    path.write_text("".join(json.dumps(row, separators=(",", ":")) + "\n" for row in rows[:count]))
final = OUT / "mips_raster_matches.jsonl"
final.write_text("".join(json.dumps(row, separators=(",", ":")) + "\n" for row in rows))
for count in (25, 50):
    checkpoint = [json.loads(line) for line in (OUT / f"mips_raster_matches.checkpoint-{count:03d}.jsonl").read_text().splitlines()]
    assert checkpoint == rows[:count]

conf = Counter(r["match"]["confidence"] for r in rows)
classes = Counter(r["class"] for r in rows)
resolved = sum(r["class"] != "UNRESOLVED" for r in rows)
lines = [
    "# B04 ARM/A320 raster/renderer first-pass proposals", "",
    "This package contains 50 A2 proposals for `/7days_a320.bin`. All rows are `status=proposed`, `owner=A2`, and `actions_applied=[]`. No native writeback, ledger merge, documentation edit, or portable-source edit was performed. Proposed classes are triage pending A0 merge and A3 semantic validation; directions remain `unknown` except `n/a` for SAME.", "",
    "## Coverage", "",
    "- Denominator: **50 bodies**; **50 resolved correspondences** and **0 unresolved numbered rows** (100% resolved, 100% triaged).",
    "- The denominator is the first 49 collector roots through FakeShadow plus the direct projection follow-up `Camera_SetViewport`. The collector actually contains a 50th root, `Texture_PrepareClippedDraw`; it is documented below as a supplementary unresolved probe rather than silently changing the stated denominator.",
    f"- Confidence: {dict(conf)}.",
    f"- Proposed classes: {dict(classes)}.",
    "- Inline rows identify instruction-level correspondences. They are comment-only candidates and do not assert standalone helper bodies or rename their containing functions.",
    "- This is a representative 50-body package, not complete semantic coverage of all 100 selectors.", "",
    "## Verified table anchors", "",
    "| Table | ARM | A320 | Entries / bytes | SHA-256 |", "|---|---:|---:|---:|---|",
    f"| Selector descriptors | `0x0015b650` | `0x80aeb330` | 100 two-word / 800 | ARM `004d54fc35112703e470b8f0b39059219ff358469195f4e84a78de97881021c8`; A320 `215531450a90d7bca2173dd16905f9f52bbb50cfc49db2bd37357412d4b5e805` |",
    "| Reciprocal | `0x00160080` | `0x80aeb850` | 65536 / 262144 | `fa2fc3c28cd4b018701f321a7d3ae83f09352eb69da1805648818424e77861e3` |", "",
    "Both selector tables have 96 unique targets. Their raw bytes and all 100 slots are in `.agent_work/a320/raster/selector_table.tsv`, backed by the two descriptor JSON files. The reciprocal hash and portable comparison are in `.agent_work/a320/geometry/table_anchors.tsv`.", "",
    "Independently checked A320 slots are 2/4 -> `0x80a1330c`, 5 -> `0x80a13480`, 10 -> `0x80a13a6c`, 14 -> `0x80a13f04`, 27/29 -> `0x80a14f08`, 52/54 -> `0x80a16dd4`, 77/79 -> `0x80a18d20`, 80 -> `0x80a18ee0`, and 85 -> `0x80a195c4`. Every other slot is marked `DESCRIPTOR_ONLY`; its table target is not promoted to a semantic claim.", "",
    "The A320 table has no direct Ghidra xref to `0x80aeb330`; signed LUI/addiu composition at `0x80a10bb0` and `0x80a114c0` resolves to it. Undefined selector bodies were inspected only with `disassemble_bytes dry_run=true`.", "",
    "## MIPS review checklist", "",
    "The mapping pass applied all 12 mandatory pitfalls: delay slots were assigned to their branch sites; Ghidra lifting was checked against disassembly; no PC-anchor/bal phantom functions were introduced; sign-extended immediates and LUI compensation were normalized; any unaligned access would be merged before deriving offsets; mult/div HI/LO and signedness were normalized; slt/sltu plus branches were used instead of ARM flag intuition; `$zero` and pseudo-ops were normalized; MIPS32 little-endian/no-FPU and soft-float RUNTIME boundaries were preserved; inlining/outlining/thunks/moved bodies were considered without making ONLY claims; save/frame patterns were not treated as deltas; and instruction/table bytes were decoded little-endian. Struct offsets come from MIPS loads/stores.", "",
    "## Row inventory", "",
    "| ID | Method | ARM | MIPS | Class | Confidence |", "|---|---|---:|---:|---|---|",
]
for row in rows:
    suffix = " inline" if "_Inlined" in row["proposed_name"] else ""
    lines.append(f"| {row['id']} | {row['class_method']} | `{row['arm_addr']}` | `{row['mips_addr']}`{suffix} | {row['class']} | {row['match']['confidence']} |")
lines += [
    "", "## Supplementary unresolved probe", "",
    "### Texture::PrepareClippedDraw (`0x000ce8a4`)", "",
    "The ARM body clips source/destination rectangles and initializes primary, secondary, and packed framebuffer pointers. `0x80a10a8c` is not this body: it tail-calls `0x80a124ec`, a clipped-polygon attribute-delta helper. `0x80a12da0` is the verified scaled-draw body. Searches for the unscaled source/destination fields did not prove a standalone, inlined, thunked, or moved counterpart. NEXT STEP: trace the ARM unscaled blit caller into the A320 blitter dispatch and inspect its direct source/destination setup, including field accesses expressed through computed pointers.", "",
    "Evidence: `.agent_work/arm/raster/000ce8a4.c`, `.agent_work/arm/raster/000ce8a4.asm`, `.agent_work/a320/raster/early_candidates_b.json`, `.agent_work/a320/raster/clipped_draw_gap_probes.json`, `.agent_work/a320/raster/clipped_draw_search_0x1da0.json`, `.agent_work/a320/raster/clipped_draw_search_0x1da4.json`, `.agent_work/a320/raster/clipped_draw_search_0x35a0.json`, `.agent_work/a320/raster/clipped_draw_search_0x35a8.json`.", "",
    "## Artifacts and validation", "",
    "- `.agent_work/outbox/A2/mips_raster_matches.checkpoint-025.jsonl`: rows 1–25.",
    "- `.agent_work/outbox/A2/mips_raster_matches.checkpoint-050.jsonl`: rows 1–50.",
    "- `.agent_work/outbox/A2/mips_raster_matches.jsonl`: all 50 rows.",
    "- `.agent_work/outbox/A2/mips_raster_matches.md`: this summary.",
    "- `.agent_work/a320/raster/selector_table.tsv`: all 100 dual-side slots, hashes, target names where independently checked, and evidence.",
    "- `.agent_work/a320/raster/build_proposals.py`: deterministic generator and validator.", "",
    "Validation checks sequential IDs, exact shared keys, address forms, non-null evidence arrays and existing evidence files, SAME/direction rules, inline comment-only notes, checkpoint prefixes, duplicate ARM roots, descriptor hashes/counts, and required selector targets. No current-name conflicts were found, so `raster_conflicts.jsonl` was not created.",
]
(OUT / "mips_raster_matches.md").write_text("\n".join(lines) + "\n")
print(f"rows=50 resolved={resolved} confidence={dict(conf)} classes={dict(classes)}")
print("checkpoints=25,50 selectors=100 independently_checked=13 unique_targets=96")
