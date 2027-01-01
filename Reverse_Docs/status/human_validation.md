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
| Source revision | `72e129b6c0438b75658197a5d1be4a06fcd458f8` plus the mixed-endian persistence and PickTrigger-link working-tree corrections |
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

The latest recorded full-matrix checkpoint used source baseline `72e129b6c` plus the working-tree
persistence corrections above. Default, STDIO, host-math, WAR, and ASan/UBSan each passed **48/48**;
SDL-independent core passed **38/38**. English layout passed **27/27** applicable tests; its full-suite
result retained the same 21 Chinese-archive-dependent failures as the pre-change baseline because no
matching 32/36 archive is available. No English-resource parity is claimed. Python passed **6/6 SOJ**
and **8/8 S3DTEX**.

Focused persistence validation covered exact native manager bytes, real map-1014/map-103 world health
packs, supplied-slot migration and 40/400-frame continuation, a 245-frame converted-movie differential,
and converted crash-movie playback smoke. The separately recorded EKA2L1 retest confirms the reported
map-103 issue; this matrix does not close other human validation issues. Later sessions must replace
this checkpoint only with a new complete result and source revision, not accumulate another status copy.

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
| <a id="h-lord-gun-001"></a>**H-LORD-GUN-001** | P1 | Musket pickup oscillated between animations, and held attack often failed to start or finish loading; after `8f2783b4`, charging started late, and in the Lord arena the musket fired without visible boss damage and Ken sometimes did not turn toward Lord. | **Code corrected; default CTest 47/47, ASan/UBSan 47/47, SDL-independent core 38/38, and real-frame Day-5 bot kill pass; human retest pending.** Prior input/animation fixes (special sword action 12, A320 frame-counted `Input` progression via `SdlInput::UpdateHeld`) stand. Replay instrumentation of `cantkilllord.s3m` under Xvfb found three further native divergences and one non-bug: (1) `Player::SelectGunTarget` called `IsWithinRadius` (`0x77a18`, slot `0x6c`) instead of native slot `0x68` `IsSegmentInside` (`0x779b0`, `blx` at `0x0003da60`); native `IsWithinRadius` ignores `r2` and reads `center+0xc` (= `localBounds.minimum.x = -116107` when `center` is `position`), so its radius test failed on all 14 recorded C2 shots and `gunTargets` stayed empty. It now calls `IsSegmentInside(position, far)` with `far = position + forward*(2*nPlayerDistance)` plus the native `1x` BSP trace, matching ARM `0x3d984` and A320 `0x80ac7cf0`. (2) `GetAttackDamage` melee used an invented `damage[5][3]` table instead of native flat words `player+0x730 + 4*(2*weapon + attackPhase)` (`flat = {health, maxHealth, healthThirds, 10, 20, 20, 40, 20, 50, 27, 27}` after `IsBoundsInside(sword.hitBounds)`; reachable values `w0: health, maxHP, 33`, `w1: 33, 10, 20`, `w2: 20, 20, 40`, `w3(p0,p1): 40, 20`, `w4(p0,p1): 50, 27`). (3) `+0x738` (`Player::healthThirds`) had been set to `health/10` (10) and gun thresholds started at 0 instead of native `maxHealth/3` (33, `0x393f0`–`0x39404`) and `{0x140000, 0x280000, 0x3c0000}` (20/40/60 units; damage rows already matched). `healthThirds` is omitted from save/load and restored by `LoadState` calling `Reset`, matching native serialization, so it also acts as the fixed 33 HP HUD danger threshold. Ken's turning is native `SelectAttackTarget`: it runs in `C1_Update` (and A1/B1), never in C2/C3, snaps facing only for the nearest target inside the `0x6666` (~66.4°) horizontal cone with `Dot(delta, forward) >= 0` and clear LOS; C1 for musket cancels to Stand if action 5 is released (`ActionUp(5)`). In the baseline replay Ken picked Lord on 473 of 488 `SelectAttackTarget` calls (12 cone skips, 3 15-unit non-gun range skips); frozen facing during later C2/C3 cycles is native. Hurt sound with `ReceivePlayerAttack` returning `false` is also native (`Lord_ReceivePlayerAttack` `0x1c8b0`): HP subtraction, blood, hurt sound and 8-frame cooldown run *before* the stage-threshold transitions (`<=160`→phase 12, `<=80`→phase 24, `<1`→phase 36, `state=7`) and before the airborne-leap (`state==6 && leapPhase!=0`) return-false path. The replay's two 27-damage hits were wrong-table melee hits during Lord's leap; no gun hit ever landed. Validation: `SelectGunTarget` fixed in isolation on real frames drove Lord `240→159→80→-1` through phases 12/24/36 to `state=16`, script `IsEnemyDead(5)`, and event 773; the same real-frame closed-loop bot against unmodified production fixed libraries (`Reversed_Game/build`) reproduces `everLordState16=1`, `ev773=1` (exit 0). Save layout unchanged (`+0x738` not serialized). Related script-command audit on Thing 15's spawn block also corrected `SetThingShin`/command 225 (`GameSI::SetThingIntensityBounce`) arg3 from `GetFixed()` to native `GetShort()` (`0x6dbc8` `int16_t` sign extension; `P10-C11`/`P10-C12`); Thing 15 has lighting disabled so its intensity bounce is visually unused. Affects melee damage across all weapons and enemy HP assertions, which were updated from native table values. Human Day-5 fight retest still required; fixed physics intentionally diverges from the old movie's RNG seed checkpoints. |
| <a id="h-lord-arena-001"></a>**H-LORD-ARENA-001** | P2 | The center seal occasionally turns black at oblique angles during the Lord battle. | **Root precision difference identified; BSP span ownership, position vectors, fake-shadow matrix, and leaf/LOD culling ruled out. The original A320 projection corrects the replay; production disposition requires an explicit ARM-versus-A320 behavior decision.** Composition: BSP floor face 9 uses `zm_fengyin_a` at plane `y = -32.0` (its texture itself has a dark/black center); Thing 15 (`oszm_fu_aa`) is script-placed at `(356.2338, -31.7678, 143.5657)`, scale 1.1 (`day5/ep0` and `day5/ep1051`), a flat horizontal Y-spinning quad at world Y `-31.7679` (`0.232` above the floor), `depthBias=0` (native default; script never calls `SetThingZBias`), `EnableThingLight(15, False)` so `SetThingShin` bounce is unused. Its `zm_fu_a` texture is color-keyed (`transparentColor=0`): only **26.8% gold rune texels**, **73.2% transparent holes** that show whatever is underneath. Selector is **90** (`50+25+5+10`), native handler `0xc59cc`: unsigned full-word `oldPixel <=u depthWord` and color-key texels write neither color nor depth — portable `Raster.cpp` matches (`Viewport_ProjectVertex` `0xd77a8`, `Renderer_TransformVertex` `0xb20d4` row-3 `z`, `depthX` add stepping also match ARM). Lifecycle/visibility probe over all 7,355 scene frames: Thing 15 linked+visible on 3,808 frames with **0 leaf rejections**, 2,873 submitted to queue 3 (matching baseline `SEALR` frame set exactly) and 935 skipped purely by frustum culling — no random leaf/LOD/`visible`/`destroying` dropout; Thing 15 position never changes. `FakeShadow` is opaque flat black (`color=0`, `bm=0`) in **queue 2 with `depthWrite=false`** (`depthBias` `0x12c0000` -> `+300` `depth16` so it passes floor depth), correct `transform*secondaryTransform` matrix landing on floor `y=-32` under Lord. It **cannot Z-block Thing 15** (draws before queue 3, writes no depth), but its opaque black pixels **show through Thing 15's 73% transparent holes** as a black backdrop on frames when Lord's shadow lies under the seal — compositing, not Z-fighting against shadow depth. Three-layer pixel attribution (3-pass clean/BSP-only/full re-render provenance on baseline-aligned timeline over 2,873 Thing-15 frames + exact `oldD16`/`newD16`/`lastDepthWriter`/color accounting on user-matched frames): (1) Of `2,375,076` exposed golden texels across all 2,873 frames, `2,080,659` (`87.60%`, within 16 px of baseline draw sum) pass; of `294,417` failed golden texels, **95.76% (`281,940`) fail only against closer queue-3 `Object` meshes** and only **1.64% (`4,829`) fail on pure BSP alone** (all BSP-only failures by 1–4 `depth16` LSBs: `1:3816, 2:832, 3:177, 4:4`). Object blockers: cutscene Thing 1 `daye_nanjue_a` `145,356` (51.6%, inside the two `ep0` cutscene windows), Lord body `r_nanjue_b` `59,355`, Ken body `r_ken_a` `37,946`, Lord shield `ow_dun_atk_a` `32,074` (expected 3D occlusion when characters cross the camera→seal sightline, e.g. gameplay `f_4310` where Lord sits at `t≈0.64` on that ray). Most occluded gold shows non-black clothing/skin texture; where gold turns pure `0x0000`, **80.5% of final black RGB comes from Lord shield/body opaque `0x0000` texels** (`ow_dun_atk_a` 64.3%, `r_nanjue_b` 16.2%; `FakeShadow` 9.7%, rest BSP/Ken) — again native render behavior. (2) User's three screenshots match instrumented presents **`2464`, `2465`, `2470`** at correlation `0.99990`–`0.99991`, with 100% pixel accounting on Thing 15's quad: `2464` 1108 = 530 pass-transparent + **187 drawn gold** + 294 floor depth-loss + 97 Ken body/gun depth-loss; `2465` 1137 = 714 pass-transparent + **259 drawn gold** + 0 floor loss + 164 Ken loss; `2470` 1333 = 357 pass-transparent + **107 drawn gold** + 451 floor loss + 418 Ken loss (`r_ken_a` 395, `ow_qiang_a` 23). On `2470` Lord is off-left, not over the seal; the center black disk is floor `zm_fengyin_a` dark texels (`(0,4,0)`/`(8,8,8)`) showing both through `zm_fu_a`'s transparent holes and where gold runes lost depth: all **451** floor-loss pixels have `oldD16 - newD16 ∈ {0,1,2}` (**239 exact `depth16` ties** failing full-word `<=` because floor RGB565 != 0, **192** at −1 LSB, **20** at −2 LSB), and 395 of those 451 pixels end up dark floor colors — gold runes that should cover the dark center were dropped. Why Thing 15 (0.232 units higher, ideal `~+0.73%` ≈ `+9` LSB inverse-depth margin at `d16≈1265`) lands on 0–2 LSB ties: BSP `ReciprocalSigned16` plane `depth` (`0xff964`, `0x1069a8`/`0x1069f8`) measures ~`1.0022` of ideal `2^40/z_view`, while model `PerspectiveReciprocal` measures ~`0.9983` and quantizes vertex `inverseDepth` to multiples of `1024` (`d16` multiples of 4), and native-verified linear span stepping (`>>6` deltas) sags between those quantized vertices (`new` minus exact ray-plane `d16` mean −2.56 LSB on `2470`). The net margin (`expected seal d16 − BSP d16` range `0..5` on 2464, `2..8` on 2465, `-1..7` on 2470) straddles 0 along straight iso-depth contour bands that sweep across the quad as camera depth moves (`sk` `-3.57M`→`-3.39M`), producing sharp-edged patches of runes flickering into the dark floor. All model/BSP depth, selector-90, shadow, and lifecycle paths checked match ARM. An ARM-derived zero-overdraw edge/surface simulation using native traversal keys (`Bsp_OpenSpan` `0x10254c`, `Bsp_CloseSpan` `0x102408`, `Bsp_BuildSpans` `0x102290`) assigns face 9 to every disputed floor-loss pixel: **294/294** on `2464` and **451/451** on `2470`, with selected depth equal to recorded `oldD16` in every case. Its whole-frame depth matches portable on all 76,800 pixels at `2470` and differs at only 34/14 pixels on `2464`/`2465`, none in the disputed set. Face 9 has static styles `{0,0,0,0}` and lightmap offset 602, so the low-16 color bits involved in ties are native static-lightmap output. This rules out portable's `oldDepth` approximation as the seal-loss cause. Removing it lets farther faces overwrite the floor and is not a correction. A320 `Viewport_ProjectVertex` (`0x80a22ac4`) instead computes `(0x40000000 / (cameraZ >> 2)) << 8` by direct signed division, while A320 BSP retains the reciprocal16 path (`0x80a57188`/`0x80a57198`). Applying that exact A320 model projection in the experimental renderer restores crop gold `187→262` on `2464` and `107→231` on `2470`, leaves `259→259` on `2465`, and preserves the floor. A full 8,000-present comparison found 2,024 frames with nonzero crop gold: **45 improvements of at least 40 pixels, zero regressions of at least 40**, and no newly introduced severe dropouts (`ARM >=180` to `A320 <120`). The largest regression was 21 pixels. This is an original-backed cross-platform correction candidate, not ARM parity: global adoption changes all model projection and ARM-derived frame expectations. Native Symbian hardware capture remains open (`P20-B07`) to confirm the visible artifact on that target; the production platform-behavior choice is also open. |
| <a id="h-graphics-001"></a>**H-GRAPHICS-001** | P2 | Minor graphics problems and differences from the original remain. | Open; split into per-effect packets with native comparison screenshots/frames. Do not treat this as one root cause. |
| <a id="h-persist-001"></a>**H-PERSIST-001** | P1/P2 pending impact | Persistence format mismatches remain despite automated round trips. | **Maintainer confirms the reported on-map health-pack issue is fixed on EKA2L1.** The converted embedded Day-5 save now correctly displays yaoping in the map-103 corridor. P18-S23 fixed the separate live inventory-quantity alias, and P18-S20 restored native LE timer/door/waypoint/game-item raw regions after the overbroad-BE conversion. Exact-offset and real world-item regressions cover transforms, zeroed records and restore/re-entry; the supplied slot3 migration preserves its five surviving table health packs. Live-enemy native-reader incompatibility remains separately scoped in P18-S22 and is not part of this confirmed scenario. |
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
