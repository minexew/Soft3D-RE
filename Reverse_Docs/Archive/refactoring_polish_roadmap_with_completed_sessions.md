# 7 Days: Salvation — correctness, refactoring, and polish roadmap

## Purpose

This roadmap follows the completed stage-16 reconstruction. Its purpose is to turn the broad automated coverage into demonstrated gameplay correctness, complete the useful reusable Soft3D surface and remaining game-object APIs, make the source maintainable, and only then add developer and remake-oriented features.

The native SDK and game-object inventories are complete. The first-room blocker was fixed in `92e0cd7` and follow-up fixes through `d5e2fee5d`; the maintainer has completed day 1's main path under human control, but not all optional rooms/pickups or a continuous playthrough. The nearest correctness scenario is now the reproducible day-2 Bully appearance cutscene hang (D2-B001). Known graphics, persistence-format, map-2009 license-nag, and camera/control discrepancies remain open. A full human playthrough is not a substitute for auditing the portable implementation against ARM, and refactoring before that audit would make regressions difficult to attribute.

The faithful configuration remains the compatibility baseline:

- ARM disassembly/decompilation is the behavioral authority; shipped resources and walkthroughs provide scenarios and coverage evidence.
- Preserve native update order, fixed-point overflow/truncation, timing, resource lifetime, save bytes, and observable quirks unless a difference is explicitly documented as a portable safety fix.
- Default builds preserve 320×240 rendering, original lookup tables, release-like disabled logging, and the disabled native debug console.
- New behavior, cheats, assists, filters, and presentation changes must be opt-in and preferably live in the application or platform layer.
- Do not recover Symbian application/UI boilerplate, C++ runtime, vendor code, or platform services as reusable Soft3D APIs. Do not invent implementations for original empty methods or duplicate compiled bodies.

## Session contract

Each numbered item below is intended to fit one focused LLM session. A session should normally touch one subsystem or a small set of related files, not an entire phase.

Every implementation session must leave behind:

1. A scoped evidence ledger mapping native addresses to portable functions, with one disposition: **matches**, **corrected**, **original no-op**, **intentional portable safety difference**, or **unresolved**. No unresolved item may be hidden by a passing test.
2. Directed tests whose expected values are derived from ARM or native data, not copied from current portable output. Existing exact hashes may only be changed after explaining the native evidence.
3. Real engine-frame coverage for behavioral changes, plus focused tests for branches that real content does not reach.
4. Corrected Ghidra names, prototypes, types, variables, comments, and tags where the investigation changes native understanding; save and read back the program.
5. Updates to the relevant existing `Reverse_Docs` document. Historical stage-completion reports should receive a correction note rather than being rewritten as if the correction had always been known.
6. A short handoff in the relevant ledger: changed behavior, new regression tests, remaining hypotheses, and the next blocking scenario.

Run the default CTest suite and the affected focused/sanitizer suites in every implementation session. Run the complete serial matrix—default, core, STDIO logging, host trigonometry, WAR, ASan/UBSan, applicable English-layout tests, and both Python suites—at every phase gate and after persistence, arithmetic, renderer, or build-option changes. Current counts are a baseline, not a target to preserve by deleting tests.

If a session uncovers too many divergences, stop at a coherent subsystem boundary and add a follow-up session. Do not finish early with a superficial audit or mix broad cosmetic edits into a correctness fix.

## Bug severity and completion gates

- **P0 — blocking:** crash, hang, softlock, impossible progression, unloadable required map/script, broken required interaction, or save corruption.
- **P1 — major:** wrong combat/QTE outcome, broken day/ending transition, missing required item, incorrect unlock persistence, or a workaround is required to continue.
- **P2 — nonblocking correctness:** wrong visual/audio presentation, minor state error, incorrect optional behavior, or misleading UI that does not prevent completion.
- **P3 — polish:** maintainability, diagnostics, optional quality-of-life work, and enhancements.

A phase is complete only when its gate is met:

- **Automated parity gate:** every reachable portable subsystem has a complete ledger, no unresolved P0/P1 divergence remains, and the full test matrix passes.
- **Completable gate:** a continuous human new-game-to-ending run succeeds without debug jumps or cheats, with save/load continuation checked on every day; zero open P0/P1 issues.
- **Content gate:** every walkthrough-listed extra event, unlock, alternate outcome, and persistent extra has a recorded successful result or a fixed/retested issue.
- **Refactor gate:** no behavior or serialized-byte change without separate native evidence; full matrix and representative human smoke scenarios pass.
- **Release-candidate gate:** all known P0/P1/P2 issues are fixed or explicitly accepted with evidence, documentation/Ghidra agree with source, and a final human regression run passes.

---

## Phase A — Freeze evidence, observe, and unblock the critical path

### Session 01 — Freeze the baseline and build the validation ledgers

Create `Reverse_Docs/portable_parity_ledger.md` and `Reverse_Docs/human_validation.md`. Record the current source revision, build options, test results, first-room reproduction steps, and exact failure point. Build a walkthrough-derived content checklist with day, episode, map, prerequisites, expected items/flags/events/unlocks, and save-persistence expectations.

Define a common bug packet: severity, build/resource variant, save before the failure, input replay if available, frame number, episode/script command, map/unit IDs, screenshot/video, log, and native addresses implicated. Link the stage-16 audit and explicitly carry forward its limits: fixed frame budgets are not dynamic branch coverage or human completion evidence.

**Exit:** one deterministic first-room failure packet, a parity-ledger template covering all source subsystems, and a content matrix covering the whole walkthrough.

**Status:** Complete at `d5e2fee5d`, with the obsolete open-first-room requirement replaced by a resolved historical FR-001 packet and an active D2-B001 day-2 Bully blocker packet. `human_validation.md` freezes the build/resource baseline, maintainer-observed day-1 main-path completion, known discrepancies, common bug packet, daily continuation matrix, and whole-walkthrough/extras checklist. `portable_parity_ledger.md` covers every portable source subsystem, defines per-function dispositions, seeds the corrected first-room evidence, and routes all known open divergences. The fresh default suite passes 44/44; this does not close the recorded human-observed issues or the Phase-B parity gate.

### Phase A replay and coverage diagnostics — completed

Add an application-level input/event recording and replay facility with a build/version/resource
identifier, initial save or new-game state, frame-indexed engine keys, and deterministic
termination. Add opt-in tracing for frame, episode, map, script task/command ID, scene transition,
player state, and unit creation/destruction. Add dynamic script-command coverage alongside the
existing static host-call inventory.

Keep diagnostics out of the default frame path unless explicitly enabled. Use unique per-run output
paths. Add replay determinism tests and prove that recording disabled produces the same state/frame
results as the uninstrumented baseline. Do not add an ARM emulator dependency merely for tracing;
use static ARM comparison and portable traces first.

**Original exit target:** a future active blocker can be replayed from a small artifact, and the trace
identifies its last successful and first divergent script/scene/player/enemy operations. Resolved
blockers must retain their regressions rather than being recreated.

**Status: complete.** The SDL application implements reconstruction-only S3DM version 2 movies from
boot, new game, or a save. The stream embeds config/all save slots and sidecars, the resource size
and SHA-256, build/sync identity, the initial RNG state, exact pre-frame 49-byte input snapshots, and
seed records at both native clock-seeded reset sites. Recording is unbuffered and writes input before
the frame; clean end markers are distinguished from crash tails and malformed truncation.

Replay uses a unique, retained persistence directory and never redirects reads back to normal player
saves. Completion and F8 return manual control without stopping the engine. F6/F7 provide pause and
single-frame advance, Tab provides temporary fast-forward, and CLI options support initial pause and
fast-forward targets. Opt-in unbuffered tracing covers frame, scene/episode/map/transition, player,
script task/command/ordinal, unit add/remove, and dynamic coverage totals. See the active
`../engine/replay_diagnostics.md` for current behavior and format details.

**Session exit notes:**

- Native RNG evidence is `MyGameUnitMgr_ResetRandomSeed` `0x00043e38`, called by `Scene_LoadDay`
  `0x0002c3e0` and `GameEngine_LoadSaveSlot` `0x0007143c`; the LCG at `Random_Next` `0x0009a29c`
  already matched. Existing Ghidra names/comments were read and required no correction.
- A supplied QTE replay exposed host-timed SDL audio as an additional RNG dependency. Native QTE
  uses `Random_Next` without reseeding; the replay-only seed request came from a divergent restart.
  Version 2 therefore requires frame-driven logical audio, including under dummy/no-output mode,
  and rejects version 1 rather than guessing its unavailable audio timing history. Focused audio,
  movie, and mixed SDL/dummy-output replay tests passed; the follow-up default and ASan/UBSan suites
  each passed 46/46.
- `seven_days_movie` proves binary validation, crash-tail handling, new-game baseline/record/replay
  equality, save-anchored replay, and trace events. `seven_days_movie_smoke` proves actual CLI
  record/replay, clean termination/manual takeover, and host-save isolation. The fresh phase-gate
  matrix passed 46/46 default, 38/38 core, 46/46 STDIO, 46/46 host-math, 46/46 WAR, 46/46
  ASan/UBSan, 26/26 applicable English-layout tests (20 Chinese-archive-dependent tests excluded),
  and 6 SOJ plus 8 S3DTEX Python tests. A real X11/SDL input run also verified recording F8 with
  continued engine frames, initially paused replay, F7 stepping, replay F8 takeover, F6
  resume/pause, and held-Tab fast-forward.
- Remaining limitation: tracer availability is not a completed per-episode dynamic coverage audit.
  Exact unexecuted shipped conditionals remain UNVERIFIED. Movies are not arbitrary whole-process
  savestates or evidence of native equivalence. The next blocking scenario should be captured with
  a unique movie plus trace and compared against the relevant static script/scene evidence.

### Session 03 — Audit and fix the complete first-room critical path

Trace new-game startup through `ep0`, initial SBP loading, spawn, movement, collision, interaction, required triggers, and the exit transition. Compare every implicated portable branch and argument against ARM. Fix the root causes rather than special-casing the first room, and add one real end-to-end regression that starts a new game, performs the required interactions, and enters the next required state/map.

Check nearby paths likely to share the defect: input masks, trigger bounding tests, player state transitions, script command argument order, map/door finalization, and fixed-point coordinate conversions. Do not close this session merely because a debug map jump works.

**Exit:** a human can leave the first room through normal controls; the real engine-loop regression passes; all implicated native/portable functions have ledger entries.

**Status:** Complete. Commit `92e0cd7` resolved the reported map-2008 startup blocker, including BSP leaf/collision transcription errors and the timed-message manager pause, and added the real `ep0` ground-movement/item-1005 pickup regression. Follow-up fixes through `d5e2fee5d` corrected ground/slide behavior, script suspension, and the document 1005 → dialog 48 → dialog 72 → control sequence. The maintainer subsequently completed day 1's main path under normal human control. Scoped native/portable evidence is recorded under FR-01–FR-07 in `portable_parity_ledger.md`; optional rooms/pickups and continuous completion remain separate human-validation work.

---

## Phase B — Automated ARM revalidation of reachable portable logic

These sessions audit complete scoped implementations, not only functions exercised by current tests. Human smoke testing may run in parallel, but a full human validation claim waits for this phase's gate.

### Session 04 — Fixed-point scalar arithmetic and trigonometry

Audit all reachable operations in `Fixed.*`, including signed wrapping, shifts, division by zero, square root/inverse square root, sine/cosine/tangent tables, arc tangent/cosine, angle masks, and polynomial coefficients. Add directed boundary, overflow, negative, zero, and table-index fixtures calculated from ARM.

Separate reachable-parity work from recovery of additional unused SDK math in Phase D.

**Exit:** every current scalar fixed-point helper has native evidence and exhaustive practical boundary coverage; host-math remains an explicitly nonfaithful variant.

### Session 05 — Base IO, streams, archives, resources, and images

Audit `s3dBase`, narrow/wide IO, file and memory streams, SPK layouts, resource ownership/cache levels, SAU/WAR data ownership, STX/TGA loading, and error/sentinel behavior. Recheck malformed-input guards to ensure they do not change valid native behavior.

Include cache eviction, repeated map/day teardown, file truncation, endian details, path normalization, and English/Chinese archive differences.

**Exit:** all functions in this resource/IO scope are classified, exact stream/archive fixtures pass, and sanitizer runs show no lifetime or bounds errors.

### Session 06 — Engine lifecycle, input, timing, queues, and resource presentation

Audit engine construction/shutdown, new-game/menu transitions, 23-key state transitions/repeats, 17 FPS timing, update ordering, render queue capacities/order, viewport/orientation propagation, and dummy/SDL backend contracts. Distinguish original behavior from application conveniences.

Exercise suspend/resume/quit, return to menu, repeated new games, simultaneous keys, handedness changes, and queue boundaries through real frames.

**Exit:** lifecycle/input/queue behavior has complete ledger coverage and deterministic frame tests, with no concrete game rules introduced into `soft3d`.

### Session 07 — SST VM, task lifecycle, and GameSI marshalling

Audit `SimpleScript.*` and the generic portions of `GameSI.*`: typed values/references, conditions, nested bodies, calls, stack/local/global state, task scheduling, suspension, timers, `runTask`, shared words, reset, and sidecar interactions. For all 218 callback slots, verify native address, C++ signature, argument conversions, return value, context pointer, and error behavior; command-specific behavior is audited in its owning subsystem session.

Use the dynamic coverage from Session 02 to identify conditionals and tasks never reached by shipped fixed-frame runs. Add synthetic native-derived cases for those branches.

**Exit:** generic VM and all dispatch signatures are accounted for; static and dynamic coverage are reported separately; no silent unknown-command path remains.

### Session 08 — Scene, day/map loading, camera, doors, and presentation sequencing

Audit `Scene.*`, `CameraController.*`, menu-backdrop integration, day/episode selection, SBP finalization/fallback, spawn/direction, eight camera modes, SPL completion/projection, door transitions, fades/titles/game-over, environment/listener scheduling, and scene shader selection.

Test every transition with subsequent frames and repeated teardown, not just arrival at a target map. Pay particular attention to stale animation/resource references and camera/listener restoration.

**Exit:** all scene/camera functions are classified; every day/map/door mode has directed coverage and real transition frames.

### Session 09 — Generic units, physics, BSP collision, and paths

Audit `Units.*`, `StateMachine.hpp`, `BspCollision.cpp`, and relevant BSP queries. Verify message ordering, manager buckets, state-template enter/update/exit order, transforms, LOD, simple/slide movement, ground/shadow traces, leaf/brush tests, and path edge weights/sentinels.

Use synthetic boundary geometry plus real maps. Include zero-length movement, exact plane contact, path endpoints, disabled collision, and pooled-unit reuse.

**Exit:** all generic movement/collision/path behavior is native-checked and covered by state-exact tests through real unit updates.

### Session 10 — Map units and all interaction triggers

Audit `MapUnits.*` and `Triggers.*`: every Things variant, BspUnit, ElectricSaw, Trap, StayBox, all nine trigger classes, prompts/choices, item requirements, door state, hide/item/talk behavior, camera/light restoration, update pre-passes, enable/removal, and second-save fields.

Verify real SBP entity records as well as synthetic entry/exit and cancellation boundaries. Preserve confirmed original double updates and no-op methods.

**Exit:** every map-unit/trigger virtual and command consumer is classified; real maps and all interaction state machines pass end-to-end tests.

### Session 11 — Player, sword, and all player states

Audit `Player.*`, `PlayerStates.*`, and `Sword.*`: all 20 states and virtual slots, input/control masks, animation windows, melee/gun hit tests, hurt/death variants, QTE, hiding, FPS mode, pushing, inventory snapshots, and script commands.

Test transition chains and interruption at native frame boundaries, including simultaneous damage/QTE/door/trigger interactions. Use real assets and engine input for representative encounters.

**Exit:** every player/state/sword function has a ledger entry and transition-exact tests; no first-room workaround remains in player logic.

### Session 12 — Common enemy AI, pooling, perception, and combat

Audit `Enemy.*` common behavior and the corresponding manager pools: construction configuration, spawn/reset, hearing/sight, waypoints/stay boxes, attacks, damage/death, blood splats, rewards, nondeleting reuse, map spawning, and persistence extensions.

Include pool exhaustion, singleton selection, linked StayBoxes, repeated day preparation, and real map combat.

**Exit:** all common enemy/pool functions are native-classified before variant audits begin; common behavior is not used to explain away a variant override.

### Session 13 — Maid and Bully families

Audit every override in `MaidBully.*`, including resource tables, extra sounds/models, hit windows, FatMaid projectiles, Day3 charge/QTE/death, Day5 saw/charge/pickup/slam behavior, and corrected gun rewards.

Exercise each class in its real day/episode context and through subsequent save/load frames where applicable.

**Exit:** all seven classes have per-override evidence and encounter tests, with no inherited generic substitute.

### Session 14 — Worm, Ghost, Lamper, and Weed

Audit `SpecialEnemies.*`: random Worm colour/scale/speed and jump/landing/death, Ghost invisibility/immunity/Twist/proximity audio, Lamper point hits and one-hit death, and Weed perception/custom damage.

Check deterministic RNG injection without changing native random-call ordering, and exercise shipped encounters on their native maps.

**Exit:** every special-enemy override and random boundary has native-derived tests and real encounter coverage.

### Session 15 — Named enemies, Lord, and Boss

Audit `NamedEnemies.*`, `Lord.*`, and `Boss.*`: Victor phases, Sam blending, Prisoner idle/death/reward, Kate/Bully linkage, DarkKen region graph and dual guns, Lord's complete crystal/equipment/corpse sequence, and Boss action/delay/death behavior.

Cover cancellation, linked-actor removal, phase interruption, and final transitions, not just successful happy paths.

**Exit:** all seven classes and every linked encounter phase are classified and tested through real engine frames.

### Session 16 — Generic UI, menus, fonts, configuration, and extras storage

Audit `Font.*`, SDT dialogs/blitters, `MenuDialogs.*`, `GameUIDlg.*` generic behavior, `GameConfig.*`, and `GameContent.*`. Recheck text ranges/wrapping, key interpolation, clipping/scaling, sound setup, handedness, all menu paths, model/document/photo storage, and configuration/save-header separation.

Retain exact native pixels for the faithful configuration and preserve original no-op rank behavior.

**Exit:** generic UI/menu/configuration functions are fully classified; fresh and completed profiles round-trip without cross-contaminating slot state.

### Session 17 — Concrete GameUI, items, maps, statistics, and unlock progression

Audit `GameUiController.*` and game-facing item/resource tables: HUD/prompt/dialog/QTE rendering, nine-slot inventory, every item use/combination, files, map calibration/markers, about models, statistics, unlocks, and related GameSI commands.

Create one end-to-end test per walkthrough progression family: acquire → use/combine → world effect → save/reload → unlock/extra availability.

**Exit:** every item and unlock consumer has a native-backed result; all content-matrix prerequisites can be inspected and tested without relying only on screenshots.

### Session 18 — Full save/load and deterministic continuation

Audit `SaveGame.cpp`, generic archive state, every concrete unit extension, slot headers, script sidecars, reconstruction links, and second-save ordering. Verify all native writer/reader asymmetries and documented portable completion fixes separately.

For every day and representative encounter, test save → load → frames → second save, plus truncation at every section, invalid links/types, missing sidecars, and continued gameplay. Include unlock/config interactions and new-game reset after loading.

**Exit:** exact expected bytes are native-justified, every reconstruction family is covered, and no loaded state requires a debug repair to continue.

### Session 19 — Objects, models, animation, effects, and render-state ownership

Audit `Object*`, `Animation`, `Texture*`, `Renderer`, and `Effects`: model/material loading, streams/bones, transforms/bounds, animation interpolation/wrapping, texture lifetime, sorting/queues, lensflare/billboard/fake-shadow/gunfire, and resource teardown.

Use real animated SOJ/SAI/STX resources and exact frames at native animation boundaries.

**Exit:** all object/effect/render-state functions are classified, with no unexplained visual hash changes or stale cache ownership.

### Session 20 — Rasterizer, BSP rendering, and presentation shaders

Audit `Raster.*`, `BspRender.cpp`, `BspEffects.cpp`, `BasicShader.*`, and `PresentationShaders.*`: clipping, selectors, winding, depth, blending, lightmaps/styles/PVS, blood splats, orientation traversal, history buffers, and terminal states.

Add directed native-derived pixels for untested selectors/branches and arbitrary uncaptured real scenes identified during human smoke tests. Do not claim exhaustive pixel parity from hashes alone.

**Exit:** all scoped rendering functions are classified; every implemented selector/effect has a directed test and all known visual discrepancies have owners.

### Session 21 — Audio, license policy, and portable platform services

Audit audio decode/mixing/voices/fades/positional behavior and music/environment integration, then license DES/MD5/protocol/gates plus device/network/SMS/vibration backends. Keep these as two review tracks within the session and split it if either produces substantial corrections.

Verify final-word decoder boundaries, 16-voice stealing/mixing, authorization retry/cancel/timeout, default cracked-binary policy, explicit test-only offline policy, and unsupported host capabilities. Do not require live Symbian services for parity claims.

**Exit:** all remaining reachable portable functions are classified; the full validation matrix passes and the automated parity gate is reviewed for omissions.

---

## Phase C — Human completability and content validation

Human play happens outside the LLM. Each session below consumes a bounded human test packet, fixes its issues, adds regressions, and produces the next test packet. Debug jumps may isolate a scenario, but cannot satisfy the continuous-run requirement.

### Session 22 — Human days 1–2: blocking-path validation

Test normal new-game progression, required interactions/combat/QTEs, doors, saves, and day transitions. Start without cheats and record every divergence from expected walkthrough behavior.

Fix all P0/P1 findings before expanding scope. Add the smallest real-script regressions that reproduce each fixed failure.

**Exit:** days 1–2 pass sequentially from a new game, including reload continuation, with no open blocker.

### Session 23 — Human days 3–4: encounter and branch validation

Continue the same profile through days 3–4, emphasizing special encounters, QTE failure/success, hiding, items, alternate script branches, and save/load before and after major encounters.

**Exit:** days 1–4 remain completable in one continuous profile; every fixed issue has an automated regression.

### Session 24 — Human days 5–7 and endings

Complete days 5–7, boss/Lord encounters, game-over/restart checks, ending transitions, credits/titles, and return to menu. Test intended failure branches separately from the successful continuous run.

**Exit:** at least one new-game-to-ending run succeeds without debug intervention and all seven daily save continuations pass under human control.

### Session 25 — Independent continuous completion rerun

Start from a fresh configuration and repeat the entire game without relying on prior debugging state. Vary save/load points, menu returns, orientation, and at least one death/retry per relevant encounter family. This run catches order-dependent flags and state leakage that isolated day tests miss.

**Exit:** the completable gate passes on a clean profile with zero open P0/P1 issues.

### Session 26 — Walkthrough extras and unlocks: days 1–3

Execute every listed optional event, hidden interaction, document/model/photo unlock, alternate choice, and missable item for days 1–3. Check both acquisition and persistence after save, reload, day transition, and return to menu.

Update the content matrix with exact steps and evidence; if the walkthrough is ambiguous, record the interpretation rather than silently dropping the entry.

**Exit:** every days-1–3 content-matrix row is passed or has a tracked, reproducible defect.

### Session 27 — Walkthrough extras and unlocks: days 4–7 and alternate outcomes

Cover remaining optional events, good/extra ending requirements, alternate QTE/combat outcomes, extras-gallery availability, and fresh-versus-completed configuration behavior. Recheck earlier-day prerequisites from a clean profile where required.

**Exit:** the content gate passes; no walkthrough-listed feature is supported only by a synthetic command test.

### Session 28 — Nonblocking bug burn-down and final human regression

Group remaining P2 findings by rendering, audio, UI, and minor gameplay logic. Fix them with native evidence and exact directed regressions; avoid unrelated refactoring. Then rerun the continuous completion path and a focused all-content checklist affected by the fixes.

**Exit:** zero unreviewed P2 issues remain, full automated and human release-candidate gates pass, and known accepted differences are explicitly documented.

---

## Phase D — Useful Soft3D SDK completeness

“Full Soft3D” here means all useful reusable SDK facilities evidenced by the analyzed build, including uncalled methods—not runtime, Symbian shell, invented APIs, or arbitrary dead code. Existing tests and source names alone cannot identify the missing surface.

### Session 29 — Native-to-portable SDK inventory and exclusion audit

Create `Reverse_Docs/soft3d_sdk_inventory.md`. Crosswalk native functions, RTTI classes, and vtable slots against `src/soft3d`, including zero-caller functions. Classify each as implemented, missing useful API, original empty, duplicate compiled body, game-specific, platform-specific, runtime/vendor, data/false function, or intentionally omitted.

Use function bodies, RTTI, call patterns, and S2D lineage as clues; do not assume an S2D declaration exists in Soft3D without native evidence. Prioritize fixed-point operations and reusable utilities with clear semantics.

**Exit:** every candidate has an address, owner, native evidence, disposition, and planned test; no unnamed useful class/API remains unreviewed.

### Session 30 — Recover missing fixed-point scalar and vector APIs

Implement the inventory's confirmed missing scalar math, conversions, angles, Vec2/Vec3/Vec4 helpers, interpolation, and related utilities in their native ownership layer. Preserve exact wrapping, rounding, shift masks, sentinel behavior, and error results.

Add synthetic tests because these functions may have no current callers. Do not rewrite working call sites merely to advertise newly recovered APIs.

**Exit:** all confirmed useful scalar/vector candidates are implemented or explicitly excluded, with native-derived tests and saved Ghidra documentation.

### Session 31 — Recover missing matrix, geometry, camera, and path APIs

Recover confirmed unused matrix transforms/factories, projection/view helpers, bounds operations, Bezier degree/edit/bounds utilities, and camera-path/storage methods not already present. Keep native argument order and mutation semantics.

Test identity, composition order, singular/degenerate inputs, clipping/bounds, and exact fixed-point results.

**Exit:** the math/geometry/camera inventory is closed with useful APIs callable by external hosts through real tests.

**Status:** Complete. The evidence ledger is in `soft3d_sdk_inventory.md` and `soft3d_geometry.md`; recovered public APIs live in `Fixed.*`/`Geometry.*`, with directed coverage in `test_math.cpp` and `test_geometry.cpp`. Existing Bezier/SPL/camera-path storage required no additions. Native type/name corrections and broken allocating-clip exclusions are explicit. The complete default/core/STDIO/host-math/WAR/ASan-UBSan/applicable-English/Python validation matrix passes.

### Session 32 — Recover unused resource, model, texture, and renderer APIs

Audit and recover useful uncalled methods for resource/cache control, Object/material/animation manipulation, texture/image operations, render-state setup, and render submission. Avoid platform-specific scanline/runtime support and avoid merging intentionally duplicate native bodies.

Exercise each API through public headers and real or synthetic resources, including teardown and repeated calls.

**Exit:** no useful uncalled resource/model/renderer candidate remains as “unknown”; API ownership and lifetime are documented and tested.

**Status:** Complete. The evidence ledger is in `soft3d_sdk_inventory.md`, with subsystem details in `resource_parsing_api.md`, `symbian3rd_raster.md`, and `sbp_format.md`. Recovered public APIs comprise `TextureTarget` and standalone STX loading, `Renderer::RenderSprite`/`Raster::DrawScaled`, clipped 16/32-bit span fills, and owned 32-entry BSP dynamic lights. `test_sdk_resource.cpp` covers exact native-derived tiling, sprite pixels, clipping, light list topology, intensity, repeated calls, and teardown. The no-ID light correction and portable allocation/bounds/clipping guards are explicit. Ghidra structures, prototypes, comments, and tags were saved and read back. The complete default/core/STDIO/host-math/WAR/ASan-UBSan/applicable-English/Python validation matrix passes.

### Session 33 — Recover remaining streams, text, UI, audio, effects, and utility APIs

Process the remaining confirmed reusable candidates by family: streams/IO/formatting, font/string/dialog accessors, audio controls, renderable effects, memory diagnostics, and small utility methods. Skip a family with no candidates rather than inventing work.

**Exit:** every useful API has a consumer-style synthetic test and public declaration; original no-ops remain empty and documented.

**Status:** Complete. The evidence ledger is in `soft3d_sdk_inventory.md`, with subsystem details in `symbian3rd_input.md`, `symbian3rd_audio.md`, and `sdt_format.md`. Recovered public APIs comprise raw any-key reset and all six scans, `SoundInstance::Reset`, non-owning dialog links, the 20-entry element-template builder, dialog blend/current-visual state, source-to-target state-key/interpolated rendering helpers, and the complete `S3dPoint`/`ScreenRect` value surface. `test_sdk_utility.cpp` covers all key slots, reset/reuse, dialog capacity and deep copies, exact interpolation and rendered pixels, rectangle signs/inclusive edges/wrapping, and repeated calls. Native read-back corrected the inventory: sound ownership is preserved, and the SDT position helper reads key `y`/`width`. The original empty dialog hook remains empty.

### Session 34 — SDK completeness gate and external-consumer validation

Re-run the inventory against source and Ghidra. Build a small external-style consumer against `soft3d` without linking `seven_days_game`, proving include hygiene, ownership, and availability of the recovered unused APIs. Update `Reversed_Game/README.md` and the format/API docs without claiming support for another engine game solely from shared lineage.

**Exit:** all native candidates are dispositioned, all “missing useful” items are resolved, the full matrix passes, and the standalone engine consumer links and runs.

**Status:** Complete. The second native/source pass and evidence ledger are in `soft3d_sdk_inventory.md`. It recovered public `GetPow2`/`ConvPow2`, `RandomGenerator`, native `Qsort`, and `ConvertUtf16ToAscii`, corrected `FillMemory` parameter order, and documented the portable termination/index-safety differences. `test_sdk_consumer.cpp` links and runs against `soft3d` alone without SDL or game code. Ghidra types, prototypes, comments, ownership tags, save, and read-back are complete. The full default/core/STDIO/host-math/WAR/ASan-UBSan/applicable-English/Python validation matrix passes.

### Session 34A — Game-object API completeness

Use `Reverse_Docs/game_object_inventory.md` to recover game-owned methods and non-RTTI helpers excluded from the reusable Soft3D SDK. Complete the missing ControlMap/Input query, event, and gate APIs; player/camera wrappers and trigger lifecycle; and the distinct alternate DarkKen comparator. Resolve the PlayDlg point fields and `GameUI_GetDialogTemplate1Value3` from native field consumers before implementing them; leave unresolved reserved setters out.

Preserve native ActionUp behavior for primary-only and both-bindings-up cases, and cover it through real QTE frames. Do not move game policy into `soft3d` to share code, merge behaviorally distinct comparators, or give reserved fields invented semantics.

**Exit:** every game-object inventory row is implemented or explicitly excluded with evidence, focused input/player/camera/menu/enemy tests and real engine frames pass, and the full matrix passes.

**Status:** Complete. The second native/source pass dispositioned every inventory row and corrected ControlMap/BSP/FadeShader ownership, QTE primary binding, PlayDlg reserved point, GameUI inherited template storage, camera saved-state fields, Player bounds arithmetic, and PickTrigger link setters. Public recovery covers ControlMap queries/events/gates, player/camera wrappers and trigger lifecycle, FadeShader renderer binding, and the distinct DarkKen descending comparator. Orbit center/target/rotation/repetition and ActionUp primary-only behavior were corrected from ARM; reserved setters remain excluded. Directed tests and real QTE/gun/player frames pass. The complete serial matrix passes 44/44 default, STDIO, host-math, and WAR tests; 37/37 core and ASan/UBSan tests; 23/23 applicable English-layout tests with the same 14 Chinese-archive exclusions; and 6/6 SOJ plus 8/8 S3DTEX Python tests. Ghidra names, prototypes, comments, tags, and the same-size camera history layout were saved and read back with no unsaved changes. The evidence ledger is `game_object_inventory.md`.

---

## Phase E — Structural cleanup and type safety

Cleanup is behavior-preserving unless a separately documented native correction is required. Use small mechanical commits/patches and exact regression fixtures; never combine a magic-number sweep with a parity fix in the same change.

### Session 35 — Engine constants, limits, flags, and sentinels

Inventory magic numbers in core engine modules. Introduce named constants or scoped enums only where semantics are native-confirmed: result codes, queue/bucket limits, texture/material flags, stream sentinels, script opcodes, input keys, and special indices.

Give enums explicit underlying types where serialized or ABI-relevant. Keep native numeric values visible in docs/tests and do not rename arbitrary literal-pool values without a consumer-backed meaning.

**Exit:** the scoped engine surface has no unexplained repeated semantic literals and all default state/frame/stream fixtures are unchanged.

### Session 36 — Scene, camera, player, and UI state enums

Replace integer modes with descriptive scoped enums for scene/loading/transition phases, eight camera modes, 20 player states, GameUI/dialog modes, and presentation selections. Preserve switch values and invalid-value behavior; add exhaustive-handling tests where native dispatch permits it.

Do not collapse distinct native states merely because their current implementations look similar.

**Exit:** state transitions read symbolically, serialized values are unchanged, and all state-machine suites pass exactly.

### Session 37 — Enemy, trigger, command, and content constants

Name enemy AI/action states, variant IDs, pool capacities, trigger types, interaction modes, GameSI command IDs, item/sound/animation indices, event-flag ranges, door special values, and gameplay sentinels. Use table-driven command registration where it removes duplication without changing dispatch behavior.

Special enemy properties belong in named per-class constants or typed configuration fields, not one global collection of unrelated numbers.

**Exit:** game logic and dispatch tables are self-describing, with exact command/state/persistence tests unchanged.

### Session 38 — Intent-revealing aliases and serialized-layout types

Add lightweight aliases where they clarify units and ownership, such as fixed-point values, angles, item/enemy/sound/command IDs, native addresses, and frame counts. Prefer aliases over elaborate strong-type machinery unless conversions are a demonstrated source of defects.

Define explicit serialized record types and field names separate from runtime objects. Add size/offset assertions where layouts are native-contractual, while retaining checked stream IO rather than raw structure reads.

**Exit:** public signatures communicate units and ID domains more clearly without ABI, save-byte, or arithmetic changes.

### Session 39 — Resolve unknown, unused, reserved, and padding fields

For every remaining unknown/unused field, enumerate all native reads/writes, constructors, vtable consumers, save/load code, and resource deserialization. Classify it as semantic state, cached/transient state, reserved, padding/alignment, or genuinely indeterminate. Check shadowed globals and adjacent-field overwrites before declaring padding.

Remove a portable field only when layout and serialization prove it is unnecessary; otherwise rename/comment it conservatively. Update Ghidra structures and exact save fixtures.

**Exit:** every field has a consumer-backed disposition; no “padding” claim rests only on absence of portable callers.

### Session 40 — Module ownership, deduplication, and large-file decomposition

Enforce the dependency direction `app → seven_days_game → soft3d → platform interfaces`, with no reverse game dependency. Move generic algorithms out of game code and episode rules out of engine/platform code only after native ownership is clear.

Deduplicate functions only when semantics, edge cases, and ownership match; preserve documented original duplicate compiled bodies in the native inventory. Split oversized files such as `GameSI.cpp`, `Units.cpp`, and `MaidBully.cpp` along existing subsystem boundaries without changing symbols' behavior.

**Exit:** include/dependency checks pass, no duplicate portable implementation remains without justification, and all tests and representative frames are unchanged.

### Session 41 — Configurable logical framebuffer and application presentation size

Centralize native 320×240 dimensions, strides, coordinates, projection aspect, UI placement, and buffer allocation behind explicit constants. Add guarded compile-time width/height overrides with 320×240 defaults; audit every hardcoded coordinate to classify it as framebuffer-relative, native UI data, world math, or an unrelated coincidental number.

Treat nonnative sizes as an experimental host variant, not pixel parity. Keep application window scaling and post-processing separate from the engine's logical framebuffer. Add default exact-pixel tests plus smoke/bounds tests for at least two nonnative sizes.

**Exit:** default output is byte/pixel identical, alternate sizes build and run without buffer errors, and any content still inherently fixed to 320×240 is explicitly documented.

### Session 42 — Test hygiene and refactor completion gate

Replace fixed temporary filenames with unique per-test/per-run directories so independent tests and build variants can run safely without collisions; retain serial execution only where a real shared resource requires it. Add dependency/layer checks and warnings-as-errors for the reconstructed targets where supported.

Re-run all variants, replay representative human scenarios, inspect generated artifacts, and compare public API/save/hash baselines. Update build documentation for every new option.

**Exit:** the refactor gate passes, test isolation is demonstrated, and no generated logs/saves/build products are added to source control.

---

## Phase F — Source comments, documentation, and Ghidra reconciliation

Comments are evidence summaries, not decompiler prose. Do not repeat what a line plainly does. Document contracts, units, ownership, native quirks, non-obvious arithmetic, and uncertainty. Every comment session must correct discrepancies found in source, docs, and Ghidra rather than choosing one silently.

### Session 43 — Comment convention, copyright plates, and core modules

Define the project's Google-C++-style comment convention in `Reversed_Game/README.md` or a short linked style section. Add module descriptions and the requested original provenance plate:

```cpp
// Copyright (c) 2006-2009, DingooGames. All rights reserved.
```

Keep reconstruction/authorship notices separate from the original copyright statement and do not invent a new license. Apply the convention to base/common/IO/log/resource modules first. Document public function purpose, arguments, returns/errors, ownership, and side effects in headers; comment complex implementation decisions at the point of interest.

**Exit:** all scoped core files have consistent plates/module/API comments and no comment contradicts current behavior.

### Session 44 — Math, formats, models, scripts, and stream comments

Document fixed-point formats/ranges/angle units, matrix order, overflow behavior, lookup tables, file structures, sentinel/endian rules, SOJ/SAI/STX/SBP/SPL/SDT/SST layouts, and VM task/call semantics. Include native addresses where they materially aid auditing, but keep long evidence tables in `Reverse_Docs`.

**Exit:** public APIs and complex parser/VM paths have argument/usage contracts and precise native quirks documented.

### Session 45 — Renderer, effects, audio, input, and generic UI comments

Document render queues/state selectors, clipping/depth/blending, scanline assumptions, BSP/PVS/lightmaps, effect ownership, shader history/orientation, mixer voice rules, positional audio, input transitions, SDT interpolation/blitter modes, and menu/configuration behavior.

**Exit:** every non-obvious algorithm has a concise explanation and each public method family has complete argument/return/ownership comments.

### Session 46 — Scene, camera, player, and GameSI comments

Document scene/day/map lifecycle, update/render ordering, door transitions, camera modes/restoration, player states and attack/QTE windows, and the GameSI context/dispatch contract. For command handlers, explain argument meaning and special return/sentinel behavior without duplicating the entire `gamesi_matrix.md` table in source.

**Exit:** a maintainer can follow startup, ordinary gameplay, transition, and script dispatch from source comments plus linked docs.

### Session 47 — Map units, triggers, enemies, and data-table comments

Comment interaction state machines, trigger persistence, Things/trap/stay-box behavior, common enemy AI, every variant override, linked actors, and boss phases. Fully annotate large tables—especially enemy constructor/configuration rows—with field name, type, units, valid range, sentinel, native source, and per-row exceptions.

Use column-group comments or a typed schema instead of repeating an opaque legend on every row. Confirm every claimed field meaning against consumers and Ghidra.

**Exit:** no major shipped table is a block of unexplained numbers and every special-enemy constant has a native-backed explanation.

### Session 48 — Save, license, debug, platform, and application comments

Document every save section/tag/link and writer/reader asymmetry, license protocol/policy distinctions, original debug-console behavior and opt-in safety additions, backend ownership, SDL orientation/presentation, and command-line options.

Distinguish original behavior, portable hardening, test policy, and application-only enhancements explicitly.

**Exit:** persistence/security-sensitive/platform code has complete contracts and no host-only policy is described as native behavior.

### Session 49 — Documentation and Ghidra final reconciliation

Sweep all `Reverse_Docs`, root `README.md`, and `Reversed_Game/README.md`. The root README currently lags the reconstruction status; update it and all stale stage-14/remaining-work statements. Reconcile counts, map totals, format statuses, controls, options, test commands, known limits, and intentional differences. Preserve historical reports with dated correction notes where useful.

In Ghidra, resolve inaccurate names/types/comments/tags/fields discovered during the roadmap, add missing native evidence, save, and read back unsaved status. Produce a final gap list containing only genuinely unverifiable or intentionally excluded items.

**Exit:** code, docs, tests, and Ghidra tell the same story; no stale completion claim or undocumented known discrepancy remains.

---

## Phase G — Developer build and investigation tools

### Session 50 — Developer configuration and real logging/performance output

Add a default-off developer CMake configuration/preset that enables appropriate warnings/assertions, STDIO logging, debug tooling, and test instrumentation without changing the faithful default. Add an independent stderr logging sink for Linux, including checked UTF-16-to-UTF-8 conversion and flush/error behavior; allow file, stderr, or both without reopening the file for every message in developer mode.

Keep native `--show-fps` restoration separate from a new, working application performance overlay, because the original helper's real-FPS field is not updated in this frame path. Expose the recovered debug console through an explicit developer/runtime option rather than a normal-build cheat shortcut.

**Exit:** default and developer builds both pass their suites, stderr output is readable and tested, the console remains opt-in, and the real FPS/frame-time overlay is not confused with native behavior.

### Session 51 — Interactive debugging and inspection controls

Add developer-only pause, single-frame advance, speed control, screenshot/state dump, replay capture, script/task inspection, and optional collision/trigger/waypoint overlays. Reuse the native console for health/item/day/map cheats; keep new inspection UI in the app layer where possible.

Any engine visualization hook must be compiled out or inert in faithful builds and must not mutate simulation state. Test debug jumps during door transitions and resource teardown under ASan/UBSan.

**Exit:** a developer can capture, reproduce, pause, inspect, and resume a failure from the same build without changing normal gameplay behavior.

---

## Phase H — Optional remake/remaster polish

These are recommendations, not parity requirements. Implement only after the relevant release-candidate gate. Default all enhancements off and label modified behavior in UI/configuration. Prefer application post-processing, input mapping, and resource-provider hooks over changes to simulation code.

### Session 52 — Emulator-style presentation filters and capture

Add an application-level post-processing chain after RGB565-to-XRGB conversion: nearest/bilinear scaling, integer-preserving filters such as Scale2x where practical, optional scanlines/CRT-style effects, aspect-correct scaling, and clean screenshot capture. Keep the original framebuffer available for exact tests and debugging.

**Exit:** filters work in both orientations without modifying engine pixels, default presentation is unchanged, and screenshots can be raw or filtered by choice.

### Session 53 — Modern controls and accessibility options

Add remappable keyboard/gamepad controls, configurable dead zones, pause behavior, and application-level display options. Consider optional text-speed, QTE-assist, hold-versus-toggle, and difficulty/accessibility aids only behind explicit non-parity settings; keep original 17 FPS simulation and default controls intact.

**Exit:** all options round-trip separately from native save/config data, defaults match current behavior, and assists clearly mark a modified gameplay session.

### Session 54 — Save/session management and player conveniences

Add application-level save-slot metadata previews, backup-before-overwrite, copy/delete with confirmation, replay/screenshot association, and optional autosave/checkpoint policy. Never change native slot bytes for these features; store host metadata separately.

**Exit:** malformed/host-metadata absence does not damage native saves, destructive actions are confirmed, and original slots remain interoperable with the reconstruction.

### Session 55 — Modding and content-inspection hooks

Add an opt-in loose-file/resource-override provider or mount layer above SPK lookup, plus developer viewers for models/animations, maps/entities, SDT tables, and SST tasks. Preserve archive fallback and checked paths; do not modify archived original resources.

**Exit:** a content author can override a resource or inspect shipped content without rebuilding the engine, while the default archive path and all fixture hashes remain unchanged.

---

## Recommended execution order and review checkpoints

1. **Sessions 29–34 and 34A first:** close the useful uncalled Soft3D and game-object API surfaces before extensive revalidation, so newly recovered code is audited only once. This maintainer-directed ordering supersedes the original Phase-D placement; it does not waive any phase gate.
2. **Sessions 01–03 complete; D2-B001 next:** the ledgers are frozen and the first-room/day-1 main-path blocker is resolved. Use Session 02's diagnostics and a scoped Session-13-priority native audit to reproduce and fix the day-2 Bully cutscene hang before broad behavioral work. Known nonblocking discrepancies remain tracked in the ledgers.
3. **Sessions 04–21:** complete the ARM revalidation, including the APIs recovered in Phase D. Human exploratory reports may reprioritize a subsystem, but do not declare completion early.
4. **Sessions 22–28:** prove completability and all content with humans; fix nonblocking correctness issues before structural churn.
5. **Sessions 35–42:** perform behavior-preserving cleanup against the strengthened regression suite.
6. **Sessions 43–49:** comment and reconcile all artifacts; continue small documentation corrections in every earlier session as well.
7. **Sessions 50–51:** formalize the developer build after normal behavior is stable.
8. **Sessions 52–55:** choose optional polish individually; none is required for a faithful release.

The core roadmap ends at Session 51, with Sessions 52–55 optional. The most important scheduling rule is to avoid mixing categories: a correctness patch proves native behavior, a refactor proves unchanged behavior, and an enhancement proves that the default remains faithful.


---

# Status narratives preserved from the active roadmap

Historical snapshot before active-status compaction. Current status is in `../status/refactoring_polish_roadmap.md` and the active parity/human documents.

## Fixed-point scalar arithmetic and trigonometry

**Status:** P04-A/P04-B scoped audits are complete. Beyond the scalar corrections, six missing
RGB/RGBA color operations and five missing matrix operations were recovered; LookAt, inverse
transform, Project W, bounds construction/sentinels, Bezier extrapolation/Reset, and Camera high-bit
half-angle behavior were corrected. The full serial matrix passed: 44/44 default, 37/37 core, 44/44
STDIO, 44/44 host-math, 44/44 WAR, 37/37 ASan/UBSan, 23/23 applicable English-layout tests, and 6/6
SOJ plus 8/8 S3DTEX Python tests. Three imported-runtime branches remain explicitly unresolved and
bookmarked: two zero-divisor outcomes and malformed nonfinite/out-of-range SPL float conversion. No
human-observed issue is claimed closed; the broader camera symptom still requires human retest.

## Base IO, streams, archives, resources, and images

**Status:** P05-A through P05-E are complete. Native-mode parsing and one-shot append seeking,
high-bit octal arithmetic shifts, and empty output-stream append state were corrected. Differential
checks covered 6,642 formatter cases, 419 SAU inputs, 124 TGA images, and 12 complete SOJ/SAI/STX
parser cases, including real resources and archive bytes. The final serial matrix passed 44/44
default, 37/37 core, 44/44 STDIO, 44/44 host-math, 44/44 WAR, 37/37 ASan/UBSan, and 24/24
applicable English-layout tests; 13 Chinese-fixture suites were explicitly excluded. Python suites
passed 6/6 SOJ and 8/8 S3DTEX. No human-observed issue is claimed closed. Native English/WAR
behavior remains unclaimed without matching original binaries, and unsafe native malformed-input or
ownership edges remain explicitly listed in the parity ledger.

## Engine lifecycle, input, timing, queues, and resource presentation

**Status:** P06-A through P06-D are complete. Native queue selection/key polarity/Qsort ordering,
transition-state resets, SDL key-release identity, focus Suspend/Start and window lifetime, and
configuration-load call order were corrected. Native differentials covered 2,055 translations, 9,600
input events, 115,200 queries, and both presentation orientations over all 65,536 colors plus 320×240
frames. The serial matrix passed 44/44 default, 37/37 core, 44/44 STDIO, 44/44 host-math, 44/44 WAR,
37/37 ASan/UBSan, 24/24 applicable English-layout tests, and 6/6 SOJ plus 8/8 S3DTEX Python tests. A
real X11 focus-loss/refocus run passed. Zero-target-FPS imported division remains unresolved and
bookmarked at P06-A05; no human-observed issue is claimed closed.

## SST VM, task lifecycle, and GameSI marshalling

**Status:** P07-A/P07-B scoped audits are complete. Nested terminate/empty-body continuation,
independent entry/primary ordinals, called-function reference ownership, raw value storage, signed
bytes, 23 callback marshalling mismatches, camera warmup reset, and BSP fog-color storage were
corrected. All 218 callback signatures and context owners are classified, including original no-ops
and unknown-ID behavior. The serial matrix passed 44/44 default, 37/37 core, 44/44 STDIO, 44/44
host-math, 44/44 WAR, 37/37 ASan/UBSan, 24/24 applicable English-layout tests, and 6/6 SOJ plus 8/8
S3DTEX Python tests. Replay tracing and per-command dynamic coverage are now available, but exact
shipped conditional/task coverage remains UNVERIFIED until traces are compared with the static
inventory; synthetic dispatch coverage is reported separately. External signed
division-by-zero and malformed uninitialized-next behavior remain bookmarked. No human-observed
issue is claimed closed.

## Scene, day/map loading, camera, doors, and presentation sequencing

**Status:** P08-A/P08-B scoped audits are complete. Native corrections cover shared camera state,
all eight modes, path projection/multiply, trigger restore/input, target smoothing and direct-follow
rounding, scene reset/visibility ordering, fog-gated fades, manual and pickup UI preparation, and the
actual 10056 authorization door. Three Reset cases matched 18 fields and 108 controlled updates
matched native controller state exactly. The persistent native menu controller's arbitrary prior
state remains a P2 unresolved item, and other retail/demo/uncracked variants are unverified. The
maintainer confirmed the license and manual/pickup inventory corrections and can no longer reproduce
the camera aiming discrepancy after the target-smoothing correction. The late-fog symptom is reported
improved.
Full native persistence and generic UI internals stay with P18 and P16/P17. Native addresses, tests,
safety boundaries and fresh validation are recorded in `parity/INDEX.md`.

## Generic units, physics, BSP collision, and paths

**Status:** P09-A/P09-B scoped audits are complete. Native corrections cover retained removal links,
LOD/group transforms and reload state, visual command propagation, positional-sound reuse, stored-axis
yaw, signed destruction thresholds, navigation branch/bounds/arrival behavior, and light-sampler
arithmetic/returns. The later absolute nearest-node-bound correction resolves D2-B003 with maintainer
confirmation. The heavy-attack adjacent-stack read and one uncalled state-link helper remain explicitly
unresolved. The diagnostic native map-1004 harness is not a complete game emulation or human
playthrough. Fresh validation and exact native addresses are recorded in `parity/INDEX.md`.

## Map units and all interaction triggers

**Status:** P10-A through P10-C are complete at scoped source-family granularity. Five corrections
restore external-transform BspUnit submission, Pickup dialog/prompt state, Door enabled persistence,
Talk's native entry conditions, and command 225's raw 32-bit period conversion. The falsely labeled
Talk helper is actually a discarded bucket-zero lookup; the confirmed Talk pre-pass/double update
remains unchanged. A raw nonzero period whose low 16 bits are zero still has an unresolved native
zero-divisor outcome at `0x000ed69c`; no result was guessed. No observed Bully, graphics,
persistence, or camera symptom is declared closed by this session. Exact addresses, safety
boundaries, systemic sweeps and the fresh validation matrix are in `parity/INDEX.md`.

## Player, sword, and all player states

**Status:** P11's scoped instruction audit is complete at grouped-function granularity. All 20
states, Sword behavior, inventory/snapshots, and commands 114–148/255–257 were classified. Native
corrections cover combat/QTE selection, damage/reset/inventory ownership, material and special-
animation paths, Sword submission/resource handling, navigation, and wrapping arithmetic. The
weapon-4 heavy-attack callee still reads an indeterminate adjacent stack word at native call
`0x0003bea8`; its runtime value remains UNVERIFIED and was not guessed. This is not a human
playthrough or whole-game equivalence claim. D2-B001 was subsequently resolved by P12-A01. D2-B004
is code-corrected by the explicit first-person stabilization and awaits human retest alongside
D2-B005. Exact findings, systemic sweeps, and fresh validation are in `parity/INDEX.md`.

## Common enemy AI, pooling, perception, and combat

**Status:** P12's common enemy/pool scope is classified. Corrections include movement retargeting,
resource replacement, pooled state, sound dispatch, blood ordering, perception/route control,
death/rewards, map-1004 navigation, hide-dialog lifetime, pool placement/reuse, and unsigned delay
promotion. Imported zero-divisor results and appended-record initialization remain UNVERIFIED with
bookmarks. D2-B004's portable stabilization and D2-B005's host guard have directed regressions;
human retests remain pending. Concrete variant overrides remain
with P13–P15; detailed evidence and Ghidra readback are in `parity/INDEX.md`.

## Maid and Bully families

**Status:** P13 is complete at scoped class/override granularity. Nine native-backed corrections cover
FatMaid chase/projectiles, Day3 idle/damage/QTE/death, and Day5 saw animation/pickup/query state. Every
native vtable difference through `0xc4` is classified; the Day5 false `SetAnimation` duplicate was the
missing indexed override. Real resource identities, directed encounters, all shipped episodes and daily
save continuations pass in the default and ASan/UBSan suites (46/46 each); Python suites pass 6/6 SOJ
and 8/8 S3DTEX. No original-emulator encounter differential or new human issue closure is claimed.
Detailed addresses, safety boundaries, sweeps and saved Ghidra readback are in `parity/INDEX.md`.

## Worm, Ghost, Lamper, and Weed

**Status:** P14 is complete at scoped class/override granularity. All 46 native special-enemy
functions, four vtables through `0xc4`, constructor/destructor duplicates, and RNG ordering are
classified. Corrections cover common/Lamper spawn movement-trace ownership and common/Lamper
zero-extended attack-window limits; the Ghost constructor duplicate's Ghidra prototype was also
corrected. Exact RNG-state, native-map 1008/2001/1020/1053, and subsequent-frame regressions pass.
Default and ASan/UBSan suites pass 46/46 each; Python suites pass 6/6 SOJ and 8/8 S3DTEX. No
original-emulator encounter differential or human-observed issue closure is claimed. Detailed
addresses, safety boundaries, sweeps, coverage, and saved Ghidra readback are in
`parity/INDEX.md`.

## Named enemies, Lord, and Boss

**Status:** P15-A/P15-B are complete at scoped class/override granularity. All 107 native functions
and seven vtables are classified. Corrections cover Victor movement traces, DarkKen shadow ownership,
farthest-first region ordering/elevation, equipment intensity and taunt audio, Lord's attack limits,
haste/impulses, phase-3 loop, camera/render/sound ordering, and Boss wrapping arithmetic. Native
execution validates all 240 DarkKen region records. Default and ASan/UBSan suites pass 46/46 each;
Python suites pass 6/6 SOJ and 8/8 S3DTEX. Boss's shifted zero divisor and coincident perception
tracing remain explicitly unresolved and bookmarked. No original-emulator encounter differential or
human-observed issue closure is claimed. Exact addresses, sweeps, coverage, and saved Ghidra readback
are in `parity/INDEX.md`.

## Generic UI, menus, fonts, configuration, and extras storage

**Status:** P16-A/P16-B remain in progress at whole-function granularity. Instruction-checked
corrections now cover the seven dialog vtables, 50 scoped duplicate pairs, generic field/text/blit
behavior, health overlays, Files selection/input, control defaults, Main/About/Help/Play/Load/Option
paths, model/document/photo navigation and storage, map projection/close, inventory/action/
combination behavior, save-menu ordering, and menu guards. Native DES and the registration-record
layout are established. Fresh validation passes 46/46 default, 38/38 core, and 46/46 each for
STDIO/host-math/WAR; ASan with non-halting UBSan diagnostics also passes 46/46. Python passes 6/6
SOJ plus 8/8 S3DTEX. This is not a fully green matrix: English lacks a matching 32-byte-path archive,
and strict UBSan stops on pre-existing unrelated camera/BSP/file-pack undefined behavior. Original-
runtime differentials and human UI closure are not claimed. Day-2+ registration remains unresolved
because the two external phone-identity buffers and real record are unavailable; Play's unproduced
`+0x278` gate and unlisted large-dispatcher branches also remain open. Exact entries, saved Ghidra
readback, and residual actions are in `parity/INDEX.md`.


---

# Final Phase B active-roadmap snapshot

Phase B is complete. The original tasks and exits are preserved above; these status paragraphs capture
the active roadmap immediately before the completed phase was removed and were not already represented
in the earlier status snapshot. Current rows and unresolved items remain in
`../status/parity/INDEX.md`.

## Concrete GameUI, items, maps, statistics, and unlock progression

**Status:** P17 is complete at scoped function/table granularity; see
[P17](../status/parity/P17.md). Corrections cover QTE/reset state, direct HUD entry, document/photo
indices, animation slots, map availability, projection/marker/floor behavior, and statistics. All six
combination families have bidirectional save/reload/unlock coverage. The full matrix passes, with no
unresolved P0/P1 row in this scope.

## Full save/load and deterministic continuation

**Status:** P18 is complete at scoped persistence granularity; see
[P18](../status/parity/P18.md). The live health-pack/item-runtime alias correction, all 17 enemy
reconstruction types, section-derived scene and sidecar truncation, fresh-process continuation,
all-day deterministic post-frame second saves, and load-then-new-game reset pass. Native writer/reader
asymmetries and portable completion choices remain explicit; human original-save interchange and
continuous completion are still separate gates.

## Objects, models, animation, effects, and render-state ownership

**Status:** P19-A through P19-C are complete at grouped-function granularity; see
[P19](../status/parity/P19.md). Its 37 rows classify 15 corrections, 10 matches and 12 explicit
portable safety differences. The shifted-zero-divisor dependency remains at canonical
[P04-S15](../status/parity/P04.md#p04-s15); concrete human graphics differences and P20
scanline/BSP/presentation coverage remain separately owned.

## Rasterizer, BSP rendering, and presentation shaders

**Status:** P20-A through P20-C are complete at grouped-function granularity; see
[P20](../status/parity/P20.md). Its 26 rows classify seven corrections, nine matches, seven
intentional safety differences and three unresolved items. All 100 scanline selectors and all six
presentation effects have directed native-derived coverage. P20-B08 dynamic-light caches, P20-B09
fog's fifth plane and P20-C08 zero-count fade remain open with native-harness actions; the frame-181
lamp discrepancy remains separately owned.

## Audio, license policy, and portable platform services

**Status:** P21-A through P21-C are complete at grouped-function granularity; see
[P21](../status/parity/P21.md). Its 32 rows classify seven corrections, 16 matches, seven intentional
host/safety differences and two unresolved items. The full matrix passes. P21-A13 extreme-distance
normalization and P21-B11 original-device registration interchange remain open; P16-A/P16-B and
earlier-scope open rows remain separate, so this does not close the overall automated parity gate.

The final Session 19–21 handoffs are preserved in
`sessions/portable_parity_ledger_revalidation_closeout.md`.
