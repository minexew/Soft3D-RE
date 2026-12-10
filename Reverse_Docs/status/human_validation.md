# Human gameplay and walkthrough-validation ledger

**Covers:** Human gameplay and walkthrough-validation ledger.
**Read when:** working on this format, subsystem, analysis, or its native evidence.
**Read instead:** `../README.md` for navigation; `../conventions.md` for shared evidence and status rules.


## Purpose and evidence rules

This is the human-validation companion to `parity/INDEX.md`. It supports blocker
investigation and the human gates in the roadmap. A checked row requires a run identifier and
observable evidence; source inspection or an automated test alone does not check a human row.

Evidence authority, in order:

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
| Source revision | `d5e2fee5de8ee8297f8a383c63911c15c1faba56` (`d5e2fee5d`) |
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

### Carried-forward validation limits

See `validation_limits.md`. The 217-episode sweep and all-map loader use fixed frame budgets. They
do not prove dynamic conditional coverage, every combat/QTE/UI outcome, human completion, or
exhaustive audiovisual parity. The 19,251 host-call inventory is static content evidence, not a
dynamic branch-coverage count. Arbitrary uncaptured frames remain unverified. Live Symbian identity,
network, SMS, and haptics are not exercised. Daily automated save continuation is useful coverage
but does not replace the human save/load matrix below.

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
matrix rows therefore remain unchecked until their evidence is attached, and this is not a
new-game-to-ending or all-extras claim.

**D2-B001, D2-B002, and D2-B003 are resolved with maintainer confirmation.** The map-1004 exit
correction is confirmed live. D2-B004 is code-corrected by the portable first-person stabilization;
real routes and replay captures confirm immediate model recovery, with human retest still pending.
The later re-entry crash has a native-established invalid-voice path and a host safety correction
awaiting retest. Continuous completion and unchecked content rows still require validation.

| Issue | Provisional severity | Maintainer-observed result | Status / missing evidence |
|---|---|---|---|
| **D2-B001** | **P0** | The day-2 Bully appearance sequence stopped because the portable `moveMode` guard rejected a script movement retarget. Native `0x00072aa4`–`0x00072ac0` instead gates on navigation-enabled state. | **Maintainer confirms the blocker is fixed after P12-A01.** The native-derived `game_enemy` retarget regression passes; no continuous full-game completion is implied. |
| **D2-B002** | **P0** | Entering a map-1004 cupboard hid Ken, but soft-right could not leave the hiding state. Live tracing reached `CHide` with action 7 accepted. | **Resolved; maintainer confirms exit now works.** Native `HideTrigger_EnterHide` clears dialog-active `+0x74` at `0x00054e84`–`0x00054e8c`; portable left it set, causing result-0 re-entry after exit. Both real-route tests keep the player unhidden from an actually overlapping position. |
| **D2-B003** | **P0** | Bully walked directly toward hidden Ken and remained against the solid bed instead of following the scripted exit route. | **Resolved with maintainer confirmation.** Native nearest-node X/Z bounds are absolute `±0x11999`, not expansions of the actor bounds. The corrected real-map route reaches its targets and despawns; the maintainer observes the subsequent exit prompt. |
| **D2-B004** | **P1** | After the exit correction, the changed viewpoint did not redraw correctly and Ken remained invisible until moving. | **Code corrected; human retest pending.** Replayed frames confirmed zero camera separation and collapsed model axes. Portable first-person stabilization preserves the previous-pose delta, and real map-1004 tests now require nonzero camera separation and nonzero Ken bounds immediately after exit. The examined ARM bodies still exhibit the isolated collapse; this is an explicit operability correction, not an ARM-match claim. |
| **D2-B005** | **P0** | A later wardrobe re-entry aborted in `std::array<unsigned int, 16>::operator[]`; the ASan stack reached `Scene::UpdateEnvironmentAudio` → `AudioManager::IsVoiceFinished`. | **Code corrected; retest pending.** PlaySound failure stored -1 and the next scheduler query indexed the 16-entry finished array. Native also queries unchecked nonzero voices; portable now uses `voice > 0` and preserves -1. Production failure-cycle tests pass under default and ASan/UBSan. |
| **H-GRAPHICS-001** | P2 | Minor graphics problems and differences from the original remain. | Open; split into per-effect packets with native comparison screenshots/frames. Do not treat this as one root cause. |
| **H-PERSIST-001** | P1/P2 pending impact | Persistence format mismatches remain despite automated round trips. | Open; record native-vs-portable byte ranges, reader/writer asymmetry, compatibility impact, and whether continuation is affected. |
| **H-LICENSE-2009** | P2 provisionally | The licensing nag screen did not appear at the map-2009/ep2009 door. Native `0x00076204`–`0x00076208` proves the hooked ID is **10056**, while portable code used 10000. | **Maintainer confirms the license correction.** Negative-control and real-episode creation tests pass. Retail/demo/uncracked variants remain unverified. |
| **H-CAMERA-INPUT-001** | P2 provisionally | Camera and controls remained different after the initial Session-08 corrections. Follow-up native differentials corrected desired-heading input (`desiredTarget - desiredPosition`) and direct-follow reciprocal/multiply ordering at `0x0007a874`–`0x0007a9e0`. | **Maintainer can no longer reproduce the aiming discrepancy after these corrections.** Three Reset cases matched 18 fields and 108 controlled updates matched native state exactly. Record a fresh map/mode/input packet if a separate discrepancy appears. |
| **H-FOG-LOAD-001** | P2 | Fog originally appeared several frames after map load. Native timer 31 skips the fade when fog is enabled; portable code incorrectly faded unconditionally. | Code corrected and both real-frame branches pass. Maintainer reports the symptom seems gone; broader retest is still pending. |
| **H-INVENTORY-WORLD-001** | P2 | World/BSP geometry and fog leaked into inventory. Native mode-0 lifecycle covers manual entry; direct pickup/examine mode 6 has its own prepare-disable call at `0x00059e9c`. | **Maintainer confirms both manual inventory and pickup corrections.** Native-state and real-frame regressions pass; preserve the distinct entry paths. |
| **H-UI-HEALTH-001** | P2 | The original in-game menu overlays Ken's health state on the portrait, while portable drew only the portrait. Native `GameUIDlg_RenderInventoryHealth` `0x0005a3f4` selects elements 8/9/10 by signed health versus danger threshold/threshold×2 and is called on five menu paths. | **Code corrected; human retest pending.** `game_ui` real-frame health cases and updated portable hashes cover the selection paths; no original-emulator screenshot comparison is claimed. |
| **H-UI-FILES-001** | P2 | Moving through Files changes selection without correctly redrawing the selection highlight. Native `GameUIDlg_RenderFiles` `0x0005cf24` uses selected-note field `+0x43c`; portable incorrectly used document scroll `+0x440`. | **Code corrected; human retest pending.** Real-frame `TestFilesSelectionRendering` checks ordinary movement, following-frame redraw, page-boundary override, and the native first-slot-only input quirk. |
| **H-UI-PICKUP-001** | P2 pending impact | Files or items opened directly by pickup did not consistently close to gameplay with one soft-right; ordinary inventory/menu-stack return was not equivalent. Portable cleared `selectedItem` on entry, losing the native direct-close branch. | **Code corrected; human retest pending.** ARM establishes final mode/menu/sentinel stores at `0x00058acc`–`0x00058b68`; real idle-frame item close passes. Map-2008 document close also passes. Retest the originally failing file/photo IDs to close the broader report. |
| **H-UI-QUANTITY-001** | P1/P2 pending impact | After the pickup-close correction, quantity-bearing items reportedly displayed 0, including a four-pack save, and one use discarded the entry. Native digit input is manager live count `+0x15c3c`, loaded at `0x0005aee4` before `0x0005aef0`. | **Maintainer retest confirms the visible regression is resolved.** Current `game_ui` verifies digit-1/2 pixels and `game_save` preserves four packs through full-scene load, leaving three/item after one use. No quantity-specific patch isolated the original trigger; retain the native live-count invariant and regression coverage rather than inventing a persistence repair. |
| **H-UI-MAP-001** | P2 | The player-map marker appeared rotated and inconsistent with room movement. ARM proves portable swapped ordinary X/Z output ratios and omitted map 1061's deliberate position/forward swaps. | **Code corrected; human retest pending.** All 2,800 calibration fields, 42 axis fields and 1,280 marker fields match native bytes. Real map-1061 direction, ordinary off-diagonal and special-map coordinates pass; map hashes are `52acd2f5`/`a8606f15`. |
| **H-LICENSE-LOAD-001** | P1/P2 pending impact | Loading a Day-2+ save appears to open authorization, unlike the remembered original behavior. Native `Scene_Update` does contain the Day>1 gate at `0x0002d138`–`0x0002d174`; portable omits the native `7days.bin` registration-record load at `0x4f4bc`. | **UNVERIFIED; no policy suppression.** The 248-byte layout and digest-gated verification copy are established. Capture both external 256-byte phone-identity buffers and native verification[16] after startup/load, and obtain the real record. Do not force `OfflineAuthorized` or infer a fix from the recollection alone. |
| **H-UI-COMPLETION-001** | P1 progression | Portable completion returned directly to the ordinary menu, omitting native post-game credits/statistics and their fade. | **Code corrected through real scene frames; human ending retest pending.** `TestCompletionFlow` covers unlock/save order, counters, Help activation, fade boundary, statistics and New Game selection. No original-emulator ending comparison is claimed. |

Green automated tests do not close these maintainer-observed discrepancies. In particular, a
deterministic save round trip can preserve the same wrong format, and fixed script frame budgets do
not detect an indefinite later cutscene.

## D2-B001: resolved day-2 Bully movement blocker

| Field | Verified record |
|---|---|
| Severity / status | **P0; resolved.** The maintainer confirms that the Bully movement blocker is fixed after P12-A01. |
| Root cause | Portable `Enemy::MoveTo` rejected calls while `moveMode != 0`, discarding the script's retarget. Native `Enemy_MoveTo` reads navigation-enabled at `0x00072aa4` and permits replacement of an active move mode. |
| Native evidence | `0x00072aa4`–`0x00072ac0`: load `+0x6c4`, reject nonzero, then signed-reject states above 14. The movement-mode field is `+0x6d0`, written only after those gates. |
| Regression | `game_enemy` retargets an already moving enemy successfully and rejects a navigation-enabled call; focused test 1/1 passes. |
| Remaining coverage | No continuous full-game run or archived original failing replay is claimed. The concrete Bully overrides still receive their separate P13 audit, but that audit must not recreate this resolved common-gate defect. |

## First-room acceptance steps

- [ ] Start `--new-game` with the recorded archive and no existing configuration. Confirm the day-1
  intro and map 2008 appear without a crash.
- [ ] Advance the introductory messages. After timed text 47, verify Ken can move and remains
  grounded without climbing walls, sticking, or slowing unexpectedly.
- [ ] Pick up the real desk papers with Enter. Verify document 1005 appears, Back returns directly
  to gameplay, dialog 48 follows, then dialog 72, and control resumes.
- [ ] Open and close the in-game menu with E/phone 1 and the map with M/phone `*`; verify the world
  and script resume correctly.
- [ ] Leave through door 10057 using normal controls and enter `ep2009`/map 2009. Continue far
  enough to trigger the map-2009 event and transition to `ep2019`/map 2019. Record frame/script IDs
  if this fails.
- [ ] At the first available save point, save, reload, repeat the pickup/door state inspection, and
  continue. Attach run ID, captures, and any bug packet.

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

## Content-matrix conventions

- `epNNNN / NNNN` means episode and map. Arrows show a required transition. `ep0` is the day
  initializer. Routes sometimes revisit a map; test the transition in the stated direction.
- **slot**: at the next available typewriter, save and reload before and after the row's effect,
  then continue. **day**: verify after the next day transition. **config**: verify in
  Files/About/new-game options after return to menu and process restart. **branch**: verify the
  stated later-day consequence in the same profile.
- Ordinary inventory IDs are below 1001, documents are 1001-2000, and photos are above 2000. IDs are
  included where shipped `itemdata.sdt`, `gameitem*.sdt`, or SST references confirm them. Unknown or
  ambiguous labels remain textual rather than receiving invented IDs.
- Every unchecked row is **not tested**, not failed. On failure, replace the checkbox with the issue
  ID and add a bug packet. On success, append the run ID and evidence reference.
- The script-derived ending prerequisites are recorded separately after the day-6 rows. They
  supersede simplified walkthrough statements when the two differ.

## Day 1 — Hallucination

| Check / ID | Episode / map | Prerequisites and action | Expected item, flag, event, or unlock | Persistence |
|---|---|---|---|---|
| [ ] D1-01 | `ep0` / 2008 | New game; finish introductory typewriter sequence. | Pick up Housekeeper's Business, document **1005**; pickup prompt and paper audio work. | slot, config |
| [ ] D1-02 | `ep0`/`ep2008` / 2008 | Close document 1005. | Dialog 48 then 72; door 10057 enabled for map 2009; no script running behind the document. | slot |
| [ ] D1-03 | `ep2009` / 2009 | Take the balcony note and approach the Central Hall route. | Housekeeper's Business 2, document **1008**; first hallucination, bleeding mask and girl's cry occur. | slot, config |
| [ ] D1-04 | `ep2009`→`ep2019` / 2009→2019 | Ignore the mask; reach and push the crate at the other end. | Continuous pushing works; reaching the end restores normal presentation and permits return. | slot |
| [ ] D1-05 | `ep2009`→`ep2019` / 2009→2019 | Follow the Sky Corridor hallucination route. | Room inversion and transition occur; no stuck collision or missing lensflare/presentation. | slot |
| [ ] D1-06 | `ep1012` / 1012 | Investigate the rope on the floor and lower it. | Rope exit becomes usable; shipped script sets event **55**. Test both lowering and deliberately not lowering it in separate profiles. | slot, day, branch |
| [ ] D1-07 | `ep2010`/`ep2011` / 2010→2011 | Traverse toward the bedroom and collect the route document. | Route document **1006** is acquired and readable. | slot, config |
| [ ] D1-08 | `ep2013` / 2013 | Enter the bedroom and search tea table, desk, and bed. | Grand Hall Key **16**, Novel Cover Design photo **2001**, and Sedative **1** acquired. | slot, day, config |
| [ ] D1-09 | `ep2014`→`ep1014` / 2014→1014 | Descend and enter the Office; take the cabinet document before approaching the girl. | Gray hallucination and crying girl; Housekeeper's Diary 2, document **1007**, plus Sedative **1**; approaching girl restores the room. | slot, config |
| [ ] D1-10 | `ep1010` / 1010 | Enter the S/typewriter room and save. | Housekeeper's Diary/document **1038** acquired; slot header and script sidecar are usable. | slot, day, config |
| [ ] D1-11 | `ep1011` / 1011 | Traverse the long colorful corridor and optional girl/Sam scenes. | Color hallucination and script scenes complete; associated one-shot events do not retrigger after reload. | slot, branch |
| [ ] D1-12 | `ep1016` / 1016 | Search Message Room before the Grand Hall. | Ken's Message/document **1010** and sheet music **15** can be acquired; sheet music remains optional for the blocking route. | slot, day, config |
| [ ] D1-13 | `ep1017` / 1017 | Enter Grand Hall, search table, then inspect the front door. | Publisher's Photograph **2002**; front door is locked. Use sheet music 15 on the piano to set event **552**. | slot, day, branch, config |
| [ ] D1-14 | `ep1018` / 1018 | Retrace the route after inspecting the front door. | Green gas appears; normal running back to the bedroom completes day 1 without a softlock. | slot, day |

### Day-1 optional and missable content

| Check / ID | Episode / map | Prerequisites and action | Expected result | Persistence |
|---|---|---|---|---|
| [ ] D1-X01 | `ep1016`→`ep1017` / 1016→1017 | Acquire sheet music 15 and place it on the Grand Hall piano. | Event **552** set; day-6 Kate church scene includes piano playing. Also run the negative case with 552 clear. | slot, day, branch |
| [ ] D1-X02 | `ep2013` / 2013 | On first bedroom arrival, look toward the balcony for several seconds. | Giant sedative bottle floats past; no progression flag is assumed without script evidence. | slot; one-shot behavior recorded |
| [ ] D1-X03 | `ep1018` / 1018 | During the corridor hallucination, inspect the women's belongings on the floor by the typewriter-room door. | Event **554** set for the later priest-outfit hallucination. Test the negative case too. | slot, day, branch |
| [ ] D1-X04 | `ep1012` / 1012 | Leave the rope unlowered through the day transition. | Day-5 church approach contains the scorpion; lowering the rope suppresses it. | slot, day, branch |

## Day 2 — Fear

| Check / ID | Episode / map | Prerequisites and action | Expected item, flag, event, or unlock | Persistence |
|---|---|---|---|---|
| [ ] D2-01 | `ep0` / 1001 | Wake in kitchen and search refrigerator. | Chunk of Meat **3**; washing scene leads toward the washroom. | slot |
| [ ] D2-02 | `ep0`→`ep1003`→`ep1002` / 1001→1003→1002 | Rinse the meat and turn around. | Blood water, mirror zombie, escape script, and pursuit trigger all complete. | slot |
| [ ] D2-03 | `ep1002` / 1002 | Reach the small guest room and hide before the giant breaks in. | Timed hide succeeds; leaving before the prompt remains dangerous/unfinished. Record both outcomes. | slot |
| [ ] D2-04 | `ep1003`/`ep1004` / 1003→1004 | Leave after the prompt and search the room and S point. | Ken's Note **1001**, Victor's Novel Synopsis **1002**, and Sedative **1** are obtainable across these rooms. | slot, config |
| [ ] D2-05 | `ep1002` / 1002 | Return to the giant's appearance location and search the pickup enabled by the encounter. | Key **6** and the knife route become available; key 6 possession selects the intended follow-up state. | slot, day |
| [ ] D2-06 | `ep2005` / 2005 | Flee into storage, defeat the sweeping servant, and search the right table. | Key **5** is acquired after the encounter; pursuit ends and servant death does not duplicate the reward. | slot |
| [ ] D2-07 | `ep1006`→`ep1007` / 1006→1007 | Use the stairwell key and leave onto 2F. | Door accepts the intended key; map-spawned key **2** remains a separate pickup and event 14 is set on its acquisition. | slot |
| [ ] D2-08 | `ep1006` / 1006 | Complete the train-track mash QTE. | Success reaches the Utility Room; failure/death/retry works. Do not accept only a synthetic QTE result. | slot |
| [ ] D2-09 | `ep2002` / 2002 | Search the Utility Room route. | Sedative **1** and Half a Crutch **17** are acquired from the shipped map-2002 spawn records. | slot |
| [ ] D2-10 | `ep1009` / 1009 | In Reception Room kill the mopping servant, toggle light, inspect telephone. | Telephone line is cut; Housekeeper's Business 3/document **1003** and Sedative **1** are available in this route. | slot, config |
| [ ] D2-11 | `ep2001` / 2001 | Trigger the optional child at the Changing Room; continue through the corridor. | Child shatters and later Sam-related scene is available; record exact scene flags from the trace rather than assuming the guide's label. | slot, day, branch |
| [ ] D2-12 | `ep2006` / 2006 | Flee the giant to Screening Room, circle the screen, hide in cabinet. | Giant smashes projector, electrocutes, and pursuit ends; hiding too late and normal success both have defined outcomes. | slot |
| [ ] D2-13 | `ep1005` / 1005 | Return to 1F Dining Room. | Grand Clock Platform Key **22** and document **1004** are dynamically spawned; key possession enables the intended clock route. | slot, config |
| [ ] D2-14 | `ep2017` / 2017 | Push Old Records Room shelves in the correct order. | Large Gear **12** and Sedative **1**; shelf state cannot be accidentally bypassed or duplicated by reload. | slot |
| [ ] D2-15 | `ep1006`→`ep2014` / 1006→2014 | Search the balcony route for the locked toolbox and bird's nest. | Locked Toolbox **20**, Small Key **21**, and Sedative **1** come from their respective map spawns; directional combination 20+21 yields Small Gear **14**. | slot |
| [ ] D2-16 | `ep1019`→`ep1010` / 1019→1010 | Follow the girl, defeat the servant, take the other crutch half; combine. | Map-1019 Half a Crutch **18** combines with **17** into Complete Crutch **19** in either inventory direction supported by itemdata. | slot |
| [ ] D2-17 | `ep1010` / 1010 | Climb Reading Room ladder and use Complete Crutch 19. | Medium Gear **13** acquired; crutch consumption/world effect match script. | slot |
| [ ] D2-18 | `ep2021` / 2021 | Install Large 12, Medium 13, and Small 14 gears individually. | Each use is accepted once, clock model updates, great bell rings, and day 3 becomes reachable. | slot, day |

### Day-2 optional and missable content

| Check / ID | Episode / map | Prerequisites and action | Expected result | Persistence |
|---|---|---|---|---|
| [ ] D2-X01 | `ep2001` / 2001 | Break the sandbag before the Tool Room; use a separate profile leaving it intact. | Broken profile sets event **763** and enables the day-7 Cycle mysterious-key path. Intact day-2 sandbag is required by the walkthrough's priest-outfit recipe. Repeat the break in day 3. | slot, day, branch |
| [ ] D2-X02 | `ep1004`/`ep2001` / 1004, 2001 | Collect all route notes/models and view them in Files/About. | Documents **1001**, **1002**, **1003**, **1004** and acquired item models unlock once with correct titles. | slot, config |

## Day 3 — Chaos

| Check / ID | Episode / map | Prerequisites and action | Expected item, flag, event, or unlock | Persistence |
|---|---|---|---|---|
| [ ] D3-01 | `ep0` / 2021 | Continue after the day-2 bell; return to Central Hall. | Clock jams; girl gives Magic Cube **24**; scream starts rescue route. | slot |
| [ ] D3-02 | `ep2001` / 2001 | Enter inverted Sky Corridor/Central Hall route. | House inversion and doors select their inverted variants; no wrong-orientation controls. | slot |
| [ ] D3-03 | `ep2003` / 2003 | Follow Screening Room passage and observe the blood number. | **740** is visible; Machine Oil **34** is acquired. | slot |
| [ ] D3-04 | `ep2002`→`ep1021` / 2002→1021 | Enter Reception Room vent and traverse in first person. | FPS movement, bounds, exit, and purple-door route work; control returns correctly afterward. | slot |
| [ ] D3-05 | `ep2006` / 2006 | Search the vent route. | Servant's Diary **1012** acquired and readable. | slot, config |
| [ ] D3-06 | `ep2011`/`ep2020` / 2011→2020 | Enter Exhibit Room without a weapon and solve the first chessboard/cube placement. | Cube moves to green square with the matching colored face upward; tremor and return route occur. | slot |
| [ ] D3-07 | `ep5001`→`ep5002`→`ep5003` / 5001→5002→5003 | Return through vents; hide in the new dead end before the exit. | Half-bodied zombie passes; Lubricating Oil **29** is obtainable in the vent route. | slot |
| [ ] D3-08 | `ep2005` / 2005 | Revisit restored Screening Room and inspect the floor photo. | Giant is gone; Torn Half of a Group Photo **2004** acquired. | slot, config |
| [ ] D3-09 | `ep2018` / 2018 | Return to Reception Room, climb the new ladder, investigate but initially leave the hole. | Servant's Diary **1011**, Damaged Old Group Photo **2005**, and ladder/hole scene states occur as scripted. | slot, config |
| [ ] D3-10 | `ep2022` / 2022 | Exit Utility Room through the other door; dodge the falling sword QTE. | Sword **28** and Ram's Horn **25** acquired; QTE failure and success both transition correctly. | slot, day |
| [ ] D3-11 | `ep2018` / 2018 | Fit Ram's Horn 25 to the incomplete statue and enter 740. | Safe opens; key **32** and Damaged Old Group Photo **2005** are acquired once. Confirm the displayed key name during the run rather than inferring it from the model ID. | slot, config |
| [ ] D3-12 | `ep2019` / 2019 | Jump through the Utility Room hole to 1F Sundries and solve the second chessboard. | Cube/board **31** interaction opens the exit; Sedative **1** remains collectible. | slot |
| [ ] D3-13 | `ep1020` / 1020 | In inverted corridor inspect the fallen clock, use Lubricating Oil 29, then ring it. | Invisible Ghost is defeated/disabled; premature rushing remains dangerous. Keys **26**/**30** and Empty Lighter **27** route becomes available. | slot |
| [ ] D3-14 | `ep1002`/`ep1020` / 1002→1020 | Collect the corpse, windowsill, and storeroom-route pickups. | Keys **26** and **30** and Empty Lighter **27** are acquired from their actual spawn variants without item-ID substitution. | slot |
| [ ] D3-15 | `ep2027` / 2027 | Drop into Tool Room, take diary, push crate, return by vent. | Servant's Diary 2 **1013**, Sedative **1**, pushable/vent return all work. | slot, config |
| [ ] D3-16 | `ep2023`→`ep2019` / 2023→2019 | Combine Empty Lighter 27 with Machine Oil 34, burn balcony weeds, then repair the half-disc. | Filled Lighter **35**, Fallen Stone Disc and upper-balcony cube puzzle; puzzle completion persists. | slot |
| [ ] D3-17 | `ep2018`/`ep2019` / 2018→2019 | Enter Changing Room, open wardrobe, defeat the incoming servant, place cube. | Key **32** use, stone-disc scene, combat, and cube placement complete in order; record the native item name/consumer if the safe/wardrobe labels prove different. | slot |
| [ ] D3-18 | `ep2014`→`ep3001` / 2014→3001 | Cross Sky Corridor to roof, hut, ladder, and vents; save at S. | Roof route and first invisible-enemy dash work; reaching 3F before its appearance is possible under normal controls. | slot |
| [ ] D3-19 | `ep3005`→`ep3008` / 3005→3008 | Deal with both stairwell servants and enter attic. | At least the required servant can be defeated; Bully boss encounter starts with correct resources and music. | slot |
| [ ] D3-20 | `ep3008` / 3008 | Fight Bully: bait slam, dodge charge, attack recovery, then perform the downed QTE. | Charge/QTE success and failure/death paths work; victory yields Bell Tower Key **33** exactly once. | slot, day |
| [ ] D3-21 | `ep3008`→bell-tower route / 3008→3004 | Return to Bell Tower and meet Kate. | Kate memory scene completes and day 4 starts; no inherited generic enemy replaces Bully behavior. | slot, day |

### Day-3 optional checks

| Check / ID | Episode / map | Prerequisites and action | Expected result | Persistence |
|---|---|---|---|---|
| [ ] D3-X01 | `ep2001` / 2001 | If not broken on day 2, break the Tool Room sandbag now. | Event **763** path is available on either day; day-7 Cycle key appears only for the intended broken state. | slot, day, branch |
| [ ] D3-X02 | `ep1020` / 1020 | Approach the invisible enemy before oiling/ringing the clock, then reload and use the intended solution. | Damage/death/retry and Ghost suppression behave distinctly; the solution survives reload. | slot |

## Day 4 — Oppression

| Check / ID | Episode / map | Prerequisites and action | Expected item, flag, event, or unlock | Persistence |
|---|---|---|---|---|
| [ ] D4-01 | `ep0` / 3004 | Enter Bell Tower and climb to the great bell. | Bloodstained Note route and photo **2006** content are available; fallen pendulum prevents ringing. | slot, config |
| [ ] D4-02 | `ep3004`→`ep3005`/`ep3006` / 3004→3005→3006 | Try the vent, encounter the falling-column blockage, then use the newly passable stairs. | Blocked vent forces the stairwell route; day-3 restriction is cleared. | slot |
| [ ] D4-03 | `ep2039` / 2039 | Enter 2F storeroom and leave after collecting the item. | Sedative **1**; cabinet maid falls out but does not attack; rusted lower door remains shut. | slot |
| [ ] D4-04 | `ep2035` / 2035 | Inspect the female statue and empty vase. | Dante's Love Letter **1018** is acquired; vase remains empty until flowers are used. | slot, config |
| [ ] D4-05 | `ep2037` / 2037 | Cross the strong-wind corridor to Housekeeper's Study. | Real Estate Advertisement **1014** and Housekeeper's Diary First Half **1015** acquired; wind does not make the route impossible. | slot, config |
| [ ] D4-06 | `ep2036` / 2036 | Continue to Housekeeper's Bedroom. | Adhesive Tape **47**, Housekeeper's Diary Second Half **1016**, and the 1F back-door objective. | slot |
| [ ] D4-07 | `ep2034` / 2034 | Search Painting Studio and its statue/chair. | Simon's Love Letter **1017**, Ken's Novel: Dante Foreword **1019**, and the second-statue interaction are present. | slot, config |
| [ ] D4-08 | `ep2039` / 2039 | Approach the Collection Room sedative and inner door. | Knight's sword drops; inner door stays locked; no required item is silently skipped. | slot |
| [ ] D4-09 | `ep2032` / 2032 | Enter Garden without a weapon, evade Weed, take flowers. | Fresh Flowers **45** and Sedative **1**; the monster remains avoidable without inventing a weapon. | slot |
| [ ] D4-10 | `ep2035`→`ep2034` / 2035→2034 | Put Flowers 45 in the vase, take the gem, then use it on the Painting Studio statue. | Ruby **46**, blood tears and withered flowers; second statue produces the hanging hallucination and Rope **43**. | slot |
| [ ] D4-11 | `ep2031` / 2031 | Return through Garden to Sunroom and fit Rope 43 to the pulley. | Old Key **44** obtained; rope use and pulley animation occur once. | slot |
| [ ] D4-12 | `ep1030`/`ep1031` / 1030→1031 | Return to 1F Typewriter Room and unlock the other door with Old Key 44. | Sedative and Power Supply Notice/documents **1020**/**1021** are available in this route. | slot, config |
| [ ] D4-13 | `ep1035` / 1035 | Enter dark Sewing Room, turn on the rear light, take the coin, then switch light off and avoid mannequin limbs. | Coin **36** is dynamically spawned; noise and maid detection respond to the light and limbs, and escape remains possible. | slot |
| [ ] D4-14 | `ep1041`→`ep1033` / 1041→1033 | On the Recreation Room route observe the fat woman chasing Sam; use Coin 36 in the jukebox and hide under the table. | Three maids gather; Switchboard Room Key **38** can be taken after the distraction. | slot, branch |
| [ ] D4-15 | `ep1033`→`ep1041` / 1033→1041 | Exit through the back and speak to the boy. | Boy agrees to find the 1F back-door key; his later dormitory encounter is enabled. | slot |
| [ ] D4-16 | `ep1037` / 1037 | Search the staff dormitories and collect all diaries; optionally patch the drafty hole with Tape 47. | Documents **1022**, **1023**, **1024** and Sedative **1**; patched/unpatched state is retained for day 5. | slot, day, branch, config |
| [ ] D4-17 | `ep1038`→`ep1040` / 1038→1040 | In the third dormitory trigger the TV, let the maid leave, then search the bed. | Maid's Note **1025** explains the mouse fear; Warehouse Key **41** is acquired. | slot, config |
| [ ] D4-18 | `ep1039` / 1039 | Investigate Bathroom, flee the fat woman, leave and re-enter. | First escape works; the innermost Sedative **1** appears only on the revisit as described. | slot |
| [ ] D4-19 | `ep1042` / 1042 | In Laundry use darkness against the first maid and lure the second near the battery before triggering current. | Insulating Tape **39** acquired; both stealth and electric-stun branches work under real AI updates. | slot |
| [ ] D4-20 | `ep1036`→`ep1041` / 1036→1041 | Re-enter the square passage, witness the second Sam chase, then find him in a dormitory cabinet. | Completed map-1036 encounter sets event **248**; map-1041 conversation yields Outer Door Key **40**. | slot, day, branch |
| [ ] D4-21 | `ep1034` / 1034 | At Warehouse climb the ladder/vent, push the yellow crate while the maid faces away, then hide or dash. | Mice scare the maid; fat-woman response works; Pliers **37** acquired on either route. | slot |
| [ ] D4-22 | `ep1040`→`ep1045` / 1040→1045 | Read Cafeteria Duty Regulations **1027**, reach Switchboard Room, combine Pliers 37 and Insulating Tape 39. | Insulated Pliers **42**; sabotage produces unstable lights in the intended rooms. | slot |
| [ ] D4-23 | `ep1035`→`ep1036` / 1035→1036 | In Cafeteria use the lighting, ring bell, hide in wardrobe, take the returned key. | Key exchange and stealth succeed only with the intended power state; leaving triggers maids from both sides and a usable wardrobe. | slot |
| [ ] D4-24 | `ep1047`→`ep0101` / 1047→0101 | Enter Kitchen, open central cellar hatch, and descend. | Above exit becomes blocked; Tattered Book Page **1026** is acquired in the underground route. | slot, config |
| [ ] D4-25 | `ep5003`→`ep5004` / 5003→5004 | Cross Back Garden toward the rear door. | Baron statue, bell and converging blood transition into day 5 without a hang. | slot, day |

### Day-4 optional and negative branches

| Check / ID | Episode / map | Prerequisites and action | Expected result | Persistence |
|---|---|---|---|---|
| [ ] D4-X01 | `ep1037` / 1037 | Leave the dormitory hole unpatched through the day transition. | Scorpion appears when Matches are collected on day 5; patching with Tape 47 suppresses it. | slot, day, branch |
| [ ] D4-X02 | `ep1033`→`ep1036` / 1033→1036 | Trigger both Sam chases before leaving the day. | The second completed encounter sets **248**, one of the shipped good-ending inputs. Run a negative profile with 248 clear. | slot, day, branch |
| [ ] D4-X03 | `ep1045` / 1045 | Attempt Cafeteria before sabotaging the switchboard, then reload and sabotage it. | Unsabotaged room remains fully lit as the guide warns; sabotaged route becomes playable. | slot |

## Day 5 — Bloodshed

| Check / ID | Episode / map | Prerequisites and action | Expected item, flag, event, or unlock | Persistence |
|---|---|---|---|---|
| [ ] D5-01 | `ep0`→`ep1051` / 1051 | Take the central weapon and destroy the right crystal before attacking Lord. | Damage is ineffective while protected; destroying crystals and knocking Lord down enables the next phase. | slot |
| [ ] D5-02 | `ep1051` / 1051 | Destroy the second crystal when Lord falls; repeat if he recovers. | Both crystal/equipment phases and final corpse/death sequence complete; no invulnerability softlock. | slot |
| [ ] D5-03 | `ep1052` / 1052 | Enter the underground passage and stay centered. | Side attraction pulls and damages Ken; centered movement can cross without an unavoidable death. | slot |
| [ ] D5-04 | `ep0102`→`ep0103` / 0102→0103 | Cross Corpse Cellar into Sewers; collect reachable items. | Sedative **1**, Hacksaw **57**, document **1035**, and the first bug/zombie encounters occur. | slot, config |
| [ ] D5-05 | `ep0103` / 0103 | Push the Typewriter Room crate into the upper corner by the door. | Bookshelf falls and hidden door opens; 7 Days Production Paranormal Casebook **1035** is acquired. | slot, config |
| [ ] D5-06 | `ep0103` / 0103 | Survive the three-zombie ambush, inspect the diagram room, take Hacksaw 57. | Real ranged combat and the two-bug reinforcement work; diagram corresponds to the crate puzzle. | slot |
| [ ] D5-07 | `ep0103`→`ep0104` / 0103→0104 | Return to the iron bar, defeat two zombies, saw it free, then use it on the upper gate. | Iron Bar **56** obtained and consumed at the gate; next ambush including the dropping bug works. | slot |
| [ ] D5-08 | `ep0104` / 0104 | Clear stairs, exit Sewers, use the save room, and pass the next mixed ambush. | Reachable Sedatives **1** are retained; Prison route opens. | slot |
| [ ] D5-09 | `ep1056` / 1056 | Enter Prison and optionally fight the nonresisting prisoners. | Prisoners have their distinct idle/death/reward behavior; farming does not break required progression. | slot |
| [ ] D5-10 | `ep1058`→`ep1061` / 1058→1061 | Search Torture Chamber and Warden's Office while surviving both-side attacks. | Sedative **1**, Jailer's Diary 2 **1029**, Jailer's Diary 1 **1028**, and Antique Key **50**. | slot, config |
| [ ] D5-11 | `ep1061`→`ep1060` / 1061→1060 | Unlock the opposite Guard's Bedroom and take Matches **52**. | Door accepts Antique Key 50; scorpion appears only when the day-4 hole was not patched. | slot, branch |
| [ ] D5-12 | `ep1054`→`ep1055` / 1054→1055 | Use Matches 52 on the Filthy Kitchen stove, then feed the woman in the inner room. | Cooked Rotten Meat **51**, poison/death scene, and Filthy Key **59**. | slot |
| [ ] D5-13 | `ep1055`→`ep1062` / 1055→1062 | Unlock the left-map door, fight through bugs and the hidden corner zombie. | Eyeball **58** acquired; unopenable middle door remains nonrequired. | slot |
| [ ] D5-14 | church approach / pre-`ep1063` | Pass the crate associated with the day-1 rope. | Scorpion appears only if the day-1 rope was not lowered; otherwise the route is clear. | slot, branch |
| [ ] D5-15 | `ep1063` / 1063 | Enter Church, take altar items, then enter the opened right stone door. | Prayer Manuscript **1030**, Dull Ring **53**, black-clad-man dialogue and split-up. | slot, config |
| [ ] D5-16 | `ep2050` / 2050 | Search upstairs bedroom and approach both bed and table. | Medical Record **1031**, Sedative **1**, moving quilt and head scare; no dialogue softlock. | slot, config |
| [ ] D5-17 | `ep2050` / 2050 | Use Eyeball 58 on the viewing-balcony lock and solve the sliding puzzle. | Pattern changes and puzzle accepts the walkthrough sequence: Left, Down, Down, Right, Right, Up, Up, Up, Left, Left, Down, Right, Up, Left, Down, Down, Down, Right, Right, Up, Left, Down, Right. | slot |
| [ ] D5-18 | `ep3051` / 3051 | After the red moon, survive capture and the tied-up chainsaw QTE. | QTE escape and failure/retry work; gun placement and controls restore correctly. | slot |
| [ ] D5-19 | `ep3051` / 3051 | Defeat Chainsaw Man/Bully Day5 and speak to the black-clad man. | Saw attack/charge/pickup/slam states complete; victory reward and dialogue occur once. | slot |
| [ ] D5-20 | `ep2051`→`ep3052`/`ep3053` / 2051→3052→3053 | Explore the giant-fan corridor and return when blocked. | Strong wind, locked side doors, giant fan and boy apparition occur; Sedative **1** obtainable. | slot |
| [ ] D5-21 | `ep2052` / 2052 | Descend through the stairwell ambushes and pass the endlessly spawning bugs. | Simon's Last Testament **1034** acquired; endless bugs do not need to be exterminated. | slot, config |
| [ ] D5-22 | `ep2062` / 2062 | Investigate the well while grabbed; use Dull Ring 53. | Blood-Stained Ring **54** is dynamically acquired and movement restored. | slot |
| [ ] D5-23 | `ep2059` / 2059 | Enter the bug-spawning door and place Blood-Stained Ring 54 on the bound figure's hand. | Crimson Heart **55** is dynamically acquired; document **1032**/photo **2012** unlock as spawned, and the scorpion can be killed or bypassed. | slot, config |
| [ ] D5-24 | `ep2057` / 2057 | Cross Railway, optionally use its Typewriter Room, and search the final crate. | Hell and Judgment: Crime and Punishment **1033**, Sedative **1**, and the scales hint. | slot, config |
| [ ] D5-25 | `ep2052`→`ep2056` / 2052→2056 | Place Crimson Heart 55 on the wall scales and enter the studio. | Map-2052 item use opens the door; map-2056 dialogue and first mirror encounter lead to Dark Ken killing Ken as scripted, not a generic game-over hang. | slot |
| [ ] D5-26 | `ep2066` / 2066 | After encouragement, take the dagger and defeat Dark Ken. | Region graph, dual-gun behavior and close-range fight work; victory restores memories, man's final line completes, and day 6 follows. | slot, day |

### Day-5 combat and optional checks

| Check / ID | Episode / map | Prerequisites and action | Expected result | Persistence |
|---|---|---|---|---|
| [ ] D5-X01 | `ep3051` / 3051 | Try the guide's iron-door lower-right no-damage position. | Record actual native/portable behavior; do not make an exploit required for completion. Ordinary victory must also be tested. | slot |
| [ ] D5-X02 | `ep2066` / 2066 | Fight Dark Ken at close range and use walls to block shots; separately test ranged play. | Proximity and region behavior match the native encounter; no reward/transition difference is lost on reload. | slot, day |
| [ ] D5-X03 | `ep0103`/`ep1056` / 0103, 1056 | Revisit cleared encounter rooms and reload their saves. | Required enemies do not respawn incorrectly; intentionally endless groups remain endless. | slot |

## Day 6 — Memory

| Check / ID | Episode / map | Prerequisites and action | Expected item, flag, event, or unlock | Persistence |
|---|---|---|---|---|
| [ ] D6-01 | `ep0` / 2008→6001 | Leave the studio, eat the food, read the note, and exit to town. | Frank's Note route and memory-mode presentation start correctly. | slot |
| [ ] D6-02 | `ep6008` / 6008 | Enter Tavern, search wall and behind the exit door. | Tavern Logbook **1046** and Solo Photo of a Man **2025**; leaving enables the matching-building investigation. | slot, config |
| [ ] D6-03 | `ep6001`→`ep6002` / 6001→6002 | Investigate the photographed building, remember Kate/home, then enter the childhood room. | Memory transition and home identification occur; no wrong day/map fallback. | slot |
| [ ] D6-04 | `ep6002` / 6002 | Search bookshelf and table. | Childhood Diary **1047** and Childhood Group Photo **2026** acquired. | slot, config |
| [ ] D6-05 | `ep6002`→`ep6105` / 6002→6105 | Follow the knocking boy to the corner and investigate the swing. | Hide-and-seek memory starts; two children and Sam's rescue dialogue play. | slot |
| [ ] D6-06 | `ep6105` / 6105 | Hide behind the water pipe or oil drum; separately do not hide or use a different place. | Both intended hiding spots complete; alternate dialogue is recorded. Successful rescue path can set event **515**. | slot, branch |
| [ ] D6-07 | `ep6009` / 6009 | Go right of the monument past Church and inspect blood on the Railway. | Sam's rare-stone memory and green-stone interaction start. | slot |
| [ ] D6-08 | `ep6009` / 6009 | Help Sam; attempt to free his caught foot before the train arrives. | Intended save path completes and sets event **508**; Sam pushes Ken clear. | slot, branch |
| [ ] D6-09 | `ep6009` / 6009 | In a separate branch, fail to save Sam. | Sam is run over immediately/according to the failed branch and Ken's first two reality lines differ. | slot, branch |
| [ ] D6-10 | `ep6008`→`ep6003` / 6008→6003 | Return to Tavern, speak with the keeper, then enter Frank's room. | Ken identifies Frank; Torn Family Portrait **2027**, Frank's Diary **1045**, and mother's belongings scene. | slot, config |
| [ ] D6-11 | `ep6004` / 6004 | Enter Kate's house, hide in the kitchen, go upstairs after the noise, then hide in the adjacent room. | Kate's father is revealed as Bully; beating scene and both hides work without an indefinite cutscene. | slot |
| [ ] D6-12 | `ep6004` / 6004 | Speak to Kate and choose to take her out; hide again when her father returns. | Kate follows; front door is locked; kitchen crate opens the underground escape. | slot |
| [ ] D6-13 | `ep6004` / 6004 | In a negative branch, get spotted before Kate escapes or fail to take her out. | Bully throws Ken out/warns him, or Kate is taken away; Ken's first two reality lines differ. | slot, branch |
| [ ] D6-14 | `ep6004`→`ep6007` / 6004→6007 | Escape through the cellar, hide at the bend, time the steam valve around Bully's patrol. | Kate remains linked, steam becomes passable, and both reach Church. | slot |
| [ ] D6-15 | `ep6007` / 6007 | Bring Kate to the piano with day-1 event **552** set and clear in separate profiles. | With 552, Kate plays piano while recounting her story; without it, the piano-playing content is absent. Successful escape sets **522**. | slot, branch |
| [ ] D6-16 | `ep6006` / 6006 | Enter the Priest's Room and listen to Frank's confession. | Complete confession is heard; related one-shot scene state does not skip after reload. | slot, branch |
| [ ] D6-17 | `ep6107` / 6107 | Leave Church after the factory bell, enter the factory, and finish the father memory. | Father conversation and Ken's reflection finish; ending selection is evaluated and day 7 follows. | slot, day |

### Day-6 optional car/photo content and ending prerequisites

| Check / ID | Episode / map | Prerequisites and action | Expected result | Persistence |
|---|---|---|---|---|
| [ ] D6-X01 | `ep6101` / 6101 | Search the alley beside Kate's house. | Old Key **60** acquired without consuming a required progression key. | slot |
| [ ] D6-X02 | `ep6101`→`ep6102` / 6101→6102 | Use Old Key 60 on the factory-gate car before the end-of-shift bell. | Car opens and contains junk; no second portrait half yet. | slot |
| [ ] D6-X03 | `ep6107` / 6107 | After hearing the factory bell, open the car with Old Key 60. | Other half of the Torn Family Portrait **2028** and its alternate humorous image/text are available. | slot, config |
| [ ] D6-X04 | `ep6107` / 6107 | Inspect shipped ending logic after completing the intended branches. | Events **55**, **248**, **508**, **522**, and **515** all set causes `day6/ep6107` to set ending event **699**. Any clear input selects the other ending path. | slot, day |
| [ ] D6-X05 | `ep6107` / 6107 | Compare the guide's four-bullet recipe with actual events. | Do not substitute sheet-music **552** for event **55**, or add a second independent day-4 flag. Record which scenes set each actual input and whether the guide wording is stale. | branch; documentation updated with run evidence |

**Script-backed ending note:** shipped `day6/ep6107.sst` checks exactly `55 && 248 && 508 && 522 &&
515` before setting 699. The walkthrough's sheet-music instruction maps to separate event 552 and
the day-6 piano presentation. The human matrix therefore tests both the guide recipe and the shipped
predicate; neither is silently rewritten to match the other.

## Day 7 — Salvation (event 699 set)

| Check / ID | Episode / map | Prerequisites and action | Expected item, flag, event, or unlock | Persistence |
|---|---|---|---|---|
| [ ] D7-S01 | `ep0`/`ep2008` / 2008 | Enter day 7 with 699 set; Ken begins in Danger with a headache. | Novel Fragment 1/document **1050** route begins from the alternate camera; health/danger presentation is correct. | slot, config |
| [ ] D7-S02 | `ep2009` / 2009 | Search the table right of the fountain and evade the maid. | Novel Fragment 2/document **1051** and the danger-state escape work. | slot, config |
| [ ] D7-S03 | `ep2011` / 2011 | Reach the opposite room/front door and then the Sky Corridor. | Novel Fragment 3/document **1052**; bedroom route remains accessible. | slot, config |
| [ ] D7-S04 | `ep2013`/`ep2014` / 2013→2014 | Enter bedroom and take/use Sedative **1**, then descend past Reading Room maid. | Medicine removes the immediate danger state; maid can be bypassed and the route continues. | slot |
| [ ] D7-S05 | `ep1014` / 1014 | Sprint past the invisible enemy into Typewriter Room and continue toward Grand Hall. | Sedative **1**; invisible enemy does not create an unavoidable blocker; hall-door maid forces the alternate route. | slot |
| [ ] D7-S06 | `ep1016` / 1016 | Take Housekeeper's Note **1056** and follow its gift/key instruction. | Office wardrobe route and correct key become available. | slot, config |
| [ ] D7-S07 | `ep1014`/`ep1012` / Office route | Take Housekeeper's Diary **1053** and unlock the corner wardrobe. | Gun acquired; maids flee/vanish when confronted by armed Ken. | slot, day |
| [ ] D7-S08 | `ep1017`→`ep7001` / 1017→7001 | Reach Grand Hall and endure the frying-pan knockout and prison nightmare. | Fat woman, endless-zombie dream, awakening in bed, housekeeper revelation and final recollections play in order. | slot; ending capture |
| [ ] D7-S09 | `ep7001`…`ep7009` / 7001→7007 and cinematic maps | Watch through all ending transitions, credits/titles and return to menu. | No black-screen/cutscene hang; completion writes the intended config flags; extras remain available after process restart. | config |

### Salvation-only priest outfit

| Check / ID | Episode / map | Prerequisites and action | Expected result | Persistence |
|---|---|---|---|---|
| [ ] D7-SX01 | `ep1013`→`ep1018`→`ep1023` / 1013→1018→1023 | Use a profile with day-1 event **554**, day-2 sandbag intact, and the appropriate day-7 scene state; inspect the hallucinated wall writing and enter Church. | Central cabinet grants the priest extra; shipped `ep1023` sets event **998**. Completed profile exposes the corresponding new-game option. | slot, config, process restart |

## Day 7 — Reincarnation/Cycle (event 699 clear)

| Check / ID | Episode / map | Prerequisites and action | Expected item, flag, event, or unlock | Persistence |
|---|---|---|---|---|
| [ ] D7-C01 | `ep0`/`ep2008` / 2008 | Enter day 7 with 699 clear and inspect the desk. | Housekeeper's Business/document **1005** route begins with no day-1-style hallucination or knocking in the stated places. | slot |
| [ ] D7-C02 | `ep2009` / 2009 | Take the other fountain door and search the opposite door. | Housekeeper's Plan route/document **1008**; Sky Corridor is not inverted. | slot, config |
| [ ] D7-C03 | `ep2013` / 2013 | Take bedside Sedative **1** and attempt to descend. | Cleaning-solvent smell and blocked stairs force a return to the bedroom and the gas-mask objective. | slot |
| [ ] D7-C04 | `ep1012` / 1012 | Return to Study and search the bookshelf. | Makeshift Gas Mask Instructions/document **1055** lists towel, clean water, and soap. | slot, config |
| [ ] D7-C05 | `ep2010`→`ep2002` / 2010→2002 | Search fountain-room corner, then Reception/Sundries crate and far corner. | Towel **70**, Water Bottle **73**, and Soap **76** acquired. | slot |
| [ ] D7-C06 | `ep2009`/`ep2001` / fountain route | Use empty bottle 73 at the pool. | Bottle of Clean Water **74** acquired; world interaction accepts only the intended bottle/location. | slot |
| [ ] D7-C07 | inventory | Combine Soap 76 + Water 74, then Soapy Water 75 + Towel 70. | Directional recipes produce Soapy Water **75**, then Makeshift Gas Mask **71**, consuming the correct inputs. | slot |
| [ ] D7-C08 | `ep2001`→`ep2013` / 2001→2013 | Use/equip the mask and cross bedroom to 1F. | Gas no longer blocks the route; inventory and control state remain correct. | slot |
| [ ] D7-C09 | `ep1017` / 1017 | Reach Grand Hall front door and read Kate's Letter. | Ken remains trapped; renovation-company man arrives and breaks the door. Record the letter's actual pickup episode/document ID in the trace rather than assuming it is acquired in this room. | slot, config |
| [ ] D7-C10 | `ep7001`…`ep7009` / ending maps | Watch the reveal and ending sequence through return to menu. | Man is revealed as Kate's father/Bully; no cutscene hang; completed profile config and extras update correctly. | config |

### Cycle-only hospital-patient outfit

| Check / ID | Episode / map | Prerequisites and action | Expected result | Persistence |
|---|---|---|---|---|
| [ ] D7-CX01 | `ep2001` / 2001 | Use a Cycle profile with day-2/day-3 sandbag event **763** set; revisit the Tool Room approach. | Mysterious Key **77** appears and can be collected; intact-sandbag profile does not receive it. | slot |
| [ ] D7-CX02 | `ep2001`→`ep1012`→`ep1024` / 2001→1012→1024 | Take Mysterious Key 77 to the first room after Reading Room and open it. | Hospital-patient extra acquired; shipped `ep1024` sets event **999**; corresponding new-game option unlocks. | slot, config, process restart |

## Extras, failure branches, and final regression

| Check / ID | Scope | Action | Expected result | Persistence |
|---|---|---|---|---|
| [ ] ALL-01 | Every document/photo/model row acquired during the runs | Open Files and About, browse all unlocked entries, close/reopen, return to menu, restart process. | Correct title/body/image/model, no duplicates or cross-slot contamination; locked entries stay locked on a fresh profile. | config |
| [ ] ALL-02 | Both completed endings | Inspect new-game weapon/outfit selection. | Event 998/999-derived options appear only on the intended completed profiles; `newGameOptions` is set; original empty rank behavior remains empty. | config |
| [ ] ALL-03 | QTE encounters on days 2, 3, 5 and hide-and-seek/stealth branches | Exercise success, wrong input, timeout, death, and reload retry where applicable. | Correct outcome and script continuation; no indefinite cutscene, stuck input mask, or retained QTE UI. | slot |
| [ ] ALL-04 | Game over / restart / return to menu | Die in representative melee, ranged, QTE, stealth, and boss contexts; retry and then start a new game. | Ink/game-over and restart complete; new game clears scene progression without erasing intended persistent extras. | slot, config |
| [ ] ALL-05 | Orientation/handedness | Repeat representative movement, QTE, inventory, map and dialogue actions in both handedness modes and portrait/landscape presentation. | Picture remains upright and controls screen-relative; native simulation is unchanged. | config |
| [ ] ALL-06 | Statistics and secrets | Inspect item uses, kills, elapsed time, deaths, files and secrets before/after reload and ending. | Values match actual play and native secret-event table; no current-run counters leak into a new game. | slot, config |
| [ ] ALL-07 | Independent continuous rerun | Fresh config, new game through one ending without debug intervention, then targeted opposite-ending/extras branches. | Zero open P0/P1 issues for the completable gate; every content row has a result and evidence for the content gate. | all daily rows and config |

## Current result summary

- Human continuous new-game-to-ending completion: **not yet demonstrated by this ledger**.
- Day-1 main path: see the maintainer-observed baseline note near the top of this file; optional
  rooms and uncollected pickups remain unchecked.
- Days 2-7 main path: **not human-validated here**.
- Optional events, alternate outcomes and persistent extras: **not human-validated here**.
- Content gate: **open** until every row has a run/evidence result or a tracked reproducible defect
  and successful retest.
