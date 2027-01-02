# Portable parity index

**Covers:** parity-scope routing, source coverage, disposition roll-up, and open-item links.
**Read when:** choosing an audit scope or locating an unresolved item; read `../../conventions.md` once first.
**Read instead:** one scope file for row evidence; `../human_validation.md` for human issue details.

The scoped automated ARM revalidation pass is complete. Remaining unresolved rows and coverage notes
are indexed below; this is not whole-game parity or human closure. See `../validation_limits.md`.
Current parity and validation routing is indexed in `../portable_parity_ledger.md`.

## Coverage matrix

| Scope | Portable files/symbols | Existing tests | Audit rows |
|---|---|---|---|
| [P04-A](P04.md) | `Fixed.*`, `Color.hpp`, `Endian.hpp`, `s3dBaseMath.*`; scalar wrapping, tables, conversion, RNG/sort, vectors/quaternions | `soft3d_math`, `soft3d_sdk_consumer`, `soft3d_spl` | [75](P04.md#audit-rows) |
| [P04-B](P04.md) | `Geometry.*`, `BezierCurve3.*`, `Camera.*`, `CameraSpot.*`; matrices, projections, Plane/Ray/frustum, bounds, path storage | `soft3d_math`, `soft3d_geometry`, `soft3d_spl`, `soft3d_effects` | [75](P04.md#audit-rows) |
| [P05-A](P05.md) | `s3dBase.*`, `s3dCommon.hpp`, `s3dIO.*`, `s3dLog.*`; shared host `File.*`, `StdioLog.*` | `soft3d_io`, `soft3d_log`, `soft3d_stream` | [36](P05.md#audit-rows) |
| [P05-B](P05.md) | `Stream.*`, `s3dMemory.hpp`, `s3dMemInfo.hpp`, `s3dExit.hpp`; Linux/Windows `Memory.cpp` | `soft3d_stream`, `soft3d_sdk_consumer` | [36](P05.md#audit-rows) |
| [P05-C](P05.md) | `s3dFilePak.*`, `s3dResManager.*`, `Resource.*`; both SPK layouts and four cache levels | `soft3d_filepak`, `soft3d_resmanager`, applicable English tests | [36](P05.md#audit-rows) |
| [P05-D](P05.md) | `AudioData.*` compressed ownership/decode boundaries; `s3dImageLoader.*` STX/TGA paths | `soft3d_audio`, `soft3d_image`, WAR variant | [36](P05.md#audit-rows) |
| [P05-E](P05.md) | `ObjectRes.*`, `Animation.*`, `TextureRes.*` resource parsing and ownership | `soft3d_effects`, `soft3d_engine`, `soft3d_sdk_resource` | [36](P05.md#audit-rows) |
| [P06-A](P06.md) | `Engine.*`, `GameEngine.*`; construction, new-game/menu/quit/suspend/resume, queues, 17 FPS update order | `soft3d_engine`, `soft3d_menu`, `game_scene`, app smoke tests | [36](P06.md#audit-rows) |
| [P06-B](P06.md) | `Input.*`, `EngineClock.hpp`; shared-host `SystemClock.*`; SDL `SdlInput.*`, `SdlClock.*` | `soft3d_input`, `soft3d_sdl_input`, QTE real frames | [36](P06.md#audit-rows) |
| [P06-C](P06.md) | `VID_impl.*`, `Renderable.*` presentation-facing portions; dummy `DummyVideoBackend.*`; SDL `SdlVideoBackend.*` | `soft3d_vidimpl`, `soft3d_sdl_video`, exact engine frames | [36](P06.md#audit-rows) |
| [P06-D](P06.md) | `src/app/Application.*`, `main.cpp`; resource/setup/orientation/frame-loop host contracts | Five `seven_days_*` smoke tests | [36](P06.md#audit-rows) |
| [P21-C](P21.md) | `DebugConsole.*` and its opt-in SceneHost integration | `game_scene` real-key tests | [6](P21.md#p21-c) |
| [P07-A](P07.md) | `SimpleScript.*`, generic `ScriptInterface`; parser, opcodes, references, continuations, tasks, calls, timers/state archives | `soft3d_script`, `game_integration` | [25](P07.md#audit-rows) |
| [P07-B](P07.md) | `GameSI.*`; all 218 records, context pointers, argument/return conversions, unknown-command behavior | `game_scene`, `game_integration`, every game fixture | [25](P07.md#audit-rows) |
| [P08-A](P08.md) | `Scene.*`; day/episode/map lifecycle, doors, fades, titles, environment/listener, authorization integration | `game_scene`, `game_integration`, app new-game smoke | [40](P08.md#audit-rows) |
| [P08-B](P08.md) | `CameraController.*`, `MenuBackdrop.*`; eight game modes, triggers, orbit/SPL, menu path | `game_camera`, `soft3d_spl`, `game_scene` | [40](P08.md#audit-rows) |
| [P09-A](P09.md) | `Units.*`, `StateMachine.hpp`; messaging, manager buckets, visual/physics/creature bases, state order | `soft3d_units`, real map-2019 movement | [30](P09.md#audit-rows) |
| [P09-B](P09.md) | `Bsp.*`, `BspCollision.cpp`; collision, ground, brushes, path nodes/edges, dynamic-light queries | `soft3d_bsp`, `soft3d_units`, `soft3d_bsp_render` | [30](P09.md#audit-rows) |
| [P10-A](P10.md) | `MapUnits.*`; all Things variants, BspUnit, ElectricSaw, Trap, StayBox, lensflare submission | `game_mapunits`, real maps 2008/2009/2019 | [35](P10.md#audit-rows) |
| [P10-B](P10.md) | `Triggers.*`; all nine interaction trigger classes and interaction state | `game_triggers`, `game_scene`, `game_save` | [35](P10.md#audit-rows) |
| [P10-C](P10.md) | `MyGameUnitMgr.*` entity factory, map finalization, item spawning, update ordering, door states | `game_data`, `game_mapunits`, `game_triggers` | [35](P10.md#audit-rows) |
| [P11](P11.md) | `Player.*`, `PlayerStates.*`, `Sword.*`; all 20 states, combat/QTE/hide/FPS/push, inventory and commands | `game_player`, `game_ui`, real map-2008 frames | [42](P11.md#audit-rows) |
| [P12](P12.md) | `Enemy.*` common AI/death/combat/blood/persistence; `MyGameUnitMgr.*` pools/spawn reuse | `game_enemy`, `soft3d_bsp_render`, real `einfo` encounters | [22](P12.md#audit-rows) |
| [P13](P13.md) | `MaidBully.*`; all seven classes and every override | `game_enemy`, real map/SST encounters | [32](P13.md#audit-rows) |
| [P14](P14.md) | `SpecialEnemies.*`; Worm/Ghost/Lamper/Weed and RNG ordering | `game_enemy`, real native maps | [25](P14.md#audit-rows) |
| [P15-A](P15.md) | `NamedEnemies.*`; Victor/Sam/Prisoner/Kate/DarkKen and linked actors | `game_enemy`, real encounters | [40](P15.md#audit-rows) |
| [P15-B](P15.md) | `Lord.*`, `Boss.*`; crystals/equipment/corpse and generic action sequences | `game_enemy`, real Lord map 1051 | [40](P15.md#audit-rows) |
| [P16-A](P16.md) | `Font.*`, `Dialog.*`, `ScreenBlitter.*`, `UiManager.*`; SBN/SDT parsing, interpolation, blits, text | `soft3d_font`, `soft3d_ui`, `soft3d_sdk_utility` | [67](P16.md#audit-rows) |
| [P16-B](P16.md) | `MenuDialogs.*`, generic `GameUIDlg.*`, `GameConfig.*`, `GameContent.hpp`; menus/extras/config separation | `soft3d_menu`, `game_ui`, `game_save`, `game_license` | [67](P16.md#audit-rows) |
| [P17](P17.md) | `GameUiController.*`, `GameData.*`, `ResourceNames.cpp`; `MyGameUnitMgr.*` content ownership; HUD/items/maps/stats/unlocks | `game_ui`, `game_data`, real pickup/item frames | [30](P17.md#audit-rows) |
| [P18](P18.md) | `SaveGame.cpp` plus every portable Save/Load/ArchiveState method in Units, scripts, Scene, player, triggers, map units and enemies | `game_save`, `game_integration`, `soft3d_stream`, all second-save fixtures | [33](P18.md#audit-rows) |
| [P19-A](P19.md) | `Object.*`, `ObjectRes.*`, `Animation.*`; streams/bones/materials/transforms/bounds/SAI | `soft3d_engine`, `soft3d_effects`, exact animation boundaries | [16](P19.md#audit-rows) |
| [P19-B](P19.md) | `Texture.*`, `TextureTarget.*`, `TextureRes.*`; loading, resize, tiling, ownership | `soft3d_sdk_resource`, `soft3d_effects` | [5](P19.md#audit-rows) |
| [P19-C](P19.md) | `Renderer.*`, `Renderable.*`, `Effects.*`; queues/state, projection, Lensflare/BillboardGroup/FakeShadow/GunFire | `soft3d_effects`, `soft3d_raster`, real map 2009 | [16](P19.md#audit-rows) |
| [P20-A](P20.md) | `Raster.*`, `BasicShader.*`; clipping, selectors, winding, lighting/depth/blending, presentation | `soft3d_raster`, `soft3d_shaders` | [9](P20.md#audit-rows) |
| [P20-B](P20.md) | `BspRender.cpp`, `BspEffects.cpp`, `Bsp.*` rendering portions; PVS/lightmaps/styles/blood/dynamic lights | `soft3d_bsp_render`, exact blood/lightmap pixels | [11](P20.md#audit-rows) |
| [P20-C](P20.md) | `PresentationShaders.*`; all six effects, orientation, history, terminal states | `soft3d_shaders`, scene ending/game-over frames | [8](P20.md#audit-rows) |
| [P21-A](P21.md) | `AudioDevice.*`, `AudioManager.*`, `SoundInstance.*`, `AudioData.*`; dummy `DummyAudioBackend.*`; SDL `SdlAudioBackend.*` | `soft3d_audio`, `game_scene`, `seven_days_audio_smoke` | [13](P21.md#p21-a) |
| [P21-B](P21.md) | `License.*`, `PlatformServices.hpp`, dummy/Test services, SDL `SdlVibrationBackend.*` | `game_license`, `game_scene`, `seven_days_movie`, app smoke | [15](P21.md#audit-rows) |

## Disposition roll-up

Counts below describe exact row labels only. Compound and historical labels remain verbatim on the rows;
“other/compound” is a presentation bucket, not a new disposition.

| Scope | matches | corrected | original no-op | intentional portable safety difference | unresolved | other/compound | total |
|---|---:|---:|---:|---:|---:|---:|---:|
| [P04](P04.md) | 45 | 22 | 0 | 5 | 3 | 0 | 75 |
| [P05](P05.md) | 10 | 4 | 0 | 21 | 0 | 1 | 36 |
| [P06](P06.md) | 14 | 5 | 1 | 14 | 1 | 1 | 36 |
| [P07](P07.md) | 9 | 9 | 0 | 4 | 2 | 1 | 25 |
| [P08](P08.md) | 5 | 27 | 1 | 1 | 2 | 4 | 40 |
| [P09](P09.md) | 10 | 11 | 0 | 5 | 1 | 3 | 30 |
| [P10](P10.md) | 11 | 4 | 1 | 15 | 0 | 4 | 35 |
| [P11](P11.md) | 3 | 21 | 0 | 0 | 0 | 18 | 42 |
| [P12](P12.md) | 4 | 9 | 0 | 0 | 0 | 9 | 22 |
| [P13](P13.md) | 14 | 13 | 1 | 4 | 0 | 0 | 32 |
| [P14](P14.md) | 18 | 5 | 1 | 1 | 0 | 0 | 25 |
| [P15](P15.md) | 17 | 17 | 3 | 1 | 1 | 1 | 40 |
| [P16](P16.md) | 3 | 49 | 1 | 3 | 0 | 11 | 67 |
| [P17](P17.md) | 10 | 15 | 1 | 4 | 0 | 0 | 30 |
| [P18](P18.md) | 17 | 3 | 0 | 8 | 2 | 3 | 33 |
| [P19](P19.md) | 10 | 15 | 0 | 12 | 0 | 0 | 37 |
| [P20](P20.md) | 6 | 12 | 0 | 6 | 4 | 0 | 28 |
| [P21](P21.md) | 15 | 7 | 0 | 7 | 5 | 0 | 34 |
| [PA](replay.md) | 1 | 0 | 0 | 0 | 0 | 1 | 2 |

Replay diagnostics rows are in [replay.md](replay.md); they do not constitute an additional native SDK scope.

## Open audit items and unresolved rows

Each link identifies the single canonical row containing the address, exact disposition, evidence, and next step.

- [P04-S09](P04.md#p04-s09)
- [P04-S15](P04.md#p04-s15)
- [P04-S37](P04.md#p04-s37)
- [P06-A05](P06.md#p06-a05)
- [P07-A07](P07.md#p07-a07)
- [P07-A16](P07.md#p07-a16)
- [P08-A15](P08.md#p08-a15)
- [P08-A19](P08.md#p08-a19)
- [P08-B16](P08.md#p08-b16)
- [P09-A07](P09.md#p09-a07)
- [P10-C12](P10.md#p10-c12)
- [P12-I03](P12.md#p12-i03)
- [P12-I05](P12.md#p12-i05)
- [P15-B04](P15.md#p15-b04)
- [P16-A11](P16.md#p16-a11)
- [P16-A19](P16.md#p16-a19)
- [P16-B44](P16.md#p16-b44)
- [P18-S27](P18.md#p18-s27)
- [P18-S31](P18.md#p18-s31)
- [P20-B08](P20.md#p20-b08)
- [P20-B09](P20.md#p20-b09)
- [P20-B10](P20.md#p20-b10)
- [P20-C08](P20.md#p20-c08)
- [P21-A13](P21.md#p21-a13)
- [P21-B08](P21.md#p21-b08)
- [P21-B11](P21.md#p21-b11)
- [P21-B14](P21.md#p21-b14)
- [P21-B15](P21.md#p21-b15)
- [Raster frame-181 lamp mismatch](../../engine/symbian3rd_raster.md#current-raster-regression-boundaries)
- [P16 unlisted Main/GameUI dispatcher branches](P16.md#open-coverage-notes)

## Human-observed issue routing

The canonical observations, dispositions, native addresses, tests, and close conditions are in
`../human_validation.md`. These links are the only index entries; do not infer closure from green tests.

- [D2-B001](../human_validation.md#d2-b001)
- [D2-B002](../human_validation.md#d2-b002)
- [D2-B003](../human_validation.md#d2-b003)
- [D2-B004](../human_validation.md#d2-b004)
- [D2-B005](../human_validation.md#d2-b005)
- [H-GRAPHICS-001](../human_validation.md#h-graphics-001)
- [H-LORD-ARENA-001](../human_validation.md#h-lord-arena-001)
- [H-PAPER-FLOOR-001](../human_validation.md#h-paper-floor-001)
- [H-PERSIST-001](../human_validation.md#h-persist-001)
- [H-LICENSE-2009](../human_validation.md#h-license-2009)
- [H-CAMERA-INPUT-001](../human_validation.md#h-camera-input-001)
- [H-FOG-LOAD-001](../human_validation.md#h-fog-load-001)
- [H-INVENTORY-WORLD-001](../human_validation.md#h-inventory-world-001)
- [H-UI-HEALTH-001](../human_validation.md#h-ui-health-001)
- [H-UI-FILES-001](../human_validation.md#h-ui-files-001)
- [H-UI-PICKUP-001](../human_validation.md#h-ui-pickup-001)
- [H-UI-QUANTITY-001](../human_validation.md#h-ui-quantity-001)
- [H-UI-MAP-001](../human_validation.md#h-ui-map-001)
- [H-LICENSE-LOAD-001](../human_validation.md#h-license-load-001)
- [H-LICENSE-SMS-UI-001](../human_validation.md#h-license-sms-ui-001)
- [H-UI-COMPLETION-001](../human_validation.md#h-ui-completion-001)
- [H-GUN-HUD-LOAD-001](../human_validation.md#h-gun-hud-load-001)
- [H-TALK-KEN-TRANSFORM-001](../human_validation.md#h-talk-ken-transform-001)
- [H-DARKKEN-REGION-AI-001](../human_validation.md#h-darkken-region-ai-001)

## Historical session material

The pre-refactor ledger and final automated-revalidation handoffs are archived at
`../../Archive/sessions/portable_parity_ledger_pre_refactor.md` and
`../../Archive/sessions/portable_parity_ledger_revalidation_closeout.md`. They are not current
guidance and no active fact depends on them.
