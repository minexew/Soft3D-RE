# Reverse-engineering documentation

This index points to the **current** technical documentation. Read only the documents relevant to
the task; source code and tests remain the authoritative portable implementation, while ARM
disassembly is the authority for original behavior.

`Archive/` contains completed plans, superseded audits, resolved incidents, and session logs. It is
retained for historical research only. Do not read it for current behavior, API ownership,
validation status, or work planning, and do not make active documentation depend on it.

## File formats and parsers

| Document | Subject |
|---|---|
| `formats/filepak_api.md` | SPK archives and `s3dFilePak`. |
| `formats/s3dtex_format.md` | Legacy S3DTEX images and pixel conversion. |
| `formats/s3dsty_format.md` | S3DSTY lightmap styles. |
| `formats/sbn_format.md` | SBN fonts, strings, glyphs, and drawing. |
| `formats/sbp_format.md` | SBP maps, BSP loading/rendering, collision data, and lightmaps. |
| `formats/sdt_format.md` | SDT UI tables, dialogs, blitting, and configuration. |
| `formats/spl_format.md` | SPL Bezier camera paths and playback. |
| `formats/sst_format.md` | SST scripts, records, VM, tasks, and host interface. |
| `formats/soft3d_models_animations.md` | SOJ models, SAI animation, and Object runtime behavior. |

## Reusable engine and platform-neutral APIs

| Document | Subject |
|---|---|
| `engine/gameengine_api.md` | Engine lifecycle, queues, rendering, and presentation. |
| `engine/resmanager_api.md` | Resource-manager cache and lookup. |
| `engine/resource_parsing_api.md` | Resource objects and SAU/SOJ/SAI/STX loaders. |
| `engine/soft3d_geometry.md` | Matrix, projection, Plane/Ray, and PointCloud APIs. |
| `engine/soft3d_sdk_inventory.md` | Current native-to-portable API ownership, evidence, and exclusions. |
| `engine/symbian3rd_audio.md` | Audio decoding, mixer, voices, music, and positional sound. |
| `engine/symbian3rd_video.md` | Video lifecycle, presentation, timing, and SDL boundary. |
| `engine/symbian3rd_raster.md` | Software renderer, clipping, materials, and scanline selectors. |
| `engine/symbian3rd_shaders.md` | Presentation shaders and exact color/history behavior. |
| `engine/symbian3rd_effects.md` | Lensflare, billboards, fake shadows, gunfire, and fixed-point support. |
| `engine/symbian3rd_image.md` | Image loader and TGA decoding. |
| `engine/symbian3rd_input.md` | Input layout, state machine, and platform translation. |
| `engine/symbian3rd_io.md` | File IO and wide formatting. |
| `engine/symbian3rd_logging.md` | Native and portable logging. |
| `engine/replay_diagnostics.md` | Reconstruction-only S3DM movies, replay controls, RNG checkpoints, and runtime tracing. |
| `engine/symbian3rd_debug.md` | Memory diagnostics, FPS text, and dormant debug console. |
| `engine/symbian3rd_streams.md` | Streams, endian rules, and generic state serialization. |
| `engine/symbian3rd_units.md` | Messaging, units, state machines, physics, and BSP queries. |

## 7 Days game layer

| Document | Subject |
|---|---|
| `game/symbian3rd_game.md` | Game architecture, Scene, ownership, and subsystem map. |
| `game/game_data_tables.md` | Item/day/enemy data and fixed resource tables. |
| `game/gamesi_matrix.md` | Complete GameSI callback and integration matrix. |
| `game/game_object_inventory.md` | Game-owned native methods, corrections, and exclusions. |
| `game/symbian3rd_camera.md` | Game camera, triggers, transitions, and environment audio. |
| `game/symbian3rd_player.md` | Player, Sword, states, combat, QTE, inventory, and commands. |
| `game/symbian3rd_mapunits.md` | Things, map units, traps, and StayBox. |
| `game/symbian3rd_triggers.md` | All interaction trigger classes and persistence. |
| `game/symbian3rd_gameui.md` | GameUI, HUD, maps, inventory, dialogs, and extras. |
| `game/symbian3rd_enemy.md` | Common Enemy AI, pools, combat, commands, and persistence. |
| `game/symbian3rd_maidbully.md` | Maid and Bully families. |
| `game/symbian3rd_specialenemies.md` | Worm, Ghost, Lamper, and Weed. |
| `game/symbian3rd_namedenemies.md` | Victor, Sam, Prisoner, Kate, DarkKen, Lord, and Boss. |
| `game/symbian3rd_savegame.md` | Save slots, scene/unit streams, sidecars, and reconstruction. |
| `game/symbian3rd_license.md` | License protocol, authorization, device services, and vibration. |

## Binary analysis and lineage

| Document | Subject |
|---|---|
| `analysis/entry_point_analysis.md` | Symbian entry point, startup chain, and application objects. |
| `analysis/symbian3rd_relocations.md` | E32 relocation encoding and address mapping. |
| `analysis/symbian3rd_rtti.md` | RTTI layouts and class inventory. |
| `analysis/s2dsdk_correlation.md` | Confirmed Soft2D lineage and important differences. |

## Current status and validation

| Document | Subject |
|---|---|
| `status/refactoring_polish_roadmap.md` | Remaining correctness, validation, refactoring, and optional work. |
| `status/portable_parity_ledger.md` | ARM-to-portable audit coverage and open divergences. |
| `status/human_validation.md` | Human test protocol, current blocker, and walkthrough checklist. |
| `status/validation_limits.md` | Limits that apply to automated coverage and parity claims. |

## Maintenance rules

- Keep current behavior, layouts, native evidence, portable ownership, tests, and open questions in
  the appropriate active document.
- Remove superseded interpretations rather than retaining both the old and new version as equal
  guidance. If a correction needs explanation, state only the current conclusion and the evidence
  needed to avoid repeating the mistake.
- Move completed plans, milestone matrices, session handoffs, Ghidra writeback logs, and resolved
  incident narratives to `Archive/` when they no longer guide work.
- Do not use session/stage numbers as the main organization for active technical facts.
- Wrap prose to a readable width. Keep tables and code blocks valid; split or simplify tables when
  they become inventories better represented in source.
