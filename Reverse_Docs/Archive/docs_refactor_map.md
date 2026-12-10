# Documentation refactor relocation map

Historical planning artifact for the 2026 documentation-only refactor. Active documents do not
depend on this map for current behavior. The pre-refactor revision is `d7bc5686f`.

## Classification and preservation contract

- **CURRENT FACT:** behavior, layouts, addresses, portable ownership, current dispositions, tests,
  safety boundaries, UNVERIFIED bookmarks, and open issues. Keep once in the listed active location.
- **AUDIT EVIDENCE:** row-level native comparisons and directed scenarios. Keep in the owning
  `status/parity/PNN.md`; move the native-behavior field to the listed subsystem owner and link it.
- **HISTORY:** session handoffs, closeouts, censuses, superseded risks, and correction narratives.
  Preserve in `Archive/sessions/portable_parity_ledger_pre_refactor.md` or the existing archived
  roadmap snapshot; never use the archive as active guidance.
- **BOILERPLATE:** repeated evidence/authority/address/disposition/safety/matrix text. Canonicalize
  in `conventions.md`, `status/human_validation.md`, or `status/validation_limits.md` and link.
- **TOOL NOISE:** save tokens, failed bulk calls, clock-skew messages, and readback acknowledgements.
  Omit from active files. The complete historical ledger remains archived; future sessions should
  rely on Git history rather than adding this noise again.

Every original ledger row is parsed mechanically. Its ID, native cell, portable cell, disposition,
test cell, hypothesis cell, and current fix/evidence are retained verbatim except explicit tool-noise
phrases. The native-behavior cell moves verbatim to its subsystem owner. Coverage rows are retained
without their per-session Matrix-state prose. No TSV sidecar is introduced.

## Global relocations

| Old file + block | Class | New canonical location |
|---|---|---|
| `README.md` / Maintenance rules | BOILERPLATE | `conventions.md`; index retains only reading rules |
| `status/portable_parity_ledger.md` / Purpose and status | CURRENT FACT + BOILERPLATE | `status/parity/INDEX.md`, with human caveats in `status/human_validation.md` |
| ledger / Evidence and disposition rules | BOILERPLATE | `conventions.md` |
| ledger / Function-entry template | BOILERPLATE | `conventions.md`, using the seven-column parity schema |
| ledger / Source-surface coverage matrix | CURRENT FACT + HISTORY | `status/parity/INDEX.md` and each scope file; session state text archived |
| ledger / Open observed divergences and audit routing | CURRENT FACT + HISTORY | Current issue rows in `status/human_validation.md`; open audit links in `status/parity/INDEX.md`; stale D2-B001 text archived |
| ledger / Phase-gate accounting | BOILERPLATE | `conventions.md` and roadmap gates |
| ledger / all Session/Pnn handoff, closeout, validation, writeback, census, ranked-risk blocks | HISTORY + TOOL NOISE | `Archive/sessions/portable_parity_ledger_pre_refactor.md`; current rows/issues remain active |
| `status/refactoring_polish_roadmap.md` / Purpose evidence rules | BOILERPLATE | `conventions.md` |
| roadmap / Implementation contract §5 | CURRENT RULE | `conventions.md` doc-hygiene rule; roadmap links |
| roadmap / each Status paragraph | HISTORY | Existing `Archive/refactoring_polish_roadmap_with_completed_sessions.md`; active phase gets one line + scope link |
| roadmap / tasks, exits, gates, execution order | CURRENT FACT | Unchanged in `status/refactoring_polish_roadmap.md` |
| `engine/soft3d_sdk_inventory.md` / all tables | CURRENT FACT + AUDIT EVIDENCE | Same file as native → portable → disposition → doc/test crosswalk; detailed semantics remain in subsystem docs and parity rows |
| `status/human_validation.md` / Purpose through Run and persistence records | CURRENT FACT + BOILERPLATE | Compact `status/human_validation.md`; global limits link to validation_limits |
| human_validation / Content-matrix conventions through final checklist | CURRENT FACT | `status/walkthrough_checklist.md` (human-only) |
| human_validation / Current result summary | CURRENT FACT | Compact human_validation, consolidated with the canonical closure caveat |
| every active subsystem / Verification or Ghidra state | AUDIT EVIDENCE + HISTORY | One line with test/parity links; current test names remain in parity rows; narratives archived |
| every active subsystem / correction-history prose | HISTORY + CURRENT FACT | Keep only current behavior in place; old interpretation survives in archived ledger/Git |

## Ledger heading relocation inventory

Rows under an evidence heading follow the row-preservation contract above rather than being
summarized. Unheaded prose directly attached to an evidence table follows that table only when it
states a current boundary; handoff prose follows the HISTORY destination.

| Old heading | Class | Destination |
|---|---|---|
| Fixed-point arithmetic and geometry | HISTORY / TOOL NOISE | `Archive/sessions/portable_parity_ledger_pre_refactor.md`; current facts extracted to parity/human docs |
| P04-A scalar fixed-point evidence | AUDIT EVIDENCE | `status/parity/P04.md`; behavior → ../engine/soft3d_geometry.md and ../formats/spl_format.md |
| Session-04 handoff and systemic sweep | HISTORY / TOOL NOISE | `Archive/sessions/portable_parity_ledger_pre_refactor.md`; current facts extracted to parity/human docs |
| P04-A color, endian, base-math, RNG, and sort evidence | AUDIT EVIDENCE | `status/parity/P04.md`; behavior → ../engine/soft3d_geometry.md and ../formats/spl_format.md |
| P04-A1 handoff and systemic sweep | HISTORY / TOOL NOISE | `Archive/sessions/portable_parity_ledger_pre_refactor.md`; current facts extracted to parity/human docs |
| P04-A vector and quaternion evidence | AUDIT EVIDENCE | `status/parity/P04.md`; behavior → ../engine/soft3d_geometry.md and ../formats/spl_format.md |
| P04-A2 handoff and systemic sweep | HISTORY / TOOL NOISE | `Archive/sessions/portable_parity_ledger_pre_refactor.md`; current facts extracted to parity/human docs |
| P04-B matrices, bounds, geometry, SPL, and camera evidence | AUDIT EVIDENCE | `status/parity/P04.md`; behavior → ../engine/soft3d_geometry.md and ../formats/spl_format.md |
| P04-B handoff and systemic sweep | HISTORY / TOOL NOISE | `Archive/sessions/portable_parity_ledger_pre_refactor.md`; current facts extracted to parity/human docs |
| Base IO, streams, archives, resources, and images | HISTORY / TOOL NOISE | `Archive/sessions/portable_parity_ledger_pre_refactor.md`; current facts extracted to parity/human docs |
| P05-A base IO, formatting, and logging evidence | AUDIT EVIDENCE | `status/parity/P05.md`; behavior → ../engine/symbian3rd_io.md, symbian3rd_streams.md, resource_parsing_api.md, resmanager_api.md, symbian3rd_audio.md, symbian3rd_image.md; ../formats/filepak_api.md and soft3d_models_animations.md |
| P05-B memory/file stream evidence | AUDIT EVIDENCE | `status/parity/P05.md`; behavior → ../engine/symbian3rd_io.md, symbian3rd_streams.md, resource_parsing_api.md, resmanager_api.md, symbian3rd_audio.md, symbian3rd_image.md; ../formats/filepak_api.md and soft3d_models_animations.md |
| P05-C SPK, resource paths, and cache evidence | AUDIT EVIDENCE | `status/parity/P05.md`; behavior → ../engine/symbian3rd_io.md, symbian3rd_streams.md, resource_parsing_api.md, resmanager_api.md, symbian3rd_audio.md, symbian3rd_image.md; ../formats/filepak_api.md and soft3d_models_animations.md |
| P05-D SAU/WAR and TGA evidence | AUDIT EVIDENCE | `status/parity/P05.md`; behavior → ../engine/symbian3rd_io.md, symbian3rd_streams.md, resource_parsing_api.md, resmanager_api.md, symbian3rd_audio.md, symbian3rd_image.md; ../formats/filepak_api.md and soft3d_models_animations.md |
| P05-E SOJ/SAI/STX parser evidence | AUDIT EVIDENCE | `status/parity/P05.md`; behavior → ../engine/symbian3rd_io.md, symbian3rd_streams.md, resource_parsing_api.md, resmanager_api.md, symbian3rd_audio.md, symbian3rd_image.md; ../formats/filepak_api.md and soft3d_models_animations.md |
| Lifecycle, input, timing, queues, video, and application | HISTORY / TOOL NOISE | `Archive/sessions/portable_parity_ledger_pre_refactor.md`; current facts extracted to parity/human docs |
| P06-A engine lifecycle, frame order, transition resets, and queues | AUDIT EVIDENCE | `status/parity/P06.md`; behavior → ../engine/gameengine_api.md, symbian3rd_input.md, symbian3rd_video.md, symbian3rd_shaders.md |
| P06-B input state machines, host key identity, and clocks | AUDIT EVIDENCE | `status/parity/P06.md`; behavior → ../engine/gameengine_api.md, symbian3rd_input.md, symbian3rd_video.md, symbian3rd_shaders.md |
| P06-C video lifecycle, presentation, and backend contracts | AUDIT EVIDENCE | `status/parity/P06.md`; behavior → ../engine/gameengine_api.md, symbian3rd_input.md, symbian3rd_video.md, symbian3rd_shaders.md |
| P06-D application startup, focus lifecycle, frame loop, and host options | AUDIT EVIDENCE | `status/parity/P06.md`; behavior → ../engine/gameengine_api.md, symbian3rd_input.md, symbian3rd_video.md, symbian3rd_shaders.md |
| SST VM and GameSI marshalling | HISTORY / TOOL NOISE | `Archive/sessions/portable_parity_ledger_pre_refactor.md`; current facts extracted to parity/human docs |
| Scene, camera, units, collision, map units, and triggers | HISTORY / TOOL NOISE | `Archive/sessions/portable_parity_ledger_pre_refactor.md`; current facts extracted to parity/human docs |
| Player and concrete enemies | HISTORY / TOOL NOISE | `Archive/sessions/portable_parity_ledger_pre_refactor.md`; current facts extracted to parity/human docs |
| UI, progression, and persistence | HISTORY / TOOL NOISE | `Archive/sessions/portable_parity_ledger_pre_refactor.md`; current facts extracted to parity/human docs |
| Objects, rendering, and effects | HISTORY / TOOL NOISE | `Archive/sessions/portable_parity_ledger_pre_refactor.md`; current facts extracted to parity/human docs |
| Audio, license, and platform services | HISTORY / TOOL NOISE | `Archive/sessions/portable_parity_ledger_pre_refactor.md`; current facts extracted to parity/human docs |
| Session-04 closeout | HISTORY / TOOL NOISE | `Archive/sessions/portable_parity_ledger_pre_refactor.md`; current facts extracted to parity/human docs |
| Coverage and observed-issue parity | HISTORY / TOOL NOISE | `Archive/sessions/portable_parity_ledger_pre_refactor.md`; current facts extracted to parity/human docs |
| Systemic sweeps and remaining uncertainty | HISTORY / TOOL NOISE | `Archive/sessions/portable_parity_ledger_pre_refactor.md`; current facts extracted to parity/human docs |
| Fresh validation | HISTORY / TOOL NOISE | `Archive/sessions/portable_parity_ledger_pre_refactor.md`; current facts extracted to parity/human docs |
| Session-05 closeout | HISTORY / TOOL NOISE | `Archive/sessions/portable_parity_ledger_pre_refactor.md`; current facts extracted to parity/human docs |
| Coverage and observed-issue parity | HISTORY / TOOL NOISE | `Archive/sessions/portable_parity_ledger_pre_refactor.md`; current facts extracted to parity/human docs |
| Systemic sweeps and native differential evidence | AUDIT EVIDENCE | `status/parity/P06.md`; behavior → ../engine/gameengine_api.md, symbian3rd_input.md, symbian3rd_video.md, symbian3rd_shaders.md |
| Residual risk and explicit safety boundaries | HISTORY / TOOL NOISE | `Archive/sessions/portable_parity_ledger_pre_refactor.md`; current facts extracted to parity/human docs |
| Fresh validation | HISTORY / TOOL NOISE | `Archive/sessions/portable_parity_ledger_pre_refactor.md`; current facts extracted to parity/human docs |
| Session-06 closeout | HISTORY / TOOL NOISE | `Archive/sessions/portable_parity_ledger_pre_refactor.md`; current facts extracted to parity/human docs |
| Coverage and observed-issue parity | HISTORY / TOOL NOISE | `Archive/sessions/portable_parity_ledger_pre_refactor.md`; current facts extracted to parity/human docs |
| Corrections, systemic sweeps, and native write-back | HISTORY / TOOL NOISE | `Archive/sessions/portable_parity_ledger_pre_refactor.md`; current facts extracted to parity/human docs |
| Residual risk and explicit boundaries | HISTORY / TOOL NOISE | `Archive/sessions/portable_parity_ledger_pre_refactor.md`; current facts extracted to parity/human docs |
| Fresh validation | HISTORY / TOOL NOISE | `Archive/sessions/portable_parity_ledger_pre_refactor.md`; current facts extracted to parity/human docs |
| Session-07 closeout | HISTORY / TOOL NOISE | `Archive/sessions/portable_parity_ledger_pre_refactor.md`; current facts extracted to parity/human docs |
| P07-A SST parser, VM, task lifecycle, timers, and sidecars | AUDIT EVIDENCE | `status/parity/P07.md`; behavior → ../formats/sst_format.md and ../game/gamesi_matrix.md |
| P07-B GameSI table, marshalling, contexts, and errors | AUDIT EVIDENCE | `status/parity/P07.md`; behavior → ../formats/sst_format.md and ../game/gamesi_matrix.md |
| Coverage, observed-issue parity, and systemic sweeps | HISTORY / TOOL NOISE | `Archive/sessions/portable_parity_ledger_pre_refactor.md`; current facts extracted to parity/human docs |
| Fresh validation | HISTORY / TOOL NOISE | `Archive/sessions/portable_parity_ledger_pre_refactor.md`; current facts extracted to parity/human docs |
| Session-08 closeout | HISTORY / TOOL NOISE | `Archive/sessions/portable_parity_ledger_pre_refactor.md`; current facts extracted to parity/human docs |
| P08-A scene, transitions, presentation, and authorization integration | AUDIT EVIDENCE | `status/parity/P08.md`; behavior → ../game/symbian3rd_game.md and symbian3rd_camera.md |
| P08-B camera, triggers, and menu path | AUDIT EVIDENCE | `status/parity/P08.md`; behavior → ../game/symbian3rd_game.md and symbian3rd_camera.md |
| Parity ledger for observed bugs | HISTORY / TOOL NOISE | `Archive/sessions/portable_parity_ledger_pre_refactor.md`; current facts extracted to parity/human docs |
| Systemic sweeps | HISTORY / TOOL NOISE | `Archive/sessions/portable_parity_ledger_pre_refactor.md`; current facts extracted to parity/human docs |
| Residual risk and coverage | HISTORY / TOOL NOISE | `Archive/sessions/portable_parity_ledger_pre_refactor.md`; current facts extracted to parity/human docs |
| Ghidra write-back | HISTORY / TOOL NOISE | `Archive/sessions/portable_parity_ledger_pre_refactor.md`; current facts extracted to parity/human docs |
| Fresh validation | HISTORY / TOOL NOISE | `Archive/sessions/portable_parity_ledger_pre_refactor.md`; current facts extracted to parity/human docs |
| Session-09 closeout | HISTORY / TOOL NOISE | `Archive/sessions/portable_parity_ledger_pre_refactor.md`; current facts extracted to parity/human docs |
| P09-A generic units, state machines, and physics | AUDIT EVIDENCE | `status/parity/P09.md`; behavior → ../engine/symbian3rd_units.md and ../formats/sbp_format.md |
| P09-B BSP collision, paths, and dynamic-light queries | AUDIT EVIDENCE | `status/parity/P09.md`; behavior → ../engine/symbian3rd_units.md and ../formats/sbp_format.md |
| Parity ledger for observed bugs | HISTORY / TOOL NOISE | `Archive/sessions/portable_parity_ledger_pre_refactor.md`; current facts extracted to parity/human docs |
| Systemic sweeps | HISTORY / TOOL NOISE | `Archive/sessions/portable_parity_ledger_pre_refactor.md`; current facts extracted to parity/human docs |
| Residual risk and coverage | HISTORY / TOOL NOISE | `Archive/sessions/portable_parity_ledger_pre_refactor.md`; current facts extracted to parity/human docs |
| Ghidra write-back | HISTORY / TOOL NOISE | `Archive/sessions/portable_parity_ledger_pre_refactor.md`; current facts extracted to parity/human docs |
| Session-09 validation | HISTORY / TOOL NOISE | `Archive/sessions/portable_parity_ledger_pre_refactor.md`; current facts extracted to parity/human docs |
| Session-10 map units and interaction triggers | HISTORY / TOOL NOISE | `Archive/sessions/portable_parity_ledger_pre_refactor.md`; current facts extracted to parity/human docs |
| P10-A map-unit evidence | AUDIT EVIDENCE | `status/parity/P10.md`; behavior → ../game/symbian3rd_mapunits.md, symbian3rd_triggers.md, symbian3rd_game.md |
| P10-B interaction-trigger evidence | AUDIT EVIDENCE | `status/parity/P10.md`; behavior → ../game/symbian3rd_mapunits.md, symbian3rd_triggers.md, symbian3rd_game.md |
| P10-C manager, factory, command-consumer, and map-integration evidence | AUDIT EVIDENCE | `status/parity/P10.md`; behavior → ../game/symbian3rd_mapunits.md, symbian3rd_triggers.md, symbian3rd_game.md |
| Session-10 disposition census | HISTORY / TOOL NOISE | `Archive/sessions/portable_parity_ledger_pre_refactor.md`; current facts extracted to parity/human docs |
| Parity ledger for observed bugs | HISTORY / TOOL NOISE | `Archive/sessions/portable_parity_ledger_pre_refactor.md`; current facts extracted to parity/human docs |
| Session-10 systemic sweeps | HISTORY / TOOL NOISE | `Archive/sessions/portable_parity_ledger_pre_refactor.md`; current facts extracted to parity/human docs |
| Residual risk, ranked | HISTORY / TOOL NOISE | `Archive/sessions/portable_parity_ledger_pre_refactor.md`; current facts extracted to parity/human docs |
| Session-10 coverage statement | HISTORY / TOOL NOISE | `Archive/sessions/portable_parity_ledger_pre_refactor.md`; current facts extracted to parity/human docs |
| Session-10 Ghidra write-back and readback | HISTORY / TOOL NOISE | `Archive/sessions/portable_parity_ledger_pre_refactor.md`; current facts extracted to parity/human docs |
| Session-10 fresh validation | HISTORY / TOOL NOISE | `Archive/sessions/portable_parity_ledger_pre_refactor.md`; current facts extracted to parity/human docs |
| P11 — Player, Sword, and all player states (session 11, in progress) | HISTORY / TOOL NOISE | `Archive/sessions/portable_parity_ledger_pre_refactor.md`; current facts extracted to parity/human docs |
| P11 initial correction evidence | AUDIT EVIDENCE | `status/parity/P11.md`; behavior → ../game/symbian3rd_player.md |
| Initial P11 write-back and unresolved boundary | HISTORY / TOOL NOISE | `Archive/sessions/portable_parity_ledger_pre_refactor.md`; current facts extracted to parity/human docs |
| P11 second correction batch: virtual slots and material/speed propagation | AUDIT EVIDENCE | `status/parity/P11.md`; behavior → ../game/symbian3rd_player.md |
| P11 third correction batch: reset inventory and push cache ordering | AUDIT EVIDENCE | `status/parity/P11.md`; behavior → ../game/symbian3rd_player.md |
| P11 propagation correction: new-game versus load health-pack ownership | AUDIT EVIDENCE | `status/parity/P11.md`; behavior → ../game/symbian3rd_player.md |
| P11 fourth batch: native wrapping arithmetic and inventory counters | AUDIT EVIDENCE | `status/parity/P11.md`; behavior → ../game/symbian3rd_player.md |
| P11 fifth batch: resource failure and Sword history boundaries | AUDIT EVIDENCE | `status/parity/P11.md`; behavior → ../game/symbian3rd_player.md |
| P11 sixth batch: navigation, complete state interruption matrix, and counter sweep | AUDIT EVIDENCE | `status/parity/P11.md`; behavior → ../game/symbian3rd_player.md |
| Session-11 parity ledger for observed and audit-found defects | HISTORY / TOOL NOISE | `Archive/sessions/portable_parity_ledger_pre_refactor.md`; current facts extracted to parity/human docs |
| Session-11 systemic sweeps | HISTORY / TOOL NOISE | `Archive/sessions/portable_parity_ledger_pre_refactor.md`; current facts extracted to parity/human docs |
| Session-11 residual risk, ranked | HISTORY / TOOL NOISE | `Archive/sessions/portable_parity_ledger_pre_refactor.md`; current facts extracted to parity/human docs |
| Session-11 coverage statement | HISTORY / TOOL NOISE | `Archive/sessions/portable_parity_ledger_pre_refactor.md`; current facts extracted to parity/human docs |
| Session-11 final Ghidra and validation record | HISTORY / TOOL NOISE | `Archive/sessions/portable_parity_ledger_pre_refactor.md`; current facts extracted to parity/human docs |
| P12-A movement-gate correction (session 12) | HISTORY / TOOL NOISE | `Archive/sessions/portable_parity_ledger_pre_refactor.md`; current facts extracted to parity/human docs |
| P12-B resource replacement on repeated preparation | AUDIT EVIDENCE | `status/parity/P12.md`; behavior → ../game/symbian3rd_enemy.md |
| P12-C pooled knockback-state retention | AUDIT EVIDENCE | `status/parity/P12.md`; behavior → ../game/symbian3rd_enemy.md |
| P12-D direct base sound-stop sweep | AUDIT EVIDENCE | `status/parity/P12.md`; behavior → ../game/symbian3rd_enemy.md |
| P12-E blood update/commit ordering and configuration gate | AUDIT EVIDENCE | `status/parity/P12.md`; behavior → ../game/symbian3rd_enemy.md |
| P12-F hidden-player perception, route control, and real map 1004 | AUDIT EVIDENCE | `status/parity/P12.md`; behavior → ../game/symbian3rd_enemy.md |
| P12-G combat bodies and death/reward ordering | AUDIT EVIDENCE | `status/parity/P12.md`; behavior → ../game/symbian3rd_enemy.md |
| P12-H map-1004 blocker corrections and unresolved follow-ups | AUDIT EVIDENCE | `status/parity/P12.md`; behavior → ../game/symbian3rd_enemy.md |
| P12-I pool placement, spawn reuse, and common helper completion | AUDIT EVIDENCE | `status/parity/P12.md`; behavior → ../game/symbian3rd_enemy.md |
| P12 fresh validation and coverage limits | HISTORY / TOOL NOISE | `Archive/sessions/portable_parity_ledger_pre_refactor.md`; current facts extracted to parity/human docs |
| P12-J failed environment-voice allocation and host array safety | AUDIT EVIDENCE | `status/parity/P12.md`; behavior → ../game/symbian3rd_enemy.md |
| P13 Maid and Bully families (session 13) | HISTORY / TOOL NOISE | `Archive/sessions/portable_parity_ledger_pre_refactor.md`; current facts extracted to parity/human docs |
| Maid, Maid2, Maid3, and Bully | HISTORY / TOOL NOISE | `Archive/sessions/portable_parity_ledger_pre_refactor.md`; current facts extracted to parity/human docs |
| FatMaid | HISTORY / TOOL NOISE | `Archive/sessions/portable_parity_ledger_pre_refactor.md`; current facts extracted to parity/human docs |
| BullyDay3 | HISTORY / TOOL NOISE | `Archive/sessions/portable_parity_ledger_pre_refactor.md`; current facts extracted to parity/human docs |
| BullyDay5 and owned saw | HISTORY / TOOL NOISE | `Archive/sessions/portable_parity_ledger_pre_refactor.md`; current facts extracted to parity/human docs |
| P13 handoff, parity ledger, sweeps, and residual risk | HISTORY / TOOL NOISE | `Archive/sessions/portable_parity_ledger_pre_refactor.md`; current facts extracted to parity/human docs |
| P14 Worm, Ghost, Lamper, and Weed (session 14) | HISTORY / TOOL NOISE | `Archive/sessions/portable_parity_ledger_pre_refactor.md`; current facts extracted to parity/human docs |
| Worm | HISTORY / TOOL NOISE | `Archive/sessions/portable_parity_ledger_pre_refactor.md`; current facts extracted to parity/human docs |
| Ghost | HISTORY / TOOL NOISE | `Archive/sessions/portable_parity_ledger_pre_refactor.md`; current facts extracted to parity/human docs |
| Lamper and Weed | HISTORY / TOOL NOISE | `Archive/sessions/portable_parity_ledger_pre_refactor.md`; current facts extracted to parity/human docs |
| Propagated common corrections, vtables, and resource scenarios | HISTORY / TOOL NOISE | `Archive/sessions/portable_parity_ledger_pre_refactor.md`; current facts extracted to parity/human docs |
| P14 handoff, parity ledger, sweeps, and residual risk | HISTORY / TOOL NOISE | `Archive/sessions/portable_parity_ledger_pre_refactor.md`; current facts extracted to parity/human docs |
| P15-A Victor, Sam, Prisoner, Kate, and DarkKen (session 15) | HISTORY / TOOL NOISE | `Archive/sessions/portable_parity_ledger_pre_refactor.md`; current facts extracted to parity/human docs |
| P15-A handoff, sweeps, and residual risk | HISTORY / TOOL NOISE | `Archive/sessions/portable_parity_ledger_pre_refactor.md`; current facts extracted to parity/human docs |
| P15-B Lord and Boss (session 15) | HISTORY / TOOL NOISE | `Archive/sessions/portable_parity_ledger_pre_refactor.md`; current facts extracted to parity/human docs |
| P15-B handoff, sweeps, and residual risk | HISTORY / TOOL NOISE | `Archive/sessions/portable_parity_ledger_pre_refactor.md`; current facts extracted to parity/human docs |
| P16-A/P16-B Generic UI, menus, fonts, configuration, and extras (session 16, in progress) | HISTORY / TOOL NOISE | `Archive/sessions/portable_parity_ledger_pre_refactor.md`; current facts extracted to parity/human docs |
| P16 checkpoint: observed issues, sweeps, residual risk, and coverage | HISTORY / TOOL NOISE | `Archive/sessions/portable_parity_ledger_pre_refactor.md`; current facts extracted to parity/human docs |
| Targeted object and rendering corrections | HISTORY / TOOL NOISE | `Archive/sessions/portable_parity_ledger_pre_refactor.md`; current facts extracted to parity/human docs |
| Replay diagnostics evidence | AUDIT EVIDENCE | `status/parity/P16.md`; behavior → ../formats/sbn_format.md, sdt_format.md and ../game/symbian3rd_gameui.md |

## Active-document block inventory

Each active heading not already listed above is classified here. “Retain compactly” means the
technical content stays in that file; only duplicated rules or status/history prose move.

| File + heading | Class | Action |
|---|---|---|
| `README.md` / File formats and parsers | CURRENT FACT | Retain compactly in place |
| `README.md` / Reusable engine and platform-neutral APIs | CURRENT FACT | Retain compactly in place |
| `README.md` / 7 Days game layer | CURRENT FACT | Retain compactly in place |
| `README.md` / Binary analysis and lineage | CURRENT FACT | Retain compactly in place |
| `README.md` / Current status and validation | AUDIT EVIDENCE / HISTORY | Retain one current verification link; move narrative/superseded detail to Archive/Git |
| `README.md` / Maintenance rules | CURRENT FACT | Retain compactly in place |
| `analysis/entry_point_analysis.md` / Binary layout | CURRENT FACT | Retain compactly in place |
| `analysis/entry_point_analysis.md` / Startup call chain | CURRENT FACT | Retain compactly in place |
| `analysis/entry_point_analysis.md` / Header entry and Thumb transition | CURRENT FACT | Retain compactly in place |
| `analysis/entry_point_analysis.md` / Runtime dispatch | CURRENT FACT | Retain compactly in place |
| `analysis/entry_point_analysis.md` / Application objects | CURRENT FACT | Retain compactly in place |
| `analysis/entry_point_analysis.md` / Application | CURRENT FACT | Retain compactly in place |
| `analysis/entry_point_analysis.md` / Document | CURRENT FACT | Retain compactly in place |
| `analysis/entry_point_analysis.md` / Application UI | CURRENT FACT | Retain compactly in place |
| `analysis/entry_point_analysis.md` / Ghidra import notes | CURRENT FACT | Retain compactly in place |
| `analysis/s2dsdk_correlation.md` / Scope and evidence rules | CURRENT FACT + BOILERPLATE | Retain scope; link global authority/address rules to conventions.md |
| `analysis/s2dsdk_correlation.md` / SDK inventory and binary formats | CURRENT FACT | Retain compactly in place |
| `analysis/s2dsdk_correlation.md` / Overall architectural relationship | CURRENT FACT | Retain compactly in place |
| `analysis/s2dsdk_correlation.md` / Shared result codes | CURRENT FACT | Retain compactly in place |
| `analysis/s2dsdk_correlation.md` / Logging: exact compile-time design, adapted output type | CURRENT FACT | Retain compactly in place |
| `analysis/s2dsdk_correlation.md` / Input: exact state machine, changed key layout | CURRENT FACT | Retain compactly in place |
| `analysis/s2dsdk_correlation.md` / Math and texture: some of the strongest evidence | CURRENT FACT | Retain compactly in place |
| `analysis/s2dsdk_correlation.md` / Exact power-of-two helpers | CURRENT FACT | Retain compactly in place |
| `analysis/s2dsdk_correlation.md` / Texture layout lineage | CURRENT FACT | Retain compactly in place |
| `analysis/s2dsdk_correlation.md` / Audio: shared decoder and lifecycle, changed format and scale | CURRENT FACT | Retain compactly in place |
| `analysis/s2dsdk_correlation.md` / Video and frame lifecycle | CURRENT FACT | Retain compactly in place |
| `analysis/s2dsdk_correlation.md` / StringManager, Font, and VisString: exact structural match | CURRENT FACT | Retain compactly in place |
| `analysis/s2dsdk_correlation.md` / StringManager | CURRENT FACT | Retain compactly in place |
| `analysis/s2dsdk_correlation.md` / Font and glyph records | CURRENT FACT | Retain compactly in place |
| `analysis/s2dsdk_correlation.md` / FadeShader: conceptual lineage, incompatible implementation | CURRENT FACT | Retain compactly in place |
| `analysis/s2dsdk_correlation.md` / Color4: exact unused Soft2D leftovers | CURRENT FACT | Retain compactly in place |
| `analysis/s2dsdk_correlation.md` / What should not be inferred from the SDK | CURRENT FACT | Retain compactly in place |
| `analysis/s2dsdk_correlation.md` / Ghidra changes from this pass | AUDIT EVIDENCE / HISTORY | Retain one current verification link; move narrative/superseded detail to Archive/Git |
| `analysis/symbian3rd_relocations.md` / Encoding and address validation | AUDIT EVIDENCE / HISTORY | Retain one current verification link; move narrative/superseded detail to Archive/Git |
| `analysis/symbian3rd_relocations.md` / Blocks and zero entries | CURRENT FACT | Retain compactly in place |
| `analysis/symbian3rd_relocations.md` / Ghidra import and recovered information | CURRENT FACT | Retain compactly in place |
| `analysis/symbian3rd_relocations.md` / Portable-source validation | AUDIT EVIDENCE / HISTORY | Retain one current verification link; move narrative/superseded detail to Archive/Git |
| `analysis/symbian3rd_rtti.md` / Scope and conclusions | CURRENT FACT | Retain compactly in place |
| `analysis/symbian3rd_rtti.md` / Runtime support and direct use | CURRENT FACT | Retain compactly in place |
| `analysis/symbian3rd_rtti.md` / Binary layouts | CURRENT FACT | Retain compactly in place |
| `analysis/symbian3rd_rtti.md` / Ghidra reconstruction | CURRENT FACT | Retain compactly in place |
| `analysis/symbian3rd_rtti.md` / Complete local RTTI inventory | CURRENT FACT | Retain compactly in place |
| `analysis/symbian3rd_rtti.md` / Audio/video follow-up | CURRENT FACT | Retain compactly in place |
| `analysis/symbian3rd_rtti.md` / Portable ownership boundary | CURRENT FACT | Retain compactly in place |
| `engine/gameengine_api.md` / Engine and game-specific object | CURRENT FACT | Retain compactly in place |
| `engine/gameengine_api.md` / Verified `Engine` fields | CURRENT FACT | Retain compactly in place |
| `engine/gameengine_api.md` / Game-specific ownership points | CURRENT FACT | Retain compactly in place |
| `engine/gameengine_api.md` / Early initialization order | CURRENT FACT | Retain compactly in place |
| `engine/gameengine_api.md` / Frame lifecycle | CURRENT FACT | Retain compactly in place |
| `engine/gameengine_api.md` / Render queues | CURRENT FACT | Retain compactly in place |
| `engine/gameengine_api.md` / Object-to-pixel path | CURRENT FACT | Retain compactly in place |
| `engine/gameengine_api.md` / Presenter identification | CURRENT FACT | Retain compactly in place |
| `engine/gameengine_api.md` / Portable reconstruction and tests | CURRENT FACT | Retain compactly in place |
| `engine/replay_diagnostics.md` / Scope | CURRENT FACT | Retain compactly in place |
| `engine/replay_diagnostics.md` / Recording and playback | CURRENT FACT | Retain compactly in place |
| `engine/replay_diagnostics.md` / Controls | CURRENT FACT | Retain compactly in place |
| `engine/replay_diagnostics.md` / Initial state and persistence isolation | CURRENT FACT | Retain compactly in place |
| `engine/replay_diagnostics.md` / RNG checkpoints and determinism boundary | CURRENT FACT | Retain compactly in place |
| `engine/replay_diagnostics.md` / Frame-driven logical audio | CURRENT FACT | Retain compactly in place |
| `engine/replay_diagnostics.md` / S3DM version 2 binary format | CURRENT FACT | Retain compactly in place |
| `engine/replay_diagnostics.md` / Header | CURRENT FACT | Retain compactly in place |
| `engine/replay_diagnostics.md` / Records | CURRENT FACT | Retain compactly in place |
| `engine/replay_diagnostics.md` / Trace output | CURRENT FACT | Retain compactly in place |
| `engine/replay_diagnostics.md` / Source ownership and verification | AUDIT EVIDENCE / HISTORY | Retain one current verification link; move narrative/superseded detail to Archive/Git |
| `engine/resmanager_api.md` / Scope | CURRENT FACT | Retain compactly in place |
| `engine/resmanager_api.md` / Class layout | CURRENT FACT | Retain compactly in place |
| `engine/resmanager_api.md` / Manager entry points | CURRENT FACT | Retain compactly in place |
| `engine/resmanager_api.md` / Name and directory construction | CURRENT FACT | Retain compactly in place |
| `engine/resmanager_api.md` / Cache lookup and promotion | CURRENT FACT | Retain compactly in place |
| `engine/resmanager_api.md` / Cache implementation helpers | CURRENT FACT | Retain compactly in place |
| `engine/resmanager_api.md` / Portable reconstruction | CURRENT FACT | Retain compactly in place |
| `engine/resource_parsing_api.md` / Shared `Resource` base | CURRENT FACT | Retain compactly in place |
| `engine/resource_parsing_api.md` / Common loader pattern and status codes | CURRENT FACT + HISTORY | Retain current behavior only; remove correction/session narrative |
| `engine/resource_parsing_api.md` / SAU/WAR: `AudioData` | CURRENT FACT | Retain compactly in place |
| `engine/resource_parsing_api.md` / STX: `TextureRes` and `Texture` | CURRENT FACT | Retain compactly in place |
| `engine/resource_parsing_api.md` / Standalone STX and `TextureTarget` | CURRENT FACT | Retain compactly in place |
| `engine/resource_parsing_api.md` / SOJ: `ObjectRes` | CURRENT FACT | Retain compactly in place |
| `engine/resource_parsing_api.md` / SAI: `Animation` | CURRENT FACT | Retain compactly in place |
| `engine/resource_parsing_api.md` / Reconstruction and verification | AUDIT EVIDENCE / HISTORY | Retain one current verification link; move narrative/superseded detail to Archive/Git |
| `engine/soft3d_geometry.md` / Scope and native types | CURRENT FACT | Retain compactly in place |
| `engine/soft3d_geometry.md` / Matrix operations | CURRENT FACT | Retain compactly in place |
| `engine/soft3d_geometry.md` / Projection, viewport, and homogeneous transforms | CURRENT FACT | Retain compactly in place |
| `engine/soft3d_geometry.md` / Ray, plane, frustum, and slide operations | CURRENT FACT | Retain compactly in place |
| `engine/soft3d_geometry.md` / PointCloud ownership and algorithms | CURRENT FACT | Retain compactly in place |
| `engine/soft3d_geometry.md` / Verification | AUDIT EVIDENCE / HISTORY | Retain one current verification link; move narrative/superseded detail to Archive/Git |
| `engine/soft3d_sdk_inventory.md` / Scope and evidence rules | CURRENT FACT + BOILERPLATE | Retain scope; link global authority/address rules to conventions.md |
| `engine/soft3d_sdk_inventory.md` / RTTI and portable-owner crosswalk | CURRENT FACT | Retain compactly in place |
| `engine/soft3d_sdk_inventory.md` / Implemented native API crosswalk | CURRENT FACT | Retain compactly in place |
| `engine/soft3d_sdk_inventory.md` / Scalar, Color4, vector, and quaternion APIs | CURRENT FACT | Retain compactly in place |
| `engine/soft3d_sdk_inventory.md` / Matrix, projection, ray, plane, and point-cloud APIs | CURRENT FACT | Retain compactly in place |
| `engine/soft3d_sdk_inventory.md` / Resource, texture, renderer, and BSP APIs | CURRENT FACT | Retain compactly in place |
| `engine/soft3d_sdk_inventory.md` / Input, sound, dialog, and screen-geometry APIs | CURRENT FACT | Retain compactly in place |
| `engine/soft3d_sdk_inventory.md` / Base math, sorting, and conversion APIs | CURRENT FACT | Retain compactly in place |
| `engine/soft3d_sdk_inventory.md` / Duplicate, empty, runtime, game, and platform exclusions | CURRENT FACT | Retain compactly in place |
| `engine/symbian3rd_audio.md` / Scope and reliability | CURRENT FACT + BOILERPLATE | Retain scope; link global authority/address rules to conventions.md |
| `engine/symbian3rd_audio.md` / RTTI and vtables | CURRENT FACT | Retain compactly in place |
| `engine/symbian3rd_audio.md` / SAU loading and decoding | CURRENT FACT | Retain compactly in place |
| `engine/symbian3rd_audio.md` / High-level audio manager | CURRENT FACT | Retain compactly in place |
| `engine/symbian3rd_audio.md` / Scene environment channels and listener | CURRENT FACT | Retain compactly in place |
| `engine/symbian3rd_audio.md` / Music fades and end heuristic | CURRENT FACT | Retain compactly in place |
| `engine/symbian3rd_audio.md` / `AudioPlayer` forwarding layer | CURRENT FACT | Retain compactly in place |
| `engine/symbian3rd_audio.md` / Voice state and exact software mixing | CURRENT FACT | Retain compactly in place |
| `engine/symbian3rd_audio.md` / Symbian thread, stream, and recovery | CURRENT FACT | Retain compactly in place |
| `engine/symbian3rd_audio.md` / Positional sound and scheduling | CURRENT FACT | Retain compactly in place |
| `engine/symbian3rd_audio.md` / Portable reconstruction and SDL3 boundary | CURRENT FACT | Retain compactly in place |
| `engine/symbian3rd_debug.md` / `s3dMemInfo` is an empty class shell | CURRENT FACT | Retain compactly in place |
| `engine/symbian3rd_debug.md` / Standalone RAM queries | CURRENT FACT | Retain compactly in place |
| `engine/symbian3rd_debug.md` / FPS text and stale real-FPS field | CURRENT FACT | Retain compactly in place |
| `engine/symbian3rd_debug.md` / Dormant debug console | CURRENT FACT | Retain compactly in place |
| `engine/symbian3rd_effects.md` / Scope | CURRENT FACT | Retain compactly in place |
| `engine/symbian3rd_effects.md` / Shared rendering model | CURRENT FACT | Retain compactly in place |
| `engine/symbian3rd_effects.md` / Lensflare | CURRENT FACT | Retain compactly in place |
| `engine/symbian3rd_effects.md` / Layout and API | CURRENT FACT | Retain compactly in place |
| `engine/symbian3rd_effects.md` / Projection and depth | CURRENT FACT | Retain compactly in place |
| `engine/symbian3rd_effects.md` / BillboardGroup | CURRENT FACT | Retain compactly in place |
| `engine/symbian3rd_effects.md` / Layout and lifetime | CURRENT FACT | Retain compactly in place |
| `engine/symbian3rd_effects.md` / Visibility and geometry | CURRENT FACT | Retain compactly in place |
| `engine/symbian3rd_effects.md` / FakeShadow | CURRENT FACT | Retain compactly in place |
| `engine/symbian3rd_effects.md` / Geometry | CURRENT FACT | Retain compactly in place |
| `engine/symbian3rd_effects.md` / Rendering | CURRENT FACT | Retain compactly in place |
| `engine/symbian3rd_effects.md` / GunFire | CURRENT FACT | Retain compactly in place |
| `engine/symbian3rd_effects.md` / Fixed-point trigonometry | CURRENT FACT | Retain compactly in place |
| `engine/symbian3rd_effects.md` / Matrix and raster corrections | CURRENT FACT + HISTORY | Retain current behavior only; remove correction/session narrative |
| `engine/symbian3rd_effects.md` / Verification | AUDIT EVIDENCE / HISTORY | Retain one current verification link; move narrative/superseded detail to Archive/Git |
| `engine/symbian3rd_image.md` / `s3dImageLoader` RTTI and lifecycle | CURRENT FACT | Retain compactly in place |
| `engine/symbian3rd_image.md` / TGA entry point | CURRENT FACT | Retain compactly in place |
| `engine/symbian3rd_image.md` / Portable reconstruction and verification | AUDIT EVIDENCE / HISTORY | Retain one current verification link; move narrative/superseded detail to Archive/Git |
| `engine/symbian3rd_input.md` / Object layout and key numbers | CURRENT FACT | Retain compactly in place |
| `engine/symbian3rd_input.md` / State machine | CURRENT FACT | Retain compactly in place |
| `engine/symbian3rd_input.md` / Platform key-event wrapper | CURRENT FACT | Retain compactly in place |
| `engine/symbian3rd_input.md` / Menu control map | CURRENT FACT | Retain compactly in place |
| `engine/symbian3rd_input.md` / Portable and SDL implementation | CURRENT FACT | Retain compactly in place |
| `engine/symbian3rd_io.md` / Scope | CURRENT FACT | Retain compactly in place |
| `engine/symbian3rd_io.md` / Object and basic file API | CURRENT FACT | Retain compactly in place |
| `engine/symbian3rd_io.md` / Narrow-path variants | CURRENT FACT | Retain compactly in place |
| `engine/symbian3rd_io.md` / Formatted output | CURRENT FACT | Retain compactly in place |
| `engine/symbian3rd_io.md` / `S3dIO_Printf` and `S3dIO_VPrintf` | CURRENT FACT | Retain compactly in place |
| `engine/symbian3rd_io.md` / General wide formatter | CURRENT FACT | Retain compactly in place |
| `engine/symbian3rd_io.md` / Format parser | CURRENT FACT | Retain compactly in place |
| `engine/symbian3rd_io.md` / Nonstandard field behavior that must be preserved | CURRENT FACT | Retain compactly in place |
| `engine/symbian3rd_io.md` / Portable host implementation | CURRENT FACT | Retain compactly in place |
| `engine/symbian3rd_io.md` / UTF-16 diagnostic references | CURRENT FACT | Retain compactly in place |
| `engine/symbian3rd_io.md` / Verification | AUDIT EVIDENCE / HISTORY | Retain one current verification link; move narrative/superseded detail to Archive/Git |
| `engine/symbian3rd_logging.md` / Conclusion | CURRENT FACT | Retain compactly in place |
| `engine/symbian3rd_logging.md` / Soft2D SDK evidence | CURRENT FACT | Retain compactly in place |
| `engine/symbian3rd_logging.md` / Soft3D class and methods | CURRENT FACT | Retain compactly in place |
| `engine/symbian3rd_logging.md` / Formatting and IO chain | CURRENT FACT | Retain compactly in place |
| `engine/symbian3rd_logging.md` / Disabled debug-call path | CURRENT FACT | Retain compactly in place |
| `engine/symbian3rd_logging.md` / Messages restored in the reconstruction | CURRENT FACT | Retain compactly in place |
| `engine/symbian3rd_logging.md` / Portable host reconstruction | CURRENT FACT | Retain compactly in place |
| `engine/symbian3rd_raster.md` / Scope | CURRENT FACT | Retain compactly in place |
| `engine/symbian3rd_raster.md` / Renderer entry points and vertex records | CURRENT FACT | Retain compactly in place |
| `engine/symbian3rd_raster.md` / Projection and clipping | CURRENT FACT | Retain compactly in place |
| `engine/symbian3rd_raster.md` / SOJ material state | CURRENT FACT | Retain compactly in place |
| `engine/symbian3rd_raster.md` / Fixed-point triangle and span walking | CURRENT FACT | Retain compactly in place |
| `engine/symbian3rd_raster.md` / Scanline selector table | CURRENT FACT | Retain compactly in place |
| `engine/symbian3rd_raster.md` / Corrected indexed-texture addressing | CURRENT FACT | Retain compactly in place |
| `engine/symbian3rd_raster.md` / Sprite and target-span APIs | CURRENT FACT | Retain compactly in place |
| `engine/symbian3rd_raster.md` / Portable verification | AUDIT EVIDENCE / HISTORY | Retain one current verification link; move narrative/superseded detail to Archive/Git |
| `engine/symbian3rd_shaders.md` / Scope | CURRENT FACT | Retain compactly in place |
| `engine/symbian3rd_shaders.md` / Shared orientation traversal | CURRENT FACT | Retain compactly in place |
| `engine/symbian3rd_shaders.md` / MotionBlurShader | CURRENT FACT | Retain compactly in place |
| `engine/symbian3rd_shaders.md` / Layout and methods | CURRENT FACT | Retain compactly in place |
| `engine/symbian3rd_shaders.md` / GrayShader | CURRENT FACT | Retain compactly in place |
| `engine/symbian3rd_shaders.md` / FadeShader | CURRENT FACT | Retain compactly in place |
| `engine/symbian3rd_shaders.md` / Layout and state transitions | CURRENT FACT | Retain compactly in place |
| `engine/symbian3rd_shaders.md` / Packed color arithmetic | CURRENT FACT | Retain compactly in place |
| `engine/symbian3rd_shaders.md` / InkShader | CURRENT FACT | Retain compactly in place |
| `engine/symbian3rd_shaders.md` / Layout and engine interaction | CURRENT FACT | Retain compactly in place |
| `engine/symbian3rd_shaders.md` / History, thresholds, and darkening | CURRENT FACT | Retain compactly in place |
| `engine/symbian3rd_shaders.md` / BlindShader | CURRENT FACT | Retain compactly in place |
| `engine/symbian3rd_shaders.md` / TwistShader | CURRENT FACT | Retain compactly in place |
| `engine/symbian3rd_shaders.md` / Portable verification | AUDIT EVIDENCE / HISTORY | Retain one current verification link; move narrative/superseded detail to Archive/Git |
| `engine/symbian3rd_streams.md` / Scope | CURRENT FACT | Retain compactly in place |
| `engine/symbian3rd_streams.md` / Stored-size and cursor rules | CURRENT FACT | Retain compactly in place |
| `engine/symbian3rd_streams.md` / Input methods | CURRENT FACT | Retain compactly in place |
| `engine/symbian3rd_streams.md` / Output methods | CURRENT FACT | Retain compactly in place |
| `engine/symbian3rd_streams.md` / `GameUnit` state | CURRENT FACT | Retain compactly in place |
| `engine/symbian3rd_streams.md` / `VisUnit` state | CURRENT FACT | Retain compactly in place |
| `engine/symbian3rd_streams.md` / `SimpleScript` archive state | CURRENT FACT | Retain compactly in place |
| `engine/symbian3rd_streams.md` / Small utilities and diagnostics | CURRENT FACT | Retain compactly in place |
| `engine/symbian3rd_streams.md` / Reconstruction and verification | AUDIT EVIDENCE / HISTORY | Retain one current verification link; move narrative/superseded detail to Archive/Git |
| `engine/symbian3rd_units.md` / Scope and reconstruction status | CURRENT FACT + HISTORY | Retain current behavior only; remove correction/session narrative |
| `engine/symbian3rd_units.md` / Messages | CURRENT FACT | Retain compactly in place |
| `engine/symbian3rd_units.md` / `GameUnit` and manager | CURRENT FACT | Retain compactly in place |
| `engine/symbian3rd_units.md` / `VisUnit` | CURRENT FACT | Retain compactly in place |
| `engine/symbian3rd_units.md` / `PhysicUnit` | CURRENT FACT | Retain compactly in place |
| `engine/symbian3rd_units.md` / `Things` | CURRENT FACT | Retain compactly in place |
| `engine/symbian3rd_units.md` / `Creature` | CURRENT FACT | Retain compactly in place |
| `engine/symbian3rd_units.md` / State templates | CURRENT FACT | Retain compactly in place |
| `engine/symbian3rd_units.md` / BSP collision and path queries | CURRENT FACT | Retain compactly in place |
| `engine/symbian3rd_units.md` / Leaf traversal correction | CURRENT FACT + HISTORY | Retain current behavior only; remove correction/session narrative |
| `engine/symbian3rd_units.md` / Shared fixed-point geometry and utility boundary | CURRENT FACT | Retain compactly in place |
| `engine/symbian3rd_units.md` / Verification | AUDIT EVIDENCE / HISTORY | Retain one current verification link; move narrative/superseded detail to Archive/Git |
| `engine/symbian3rd_video.md` / Scope and reliability | CURRENT FACT + BOILERPLATE | Retain scope; link global authority/address rules to conventions.md |
| `engine/symbian3rd_video.md` / Application and engine initialization | CURRENT FACT | Retain compactly in place |
| `engine/symbian3rd_video.md` / Platform video lifecycle | CURRENT FACT | Retain compactly in place |
| `engine/symbian3rd_video.md` / Renderer, raster, and texture objects | CURRENT FACT | Retain compactly in place |
| `engine/symbian3rd_video.md` / Texture layout | CURRENT FACT | Retain compactly in place |
| `engine/symbian3rd_video.md` / Software rasterization | CURRENT FACT | Retain compactly in place |
| `engine/symbian3rd_video.md` / ScreenBlitter modes and clipping | CURRENT FACT | Retain compactly in place |
| `engine/symbian3rd_video.md` / Presentation path | CURRENT FACT | Retain compactly in place |
| `engine/symbian3rd_video.md` / Software effects | CURRENT FACT | Retain compactly in place |
| `engine/symbian3rd_video.md` / Frame loop and timing | CURRENT FACT | Retain compactly in place |
| `engine/symbian3rd_video.md` / Portable and SDL implementations | CURRENT FACT | Retain compactly in place |
| `formats/filepak_api.md` / SPK file layout | CURRENT FACT | Retain compactly in place |
| `formats/filepak_api.md` / English and Chinese entry layouts | CURRENT FACT | Retain compactly in place |
| `formats/filepak_api.md` / Class layout | CURRENT FACT | Retain compactly in place |
| `formats/filepak_api.md` / Meaning of `allocationBase` in each mode | CURRENT FACT | Retain compactly in place |
| `formats/filepak_api.md` / API functions | CURRENT FACT | Retain compactly in place |
| `formats/filepak_api.md` / Opening an archive | CURRENT FACT | Retain compactly in place |
| `formats/filepak_api.md` / Closing an archive | CURRENT FACT | Retain compactly in place |
| `formats/filepak_api.md` / Selecting an entry | CURRENT FACT | Retain compactly in place |
| `formats/filepak_api.md` / Seeking and telling | CURRENT FACT | Retain compactly in place |
| `formats/filepak_api.md` / Reading an entry | CURRENT FACT | Retain compactly in place |
| `formats/filepak_api.md` / Typical use | CURRENT FACT | Retain compactly in place |
| `formats/filepak_api.md` / C++ reconstruction and verification | AUDIT EVIDENCE / HISTORY | Retain one current verification link; move narrative/superseded detail to Archive/Git |
| `formats/s3dsty_format.md` / Identification | CURRENT FACT | Retain compactly in place |
| `formats/s3dsty_format.md` / Update cadence | CURRENT FACT | Retain compactly in place |
| `formats/s3dsty_format.md` / Lightmap consumption | CURRENT FACT | Retain compactly in place |
| `formats/s3dsty_format.md` / Reference asset | CURRENT FACT | Retain compactly in place |
| `formats/s3dsty_format.md` / Reconstruction status | CURRENT FACT + HISTORY | Retain current behavior only; remove correction/session narrative |
| `formats/s3dtex_format.md` / Status and evidence | CURRENT FACT + HISTORY | Retain current behavior only; remove correction/session narrative |
| `formats/s3dtex_format.md` / Serialized header | CURRENT FACT | Retain compactly in place |
| `formats/s3dtex_format.md` / Loader behavior | CURRENT FACT | Retain compactly in place |
| `formats/s3dtex_format.md` / Pixel conversion and color keys | CURRENT FACT | Retain compactly in place |
| `formats/s3dtex_format.md` / Difference from STX | CURRENT FACT | Retain compactly in place |
| `formats/sbn_format.md` / Scope | CURRENT FACT | Retain compactly in place |
| `formats/sbn_format.md` / File layout | CURRENT FACT | Retain compactly in place |
| `formats/sbn_format.md` / Character codes | CURRENT FACT | Retain compactly in place |
| `formats/sbn_format.md` / Recovered parser and loader entry points | CURRENT FACT | Retain compactly in place |
| `formats/sbn_format.md` / Glyph drawing | CURRENT FACT | Retain compactly in place |
| `formats/sbn_format.md` / Soft2D SDK correlation | CURRENT FACT | Retain compactly in place |
| `formats/sbn_format.md` / Portable implementation and verification | AUDIT EVIDENCE / HISTORY | Retain one current verification link; move narrative/superseded detail to Archive/Git |
| `formats/sbp_format.md` / Scope and reference data | CURRENT FACT | Retain compactly in place |
| `formats/sbp_format.md` / Header and directory | CURRENT FACT | Retain compactly in place |
| `formats/sbp_format.md` / Actual chunk order | CURRENT FACT | Retain compactly in place |
| `formats/sbp_format.md` / Important serialized records | CURRENT FACT | Retain compactly in place |
| `formats/sbp_format.md` / Face (24 bytes) | CURRENT FACT | Retain compactly in place |
| `formats/sbp_format.md` / Vertex lights | CURRENT FACT | Retain compactly in place |
| `formats/sbp_format.md` / Map model (88 bytes) | CURRENT FACT | Retain compactly in place |
| `formats/sbp_format.md` / Entity (16 bytes) | CURRENT FACT | Retain compactly in place |
| `formats/sbp_format.md` / Path nodes and edges | CURRENT FACT | Retain compactly in place |
| `formats/sbp_format.md` / Leaves and nodes | CURRENT FACT | Retain compactly in place |
| `formats/sbp_format.md` / Incremental loading and ownership | CURRENT FACT | Retain compactly in place |
| `formats/sbp_format.md` / Texture-directory behavior | CURRENT FACT | Retain compactly in place |
| `formats/sbp_format.md` / Visibility and PVS | CURRENT FACT | Retain compactly in place |
| `formats/sbp_format.md` / Rendering and projection | CURRENT FACT | Retain compactly in place |
| `formats/sbp_format.md` / Lightmap generation and sampling | CURRENT FACT | Retain compactly in place |
| `formats/sbp_format.md` / Enemy blood splats | CURRENT FACT | Retain compactly in place |
| `formats/sbp_format.md` / Dynamic point lights | CURRENT FACT | Retain compactly in place |
| `formats/sbp_format.md` / Map-model transforms | CURRENT FACT | Retain compactly in place |
| `formats/sbp_format.md` / Portable verification | AUDIT EVIDENCE / HISTORY | Retain one current verification link; move narrative/superseded detail to Archive/Git |
| `formats/sdt_format.md` / Scope | CURRENT FACT | Retain compactly in place |
| `formats/sdt_format.md` / `str.sdt` | CURRENT FACT | Retain compactly in place |
| `formats/sdt_format.md` / `state.sdt` | CURRENT FACT | Retain compactly in place |
| `formats/sdt_format.md` / Overall hierarchy and real-data inventory | CURRENT FACT | Retain compactly in place |
| `formats/sdt_format.md` / Elements and secondary textures | CURRENT FACT | Retain compactly in place |
| `formats/sdt_format.md` / Animation keys | CURRENT FACT | Retain compactly in place |
| `formats/sdt_format.md` / State selection and interpolation | CURRENT FACT | Retain compactly in place |
| `formats/sdt_format.md` / Generic dialog and screen-geometry APIs | CURRENT FACT | Retain compactly in place |
| `formats/sdt_format.md` / ScreenBlitter | CURRENT FACT | Retain compactly in place |
| `formats/sdt_format.md` / Clipping and scaling | CURRENT FACT | Retain compactly in place |
| `formats/sdt_format.md` / Secondary alpha textures | CURRENT FACT | Retain compactly in place |
| `formats/sdt_format.md` / StringManager text integration | CURRENT FACT | Retain compactly in place |
| `formats/sdt_format.md` / Initial handedness state | CURRENT FACT | Retain compactly in place |
| `formats/sdt_format.md` / Startup modes and the sound-enable prompt | CURRENT FACT | Retain compactly in place |
| `formats/sdt_format.md` / Concrete dialog mapping and behavior | CURRENT FACT | Retain compactly in place |
| `formats/sdt_format.md` / `config.sdt` | CURRENT FACT | Retain compactly in place |
| `formats/sdt_format.md` / Other SDT families and scope | CURRENT FACT | Retain compactly in place |
| `formats/sdt_format.md` / Portable implementation and verification | AUDIT EVIDENCE / HISTORY | Retain one current verification link; move narrative/superseded detail to Archive/Git |
| `formats/soft3d_models_animations.md` / Scope | CURRENT FACT | Retain compactly in place |
| `formats/soft3d_models_animations.md` / SOJ top-level layout | CURRENT FACT | Retain compactly in place |
| `formats/soft3d_models_animations.md` / Materials (formerly “objects”) | CURRENT FACT | Retain compactly in place |
| `formats/soft3d_models_animations.md` / Packed texture names | CURRENT FACT | Retain compactly in place |
| `formats/soft3d_models_animations.md` / Surfaces and primitive topology | CURRENT FACT | Retain compactly in place |
| `formats/soft3d_models_animations.md` / Vertex header correction | CURRENT FACT + HISTORY | Retain current behavior only; remove correction/session narrative |
| `formats/soft3d_models_animations.md` / Vertex format bits | CURRENT FACT | Retain compactly in place |
| `formats/soft3d_models_animations.md` / Bone-local geometry is not a default pose | CURRENT FACT | Retain compactly in place |
| `formats/soft3d_models_animations.md` / SAI top-level layout | CURRENT FACT | Retain compactly in place |
| `formats/soft3d_models_animations.md` / Transform tracks and keyframes | CURRENT FACT | Retain compactly in place |
| `formats/soft3d_models_animations.md` / Morph section | CURRENT FACT | Retain compactly in place |
| `formats/soft3d_models_animations.md` / Portable reconstruction status | AUDIT EVIDENCE / HISTORY | Retain one current verification link; move narrative/superseded detail to Archive/Git |
| `formats/soft3d_models_animations.md` / Object runtime API | CURRENT FACT | Retain compactly in place |
| `formats/soft3d_models_animations.md` / Converter and animation-frame export | CURRENT FACT | Retain compactly in place |
| `formats/spl_format.md` / Identification and container | CURRENT FACT | Retain compactly in place |
| `formats/spl_format.md` / Serialized record layout | CURRENT FACT | Retain compactly in place |
| `formats/spl_format.md` / Curve evaluation | CURRENT FACT | Retain compactly in place |
| `formats/spl_format.md` / Collection ownership and timing | CURRENT FACT | Retain compactly in place |
| `formats/spl_format.md` / Camera and `CameraSpot` | CURRENT FACT | Retain compactly in place |
| `formats/spl_format.md` / Menu path playback and rendering | CURRENT FACT | Retain compactly in place |
| `formats/spl_format.md` / Portable verification | AUDIT EVIDENCE / HISTORY | Retain one current verification link; move narrative/superseded detail to Archive/Git |
| `formats/sst_format.md` / Scope and evidence | CURRENT FACT + BOILERPLATE | Retain scope; link global authority/address rules to conventions.md |
| `formats/sst_format.md` / Mobile binary format | CURRENT FACT | Retain compactly in place |
| `formats/sst_format.md` / Top level | CURRENT FACT | Retain compactly in place |
| `formats/sst_format.md` / Function record | CURRENT FACT | Retain compactly in place |
| `formats/sst_format.md` / Command record | CURRENT FACT | Retain compactly in place |
| `formats/sst_format.md` / Value and reference types | CURRENT FACT | Retain compactly in place |
| `formats/sst_format.md` / Internal opcodes | CURRENT FACT | Retain compactly in place |
| `formats/sst_format.md` / Continuation links | CURRENT FACT | Retain compactly in place |
| `formats/sst_format.md` / Generic `ScriptInterface` | CURRENT FACT | Retain compactly in place |
| `formats/sst_format.md` / `GameSI` callback inventory | CURRENT FACT | Retain compactly in place |
| `formats/sst_format.md` / Task execution and calls | CURRENT FACT | Retain compactly in place |
| `formats/sst_format.md` / `SimpleScript` lifecycle | CURRENT FACT | Retain compactly in place |
| `formats/sst_format.md` / Portable safety differences | CURRENT FACT | Retain compactly in place |
| `formats/sst_format.md` / Win32 variant and tools | CURRENT FACT | Retain compactly in place |
| `formats/sst_format.md` / Key runtime layouts | CURRENT FACT | Retain compactly in place |
| `game/game_data_tables.md` / Scope and authority | CURRENT FACT + BOILERPLATE | Retain scope; link global authority/address rules to conventions.md |
| `game/game_data_tables.md` / `itemdata.sdt` | CURRENT FACT | Retain compactly in place |
| `game/game_data_tables.md` / Serialized layout | CURRENT FACT | Retain compactly in place |
| `game/game_data_tables.md` / Runtime records and unlocks | CURRENT FACT | Retain compactly in place |
| `game/game_data_tables.md` / `gameitem1.sdt`–`gameitem7.sdt` | CURRENT FACT | Retain compactly in place |
| `game/game_data_tables.md` / Serialized layout | CURRENT FACT | Retain compactly in place |
| `game/game_data_tables.md` / `einfo1.sdt`–`einfo5.sdt` | CURRENT FACT | Retain compactly in place |
| `game/game_data_tables.md` / Serialized layout | CURRENT FACT | Retain compactly in place |
| `game/game_data_tables.md` / Fixed animation, sound, and door tables | CURRENT FACT | Retain compactly in place |
| `game/game_data_tables.md` / Portable validation and integration | AUDIT EVIDENCE / HISTORY | Retain one current verification link; move narrative/superseded detail to Archive/Git |
| `game/game_object_inventory.md` / Scope | CURRENT FACT | Retain compactly in place |
| `game/game_object_inventory.md` / Verification codes | AUDIT EVIDENCE / HISTORY | Retain one current verification link; move narrative/superseded detail to Archive/Git |
| `game/game_object_inventory.md` / Native ownership and naming corrections | CURRENT FACT + HISTORY | Retain current behavior only; remove correction/session narrative |
| `game/game_object_inventory.md` / ControlMap and input policy | CURRENT FACT | Retain compactly in place |
| `game/game_object_inventory.md` / Player and game camera | CURRENT FACT | Retain compactly in place |
| `game/game_object_inventory.md` / Menu, GameUI, license, and enemy helpers | CURRENT FACT | Retain compactly in place |
| `game/game_object_inventory.md` / Reserved, duplicate, empty, internal, and platform exclusions | CURRENT FACT | Retain compactly in place |
| `game/game_object_inventory.md` / Completion state | AUDIT EVIDENCE / HISTORY | Retain one current verification link; move narrative/superseded detail to Archive/Git |
| `game/gamesi_matrix.md` / Coverage contract | CURRENT FACT | Retain compactly in place |
| `game/gamesi_matrix.md` / Integration corrections recovered by the sweep | CURRENT FACT + HISTORY | Retain current behavior only; remove correction/session narrative |
| `game/symbian3rd_camera.md` / Scope and evidence | CURRENT FACT + BOILERPLATE | Retain scope; link global authority/address rules to conventions.md |
| `game/symbian3rd_camera.md` / Native layouts | CURRENT FACT | Retain compactly in place |
| `game/symbian3rd_camera.md` / Eight camera modes | CURRENT FACT | Retain compactly in place |
| `game/symbian3rd_camera.md` / Orbit and accessor behavior | CURRENT FACT | Retain compactly in place |
| `game/symbian3rd_camera.md` / SPL playback and target modes | CURRENT FACT | Retain compactly in place |
| `game/symbian3rd_camera.md` / Map camera and light triggers | CURRENT FACT | Retain compactly in place |
| `game/symbian3rd_camera.md` / Scene transitions and presentation | CURRENT FACT | Retain compactly in place |
| `game/symbian3rd_camera.md` / Environment audio and listener selection | CURRENT FACT | Retain compactly in place |
| `game/symbian3rd_camera.md` / Camera and scene `GameSI` commands | CURRENT FACT | Retain compactly in place |
| `game/symbian3rd_camera.md` / Portable integration and verification | AUDIT EVIDENCE / HISTORY | Retain one current verification link; move narrative/superseded detail to Archive/Git |
| `game/symbian3rd_enemy.md` / Scope and portable status | CURRENT FACT + HISTORY | Retain current behavior only; remove correction/session narrative |
| `game/symbian3rd_enemy.md` / Native `Enemy` layout | CURRENT FACT | Retain compactly in place |
| `game/symbian3rd_enemy.md` / Common virtual slots | CURRENT FACT | Retain compactly in place |
| `game/symbian3rd_enemy.md` / State machine and perception | CURRENT FACT | Retain compactly in place |
| `game/symbian3rd_enemy.md` / Pools, day preparation, and map spawning | CURRENT FACT | Retain compactly in place |
| `game/symbian3rd_enemy.md` / Script commands | CURRENT FACT | Retain compactly in place |
| `game/symbian3rd_enemy.md` / Persistence corrections | CURRENT FACT + HISTORY | Retain current behavior only; remove correction/session narrative |
| `game/symbian3rd_enemy.md` / Blood-splat lightmap update | CURRENT FACT | Retain compactly in place |
| `game/symbian3rd_enemy.md` / Verification | AUDIT EVIDENCE / HISTORY | Retain one current verification link; move narrative/superseded detail to Archive/Git |
| `game/symbian3rd_game.md` / Scope and evidence rules | CURRENT FACT + BOILERPLATE | Retain scope; link global authority/address rules to conventions.md |
| `game/symbian3rd_game.md` / Portable boundary | CURRENT FACT | Retain compactly in place |
| `game/symbian3rd_game.md` / Scene and engine wiring | CURRENT FACT | Retain compactly in place |
| `game/symbian3rd_game.md` / `GameSI` and script commands | CURRENT FACT | Retain compactly in place |
| `game/symbian3rd_game.md` / Player and player states | CURRENT FACT | Retain compactly in place |
| `game/symbian3rd_game.md` / Unit manager, things, and map entities | CURRENT FACT | Retain compactly in place |
| `game/symbian3rd_game.md` / Enemy hierarchy | CURRENT FACT | Retain compactly in place |
| `game/symbian3rd_game.md` / Full save format and unit reconstruction | CURRENT FACT | Retain compactly in place |
| `game/symbian3rd_game.md` / Game-data tables | CURRENT FACT | Retain compactly in place |
| `game/symbian3rd_game.md` / `itemdata.sdt` | CURRENT FACT | Retain compactly in place |
| `game/symbian3rd_game.md` / `gameitem1.sdt`–`gameitem7.sdt` | CURRENT FACT | Retain compactly in place |
| `game/symbian3rd_game.md` / `einfo1.sdt`–`einfo5.sdt` | CURRENT FACT | Retain compactly in place |
| `game/symbian3rd_game.md` / `message.sdt` and `domain.sdt` | CURRENT FACT | Retain compactly in place |
| `game/symbian3rd_game.md` / Resource-name and statistics tables | CURRENT FACT | Retain compactly in place |
| `game/symbian3rd_game.md` / Game UI and progression | CURRENT FACT | Retain compactly in place |
| `game/symbian3rd_game.md` / License and platform services | CURRENT FACT | Retain compactly in place |
| `game/symbian3rd_game.md` / Native analysis notes | CURRENT FACT | Retain compactly in place |
| `game/symbian3rd_gameui.md` / Evidence and portable ownership | CURRENT FACT | Retain compactly in place |
| `game/symbian3rd_gameui.md` / Native `GameUIDlg` layout | CURRENT FACT | Retain compactly in place |
| `game/symbian3rd_gameui.md` / HUD and overlay order | CURRENT FACT | Retain compactly in place |
| `game/symbian3rd_gameui.md` / Dialogs | CURRENT FACT | Retain compactly in place |
| `game/symbian3rd_gameui.md` / Inventory, documents, and unlocks | CURRENT FACT | Retain compactly in place |
| `game/symbian3rd_gameui.md` / Inventory, options, and modal lifetime | CURRENT FACT | Retain compactly in place |
| `game/symbian3rd_gameui.md` / Maps | CURRENT FACT | Retain compactly in place |
| `game/symbian3rd_gameui.md` / Calibration | CURRENT FACT | Retain compactly in place |
| `game/symbian3rd_gameui.md` / Door markers | CURRENT FACT | Retain compactly in place |
| `game/symbian3rd_gameui.md` / Item and About model rendering | CURRENT FACT | Retain compactly in place |
| `game/symbian3rd_gameui.md` / Menu open/close guards | CURRENT FACT | Retain compactly in place |
| `game/symbian3rd_gameui.md` / Recovered commands | CURRENT FACT | Retain compactly in place |
| `game/symbian3rd_gameui.md` / Verification and Ghidra state | AUDIT EVIDENCE / HISTORY | Retain one current verification link; move narrative/superseded detail to Archive/Git |
| `game/symbian3rd_license.md` / Scope and evidence | CURRENT FACT + BOILERPLATE | Retain scope; link global authority/address rules to conventions.md |
| `game/symbian3rd_license.md` / Suspected license-check crack | CURRENT FACT | Retain compactly in place |
| `game/symbian3rd_license.md` / Verification state and gates | AUDIT EVIDENCE / HISTORY | Retain one current verification link; move narrative/superseded detail to Archive/Git |
| `game/symbian3rd_license.md` / Client and transport classes | CURRENT FACT | Retain compactly in place |
| `game/symbian3rd_license.md` / Cryptography and packet records | CURRENT FACT | Retain compactly in place |
| `game/symbian3rd_license.md` / Requests | CURRENT FACT | Retain compactly in place |
| `game/symbian3rd_license.md` / Responses | CURRENT FACT | Retain compactly in place |
| `game/symbian3rd_license.md` / Main-menu authorization | CURRENT FACT | Retain compactly in place |
| `game/symbian3rd_license.md` / Scene authorization | CURRENT FACT | Retain compactly in place |
| `game/symbian3rd_license.md` / Device identity and vibration policy | CURRENT FACT | Retain compactly in place |
| `game/symbian3rd_license.md` / Verification | AUDIT EVIDENCE / HISTORY | Retain one current verification link; move narrative/superseded detail to Archive/Git |
| `game/symbian3rd_maidbully.md` / Scope and portable status | CURRENT FACT + HISTORY | Retain current behavior only; remove correction/session narrative |
| `game/symbian3rd_maidbully.md` / Gun-experience correction | CURRENT FACT + HISTORY | Retain current behavior only; remove correction/session narrative |
| `game/symbian3rd_maidbully.md` / Resource tables | CURRENT FACT | Retain compactly in place |
| `game/symbian3rd_maidbully.md` / Maid variants | CURRENT FACT | Retain compactly in place |
| `game/symbian3rd_maidbully.md` / Bully melee volume | CURRENT FACT | Retain compactly in place |
| `game/symbian3rd_maidbully.md` / FatMaid layout and behavior | CURRENT FACT | Retain compactly in place |
| `game/symbian3rd_maidbully.md` / BullyDay3 layout and encounter | CURRENT FACT | Retain compactly in place |
| `game/symbian3rd_maidbully.md` / BullyDay5 layout and saw encounter | CURRENT FACT | Retain compactly in place |
| `game/symbian3rd_maidbully.md` / Verification | AUDIT EVIDENCE / HISTORY | Retain one current verification link; move narrative/superseded detail to Archive/Git |
| `game/symbian3rd_mapunits.md` / Scope and portable status | CURRENT FACT + HISTORY | Retain current behavior only; remove correction/session narrative |
| `game/symbian3rd_mapunits.md` / Native layouts | CURRENT FACT | Retain compactly in place |
| `game/symbian3rd_mapunits.md` / Construction and `Things` behavior | CURRENT FACT | Retain compactly in place |
| `game/symbian3rd_mapunits.md` / Breakable hit and destruction state | CURRENT FACT | Retain compactly in place |
| `game/symbian3rd_mapunits.md` / `Things` persistence correction | CURRENT FACT + HISTORY | Retain current behavior only; remove correction/session narrative |
| `game/symbian3rd_mapunits.md` / Map entities | CURRENT FACT | Retain compactly in place |
| `game/symbian3rd_mapunits.md` / Trap | CURRENT FACT | Retain compactly in place |
| `game/symbian3rd_mapunits.md` / StayBox | CURRENT FACT | Retain compactly in place |
| `game/symbian3rd_mapunits.md` / Script commands | CURRENT FACT | Retain compactly in place |
| `game/symbian3rd_mapunits.md` / Verification | AUDIT EVIDENCE / HISTORY | Retain one current verification link; move narrative/superseded detail to Archive/Git |
| `game/symbian3rd_namedenemies.md` / Scope and portable status | CURRENT FACT + HISTORY | Retain current behavior only; remove correction/session narrative |
| `game/symbian3rd_namedenemies.md` / Victor | CURRENT FACT | Retain compactly in place |
| `game/symbian3rd_namedenemies.md` / Sam | CURRENT FACT | Retain compactly in place |
| `game/symbian3rd_namedenemies.md` / Prisoner | CURRENT FACT | Retain compactly in place |
| `game/symbian3rd_namedenemies.md` / Kate | CURRENT FACT | Retain compactly in place |
| `game/symbian3rd_namedenemies.md` / DarkKen | CURRENT FACT | Retain compactly in place |
| `game/symbian3rd_namedenemies.md` / Lord | CURRENT FACT | Retain compactly in place |
| `game/symbian3rd_namedenemies.md` / Resources and equipment stages | CURRENT FACT | Retain compactly in place |
| `game/symbian3rd_namedenemies.md` / Combat | CURRENT FACT | Retain compactly in place |
| `game/symbian3rd_namedenemies.md` / Encounter state machine | CURRENT FACT | Retain compactly in place |
| `game/symbian3rd_namedenemies.md` / Boss | CURRENT FACT | Retain compactly in place |
| `game/symbian3rd_namedenemies.md` / Verification | AUDIT EVIDENCE / HISTORY | Retain one current verification link; move narrative/superseded detail to Archive/Git |
| `game/symbian3rd_player.md` / Scope and evidence | CURRENT FACT + BOILERPLATE | Retain scope; link global authority/address rules to conventions.md |
| `game/symbian3rd_player.md` / Native object layout | CURRENT FACT | Retain compactly in place |
| `game/symbian3rd_player.md` / State registration and common transitions | CURRENT FACT | Retain compactly in place |
| `game/symbian3rd_player.md` / Movement and ordinary states | CURRENT FACT | Retain compactly in place |
| `game/symbian3rd_player.md` / Attacks and damage | CURRENT FACT | Retain compactly in place |
| `game/symbian3rd_player.md` / Sword and gunfire | CURRENT FACT | Retain compactly in place |
| `game/symbian3rd_player.md` / Hurt, death, push, QTE, hide, and FPS | CURRENT FACT | Retain compactly in place |
| `game/symbian3rd_player.md` / Inventory and saved state | CURRENT FACT | Retain compactly in place |
| `game/symbian3rd_player.md` / `GameSI` player commands | CURRENT FACT | Retain compactly in place |
| `game/symbian3rd_player.md` / Generic corrections and integration | CURRENT FACT + HISTORY | Retain current behavior only; remove correction/session narrative |
| `game/symbian3rd_player.md` / Additional player APIs | CURRENT FACT | Retain compactly in place |
| `game/symbian3rd_player.md` / Verification | AUDIT EVIDENCE / HISTORY | Retain one current verification link; move narrative/superseded detail to Archive/Git |
| `game/symbian3rd_savegame.md` / Scope and implementation | CURRENT FACT | Retain compactly in place |
| `game/symbian3rd_savegame.md` / Forty-four-byte slot header | CURRENT FACT | Retain compactly in place |
| `game/symbian3rd_savegame.md` / Scene body order | CURRENT FACT | Retain compactly in place |
| `game/symbian3rd_savegame.md` / Manager content | CURRENT FACT | Retain compactly in place |
| `game/symbian3rd_savegame.md` / Typed unit reconstruction | CURRENT FACT | Retain compactly in place |
| `game/symbian3rd_savegame.md` / Determinism and portable corrections | CURRENT FACT + HISTORY | Retain current behavior only; remove correction/session narrative |
| `game/symbian3rd_savegame.md` / Verification | AUDIT EVIDENCE / HISTORY | Retain one current verification link; move narrative/superseded detail to Archive/Git |
| `game/symbian3rd_specialenemies.md` / Scope and portable status | CURRENT FACT + HISTORY | Retain current behavior only; remove correction/session narrative |
| `game/symbian3rd_specialenemies.md` / Worm | CURRENT FACT | Retain compactly in place |
| `game/symbian3rd_specialenemies.md` / Spawn variation | CURRENT FACT | Retain compactly in place |
| `game/symbian3rd_specialenemies.md` / Attack path and movement | CURRENT FACT | Retain compactly in place |
| `game/symbian3rd_specialenemies.md` / Jump attack and death | CURRENT FACT | Retain compactly in place |
| `game/symbian3rd_specialenemies.md` / Ghost | CURRENT FACT | Retain compactly in place |
| `game/symbian3rd_specialenemies.md` / Lamper | CURRENT FACT | Retain compactly in place |
| `game/symbian3rd_specialenemies.md` / Weed | CURRENT FACT | Retain compactly in place |
| `game/symbian3rd_specialenemies.md` / Verification | AUDIT EVIDENCE / HISTORY | Retain one current verification link; move narrative/superseded detail to Archive/Git |
| `game/symbian3rd_triggers.md` / Scope and evidence | CURRENT FACT + BOILERPLATE | Retain scope; link global authority/address rules to conventions.md |
| `game/symbian3rd_triggers.md` / Shared proximity and interaction rules | CURRENT FACT | Retain compactly in place |
| `game/symbian3rd_triggers.md` / Native layouts | CURRENT FACT | Retain compactly in place |
| `game/symbian3rd_triggers.md` / `EventTriggerLayout` — 0x64 bytes | CURRENT FACT | Retain compactly in place |
| `game/symbian3rd_triggers.md` / `PickTriggerLayout` — 0x74 bytes | CURRENT FACT | Retain compactly in place |
| `game/symbian3rd_triggers.md` / `DoorTriggerLayout` — 0xa4 bytes | CURRENT FACT | Retain compactly in place |
| `game/symbian3rd_triggers.md` / `ActTriggerLayout` — 0xa0 bytes | CURRENT FACT | Retain compactly in place |
| `game/symbian3rd_triggers.md` / `HideTriggerLayout` — 0x90 bytes | CURRENT FACT | Retain compactly in place |
| `game/symbian3rd_triggers.md` / `ItemTriggerLayout` — 0x7c bytes | CURRENT FACT | Retain compactly in place |
| `game/symbian3rd_triggers.md` / `TalkTriggerLayout` — 0xb8 bytes | CURRENT FACT | Retain compactly in place |
| `game/symbian3rd_triggers.md` / Manager helpers and real map items | CURRENT FACT | Retain compactly in place |
| `game/symbian3rd_triggers.md` / `GameSI` commands | CURRENT FACT | Retain compactly in place |
| `game/symbian3rd_triggers.md` / Verification | AUDIT EVIDENCE / HISTORY | Retain one current verification link; move narrative/superseded detail to Archive/Git |

## Size plan

Sizes are bytes and estimates are ceilings for planning, not permission to drop evidence. Final
verified sizes belong in the refactor completion report/commit, not in active technical docs.

| Active file | Before | Estimated after |
|---|---:|---:|
| `README.md` | 6042 | ~6042 |
| `analysis/entry_point_analysis.md` | 3654 | ~3654 |
| `analysis/s2dsdk_correlation.md` | 21371 | ~21371 |
| `analysis/symbian3rd_relocations.md` | 5077 | ~5077 |
| `analysis/symbian3rd_rtti.md` | 23901 | ~23901 |
| `engine/gameengine_api.md` | 14843 | ~30843 |
| `engine/replay_diagnostics.md` | 13543 | ~29543 |
| `engine/resmanager_api.md` | 6755 | ~22755 |
| `engine/resource_parsing_api.md` | 10254 | ~26254 |
| `engine/soft3d_geometry.md` | 13494 | ~29494 |
| `engine/soft3d_sdk_inventory.md` | 43520 | ~59000 |
| `engine/symbian3rd_audio.md` | 25016 | ~41016 |
| `engine/symbian3rd_debug.md` | 7039 | ~23039 |
| `engine/symbian3rd_effects.md` | 12385 | ~28385 |
| `engine/symbian3rd_image.md` | 3174 | ~19174 |
| `engine/symbian3rd_input.md` | 12097 | ~28097 |
| `engine/symbian3rd_io.md` | 11409 | ~27409 |
| `engine/symbian3rd_logging.md` | 7389 | ~23389 |
| `engine/symbian3rd_raster.md` | 19277 | ~35277 |
| `engine/symbian3rd_shaders.md` | 14085 | ~30085 |
| `engine/symbian3rd_streams.md` | 13923 | ~29923 |
| `engine/symbian3rd_units.md` | 24435 | ~40435 |
| `engine/symbian3rd_video.md` | 22422 | ~38422 |
| `formats/filepak_api.md` | 14431 | ~30431 |
| `formats/s3dsty_format.md` | 3578 | ~19578 |
| `formats/s3dtex_format.md` | 5632 | ~21632 |
| `formats/sbn_format.md` | 6255 | ~22255 |
| `formats/sbp_format.md` | 32134 | ~48134 |
| `formats/sdt_format.md` | 37504 | ~53504 |
| `formats/soft3d_models_animations.md` | 20433 | ~36433 |
| `formats/spl_format.md` | 17476 | ~33476 |
| `formats/sst_format.md` | 18413 | ~34413 |
| `game/game_data_tables.md` | 13490 | ~29490 |
| `game/game_object_inventory.md` | 13933 | ~29933 |
| `game/gamesi_matrix.md` | 28052 | ~44052 |
| `game/symbian3rd_camera.md` | 25672 | ~41672 |
| `game/symbian3rd_enemy.md` | 26234 | ~42234 |
| `game/symbian3rd_game.md` | 27765 | ~43765 |
| `game/symbian3rd_gameui.md` | 26342 | ~42342 |
| `game/symbian3rd_license.md` | 16278 | ~32278 |
| `game/symbian3rd_maidbully.md` | 16001 | ~32001 |
| `game/symbian3rd_mapunits.md` | 17229 | ~33229 |
| `game/symbian3rd_namedenemies.md` | 16835 | ~32835 |
| `game/symbian3rd_player.md` | 33353 | ~49353 |
| `game/symbian3rd_savegame.md` | 10267 | ~26267 |
| `game/symbian3rd_specialenemies.md` | 12028 | ~28028 |
| `game/symbian3rd_triggers.md` | 24013 | ~40013 |
| `status/human_validation.md` | 60869 | ~18000 |
| `status/portable_parity_ledger.md` | 484369 | ~0 |
| `status/refactoring_polish_roadmap.md` | 47740 | ~34000 |
| `status/validation_limits.md` | 1924 | ~1924 |
| `conventions.md` | 0 | ~7000 |
| `status/parity/INDEX.md` | 0 | ~14000 |
| `status/parity/P04.md` | 0 | ~25000 |
| `status/parity/P05.md` | 0 | ~25000 |
| `status/parity/P06.md` | 0 | ~25000 |
| `status/parity/P07.md` | 0 | ~25000 |
| `status/parity/P08.md` | 0 | ~25000 |
| `status/parity/P09.md` | 0 | ~25000 |
| `status/parity/P10.md` | 0 | ~25000 |
| `status/parity/P11.md` | 0 | ~25000 |
| `status/parity/P12.md` | 0 | ~25000 |
| `status/parity/P13.md` | 0 | ~25000 |
| `status/parity/P14.md` | 0 | ~25000 |
| `status/parity/P15.md` | 0 | ~25000 |
| `status/parity/P16.md` | 0 | ~39000 |
| `status/parity/P17.md` | 0 | ~25000 |
| `status/parity/P18.md` | 0 | ~25000 |
| `status/parity/P19.md` | 0 | ~25000 |
| `status/parity/P20.md` | 0 | ~25000 |
| `status/parity/P21.md` | 0 | ~25000 |
| `status/parity/replay.md` | 0 | ~2000 |
| `status/walkthrough_checklist.md` | 0 | ~45000 |

**Active Markdown before:** 1393355 bytes. **Estimated active Markdown after:** approximately 850–950 KiB, with exact totals measured
after the split. Historical archive size is intentionally excluded from active budgets.

## Removed or respelled address tokens

The final address audit found the following exact pre-refactor tokens outside the active tree. Their
current native addresses remain represented by equivalent zero-padded tokens, containing ranges, or
owning rows where applicable. Superseded interpretations and verification-only occurrences remain in
`Archive/sessions/portable_parity_ledger_pre_refactor.md`,
`Archive/sessions/subsystem_verification_pre_refactor.md`, or Git history. In particular, `0x52948`
was a superseded identification, not a second current function address.

`0x00058fec`, `0x00059050`, `0x00073bd4`, `0x00093f20`, `0x00093f68`, `0x000ea094`, `0x000fd7d0`, `0x000fd7e8`,
`0x105b10`, `0x105ed4`, `0x149f8`, `0x2e0`, `0x32204`, `0x334d0`, `0x3b53c`, `0x3b9d8`,
`0x3bd80`, `0x3bea8`, `0x3c0d0`, `0x3cc24`, `0x4f0cc`, `0x52948`, `0x59e9c`, `0x5aee4`,
`0x67a54`, `0x74300`, `0x77a18`, `0xe65a8`, `0xef9f4`, `0xefb10`, `0xfd790`, `0xfd7e8`,
