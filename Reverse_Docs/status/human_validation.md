# Human validation protocol, baseline, and issues

**Covers:** human test protocol, reproduction baseline, current issue states, and run/persistence records.
**Read when:** planning or recording human gameplay validation or investigating a maintainer-observed issue.
**Read instead:** `walkthrough_checklist.md` for content steps; `parity/INDEX.md` for audit rows; `../conventions.md` for shared rules.


## Purpose and evidence rules

This supports blocker investigation and the human gates in the roadmap. A checked row requires a run
identifier and observable evidence; source inspection or an automated test alone does not check a
human row. Shared evidence and closure rules are in `../conventions.md`.

Walkthrough evidence order:

1. ARM code and shipped SST/SDT/SBP resources determine actual behavior and prerequisites.
2. `Walkthrough/ChWalkthru.txt` is the primary route and optional-content source.
   `EnQwenWalkthru.txt` is a translation aid. `RuQwenWalkthru.txt` contains additional
   interpretations and some mistranslations, so it is not independent evidence when it disagrees
   with the Chinese text or shipped scripts.
3. Human captures demonstrate the portable result. They do not prove native parity without the
   corresponding ARM ledger entry.

Every run must use normal controls for a completion claim. Debug map/day jumps may isolate optional
content but cannot satisfy the continuous-run gate. Record ambiguities instead of silently dropping
a walkthrough item.

## Recorded reproduction baseline

| Field | Value |
|---|---|
| Source revision | `ca473fec407eb0fae6e81a8d9c32842d7037a1cb` plus the combat, cube-angle and homogeneous-depth working-tree corrections |
| Build directory | `Reversed_Game/build` |
| Build type / compiler | `Debug`; `/usr/bin/c++` |
| CMake options | `SOFT3D_BUILD_APP=ON`, `BUILD_TESTING=ON`, `SOFT3D_LOG_BACKEND=NULL`, `SOFT3D_AUDIO_REVERSE_NIBBLE_ORDER=OFF`, `SOFT3D_SPK_ENGLISH_LAYOUT=OFF`, `SOFT3D_TRIG_USE_MATH=OFF` |
| Resource archive | `Reversed_Game/src/resources/res.spk`; 51,984,563 bytes |
| Resource SHA-256 | `37b0b7645b80c8b55ff8e9aebe7d7ff1069a82a3d5ee1d2d84ac3d27b4448b02` |
| Default build and test | `cmake --build Reversed_Game/build --parallel && ctest --test-dir Reversed_Game/build --output-on-failure` |

The default configuration is the compatibility baseline: Chinese 64-byte-path SPK, bundled SAU
audio, original trigonometry tables, release-like null logging, 320x240 logical rendering, and the
debug console disabled. A variant run must repeat this table with its own revision, archive hash,
options, and test result.

### Latest recorded automated matrix

The latest recorded full-matrix checkpoint used source baseline `ca473fec4` plus the working-tree
corrections above. Default, STDIO, host-math, WAR, and ASan/UBSan each passed **46/46**;
SDL-independent core passed **38/38**. SDL-independent English layout passed **20/20** applicable
tests, with 18 Chinese-archive-dependent suites explicitly excluded; no English-resource parity is
claimed. Python passed **6/6 SOJ** and **8/8 S3DTEX**.

The final default rerun also passed **46/46**, including the native hit-query, cube-angle and
homogeneous-depth regressions. No original-emulator or human closure is claimed by this matrix.
Later sessions must replace this checkpoint only with a new complete result and source revision,
not accumulate another status copy.

### Validation limits

See `validation_limits.md` for the canonical automated-coverage and parity limits.

## Test protocol and common bug packet

Run from `Reversed_Game` with the archive supplied explicitly, for example:

```sh
./build/seven_days --resources src/resources/res.spk --new-game
```

Use a clean working directory for a clean-profile run because `config.sdt`, `slot%d.sav`, and
`spt\slot%d.sav` are written relative to it. Controls are arrows/WASD, Space/Enter, Q/E soft keys, M
or phone `*` for the map, phone 1 or E for the in-game menu, phone 9 for native direct-number back
paths, and Escape to quit the application shell. About uses phone 9 for local page Back and
E/soft-right for a full exit to Main. Test both handedness selections and at least one
portrait/landscape change during the independent rerun.

Use a unique run ID such as `YYYYMMDD-buildshort-purpose`. Every issue gets the following packet,
even when a field is unavailable:

| Field | Required content |
|---|---|
| Issue / run IDs | Stable issue ID, run ID, tester, and UTC start time. |
| Severity | P0 blocking, P1 major, P2 nonblocking correctness, or P3 polish as defined in the roadmap. |
| Source and build | Full commit, dirty/source patch state, build type, every `SOFT3D_*` option, compiler, and SDL renderer. |
| Resource variant | Archive path, byte size, SHA-256, language/layout, SAU/WAR selection, and any override files. |
| Starting state | Clean/new game or exact save slot; attach the pre-failure `.sav` and script sidecar where possible; record prior debug jumps/cheats. |
| Reproduction | Numbered normal-control steps and expected walkthrough/native result. |
| Actual result | Last successful operation and first divergent operation; state whether deterministic and the reproduction rate. |
| Input replay | Attach a reconstruction `.s3m` movie and its format version, or state `unavailable`. Use `--record`, `--play`, and `--trace` as documented in `../engine/replay_diagnostics.md`. |
| Timing | Application frame number, scene/script timer values, real timestamp, and orientation/handedness. |
| Script location | Day, episode, task/function, command ID, command arguments, and previous/next host command. |
| World location | Map ID/progress, door ID, unit IDs/types, item IDs, event flags, player state/position, and relevant enemy state. |
| Evidence | Screenshot/video, input recording, trace, stdout/stderr, and `log.log` when STDIO logging is enabled. |
| Native comparison | Implicated ARM addresses and portable functions; link the `parity/INDEX.md` entries. |
| Persistence | Whether save, reload, second save, day transition, return to menu, and process restart preserve or clear the issue. |
| Disposition | Open/duplicate/accepted/fixed; fix commit, regression test, retest run ID, and remaining hypothesis. |

Do not put proprietary resource extracts or unrelated personal data in a public packet. Saves and
replay artifacts must identify their resource hash so they are not applied to an incompatible build
silently.

## Maintainer-observed state at the recorded revision

The maintainer completed **day 1's main path under human control after `d5e2fee5d`** and reports it
mostly feature-complete on that path. This supersedes the old first-room blocker for scheduling. It
was not an exhaustive content run: nonrequired rooms and pickups were not all visited. Individual
checklist rows therefore remain unchecked until their evidence is attached, and this is not a
new-game-to-ending or all-extras claim.

**D2-B001, D2-B002, and D2-B003 are resolved with maintainer confirmation.** The map-1004 exit
correction is confirmed live. D2-B004 is code-corrected by restoring the native mode-6 free-look
callback; real routes confirm immediate model recovery, with human retest still pending.
The later re-entry crash has a native-established invalid-voice path and a host safety correction
awaiting retest. Continuous completion and unchecked content rows still require validation.

| Issue | Provisional severity | Maintainer-observed result | Status / missing evidence |
|---|---|---|---|
| <a id="d2-b001"></a>**D2-B001** | **P0** | The day-2 Bully appearance sequence stopped because the portable `moveMode` guard rejected a script movement retarget. Native `0x00072aa4`–`0x00072ac0` instead gates on navigation-enabled state. | **Maintainer confirms the blocker is fixed after P12-A01.** The native-derived `game_enemy` retarget regression passes; no continuous full-game completion is implied. The native gate loads `+0x6c4`, rejects nonzero, then signed-rejects states above 14; movement mode `+0x6d0` is written only after those gates. The focused `game_enemy` retarget test passes 1/1 and rejects a navigation-enabled call. No archived original failing replay is claimed; concrete Bully overrides remain separately audited in P13. |
| <a id="d2-b002"></a>**D2-B002** | **P0** | Entering a map-1004 cupboard hid Ken, but soft-right could not leave the hiding state. Live tracing reached `CHide` with action 7 accepted. | **Resolved; maintainer confirms exit now works.** Native `HideTrigger_EnterHide` clears dialog-active `+0x74` at `0x00054e84`–`0x00054e8c`; portable left it set, causing result-0 re-entry after exit. Both real-route tests keep the player unhidden from an actually overlapping position. |
| <a id="d2-b003"></a>**D2-B003** | **P0** | Bully walked directly toward hidden Ken and remained against the solid bed instead of following the scripted exit route. | **Resolved with maintainer confirmation.** Native target-node X/Z bounds are absolute `±0x11999`, while the start-node query retains Y-shrunk path bounds. The corrected real-map route reaches its targets and despawns; the maintainer observes the subsequent exit prompt. |
| <a id="d2-b004"></a>**D2-B004** | **P1** | After the exit correction, the changed viewpoint did not redraw correctly and Ken remained invisible until moving. | **Code corrected; human retest pending.** Native mode 6 installs `CameraController_UpdateFreeLook`; portable incorrectly dispatched the mode-8 position-orbit callback. The corrected real map-1004 route preserves separation, rotates the target and retains nonzero Ken bounds after exit. The earlier isolated collapse analysis belonged to mode 8, not native hiding. |
| <a id="d2-b005"></a>**D2-B005** | **P0** | A later wardrobe re-entry aborted in `std::array<unsigned int, 16>::operator[]`; the ASan stack reached `Scene::UpdateEnvironmentAudio` → `AudioManager::IsVoiceFinished`. | **Code corrected; retest pending.** PlaySound failure stored -1 and the next scheduler query indexed the 16-entry finished array. Native also queries unchecked nonzero voices; portable now uses `voice > 0` and preserves -1. Production failure-cycle tests pass under default and ASan/UBSan. |
| <a id="d2-b006"></a>**D2-B006** | **P1** | Bully remained vertical after electrocution instead of playing the falling/death animation. | **Code corrected; human retest pending.** Native Bully slots are 93/94/95/96/98/99, so common slot 5 is `r_bully_die_a`; portable incorrectly loaded contiguous 93–98. `game_enemy` checks the complete real resource table and actual death transition. |
| <a id="d3-b001"></a>**D3-B001** | **P0** | The day-3 ladder transition from ep2006 to map 2026 aborted with `Scene transition door model` result 3. Door index 9 has an intentionally empty native model name. | **Code corrected; supplied replay passes.** Empty entries 9/10 remain model-less, their load status no longer becomes fatal, and the persistent door's stale primary pointer is cleared. Nonempty resource errors remain checked. The 614-frame replay reaches its crash tail at frame 613 without the former fatal. |
| <a id="d3-b002"></a>**D3-B002** | **P1** | FPS/hiding Left/Right was inverted, FPS vent Up pitched the camera and required Up+Down, and hide pitch/yaw limits were ineffective. | **Code corrected; human retest pending.** Native mode 6 installs `UpdateFreeLook`, while portable dispatched the mode-8 callback. Restoring that assignment fixes polarity, the FPS pitch lock and configured angular limits. Directed tests and the supplied replay pass; no input constants were changed. |
| <a id="d3-b003"></a>**D3-B003** | **P1** | The second chessboard camera shows the tabletop rather than the board, and the on-map board can disappear at nearby view angles. | **Code corrected; replay retest passes, human retest pending.** ARM `0x000b224c`–`0x000b2274` and `0x000b27f0`–`0x000b2890` use homogeneous row-3 depth for ordinary and two-stream vertices; portable used projected row-2 Z on non-palette paths. Restoring W makes the table, board and cube occlude correctly and preserves the sampled on-map board. Cube angle conversion is corrected separately. |
| <a id="d3-b004"></a>**D3-B004** | **P1** | Bully's charge immediately produced its wall-impact sound and recovery instead of running until a wall. | **Code corrected; human retest pending.** Native charge clears/tests movement start-solid `this+0xf0` at `0x0008db38`/`0x0008deb4`; portable read the normally set ground flag at `this+0x128`. Focused tests distinguish ground-only contact from movement impact, and the Day5 sibling is corrected too. |
| <a id="d3-b005"></a>**D3-B005** | **P1** | Day3 Bully used wrong animations during attacks and QTE. | **Code corrected; human retest pending.** Native extras are 97 followed by 100–109, not 99–109. Portable therefore used the death animation for attack B and shifted later QTE resources. Real-resource and attack/QTE transition tests cover the corrected table. |
| <a id="h-replay-day4-001"></a>**H-REPLAY-DAY4-001** | **P0** | The supplied Bully/Day4 movie reported invalid spawn-record writes and later aborted around focus loss/regain. | **Code corrected; human focus retest pending.** Day-content replacement freed records still linked from live enemies; portable now detaches enemy/Pickable links first and reserves native record capacity after restore. Normal and ASan isolated memory-fix builds complete the 4454-frame crash tail and six manual frames without an abort or sanitizer diagnostic. Full behavior corrections change the old movie's RNG timeline at frame 1561, so final audiovisual retesting needs a fresh recording. |
| <a id="h-maid-path-001"></a>**H-MAID-PATH-001** | **P1** | Maid movement stalled around path nodes, with approximately 180-degree facing/velocity reversals on successive frames and shortened routes. | **Code corrected; human visual retest pending.** ARM `Creature_NavigateTo` preserves current X/Z on arrival, uses path bounds for the start-node query, and clears Y when testing current-node arrival (`0x00076cc4`–`0x00076d68`, `0x000770b0`, `0x000771c0`–`0x00077288`). The supplied 2,066-frame `maid_bugged_path.s3m` now completes with zero reversals and waypoint 0→1 advancement; the old code produced 991 reversals between two positions. Native-directed `soft3d_units` and the real map-1004 `game_enemy` route pass. Other Maid speed/timing observations need the same human retest; their common speed selection and counter order match ARM. |
| <a id="h-map101-load-001"></a>**H-MAP101-LOAD-001** | **P0** | The Day-4 kitchen/cellar transition aborted with `Scene_UpdateMapLoad day1 fallback` result 5 while entering map 101. | **Code corrected; human continuation retest pending.** Portable formatted `0_101.sbp`, but ARM `Scene_Update` uses `0%d.sbp` at `0x0002df0c`–`0x0002df14`, selecting shipped `0101.sbp`. The same trace spelling is corrected. The supplied 276-frame crash tail passes the former fatal point and 120 cleared-input continuation frames reach map 101 with progress -1 and a loaded BSP. Real Day-4 episode/map loading and the full `game_scene`/`seven_days_movie` tests pass. |
| <a id="h-bsp-holes-001"></a>**H-BSP-HOLES-001** | P1 | Map-1022 furniture lost surfaces and left track artifacts while the camera moved. | **Code corrected; human retest pending.** Portable two-stage projection and unadjusted depth/lightmap centers shifted spans, while missing black sentinel spans retained stale RGB. The 944-frame `bsp_holes.s3m` replay completes; a controlled native three-face comparison matches all 76,800 color/depth words. |
| <a id="h-menu-camera-001"></a>**H-MENU-CAMERA-001** | P1 | Each return to the main menu accelerated its camera until it left the map and the view became black with stale UI tracks. | **Code corrected; the 1,265-frame `save_bug.s3m` replay passes, human retest pending.** Native `Scene_InitRendering` loads `1000.spl` once, while portable menu reload appended 11 more curves each time and shortened the normalized route duration. `soft3d_spl` now performs six reloads after 484 real frames and verifies successful loads, 11 curves, reset timing, and the original first camera position. |
| <a id="h-save-slots-001"></a>**H-SAVE-SLOTS-001** | P2 | `--load-slot` made the two nonselected saves display “No data” even though their files loaded. | **Code corrected; the 1,265-frame `save_bug.s3m` replay passes, human retest pending.** Direct-save startup bypassed the normal three-header refresh, and loading populated only the selected cache entry. Application startup now refreshes all three headers before either direct or replayed save loading; native `GameEngine_LoadSaveSlot` still consumes the existing cache without an added refresh call. |
| <a id="h-lord-gun-001"></a>**H-LORD-GUN-001** | P1 | Musket pickup oscillated between animations, and held attack often failed to start or finish loading; after `8f2783b4`, charging still started late after holding fire. | **Code corrected; human retest pending.** Lord's type-3/4 special sword animations now occupy native action 12 (`Sword+0x22c`/`+0x26c`) instead of the looped stand slot. Follow-up ARM/MIPS/WS investigation found the remaining input cause: `GameView_OfferKeyEvent` (`0x137fcc`) calls `Input_KeyPress` on `EEventKey` (`aType == 1`, mislabeled `EKeyDown` in old docs) when `iRepeats == 1` (WS auto-repeat `EEventKey`, Avkon foreground 600 ms initial delay / 6 Hz; WS never auto-repeats `EEventKeyDown` `aType == 3`), whereas A320 adapter `0x80a000fc` polls `ks.status` level once per frame into `Input_KeyDown` and reaches `PRESS` on the 7th held poll (6 frame intervals, ~352.94 ms nominal after first poll at 17 FPS). SDL `event.key.repeat` is a boolean, and desktop `PRESS` was gated on host OS initial repeat delay/rate (500–660 ms defaults or user settings) and repeat steering to other held keys. `SdlInput` now ignores OS `repeat` events for `Input` progression and drives once-per-frame held `KeyDown` via `UpdateHeld` before `RunFrame`, matching A320 frame-counted onset while preserving tap `KeyUp`/`CLICK` and early-release cancellation; `Input` itself is unchanged. Fresh default (**47/47**), ASan/UBSan (**47/47**), and SDL-independent core (**38/38**) CTest runs pass, including new `game_sdl_input` real SDL-queue + real musket frame tests (`PlayerAttackC1` on exact hold frame 7, `PlayerAttackC2` while held, tap `PlayerAttackA1`, charge while moving with OS repeats steered elsewhere). Live Xvfb X11 verification with real XTEST `xdotool` holds through SDL3 passed `PRESS` at 7th poll with X repeat delay set to 3000 ms and with X auto-repeat disabled, `PRESS` stability across real OS repeat events, independent two-key holds, and one-frame `CLICK` on short/sub-frame taps. The old pre-`8f2783b4` `broken_gun.s3m` restores `Input` snapshots in replay (bypassing `SdlInput`) and currently stops at frame 1281 on a seed-checkpoint mismatch from cross-revision RNG timeline drift; human Lord-battle retest is still required. |
| <a id="h-lord-arena-001"></a>**H-LORD-ARENA-001** | P2 | The center seal occasionally turns black at oblique angles during the Lord battle. | **Open.** `zm_fengyin_a.stx` has a black center in the source texture, while `oszm_fu_aa` supplies the golden contribution seen in gameplay. Native and portable frustum results agree on all 1,080 controlled cameras, and all 382 sampled `oszm_fu_aa.sai` transforms match. A valid native rendered-pixel differential for the missing-seal frame is still required; the current evidence does not establish a renderer fix. |
| <a id="h-graphics-001"></a>**H-GRAPHICS-001** | P2 | Minor graphics problems and differences from the original remain. | Open; split into per-effect packets with native comparison screenshots/frames. Do not treat this as one root cause. |
| <a id="h-persist-001"></a>**H-PERSIST-001** | P1/P2 pending impact | Persistence format mismatches remain despite automated round trips. | **P18 code audit complete; human interoperability retest pending.** The live health-pack count was not mirrored into native item runtime word 1 and was lost in a fresh process; P18-S23 fixes that root cause. All native sections, reconstruction types, sidecars, truncation boundaries, all-day post-frame second saves and new-game reset now have passing coverage. Native enemy/StayBox writer/reader asymmetries and portable completion choices are explicit in P18-S22. Retest original-save interchange and the reported scenario before closing the human issue. |
| <a id="h-license-2009"></a>**H-LICENSE-2009** | P2 provisionally | The licensing nag screen did not appear at the map-2009/ep2009 door. Native `0x00076204`–`0x00076208` proves the hooked ID is **10056**, while portable code used 10000. | **Maintainer confirms the license correction.** Negative-control and real-episode creation tests pass. Retail/demo/uncracked variants remain unverified. |
| <a id="h-camera-input-001"></a>**H-CAMERA-INPUT-001** | P2 provisionally | Camera and controls remained different after the initial Session-08 corrections. Follow-up native differentials corrected desired-heading input (`desiredTarget - desiredPosition`) and direct-follow reciprocal/multiply ordering at `0x0007a874`–`0x0007a9e0`. | **Maintainer can no longer reproduce the aiming discrepancy after these corrections.** Three Reset cases matched 18 fields and 108 controlled updates matched native state exactly. Record a fresh map/mode/input packet if a separate discrepancy appears. |
| <a id="h-fog-load-001"></a>**H-FOG-LOAD-001** | P2 | Fog originally appeared several frames after map load. Native timer 31 skips the fade when fog is enabled; portable code incorrectly faded unconditionally. | Code corrected and both real-frame branches pass. Maintainer reports the symptom seems gone; broader retest is still pending. |
| <a id="h-inventory-world-001"></a>**H-INVENTORY-WORLD-001** | P2 | World/BSP geometry and fog leaked into inventory. Native mode-0 lifecycle covers manual entry; direct pickup/examine mode 6 has its own prepare-disable call at `0x00059e9c`. | **Maintainer confirms both manual inventory and pickup corrections.** Native-state and real-frame regressions pass; preserve the distinct entry paths. |
| <a id="h-ui-health-001"></a>**H-UI-HEALTH-001** | P2 | The original in-game menu overlays Ken's health state on the portrait, while portable drew only the portrait. Native `GameUIDlg_RenderInventoryHealth` `0x0005a3f4` selects elements 8/9/10 by signed health versus danger threshold/threshold×2 and is called on five menu paths. | **Code corrected; human retest pending.** `game_ui` real-frame health cases and updated portable hashes cover the selection paths; no original-emulator screenshot comparison is claimed. |
| <a id="h-ui-files-001"></a>**H-UI-FILES-001** | P2 | Moving through Files changes selection without correctly redrawing the selection highlight. Native `GameUIDlg_RenderFiles` `0x0005cf24` uses selected-note field `+0x43c`; portable incorrectly used document scroll `+0x440`. | **Code corrected; human retest pending.** Real-frame `TestFilesSelectionRendering` checks ordinary movement, following-frame redraw, page-boundary override, and the native first-slot-only input quirk. |
| <a id="h-ui-pickup-001"></a>**H-UI-PICKUP-001** | P2 pending impact | Files or items opened directly by pickup did not consistently close to gameplay with one soft-right; ordinary inventory/menu-stack return was not equivalent. Portable cleared `selectedItem` on entry, losing the native direct-close branch. | **Code corrected; human retest pending.** ARM establishes final mode/menu/sentinel stores at `0x00058acc`–`0x00058b68`; real idle-frame item close passes. Map-2008 document close also passes. Retest the originally failing file/photo IDs to close the broader report. |
| <a id="h-ui-quantity-001"></a>**H-UI-QUANTITY-001** | P1/P2 pending impact | After the pickup-close correction, quantity-bearing items reportedly displayed 0, including a four-pack save, and one use discarded the entry. Native digit input is manager live count `+0x15c3c`, loaded at `0x0005aee4` before `0x0005aef0`. | **Maintainer retest confirms the visible regression is resolved.** Current `game_ui` verifies digit-1/2 pixels and `game_save` preserves four packs through full-scene load, leaving three/item after one use. P18-S23 separately proved that `+0x15c3c` is serialized item runtime word 1 and corrected fresh-process persistence; whether that defect was the originally reported trigger remains unverified. |
| <a id="h-ui-map-001"></a>**H-UI-MAP-001** | P2 | The player-map marker appeared rotated and inconsistent with room movement. ARM proves portable swapped ordinary X/Z output ratios and omitted map 1061's deliberate position/forward swaps. | **Code corrected; human retest pending.** All 2,800 calibration fields, 42 axis fields and 1,280 marker fields match native bytes. Real map-1061 direction, ordinary off-diagonal and special-map coordinates pass; map hashes are `52acd2f5`/`a8606f15`. |
| <a id="h-license-load-001"></a>**H-LICENSE-LOAD-001** | P1/P2 pending impact | Loading a Day-2+ save opened authorization repeatedly, unlike the original's one-time activation. Native saves `7days.bin` after local success/failure exit at `0x30bf0`/`0x30da8` and reloads it at `0x6f9fc`; portable omitted both sides of that persistence. | **Code corrected; maintainer retest pending.** Native writer/reader differential and fresh-engine Day-2 save/load pass without OfflineAuthorized. Original-device record interchange remains [P21-B11](parity/P21.md#p21-b11). |
| <a id="h-ui-completion-001"></a>**H-UI-COMPLETION-001** | P1 progression | Portable completion returned directly to the ordinary menu, omitting native post-game credits/statistics and their fade. | **Code corrected through real scene frames; human ending retest pending.** `TestCompletionFlow` covers unlock/save order, counters, Help activation, fade boundary, statistics and New Game selection. No original-emulator ending comparison is claimed. |

A deterministic save round trip can preserve the same wrong format, and fixed script frame budgets
do not detect an indefinite later cutscene; closure rules are in `../conventions.md`.


## Run and persistence records

### Continuous runs

| Run ID | Revision/options/archive hash | Profile/start | Route and ending | Save/load days | Debug/cheats | P0/P1 issues | Result/evidence |
|---|---|---|---|---|---|---|---|
| _pending_ | | | | | | | |
| _pending independent clean rerun_ | | | | | | | |

### Mandatory human daily continuation

For each row, load the listed save under human control, play at least one meaningful interaction or
encounter afterward, save again where the game permits, and verify day/map/items/events/script
state. A day-arrival screen alone is insufficient.

| Day | Save before transition | Reload and continue on day | Second save/return-to-menu check | Run/evidence |
|---:|---|---|---|---|
| 1 | After first-room escape and before day 2 | 2 | _pending_ | |
| 2 | After bell completion and before day 3 | 3 | _pending_ | |
| 3 | After Bully/Bell Tower completion and before day 4 | 4 | _pending_ | |
| 4 | Before kitchen cellar/back-garden transition to day 5 | 5 | _pending_ | |
| 5 | After Dark Ken and before day 6 | 6 | _pending_ | |
| 6 | Before the factory chapter transition to day 7 | 7 | _pending_ | |
| 7 | At the last available pre-ending save; verify ending and return to menu | 7 / completed profile | _pending_ | |

## Current result summary

- Human continuous new-game-to-ending completion: **not yet demonstrated by this ledger**.
- Day-1 main path: see `Maintainer-observed state at the recorded revision` above; optional
  rooms and uncollected pickups remain unchecked.
- Days 2-7 main path: **not human-validated here**.
- Optional events, alternate outcomes and persistent extras: **not human-validated here**.
- Content gate: **open** until every row has a run/evidence result or a tracked reproducible defect
  and successful retest.

The walkthrough steps are in `walkthrough_checklist.md` (human-only; do not load for code tasks).
