# Portable-to-ARM parity ledger

## Purpose and status

This is the scoped decompiled-code/disassembly parity ledger required by `refactoring_polish_roadmap.md`. It is a working audit surface, not a declaration that the reconstruction is already parity-complete. Phase D established native API ownership and recovered missing APIs; Phase B must still revalidate every reachable portable implementation, including uncalled branches inside otherwise tested functions.

**Session-01 state:** template and source-surface coverage complete; broad behavioral revalidation not complete. **Nearest blocker:** human-observed day-2 Bully cutscene hang **D2-B001**, recorded in `human_validation.md`. The former first-room blocker is resolved, and the maintainer reports day 1's main path human-completable at the frozen revision.

Frozen source: `d5e2fee5de8ee8297f8a383c63911c15c1faba56`. Default Debug build uses the Chinese `res.spk` (SHA-256 `37b0b7645b80c8b55ff8e9aebe7d7ff1069a82a3d5ee1d2d84ac3d27b4448b02`), SAU nibble order, original trig tables, NULL logging, English-layout option off, and SDL app on. Fresh Session-01 result: **44/44 default CTest tests passed**. See `human_validation.md` for the complete build record and historical matrix results.

## Evidence and disposition rules

ARM disassembly is authoritative. Ghidra decompilation is an analysis aid and must be checked against instructions when types, arithmetic, calls, or control flow are ambiguous. Shipped resources, walkthroughs, and portable output supply scenarios, not semantic authority.

Every audited function or coherent inlined body gets one row with exactly one final disposition:

- **matches:** portable behavior agrees with native over the scoped inputs and side effects.
- **corrected:** a divergence was found and fixed; identify the fix commit and native-derived regression.
- **original no-op:** the native body is empty or an intentional shared empty implementation; keep it empty.
- **intentional portable safety difference:** valid native behavior is retained, while malformed input, host termination, bounds, allocation, ownership, or undefined behavior is deliberately guarded; state the observable boundary.
- **unresolved:** evidence is incomplete, behavior differs without a fix, or a hypothesis remains. A passing test cannot hide an unresolved row.

`pending` is allowed only as an initial workflow marker in the coverage matrix; it is **not** a final function disposition. A function with several materially different branches may be split into multiple rows. Original duplicate compiled bodies remain separate entries. Original empty methods are not filled with invented behavior. Symbian shell/runtime/vendor code stays excluded unless it has a portable platform contract.

For each correction, update Ghidra names, prototypes, variables, types, comments, and tags as needed; save and read back the program. Derive expected test values from ARM or native data, not from current portable output. Link exact source symbols and test names rather than relying on line numbers alone.

## Function-entry template

Copy this table row into the relevant audit section and complete every field:

| Entry | Native address / symbol / variant | Portable symbol and file | Scoped native behavior and branches | Disposition | Native-derived test / real-frame scenario | Safety difference or remaining hypothesis | Fix / evidence / Ghidra readback |
|---|---|---|---|---|---|---|---|
| _pending_ | `0x........` / symbol / called or uncalled | `Type::Method`, `src/...` | Inputs, outputs, order, arithmetic, persistence, lifetime | pending | | | |

For a subsystem handoff, add: audited source revision, functions classified/total by disposition, changed behavior, new regression tests, real engine-frame result, remaining hypotheses, next blocking scenario, and explicit exclusions.

## Seed ledger: resolved first-room critical path

These entries record only the named corrections and their scoped behavior. They do not classify every branch in the owning function.

| Entry | Native address / symbol | Portable symbol and file | Scoped behavior | Disposition | Regression / real-frame evidence | Remaining scope |
|---|---|---|---|---|---|---|
| FR-01 | `Bsp_FindLeaf` `0x001070c8`; serialized leaf `+0x0c/+0x0e` | `Bsp` loading/lookup, `src/soft3d/Bsp.cpp`, `BspCollision.cpp` | PVS cluster and solid contents occupy separate signed fields; collision must not key solidity off the cluster. | **corrected** (`92e0cd7`) | `soft3d_bsp`, `soft3d_units`, real map-2008 startup | Complete Session-09 audit still pending. |
| FR-02 | `Bsp_Trace` `0x00011378`; near/far recursion including parallel case at `0x00108f9c` | BSP trace routines, `src/soft3d/BspCollision.cpp` | Near/far fractions, hit/all-solid flags and parallel-plane near `0x10000` / far `0` follow ARM. | **corrected** (`92e0cd7`, `d5e2fee5d`) | `test_units.cpp`, real map-2019 exact native position/velocity, real startup ground contact | Other clipping/brush branches require Session 09. |
| FR-03 | `GameUIDlg_Update` `0x000566cc`; timed-message path | `GameUIDlg`/UI update and manager pause handling | Native timed messages do not pause the unit manager; intro simulation continues. | **corrected** (`92e0cd7`) | `TestRealStartupControlAndPickup` reaches timed text 47 with manager unpaused, then moves and acquires item 1005 | Full UI dispatcher audit belongs to Sessions 16/17. |
| FR-04 | `PhysicUnit_Update` `0x000e64b8`; `MoveSlide` `0x000e6b78`; `MoveSimple` `0x000e74b4` | `PhysicUnit`, `src/soft3d/Units.cpp` | Ground and movement trace roles remain distinct; physics bit `0x4` selects slide when set; wall results do not overwrite ground state. | **corrected** (`fa075e090`, `d5e2fee5d`) | Real map-2008 movement and map-2019 exact movement/pushing through `GameEngine::RunFrame` | Complete generic movement audit belongs to Session 09. |
| FR-05 | `SimpleScript` menu helpers `0x00061b94` / `0x00061b68` | `SimpleScript::SuspendForMenu` / `ResumeAfterMenu`; GameUI integration | Opening a newly acquired document suspends script tasks; close restores the prior state and follow-up text is not rejected by the menu guard. | **corrected** (`d5e2fee5d`) | Real map-2008 pickup: close document, dialog **48**, then **72**, then player control | Generic VM/task behavior remains Session 07. |
| FR-06 | `GameSI_SetActTriggerString` `0x000694b8` | GameSI command 161 and `ActTrigger` strings | Index 0/5 selects title; indices 1-4 select four choices. Shipped `ep2008` uses title 15, Yes 3, No 4. | **corrected** (`32255b974`) | `soft3d_ui`, `game_triggers`, real `ep2008` strings and persistence | Other ActTrigger branches remain Session 10. |
| FR-07 | `MyGameUnitMgr_SpawnMapItems` `0x00047198`; map-2008 item record | `MyGameUnitMgr` spawn and Pickable/PickTrigger creation | Real map 2008 creates unit 9999 with document 1005 and pickup title 26; pickup suppresses respawn. | **corrected** as an end-to-end path by the fixes above | Real engine input acquires 1005; `game_triggers`, `game_ui`, `game_save` cover spawn/reload behavior | Do not generalize this seed row to all maps/items. |

## Source-surface coverage matrix

Every portable implementation file is assigned to at least one audit row. Shared files appear in more than one row where different consumers require separate evidence. The listed native references are starting points, not substitutes for per-function entries. Existing tests are baselines to retain and extend.

### Session 04 — fixed-point arithmetic and geometry

| Scope ID | Portable files/symbols | Native starting points | Existing test baseline | Matrix state |
|---|---|---|---|---|
| P04-A | `Fixed.*`, `Color.hpp`, `Endian.hpp`, `s3dBaseMath.*`; scalar wrapping, tables, conversion, RNG/sort, vectors/quaternions | `soft3d_sdk_inventory.md`, `soft3d_models_animations.md`, `spl_format.md`; recovered native scalar/table addresses | `soft3d_math`, `soft3d_sdk_consumer`, `soft3d_spl` | pending Session 04 |
| P04-B | `Geometry.*`, `BezierCurve3.*`, `Camera.*`, `CameraSpot.*`; matrices, projections, Plane/Ray/frustum, bounds, path storage | `soft3d_geometry.md`, `spl_format.md`, `symbian3rd_camera.md`; matrix/projection native ledger | `soft3d_math`, `soft3d_geometry`, `soft3d_spl`, `soft3d_effects` | pending scoped reachable-behavior audit |

### Session 05 — base IO, streams, archives, resources, and images

| Scope ID | Portable files/symbols | Native starting points | Existing test baseline | Matrix state |
|---|---|---|---|---|
| P05-A | `s3dBase.*`, `s3dCommon.hpp`, `s3dIO.*`, `s3dLog.*`; shared host `File.*`, `StdioLog.*` | `symbian3rd_io.md`, `symbian3rd_logging.md`, `soft3d_sdk_inventory.md` | `soft3d_io`, `soft3d_log`, `soft3d_stream` | pending Session 05 |
| P05-B | `Stream.*`, `s3dMemory.hpp`, `s3dMemInfo.hpp`, `s3dExit.hpp`; Linux/Windows `Memory.cpp` | `symbian3rd_streams.md`, `symbian3rd_debug.md` | `soft3d_stream`, `soft3d_sdk_consumer` | pending Session 05 |
| P05-C | `s3dFilePak.*`, `s3dResManager.*`, `Resource.*`; both SPK layouts and four cache levels | `filepak_api.md`, `resmanager_api.md` | `soft3d_filepak`, `soft3d_resmanager`, applicable English tests | pending Session 05 |
| P05-D | `AudioData.*` compressed ownership/decode boundaries; `s3dImageLoader.*` STX/TGA paths | `symbian3rd_audio.md`, `symbian3rd_image.md`, `resource_parsing_api.md` | `soft3d_audio`, `soft3d_image`, WAR variant | pending Session 05; mixer remains P21-A |
| P05-E | `ObjectRes.*`, `Animation.*`, `TextureRes.*` resource parsing and ownership | `resource_parsing_api.md`, `soft3d_models_animations.md`, `s3dtex_format.md` | `soft3d_effects`, `soft3d_engine`, `soft3d_sdk_resource` | pending Session 05; model/animation behavior remains P19 |

### Sessions 06 and 21 — lifecycle, input, timing, queues, video, and application

| Scope ID | Portable files/symbols | Native starting points | Existing test baseline | Matrix state |
|---|---|---|---|---|
| P06-A | `Engine.*`, `GameEngine.*`; construction, new-game/menu/quit/suspend/resume, queues, 17 FPS update order | `gameengine_api.md`, `symbian3rd_game.md`, `symbian3rd_video.md` | `soft3d_engine`, `soft3d_menu`, `game_scene`, app smoke tests | pending Session 06 |
| P06-B | `Input.*`, `EngineClock.hpp`; shared-host `SystemClock.*`; SDL `SdlInput.*`, `SdlClock.*` | `symbian3rd_input.md`, `symbian3rd_video.md`; any-key `0x000ef2a0` | `soft3d_input`, `soft3d_sdl_input`, QTE real frames | pending Session 06 |
| P06-C | `VID_impl.*`, `Renderable.*` presentation-facing portions; dummy `DummyVideoBackend.*`; SDL `SdlVideoBackend.*` | `symbian3rd_video.md`, `symbian3rd_shaders.md` | `soft3d_vidimpl`, `soft3d_sdl_video`, exact engine frames | pending Session 06; `Renderable` ownership also P19 |
| P06-D | `src/app/Application.*`, `main.cpp`; resource/setup/orientation/frame-loop host contracts | Native entry/lifecycle references in `entry_point_analysis.md`, `symbian3rd_game.md`; distinguish app conveniences | Five `seven_days_*` smoke tests | pending Session 06 |
| P21-C | `DebugConsole.*` and its opt-in SceneHost integration | `symbian3rd_debug.md`, native `0x00095730`-`0x000966c7` | `game_scene` real-key tests | scoped native recovery complete; integration revalidation pending with Session 06/Scene |

### Session 07 — SST VM and GameSI marshalling

| Scope ID | Portable files/symbols | Native starting points | Existing test baseline | Matrix state |
|---|---|---|---|---|
| P07-A | `SimpleScript.*`, generic `ScriptInterface`; parser, opcodes, references, continuations, tasks, calls, timers/state archives | `sst_format.md`: `0x00130780`, `0x00130a88`, `0x00131370`, `0x001318d8`, `0x00131c34`, `0x00132630`, `0x00134b58`, `0x001359e4` | `soft3d_script`, `game_integration` | pending Session 07 |
| P07-B | `GameSI.*`; all 218 records, context pointers, argument/return conversions, unknown-command behavior | `gamesi_matrix.md`, `GameSI_ExecuteCommand` `0x0006528c`; callback owner docs | `game_scene`, `game_integration`, every game fixture | pending Session 07; command semantics audited in owning rows |

### Sessions 08-10 — scene, camera, units, collision, map units, and triggers

| Scope ID | Portable files/symbols | Native starting points | Existing test baseline | Matrix state |
|---|---|---|---|---|
| P08-A | `Scene.*`; day/episode/map lifecycle, doors, fades, titles, environment/listener, authorization integration | `symbian3rd_game.md`, `symbian3rd_camera.md`, `symbian3rd_savegame.md` | `game_scene`, `game_integration`, app new-game smoke | pending Session 08 |
| P08-B | `CameraController.*`, `MenuBackdrop.*`; eight game modes, triggers, orbit/SPL, menu path | `symbian3rd_camera.md`, `spl_format.md` | `game_camera`, `soft3d_spl`, `game_scene` | pending Session 08 |
| P09-A | `Units.*`, `StateMachine.hpp`; messaging, manager buckets, visual/physics/creature bases, state order | `symbian3rd_units.md`; `PhysicUnit_Update` `0x000e64b8`, slide/simple `0x000e6b78`/`0x000e74b4` | `soft3d_units`, real map-2019 movement | pending Session 09 |
| P09-B | `Bsp.*`, `BspCollision.cpp`; collision, ground, brushes, path nodes/edges, dynamic-light queries | `sbp_format.md`, `symbian3rd_units.md`; `Bsp_Trace` `0x00011378` | `soft3d_bsp`, `soft3d_units`, `soft3d_bsp_render` | pending Session 09 |
| P10-A | `MapUnits.*`; all Things variants, BspUnit, ElectricSaw, Trap, StayBox, lensflare submission | `symbian3rd_mapunits.md` | `game_mapunits`, real maps 2008/2009/2019 | pending Session 10 |
| P10-B | `Triggers.*`; all nine interaction trigger classes and interaction state | `symbian3rd_triggers.md` | `game_triggers`, `game_scene`, `game_save` | pending Session 10 |
| P10-C | `MyGameUnitMgr.*` entity factory, map finalization, item spawning, update ordering, door states | `symbian3rd_game.md`, `symbian3rd_mapunits.md`, `symbian3rd_triggers.md` | `game_data`, `game_mapunits`, `game_triggers` | pending Sessions 09/10 |

### Sessions 11-15 — player and concrete enemies

| Scope ID | Portable files/symbols | Native starting points | Existing test baseline | Matrix state |
|---|---|---|---|---|
| P11 | `Player.*`, `PlayerStates.*`, `Sword.*`; all 20 states, combat/QTE/hide/FPS/push, inventory and commands | `symbian3rd_player.md`, `game_object_inventory.md` | `game_player`, `game_ui`, real map-2008 frames | pending Session 11 |
| P12 | `Enemy.*` common AI/death/combat/blood/persistence; `MyGameUnitMgr.*` pools/spawn reuse | `symbian3rd_enemy.md` | `game_enemy`, `soft3d_bsp_render`, real `einfo` encounters | pending Session 12 |
| P13 | `MaidBully.*`; all seven classes and every override | `symbian3rd_maidbully.md` | `game_enemy`, real map/SST encounters | **priority audit for D2-B001**, then complete Session 13 |
| P14 | `SpecialEnemies.*`; Worm/Ghost/Lamper/Weed and RNG ordering | `symbian3rd_specialenemies.md` | `game_enemy`, real native maps | pending Session 14 |
| P15-A | `NamedEnemies.*`; Victor/Sam/Prisoner/Kate/DarkKen and linked actors | `symbian3rd_namedenemies.md`, `game_object_inventory.md` | `game_enemy`, real encounters | pending Session 15 |
| P15-B | `Lord.*`, `Boss.*`; crystals/equipment/corpse and generic action sequences | `symbian3rd_namedenemies.md` | `game_enemy`, real Lord map 1051 | pending Session 15 |

### Sessions 16-18 — UI, progression, and persistence

| Scope ID | Portable files/symbols | Native starting points | Existing test baseline | Matrix state |
|---|---|---|---|---|
| P16-A | `Font.*`, `Dialog.*`, `ScreenBlitter.*`, `UiManager.*`; SBN/SDT parsing, interpolation, blits, text | `sbn_format.md`, `sdt_format.md` | `soft3d_font`, `soft3d_ui`, `soft3d_sdk_utility` | pending Session 16 |
| P16-B | `MenuDialogs.*`, generic `GameUIDlg.*`, `GameConfig.*`, `GameContent.hpp`; menus/extras/config separation | `sdt_format.md`, `symbian3rd_gameui.md` | `soft3d_menu`, `game_ui`, `game_save` | pending Session 16 |
| P17 | `GameUiController.*`, `GameData.*`, `ResourceNames.cpp`; `MyGameUnitMgr.*` content ownership; HUD/items/maps/stats/unlocks | `symbian3rd_gameui.md`, `game_data_tables.md`, `gamesi_matrix.md` | `game_ui`, `game_data`, real pickup/item frames | pending Session 17 |
| P18 | `SaveGame.cpp` plus every portable Save/Load/ArchiveState method in Units, scripts, Scene, player, triggers, map units and enemies | `symbian3rd_savegame.md`, `symbian3rd_streams.md`, owning subsystem docs | `game_save`, `game_integration`, `soft3d_stream`, all second-save fixtures | **pending and open H-PERSIST-001**; do not infer native byte parity from portable round trips |

### Sessions 19-20 — objects, rendering, and effects

| Scope ID | Portable files/symbols | Native starting points | Existing test baseline | Matrix state |
|---|---|---|---|---|
| P19-A | `Object.*`, `ObjectRes.*`, `Animation.*`; streams/bones/materials/transforms/bounds/SAI | `soft3d_models_animations.md`, `resource_parsing_api.md` | `soft3d_engine`, `soft3d_effects`, exact animation boundaries | pending Session 19 |
| P19-B | `Texture.*`, `TextureTarget.*`, `TextureRes.*`; loading, resize, tiling, ownership | `resource_parsing_api.md`, `s3dtex_format.md`, `soft3d_sdk_inventory.md` | `soft3d_sdk_resource`, `soft3d_effects` | pending Session 19 |
| P19-C | `Renderer.*`, `Renderable.*`, `Effects.*`; queues/state, projection, Lensflare/BillboardGroup/FakeShadow/GunFire | `gameengine_api.md`, `symbian3rd_effects.md`; `Renderer_ProjectPoint` `0x000b3bb4` | `soft3d_effects`, `soft3d_raster`, real map 2009 | pending Session 19 |
| P20-A | `Raster.*`, `BasicShader.*`; clipping, selectors, winding, lighting/depth/blending, presentation | `symbian3rd_raster.md`, `symbian3rd_video.md` | `soft3d_raster`, `soft3d_shaders` | pending Session 20 |
| P20-B | `BspRender.cpp`, `BspEffects.cpp`, `Bsp.*` rendering portions; PVS/lightmaps/styles/blood/dynamic lights | `sbp_format.md`, `symbian3rd_raster.md` | `soft3d_bsp_render`, exact blood/lightmap pixels | pending Session 20 |
| P20-C | `PresentationShaders.*`; all six effects, orientation, history, terminal states | `symbian3rd_shaders.md` | `soft3d_shaders`, scene ending/game-over frames | pending Session 20 |

### Session 21 — audio, license, and platform services

| Scope ID | Portable files/symbols | Native starting points | Existing test baseline | Matrix state |
|---|---|---|---|---|
| P21-A | `AudioDevice.*`, `AudioManager.*`, `SoundInstance.*`, `AudioData.*`; dummy `DummyAudioBackend.*`; SDL `SdlAudioBackend.*` | `symbian3rd_audio.md` | `soft3d_audio`, `game_scene`, `seven_days_audio_smoke` | pending Session 21 |
| P21-B | `License.*`, `PlatformServices.hpp`, Linux `LinuxServices.hpp`, dummy `DummyServices.hpp`, SDL `SdlVibrationBackend.*` | `symbian3rd_license.md`; map-2009 nag issue H-LICENSE-2009 | `game_license`, `game_scene`, app smoke | **pending and open H-LICENSE-2009**; audit expected trigger before policy work |

## Open observed divergences and audit routing

These are carried forward even though the default suite is green. Severity and repro details are maintained in `human_validation.md`.

| Issue | Current knowledge | Required parity work | Close condition |
|---|---|---|---|
| **D2-B001** | Day-2 Bully appearance cutscene hangs indefinitely; wrong state transition suspected, exact encounter/state not yet captured. | Identify shipped episode/task/command and unit; audit concrete Bully override, common Enemy transitions, cutscene/player control masks, timers and VM waits. Add entries under P13 and every implicated row. | Human continues past the encounter; real shipped-script regression enters and leaves the state; no unresolved P0/P1 row remains on that path. |
| **H-GRAPHICS-001** | Minor graphics differences from original remain; not yet decomposed. | Split into P19/P20/P08/P16 issues with native frames and exact functions. | Each discrepancy corrected or explicitly accepted with native evidence; directed pixels plus human retest. |
| **H-PERSIST-001** | Native persistence format mismatches remain despite deterministic portable saves. | P18: compare native reader/writer sections and byte ranges, including second-save asymmetries and script sidecars. | Native-justified bytes and continued gameplay, or an explicit safety difference that cannot affect valid saves. |
| **H-LICENSE-2009** | Expected license nag absent at map 2009. | P08/P10/P21-B: identify native map/door/scene trigger and compare day-1 authorization phases and default cracked policy. | Expected screen appears under the correct conditions or native evidence disproves the expectation; human retest. |
| **H-CAMERA-INPUT-001** | Camera/controls slightly off; day-1 main path still completed. | P06/P08/P09/P11: capture concrete mode/map/input and compare fixed-point transforms, thresholds and key edges. | Directed native-derived values plus representative human controls; no required-action regression. |

## Phase-gate accounting

A coverage-matrix row can be marked complete only when every reachable function in its scope has a final entry, uncalled and error branches are dispositioned, native-derived focused tests and real engine frames pass, and no unresolved P0/P1 item remains. Static host-call counts and fixed episode frame budgets remain separate from dynamic branch coverage. The full serial validation matrix is required at each phase gate and after persistence, arithmetic, renderer, or build-option changes.

### Session-01 handoff

- **Changed behavior:** none; this session creates validation documentation and records existing fixes/observed divergences.
- **Fresh verification:** default build succeeded and 44/44 default CTest tests passed at the frozen revision.
- **Baseline human result:** day-1 main path completed by the maintainer; optional rooms/pickups and continuous completion are not claimed.
- **Remaining hypotheses:** D2-B001 may be a Bully state-transition error, but VM wait conditions, timers, control masks, or common Enemy behavior have not been excluded. Other known issues need individual reproduction packets before assigning root causes.
- **Next blocking scenario:** capture and replay D2-B001, identify the exact episode/task/unit and last successful/first divergent operations, then perform the scoped native audit and real engine-loop regression.
