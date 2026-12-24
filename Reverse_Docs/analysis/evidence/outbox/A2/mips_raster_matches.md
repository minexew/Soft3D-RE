# B04 ARM/A320 raster/renderer first-pass proposals

This package contains 50 A2 proposals for `/7days_a320.bin`. All rows are `status=proposed`, `owner=A2`, and `actions_applied=[]`. No native writeback, ledger merge, documentation edit, or portable-source edit was performed. Proposed classes are triage pending A0 merge and A3 semantic validation; directions remain `unknown` except `n/a` for SAME.

## Coverage

- Denominator: **50 bodies**; **50 resolved correspondences** and **0 unresolved numbered rows** (100% resolved, 100% triaged).
- The denominator is the first 49 collector roots through FakeShadow plus the direct projection follow-up `Camera_SetViewport`. The collector actually contains a 50th root, `Texture_PrepareClippedDraw`; it is documented below as a supplementary unresolved probe rather than silently changing the stated denominator.
- Confidence: {'CONFIRMED': 50}.
- Proposed classes: {'SAME': 43, 'DELTA': 4, 'REWRITE': 3}.
- Inline rows identify instruction-level correspondences. They are comment-only candidates and do not assert standalone helper bodies or rename their containing functions.
- This is a representative 50-body package, not complete semantic coverage of all 100 selectors.

## Verified table anchors

| Table | ARM | A320 | Entries / bytes | SHA-256 |
|---|---:|---:|---:|---|
| Selector descriptors | `0x0015b650` | `0x80aeb330` | 100 two-word / 800 | ARM `004d54fc35112703e470b8f0b39059219ff358469195f4e84a78de97881021c8`; A320 `215531450a90d7bca2173dd16905f9f52bbb50cfc49db2bd37357412d4b5e805` |
| Reciprocal | `0x00160080` | `0x80aeb850` | 65536 / 262144 | `fa2fc3c28cd4b018701f321a7d3ae83f09352eb69da1805648818424e77861e3` |

Both selector tables have 96 unique targets. Their raw bytes and all 100 slots are in `.agent_work/a320/raster/selector_table.tsv`, backed by the two descriptor JSON files. The reciprocal hash and portable comparison are in `.agent_work/a320/geometry/table_anchors.tsv`.

Independently checked A320 slots are 2/4 -> `0x80a1330c`, 5 -> `0x80a13480`, 10 -> `0x80a13a6c`, 14 -> `0x80a13f04`, 27/29 -> `0x80a14f08`, 52/54 -> `0x80a16dd4`, 77/79 -> `0x80a18d20`, 80 -> `0x80a18ee0`, and 85 -> `0x80a195c4`. Every other slot is marked `DESCRIPTOR_ONLY`; its table target is not promoted to a semantic claim.

The A320 table has no direct Ghidra xref to `0x80aeb330`; signed LUI/addiu composition at `0x80a10bb0` and `0x80a114c0` resolves to it. Undefined selector bodies were inspected only with `disassemble_bytes dry_run=true`.

## MIPS review checklist

The mapping pass applied all 12 mandatory pitfalls: delay slots were assigned to their branch sites; Ghidra lifting was checked against disassembly; no PC-anchor/bal phantom functions were introduced; sign-extended immediates and LUI compensation were normalized; any unaligned access would be merged before deriving offsets; mult/div HI/LO and signedness were normalized; slt/sltu plus branches were used instead of ARM flag intuition; `$zero` and pseudo-ops were normalized; MIPS32 little-endian/no-FPU and soft-float RUNTIME boundaries were preserved; inlining/outlining/thunks/moved bodies were considered without making ONLY claims; save/frame patterns were not treated as deltas; and instruction/table bytes were decoded little-endian. Struct offsets come from MIPS loads/stores.

## Row inventory

| ID | Method | ARM | MIPS | Class | Confidence |
|---|---|---:|---:|---|---|
| A2-RAS-001 | Renderer::Constructor | `0x000b0454` | `0x80a1b074` | SAME | CONFIRMED |
| A2-RAS-002 | Renderer::DrawSequential | `0x000b106c` | `0x80a1b7bc` | SAME | CONFIRMED |
| A2-RAS-003 | Renderer::DrawIndexed | `0x000b1404` | `0x80a1ba44` | SAME | CONFIRMED |
| A2-RAS-004 | Renderer::DrawIndexedTextured | `0x000b1c38` | `0x80a1bfe8` | SAME | CONFIRMED |
| A2-RAS-005 | Renderer::PrepareDrawState | `0x000b5144` | `0x80ae22cc` | SAME | CONFIRMED |
| A2-RAS-006 | Renderer::UpdateViewProjection | `0x00050e4c` | `0x80a5cf7c` inline | SAME | CONFIRMED |
| A2-RAS-007 | Renderer::ProjectPoint | `0x000b3bb4` | `0x80a1f760` | SAME | CONFIRMED |
| A2-RAS-008 | Renderer::ProjectVertex | `0x000b5988` | `0x80a1e188` inline | SAME | CONFIRMED |
| A2-RAS-009 | Viewport::ProjectVertex | `0x000d77a8` | `0x80a22ac4` | DELTA | CONFIRMED |
| A2-RAS-010 | Renderer::CheckTriangleWinding | `0x000b4a6c` | `0x80a21574` | SAME | CONFIRMED |
| A2-RAS-011 | Renderer::ComputeVertexLighting | `0x000b4be8` | `0x80a2161c` | REWRITE | CONFIRMED |
| A2-RAS-012 | Plane::SetFromPointNormal | `0x000b5490` | `0x80ae242c` inline | SAME | CONFIRMED |
| A2-RAS-013 | Renderer::RenderSprite | `0x000b446c` | `0x80a20cc0` | SAME | CONFIRMED |
| A2-RAS-014 | Renderer::ClipAndRasterizeTriangle | `0x000b2d54` | `0x80a1e0e0` | SAME | CONFIRMED |
| A2-RAS-015 | Renderer::TransformVertex | `0x000b20d4` | `0x80a1c304` | DELTA | CONFIRMED |
| A2-RAS-016 | Renderer::TransformVertexStreams | `0x000b23e0` | `0x80a1d214` | SAME | CONFIRMED |
| A2-RAS-017 | Renderer::ClipNearEdge | `0x000d5f2c` | `0x80a0ba5c` | REWRITE | CONFIRMED |
| A2-RAS-018 | Renderer::ClipPolygonEdge | `0x000d5504` | `0x80a0a5e0` | SAME | CONFIRMED |
| A2-RAS-019 | Viewport::SetBounds | `0x000d75e0` | `0x80a22a50` | SAME | CONFIRMED |
| A2-RAS-020 | Raster::Constructor | `0x000c98c8` | `0x80a10718` | SAME | CONFIRMED |
| A2-RAS-021 | Raster::SetTexture | `0x000ca194` | `0x80a10a50` | SAME | CONFIRMED |
| A2-RAS-022 | Raster::SetTextureEnabled | `0x000b5918` | `0x80a1e2c4` inline | SAME | CONFIRMED |
| A2-RAS-023 | Raster::PrepareTriangle | `0x000ca29c` | `0x80a10aa8` | SAME | CONFIRMED |
| A2-RAS-024 | Raster::SelectEdgeOrder | `0x000ca600` | `0x80a10c3c` | SAME | CONFIRMED |
| A2-RAS-025 | Raster::PrepareClippedPolygon | `0x000cba40` | `0x80a11388` | SAME | CONFIRMED |
| A2-RAS-026 | Raster::SelectPolygonExtrema | `0x000cbd38` | `0x80a114f8` | SAME | CONFIRMED |
| A2-RAS-027 | Raster::RasterizePolygon | `0x000cc24c` | `0x80a11734` | SAME | CONFIRMED |
| A2-RAS-028 | Raster::ComputeAttributeDeltas | `0x000cdcb8` | `0x80a1200c` | REWRITE | CONFIRMED |
| A2-RAS-029 | Raster::SetupEdge | `0x000ce170` | `0x80a129d4` | SAME | CONFIRMED |
| A2-RAS-030 | Raster::ComputeEdgeStep | `0x000c93ac` | `0x80a10368` | SAME | CONFIRMED |
| A2-RAS-031 | Raster::EmitScanline | `0x000ce27c` | `0x80a12a38` | SAME | CONFIRMED |
| A2-RAS-032 | Raster::InnerLoop05_TextureCopy | `0x000b60c8` | `0x80a13480` | SAME | CONFIRMED |
| A2-RAS-033 | Raster::InnerLoop02_FlatBlend50 | `0x000b5d98` | `0x80a1330c` | SAME | CONFIRMED |
| A2-RAS-034 | Raster::InnerLoop27_DepthFlatBlend50 | `0x000ba10c` | `0x80a14f08` | SAME | CONFIRMED |
| A2-RAS-035 | Raster::InnerLoop52_WriteFlatBlend50 | `0x000beb58` | `0x80a16dd4` | SAME | CONFIRMED |
| A2-RAS-036 | Raster::InnerLoop77_TestWriteFlatBlend50 | `0x000c36f4` | `0x80a18d20` | SAME | CONFIRMED |
| A2-RAS-037 | Raster::InnerLoop80_TestWriteTextureCopy | `0x000c3b24` | `0x80a18ee0` | DELTA | CONFIRMED |
| A2-RAS-038 | Raster::InnerLoop85_TestWriteLitTextureCopy | `0x000c4a18` | `0x80a195c4` | DELTA | CONFIRMED |
| A2-RAS-039 | Raster::InnerLoop10_LitTextureCopy | `0x000b6f2c` | `0x80a13a6c` | SAME | CONFIRMED |
| A2-RAS-040 | Raster::InnerLoop14_LitTextureDetail | `0x000b7b34` | `0x80a13f04` | SAME | CONFIRMED |
| A2-RAS-041 | Texture::GetPaletteEntry | `0x000c8024` | `0x80a13fcc` inline | SAME | CONFIRMED |
| A2-RAS-042 | ScreenBlitter::BlendSecondaryAlpha | `0x000c80bc` | `0x80a13fec` inline | SAME | CONFIRMED |
| A2-RAS-043 | Texture::PrepareScaledDraw | `0x000cec48` | `0x80a12da0` | SAME | CONFIRMED |
| A2-RAS-044 | Texture::FillColor16 | `0x000ce6b8` | `0x80a12bd8` | SAME | CONFIRMED |
| A2-RAS-045 | Texture::FillColor32 | `0x000ce804` | `0x80a12c14` | SAME | CONFIRMED |
| A2-RAS-046 | Lensflare::Render | `0x000ee7f8` | `0x80a681ec` | SAME | CONFIRMED |
| A2-RAS-047 | Raster::GetDepth | `0x000eeb08` | `0x80a682a4` inline | SAME | CONFIRMED |
| A2-RAS-048 | BillboardGroup::Render | `0x001127c8` | `0x80a4c17c` | SAME | CONFIRMED |
| A2-RAS-049 | FakeShadow::Render | `0x000f1328` | `0x80a6716c` | SAME | CONFIRMED |
| A2-RAS-050 | Camera::SetViewport | `0x000fd41c` | `0x80a5d708` | SAME | CONFIRMED |

## Supplementary unresolved probe

### Texture::PrepareClippedDraw (`0x000ce8a4`)

The ARM body clips source/destination rectangles and initializes primary, secondary, and packed framebuffer pointers. `0x80a10a8c` is not this body: it tail-calls `0x80a124ec`, a clipped-polygon attribute-delta helper. `0x80a12da0` is the verified scaled-draw body. Searches for the unscaled source/destination fields did not prove a standalone, inlined, thunked, or moved counterpart. NEXT STEP: trace the ARM unscaled blit caller into the A320 blitter dispatch and inspect its direct source/destination setup, including field accesses expressed through computed pointers.

Evidence: `.agent_work/arm/raster/000ce8a4.c`, `.agent_work/arm/raster/000ce8a4.asm`, `.agent_work/a320/raster/early_candidates_b.json`, `.agent_work/a320/raster/clipped_draw_gap_probes.json`, `.agent_work/a320/raster/clipped_draw_search_0x1da0.json`, `.agent_work/a320/raster/clipped_draw_search_0x1da4.json`, `.agent_work/a320/raster/clipped_draw_search_0x35a0.json`, `.agent_work/a320/raster/clipped_draw_search_0x35a8.json`.

## Artifacts and validation

- `.agent_work/outbox/A2/mips_raster_matches.checkpoint-025.jsonl`: rows 1–25.
- `.agent_work/outbox/A2/mips_raster_matches.checkpoint-050.jsonl`: rows 1–50.
- `.agent_work/outbox/A2/mips_raster_matches.jsonl`: all 50 rows.
- `.agent_work/outbox/A2/mips_raster_matches.md`: this summary.
- `.agent_work/a320/raster/selector_table.tsv`: all 100 dual-side slots, hashes, target names where independently checked, and evidence.
- `.agent_work/a320/raster/build_proposals.py`: deterministic generator and validator.

Validation checks sequential IDs, exact shared keys, address forms, non-null evidence arrays and existing evidence files, SAME/direction rules, inline comment-only notes, checkpoint prefixes, duplicate ARM roots, descriptor hashes/counts, and required selector targets. No current-name conflicts were found, so `raster_conflicts.jsonl` was not created.
