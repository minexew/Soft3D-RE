# Reverse-engineering documentation

**Covers:** navigation to current technical, status, and validation documents.
**Read when:** selecting task-relevant documentation.
**Read instead:** `conventions.md` for shared rules; the linked subsystem file for current facts.

Read `conventions.md` once, then only task-relevant scope files. Never bulk-read `status/` or
`Archive/`. Approximate sizes are provided to keep LLM context loading deliberate.

`Archive/` contains historical plans, superseded audits, resolved incidents, and session logs. It
is not current technical guidance; active documents do not depend on it for current facts.

## File formats and parsers

| Document | Approx. size | Read when |
|---|---:|---|
| [`formats/filepak_api.md`](formats/filepak_api.md) | ~15 KiB | SPK archives and `s3dFilePak`. |
| [`formats/s3dsty_format.md`](formats/s3dsty_format.md) | ~3.6 KiB | S3DSTY lightmap styles. |
| [`formats/s3dtex_format.md`](formats/s3dtex_format.md) | ~5.5 KiB | Legacy S3DTEX images and pixel conversion. |
| [`formats/sbn_format.md`](formats/sbn_format.md) | ~20.5 KiB | SBN fonts, strings, glyphs, and drawing. |
| [`formats/sbp_format.md`](formats/sbp_format.md) | ~32 KiB | SBP maps, BSP loading/rendering, collision data, and lightmaps. |
| [`formats/sdt_format.md`](formats/sdt_format.md) | ~41.8 KiB| SDT UI tables, dialogs, blitting, and configuration. |
| [`formats/soft3d_models_animations.md`](formats/soft3d_models_animations.md) | ~20 KiB | SOJ models, SAI animation, and Object runtime behavior. |
| [`formats/spl_format.md`](formats/spl_format.md) | ~18 KiB | SPL Bezier camera paths and playback. |
| [`formats/sst_format.md`](formats/sst_format.md) | ~22 KiB | SST scripts, records, VM, tasks, and host interface. |

## Reusable engine and platform-neutral APIs

| Document | Approx. size | Read when |
|---|---:|---|
| [`engine/gameengine_api.md`](engine/gameengine_api.md) | ~19.1 KiB | Engine lifecycle, queues, rendering, and presentation. |
| [`engine/replay_diagnostics.md`](engine/replay_diagnostics.md) | ~15.5 KiB | Reconstruction-only S3DM movies, replay controls, RNG checkpoints, and runtime tracing. |
| [`engine/resmanager_api.md`](engine/resmanager_api.md) | ~7.9 KiB | Resource-manager cache and lookup. |
| [`engine/resource_parsing_api.md`](engine/resource_parsing_api.md) | ~12 KiB | Resource objects and SAU/SOJ/SAI/STX loaders. |
| [`engine/soft3d_geometry.md`](engine/soft3d_geometry.md) | ~24 KiB | Matrix, projection, Plane/Ray, and PointCloud APIs. |
| [`engine/soft3d_sdk_inventory.md`](engine/soft3d_sdk_inventory.md) | ~28 KiB | Current native-to-portable API ownership, evidence, and exclusions. |
| [`engine/symbian3rd_audio.md`](engine/symbian3rd_audio.md) | ~25 KiB | Audio decoding, mixer, voices, music, and positional sound. |
| [`engine/symbian3rd_debug.md`](engine/symbian3rd_debug.md) | ~7.0 KiB | Memory diagnostics, FPS text, and dormant debug console. |
| [`engine/symbian3rd_effects.md`](engine/symbian3rd_effects.md) | ~12 KiB | Lensflare, billboards, fake shadows, gunfire, and fixed-point support. |
| [`engine/symbian3rd_image.md`](engine/symbian3rd_image.md) | ~3.8 KiB | Image loader and TGA decoding. |
| [`engine/symbian3rd_input.md`](engine/symbian3rd_input.md) | ~14 KiB | Input layout, state machine, and platform translation. |
| [`engine/symbian3rd_io.md`](engine/symbian3rd_io.md) | ~13 KiB | File IO and wide formatting. |
| [`engine/symbian3rd_logging.md`](engine/symbian3rd_logging.md) | ~7.4 KiB | Native and portable logging. |
| [`engine/symbian3rd_raster.md`](engine/symbian3rd_raster.md) | ~17 KiB | Software renderer, clipping, materials, and scanline selectors. |
| [`engine/symbian3rd_shaders.md`](engine/symbian3rd_shaders.md) | ~13 KiB | Presentation shaders and exact color/history behavior. |
| [`engine/symbian3rd_streams.md`](engine/symbian3rd_streams.md) | ~16 KiB | Streams, endian rules, and generic state serialization. |
| [`engine/symbian3rd_units.md`](engine/symbian3rd_units.md) | ~28 KiB | Messaging, units, state machines, physics, and BSP queries. |
| [`engine/symbian3rd_video.md`](engine/symbian3rd_video.md) | ~24 KiB | Video lifecycle, presentation, timing, and SDL boundary. |

## 7 Days game layer

| Document | Approx. size | Read when |
|---|---:|---|
| [`game/game_data_tables.md`](game/game_data_tables.md) | ~13 KiB | Item/day/enemy data and fixed resource tables. |
| [`game/game_object_inventory.md`](game/game_object_inventory.md) | ~14 KiB | Game-owned native methods, corrections, and exclusions. |
| [`game/gamesi_matrix.md`](game/gamesi_matrix.md) | ~29 KiB | Complete GameSI callback and integration matrix. |
| [`game/symbian3rd_camera.md`](game/symbian3rd_camera.md) | ~29 KiB | Game camera, triggers, transitions, and environment audio. |
| [`game/symbian3rd_enemy.md`](game/symbian3rd_enemy.md) | ~30 KiB | Common Enemy AI, pools, combat, commands, and persistence. |
| [`game/symbian3rd_game.md`](game/symbian3rd_game.md) | ~38.3 KiB | Game architecture, Scene, ownership, and subsystem map. |
| [`game/symbian3rd_gameui.md`](game/symbian3rd_gameui.md) | ~43.7 KiB | GameUI, HUD, maps, inventory, dialogs, and extras. |
| [`game/symbian3rd_license.md`](game/symbian3rd_license.md) | ~34.1 KiB | License protocol, authorization, device services, and vibration. |
| [`game/symbian3rd_maidbully.md`](game/symbian3rd_maidbully.md) | ~23 KiB | Maid and Bully families. |
| [`game/symbian3rd_mapunits.md`](game/symbian3rd_mapunits.md) | ~19 KiB | Things, map units, traps, and StayBox. |
| [`game/symbian3rd_namedenemies.md`](game/symbian3rd_namedenemies.md) | ~23 KiB | Victor, Sam, Prisoner, Kate, DarkKen, Lord, and Boss. |
| [`game/symbian3rd_player.md`](game/symbian3rd_player.md) | ~44.1 KiB | Player, Sword, states, combat, QTE, inventory, and commands. |
| [`game/symbian3rd_savegame.md`](game/symbian3rd_savegame.md) | ~14.9 KiB | Save slots, scene/unit streams, sidecars, and reconstruction. |
| [`game/symbian3rd_specialenemies.md`](game/symbian3rd_specialenemies.md) | ~17 KiB | Worm, Ghost, Lamper, and Weed. |
| [`game/symbian3rd_triggers.md`](game/symbian3rd_triggers.md) | ~27 KiB | All interaction trigger classes and persistence. |

## Binary analysis and lineage

| Document | Approx. size | Read when |
|---|---:|---|
| [`analysis/a320_entry_point_analysis.md`](analysis/a320_entry_point_analysis.md) | ~7.0 KiB | Dingoo CCDL extraction, MIPS image layout, imports, and startup chain. |
| [`analysis/arm_a320_body_delta_inventory.md`](analysis/arm_a320_body_delta_inventory.md) | ~9.6 KiB| Thin ARM/A320 delta index: ledger-derived stats, open questions, errata pointers, package index. Start here. |
| [`analysis/arm_a320_core_deltas.md`](analysis/arm_a320_core_deltas.md) | ~5.6 KiB| Core family navigation and the canonical verbatim `DOC-WRONG` errata table (with owner links). |
| [`analysis/arm_a320_core_resources_streams.md`](analysis/arm_a320_core_resources_streams.md) | ~21.8 KiB| Confirmed core deltas (57 rows) for resources, animation, streams, configuration, and engine lifecycle/teardown. |
| [`analysis/arm_a320_core_math_geometry.md`](analysis/arm_a320_core_math_geometry.md) | ~10.9 KiB| Confirmed core deltas (24 rows) for fixed-point scalar/vector/matrix math, trigonometry, and ray/segment geometry. |
| [`analysis/arm_a320_core_render_game.md`](analysis/arm_a320_core_render_game.md) | ~38.9 KiB| Confirmed core deltas (62 rows) for renderer/raster/shaders, dialog/UI, presentation, units, and teardown. |
| [`analysis/arm_a320_platform_bodies.md`](analysis/arm_a320_platform_bodies.md) | ~2.5 KiB| Platform/runtime family navigation and canonical shared markers (`—` ARM offset, `source=A4-P-`, `(N/A)`). |
| [`analysis/arm_a320_platform_io.md`](analysis/arm_a320_platform_io.md) | ~15.1 KiB | Platform interface mappings (37 rows) for FilePak/SPK, `fsys_*`/file IO, wide paths, and path encodings. |
| [`analysis/arm_a320_platform_av.md`](analysis/arm_a320_platform_av.md) | ~25.0 KiB | Platform interface mappings (54 rows) for audio/waveout/voice device code and LCD/`VID_impl` video. |
| [`analysis/arm_a320_platform_system.md`](analysis/arm_a320_platform_system.md) | ~25.2 KiB| Platform mappings (43 rows) for OS/input/USB/serial/cache/launcher plus 21 original `RUNTIME` rows. |
| [`analysis/arm_a320_runtime_additional.md`](analysis/arm_a320_runtime_additional.md) | ~14.4 KiB| 137 additional runtime rows for string/memory, soft-float, LZW, C++ exception, and DWARF bodies. |
| [`analysis/arm_a320_candidates.md`](analysis/arm_a320_candidates.md) | ~8.2 KiB | The 12 unresolved candidate rows with verbatim confidence/status, absence caveats, and next steps. |
| [`analysis/arm_a320_ledger.jsonl`](analysis/arm_a320_ledger.jsonl) | ~1595.4 KiB| Byte-verbatim 1006-row ledger snapshot (row source of truth). Query by ID/class; do not bulk-read into context. |
| [`analysis/evidence/README.md`](analysis/evidence/README.md) | ~7.8 KiB| Frozen evidence package tree and mapping from embedded provenance paths to committed evidence paths. |
| [`analysis/symbian3rd_entry_point_analysis.md`](analysis/symbian3rd_entry_point_analysis.md) | ~3.8 KiB | Symbian entry point, startup chain, and application objects. |
| [`analysis/s2dsdk_correlation.md`](analysis/s2dsdk_correlation.md) | ~21 KiB | Confirmed Soft2D lineage and important differences. |
| [`analysis/symbian3rd_relocations.md`](analysis/symbian3rd_relocations.md) | ~5.2 KiB | E32 relocation encoding and address mapping. |
| [`analysis/symbian3rd_rtti.md`](analysis/symbian3rd_rtti.md) | ~24 KiB | RTTI layouts and class inventory. |

## Current status and validation

| Document | Approx. size | Read when |
|---|---:|---|
| [`conventions.md`](conventions.md) | ~11.6 KiB | Shared evidence, address, cross-binary, disposition, safety, table, and documentation rules. |
| [`status/portable_parity_ledger.md`](status/portable_parity_ledger.md) | ~0.8 KiB | Current parity, validation, and historical-handoff routing. |
| [`status/refactoring_polish_roadmap.md`](status/refactoring_polish_roadmap.md) | ~23 KiB | Remaining tasks, exits, gates, and execution order. |
| [`status/parity/INDEX.md`](status/parity/INDEX.md) | ~12.2 KiB | Parity coverage, disposition roll-up, and open-item routing. |
| [`status/human_validation.md`](status/human_validation.md) | ~43.1 KiB | Human protocol, reproduction/test baseline, and current issue states. |
| [`status/walkthrough_checklist.md`](status/walkthrough_checklist.md) | ~42 KiB | Human-only walkthrough, extras, branches, and regression checklist. |
| [`status/validation_limits.md`](status/validation_limits.md) | ~2.1 KiB | Canonical limits on automated and human validation claims. |

### Individual parity scopes

| Document | Approx. size | Read when |
|---|---:|---|
| [`status/parity/P04.md`](status/parity/P04.md) | ~32 KiB | Parity rows for math, geometry, SPL, generic camera. |
| [`status/parity/P05.md`](status/parity/P05.md) | ~23 KiB | Parity rows for IO, streams, archives, resources, images. |
| [`status/parity/P06.md`](status/parity/P06.md) | ~23 KiB | Parity rows for lifecycle, input, video, application. |
| [`status/parity/P07.md`](status/parity/P07.md) | ~13 KiB | Parity rows for SST VM and GameSI. |
| [`status/parity/P08.md`](status/parity/P08.md) | ~24.8 KiB | Parity rows for scene and game camera. |
| [`status/parity/P09.md`](status/parity/P09.md) | ~17 KiB | Parity rows for units, physics, collision, paths. |
| [`status/parity/P10.md`](status/parity/P10.md) | ~22 KiB | Parity rows for map units and triggers. |
| [`status/parity/P11.md`](status/parity/P11.md) | ~24.3 KiB| Parity rows for player and sword. |
| [`status/parity/P12.md`](status/parity/P12.md) | ~16 KiB | Parity rows for common enemy/pools. |
| [`status/parity/P13.md`](status/parity/P13.md) | ~14 KiB | Parity rows for Maid/Bully. |
| [`status/parity/P14.md`](status/parity/P14.md) | ~12 KiB | Parity rows for special enemies. |
| [`status/parity/P15.md`](status/parity/P15.md) | ~19 KiB | Parity rows for named enemies/Lord/Boss. |
| [`status/parity/P16.md`](status/parity/P16.md) | ~40.9 KiB | Parity rows for generic UI/menus/config/extras. |
| [`status/parity/P17.md`](status/parity/P17.md) | ~36.9 KiB | Parity rows for concrete GameUI/items/unlocks. |
| [`status/parity/P18.md`](status/parity/P18.md) | ~32.4 KiB | Parity rows for save/load continuation. |
| [`status/parity/P19.md`](status/parity/P19.md) | ~2.7 KiB | Parity rows for objects/models/animation/effects. |
| [`status/parity/P20.md`](status/parity/P20.md) | ~1.9 KiB | Parity rows for raster/BSP/shaders. |
| [`status/parity/P21.md`](status/parity/P21.md) | ~29.9 KiB | Parity rows for audio/license/platform. |
| [`status/parity/replay.md`](status/parity/replay.md) | ~2.0 KiB | Parity rows for replay diagnostics evidence. |

## Maintenance rules

See `conventions.md` for canonical evidence, disposition, addressing, closure, and documentation
hygiene rules. Historical relocation details are indexed in `Archive/README.md`; they are not
required for current work.
