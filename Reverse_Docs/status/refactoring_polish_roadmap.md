# 7 Days: Salvation — correctness, refactoring, and polish roadmap

**Covers:** remaining tasks, exits, gates, and execution order.
**Read when:** planning implementation, validation, refactoring, tooling, or optional polish.
**Read instead:** `parity/INDEX.md` for audit evidence; `human_validation.md` for current human state.

## Purpose

This roadmap covers the remaining human-validation, maintainability, developer-tooling, and optional
enhancement work. Native SDK and game-object API recovery and the scoped automated ARM revalidation
pass are complete; their results are recorded in the active inventories and parity scopes.

Current human blockers and retests are in `human_validation.md`; current audit dispositions and open
items are in `parity/INDEX.md`. Closure and whole-game parity claims follow `../conventions.md`.


Evidence authority, native fidelity, exclusions, safety differences, and the faithful configuration
follow `../conventions.md`.

## Implementation contract

Each task below is intended to fit one focused work session. A session should normally touch one
subsystem or a small set of related files, not an entire phase.

Every implementation session must leave behind:

1. A scoped evidence ledger mapping native addresses to portable functions, using the dispositions
   and unresolved-item policy in `../conventions.md`.
2. Directed tests whose expected values are derived from ARM or native data, not copied from current
   portable output. Existing exact hashes may only be changed after explaining the native evidence.
3. Real engine-frame coverage for behavioral changes, plus focused tests for branches that real
   content does not reach.
4. Corrected Ghidra names, prototypes, types, variables, comments, and tags where the investigation
   changes native understanding; save and read back the program.
5. Updates to the relevant active `Reverse_Docs` document, following the documentation-hygiene rule
   in `../conventions.md`.
6. Any needed session handoff in `../Archive/sessions/`; active parity rows retain only current
   behavior, tests, hypotheses, and the next blocking scenario.

Run the default CTest suite and the affected focused/sanitizer suites in every implementation
session. Run the complete matrix—default, core, STDIO logging, host trigonometry, WAR, ASan/UBSan,
applicable English-layout tests, and both Python suites—at every phase gate and after persistence,
arithmetic, renderer, or build-option changes. Build each variant separately, then run the independent
CTest suites concurrently; tests use isolated temporary/working directories. Current counts are a
baseline, not a target to preserve by deleting tests.

If a session uncovers too many divergences, stop at a coherent subsystem boundary and add a
follow-up session. Do not finish early with a superficial audit or mix broad cosmetic edits into a
correctness fix.

## Bug severity and completion gates

- **P0 — blocking:** crash, hang, softlock, impossible progression, unloadable required map/script,
  broken required interaction, or save corruption.
- **P1 — major:** wrong combat/QTE outcome, broken day/ending transition, missing required item,
  incorrect unlock persistence, or a workaround is required to continue.
- **P2 — nonblocking correctness:** wrong visual/audio presentation, minor state error, incorrect
  optional behavior, or misleading UI that does not prevent completion.
- **P3 — polish:** maintainability, diagnostics, optional quality-of-life work, and enhancements.

A phase is complete only when its gate is met:

- **Automated parity gate:** every reachable portable subsystem has a complete ledger, no unresolved
  P0/P1 divergence remains, and the full test matrix passes.
- **Completable gate:** a continuous human new-game-to-ending run succeeds without debug jumps or
  cheats, with save/load continuation checked on every day; zero open P0/P1 issues.
- **Content gate:** every walkthrough-listed extra event, unlock, alternate outcome, and persistent
  extra has a recorded successful result or a fixed/retested issue.
- **Refactor gate:** no behavior or serialized-byte change without separate native evidence; full
  matrix and representative human smoke scenarios pass.
- **Release-candidate gate:** all known P0/P1/P2 issues are fixed or explicitly accepted with
  evidence, documentation/Ghidra agree with source, and a final human regression run passes.

---

## Phase C — Human completability and content validation

Human play happens outside the LLM. Each session below consumes a bounded human test packet, fixes
its issues, adds regressions, and produces the next test packet. Debug jumps may isolate a scenario,
but cannot satisfy the continuous-run requirement.

### Human days 1–2: blocking-path validation

Test normal new-game progression, required interactions/combat/QTEs, doors, saves, and day
transitions. Start without cheats and record every divergence from expected walkthrough behavior.

Fix all P0/P1 findings before expanding scope. Add the smallest real-script regressions that
reproduce each fixed failure.

**Exit:** days 1–2 pass sequentially from a new game, including reload continuation, with no open
blocker.

### Human days 3–4: encounter and branch validation

Continue the same profile through days 3–4, emphasizing special encounters, QTE failure/success,
hiding, items, alternate script branches, and save/load before and after major encounters.

**Exit:** days 1–4 remain completable in one continuous profile; every fixed issue has an automated
regression.

### Human days 5–7 and endings

Complete days 5–7, boss/Lord encounters, game-over/restart checks, ending transitions,
credits/titles, and return to menu. Test intended failure branches separately from the successful
continuous run.

**Exit:** at least one new-game-to-ending run succeeds without debug intervention and all seven
daily save continuations pass under human control.

### Independent continuous completion rerun

Start from a fresh configuration and repeat the entire game without relying on prior debugging
state. Vary save/load points, menu returns, orientation, and at least one death/retry per relevant
encounter family. This run catches order-dependent flags and state leakage that isolated day tests
miss.

**Exit:** the completable gate passes on a clean profile with zero open P0/P1 issues.

### Walkthrough extras and unlocks: days 1–3

Execute every listed optional event, hidden interaction, document/model/photo unlock, alternate
choice, and missable item for days 1–3. Check both acquisition and persistence after save, reload,
day transition, and return to menu.

Update the content matrix with exact steps and evidence; if the walkthrough is ambiguous, record the
interpretation rather than silently dropping the entry.

**Exit:** every days-1–3 content-matrix row is passed or has a tracked, reproducible defect.

### Walkthrough extras and unlocks: days 4–7 and alternate outcomes

Cover remaining optional events, good/extra ending requirements, alternate QTE/combat outcomes,
extras-gallery availability, and fresh-versus-completed configuration behavior. Recheck earlier-day
prerequisites from a clean profile where required.

**Exit:** the content gate passes; no walkthrough-listed feature is supported only by a synthetic
command test.

### Nonblocking bug burn-down and final human regression

Group remaining P2 findings by rendering, audio, UI, and minor gameplay logic. Fix them with native
evidence and exact directed regressions; avoid unrelated refactoring. Then rerun the continuous
completion path and a focused all-content checklist affected by the fixes.

**Exit:** zero unreviewed P2 issues remain, full automated and human release-candidate gates pass,
and known accepted differences are explicitly documented.

---

## Phase E — Structural cleanup and type safety

Cleanup is behavior-preserving unless a separately documented native correction is required. Use
small mechanical commits/patches and exact regression fixtures; never combine a magic-number sweep
with a parity fix in the same change.

### Engine constants, limits, flags, and sentinels

Inventory magic numbers in core engine modules. Introduce named constants or scoped enums only where
semantics are native-confirmed: result codes, queue/bucket limits, texture/material flags, stream
sentinels, script opcodes, input keys, and special indices.

Give enums explicit underlying types where serialized or ABI-relevant. Keep native numeric values
visible in docs/tests and do not rename arbitrary literal-pool values without a consumer-backed
meaning.

**Exit:** the scoped engine surface has no unexplained repeated semantic literals and all default
state/frame/stream fixtures are unchanged.

### Scene, camera, player, and UI state enums

Replace integer modes with descriptive scoped enums for scene/loading/transition phases, eight
camera modes, 20 player states, GameUI/dialog modes, and presentation selections. Preserve switch
values and invalid-value behavior; add exhaustive-handling tests where native dispatch permits it.

Do not collapse distinct native states merely because their current implementations look similar.

**Exit:** state transitions read symbolically, serialized values are unchanged, and all
state-machine suites pass exactly.

### Enemy, trigger, command, and content constants

Name enemy AI/action states, variant IDs, pool capacities, trigger types, interaction modes, GameSI
command IDs, item/sound/animation indices, event-flag ranges, door special values, and gameplay
sentinels. Use table-driven command registration where it removes duplication without changing
dispatch behavior.

Special enemy properties belong in named per-class constants or typed configuration fields, not one
global collection of unrelated numbers.

**Exit:** game logic and dispatch tables are self-describing, with exact command/state/persistence
tests unchanged.

### Intent-revealing aliases and serialized-layout types

Add lightweight aliases where they clarify units and ownership, such as fixed-point values, angles,
item/enemy/sound/command IDs, native addresses, and frame counts. Prefer aliases over elaborate
strong-type machinery unless conversions are a demonstrated source of defects.

Define explicit serialized record types and field names separate from runtime objects. Add
size/offset assertions where layouts are native-contractual, while retaining checked stream IO
rather than raw structure reads.

**Exit:** public signatures communicate units and ID domains more clearly without ABI, save-byte, or
arithmetic changes.

### Resolve unknown, unused, reserved, and padding fields

For every remaining unknown/unused field, enumerate all native reads/writes, constructors, vtable
consumers, save/load code, and resource deserialization. Classify it as semantic state,
cached/transient state, reserved, padding/alignment, or genuinely indeterminate. Check shadowed
globals and adjacent-field overwrites before declaring padding.

Remove a portable field only when layout and serialization prove it is unnecessary; otherwise
rename/comment it conservatively. Update Ghidra structures and exact save fixtures.

**Exit:** every field has a consumer-backed disposition; no “padding” claim rests only on absence of
portable callers.

### Module ownership, deduplication, and large-file decomposition

Enforce the dependency direction `app → seven_days_game → soft3d → platform interfaces`, with no
reverse game dependency. Move generic algorithms out of game code and episode rules out of
engine/platform code only after native ownership is clear.

Deduplicate functions only when semantics, edge cases, and ownership match; preserve documented
original duplicate compiled bodies in the native inventory. Split oversized files such as
`GameSI.cpp`, `Units.cpp`, and `MaidBully.cpp` along existing subsystem boundaries without changing
symbols' behavior.

**Exit:** include/dependency checks pass, no duplicate portable implementation remains without
justification, and all tests and representative frames are unchanged.

### Configurable logical framebuffer and application presentation size

Centralize native 320×240 dimensions, strides, coordinates, projection aspect, UI placement, and
buffer allocation behind explicit constants. Add guarded compile-time width/height overrides with
320×240 defaults; audit every hardcoded coordinate to classify it as framebuffer-relative, native UI
data, world math, or an unrelated coincidental number.

Treat nonnative sizes as an experimental host variant, not pixel parity. Keep application window
scaling and post-processing separate from the engine's logical framebuffer. Add default exact-pixel
tests plus smoke/bounds tests for at least two nonnative sizes.

**Exit:** default output is byte/pixel identical, alternate sizes build and run without buffer
errors, and any content still inherently fixed to 320×240 is explicitly documented.

### Test hygiene and refactor completion gate

Replace fixed temporary filenames with unique per-test/per-run directories so independent tests and
build variants can run safely without collisions; retain serial execution only where a real shared
resource requires it. Add dependency/layer checks and warnings-as-errors for the reconstructed
targets where supported.

Re-run all variants, replay representative human scenarios, inspect generated artifacts, and compare
public API/save/hash baselines. Update build documentation for every new option.

**Exit:** the refactor gate passes, test isolation is demonstrated, and no generated
logs/saves/build products are added to source control.

---

## Phase F — Source comments, documentation, and Ghidra reconciliation

Comments are evidence summaries, not decompiler prose. Do not repeat what a line plainly does.
Document contracts, units, ownership, native quirks, non-obvious arithmetic, and uncertainty. Every
comment session must correct discrepancies found in source, docs, and Ghidra rather than choosing
one silently.

### Comment convention, copyright plates, and core modules

Define the project's Google-C++-style comment convention in `Reversed_Game/README.md` or a short
linked style section. Add module descriptions and the requested original provenance plate:

```cpp
// Copyright (c) 2006-2009, DingooGames. All rights reserved.
```

Keep reconstruction/authorship notices separate from the original copyright statement and do not
invent a new license. Apply the convention to base/common/IO/log/resource modules first. Document
public function purpose, arguments, returns/errors, ownership, and side effects in headers; comment
complex implementation decisions at the point of interest.

**Exit:** all scoped core files have consistent plates/module/API comments and no comment
contradicts current behavior.

### Math, formats, models, scripts, and stream comments

Document fixed-point formats/ranges/angle units, matrix order, overflow behavior, lookup tables,
file structures, sentinel/endian rules, SOJ/SAI/STX/SBP/SPL/SDT/SST layouts, and VM task/call
semantics. Include native addresses where they materially aid auditing, but keep long evidence
tables in `Reverse_Docs`.

**Exit:** public APIs and complex parser/VM paths have argument/usage contracts and precise native
quirks documented.

### Renderer, effects, audio, input, and generic UI comments

Document render queues/state selectors, clipping/depth/blending, scanline assumptions,
BSP/PVS/lightmaps, effect ownership, shader history/orientation, mixer voice rules, positional
audio, input transitions, SDT interpolation/blitter modes, and menu/configuration behavior.

**Exit:** every non-obvious algorithm has a concise explanation and each public method family has
complete argument/return/ownership comments.

### Scene, camera, player, and GameSI comments

Document scene/day/map lifecycle, update/render ordering, door transitions, camera
modes/restoration, player states and attack/QTE windows, and the GameSI context/dispatch contract.
For command handlers, explain argument meaning and special return/sentinel behavior without
duplicating the entire `../game/gamesi_matrix.md` table in source.

**Exit:** a maintainer can follow startup, ordinary gameplay, transition, and script dispatch from
source comments plus linked docs.

### Map units, triggers, enemies, and data-table comments

Comment interaction state machines, trigger persistence, Things/trap/stay-box behavior, common enemy
AI, every variant override, linked actors, and boss phases. Fully annotate large tables—especially
enemy constructor/configuration rows—with field name, type, units, valid range, sentinel, native
source, and per-row exceptions.

Use column-group comments or a typed schema instead of repeating an opaque legend on every row.
Confirm every claimed field meaning against consumers and Ghidra.

**Exit:** no major shipped table is a block of unexplained numbers and every special-enemy constant
has a native-backed explanation.

### Save, license, debug, platform, and application comments

Document every save section/tag/link and writer/reader asymmetry, license protocol/policy
distinctions, original debug-console behavior and opt-in safety additions, backend ownership, SDL
orientation/presentation, and command-line options.

Distinguish original behavior, portable hardening, test policy, and application-only enhancements
explicitly.

**Exit:** persistence/security-sensitive/platform code has complete contracts and no host-only
policy is described as native behavior.

### Documentation and Ghidra final reconciliation

Sweep all `Reverse_Docs`, root `README.md`, and `Reversed_Game/README.md`. Update stale
reconstruction-status and remaining-work statements. Reconcile counts, map totals, format statuses,
controls, options, test commands, known limits, and intentional differences. Move historical reports
to the archive and keep active documents focused on current facts.

In Ghidra, resolve inaccurate names/types/comments/tags/fields discovered during the roadmap, add
missing native evidence, save, and read back unsaved status. Produce a final gap list containing
only genuinely unverifiable or intentionally excluded items.

**Exit:** code, docs, tests, and Ghidra tell the same story; no stale completion claim or
undocumented known discrepancy remains.

---

## Phase G — Developer build and investigation tools

### Developer configuration and real logging/performance output

Add a default-off developer CMake configuration/preset that enables appropriate warnings/assertions,
STDIO logging, debug tooling, and test instrumentation without changing the faithful default. Add an
independent stderr logging sink for Linux, including checked UTF-16-to-UTF-8 conversion and
flush/error behavior; allow file, stderr, or both without reopening the file for every message in
developer mode.

Keep native `--show-fps` restoration separate from a new, working application performance overlay,
because the original helper's real-FPS field is not updated in this frame path. Expose the recovered
debug console through an explicit developer/runtime option rather than a normal-build cheat
shortcut.

**Exit:** default and developer builds both pass their suites, stderr output is readable and tested,
the console remains opt-in, and the real FPS/frame-time overlay is not confused with native
behavior.

### Interactive debugging and inspection controls

Replay capture, pause/frame advance, fast-forward, and tracing already exist; see
`../engine/replay_diagnostics.md`. Add the remaining screenshot/state dump, script/task inspection,
and optional collision/trigger/waypoint overlays. Reuse the native console for health/item/day/map
cheats; keep new inspection UI in the app layer where possible.

Any engine visualization hook must be compiled out or inert in faithful builds and must not mutate
simulation state. Test debug jumps during door transitions and resource teardown under ASan/UBSan.

**Exit:** a developer can inspect the state around a captured, reproducible failure from the same
build without changing normal gameplay behavior.

---

## Phase H — Optional remake/remaster polish

These are recommendations, not parity requirements. Implement only after the relevant
release-candidate gate. Default all enhancements off and label modified behavior in
UI/configuration. Prefer application post-processing, input mapping, and resource-provider hooks
over changes to simulation code.

### Emulator-style presentation filters and capture

Add an application-level post-processing chain after RGB565-to-XRGB conversion: nearest/bilinear
scaling, integer-preserving filters such as Scale2x where practical, optional scanlines/CRT-style
effects, aspect-correct scaling, and clean screenshot capture. Keep the original framebuffer
available for exact tests and debugging.

**Exit:** filters work in both orientations without modifying engine pixels, default presentation is
unchanged, and screenshots can be raw or filtered by choice.

### Modern controls and accessibility options

Add remappable keyboard/gamepad controls, configurable dead zones, pause behavior, and
application-level display options. Consider optional text-speed, QTE-assist, hold-versus-toggle, and
difficulty/accessibility aids only behind explicit non-parity settings; keep original 17 FPS
simulation and default controls intact.

**Exit:** all options round-trip separately from native save/config data, defaults match current
behavior, and assists clearly mark a modified gameplay session.

### Save/session management and player conveniences

Add application-level save-slot metadata previews, backup-before-overwrite, copy/delete with
confirmation, replay/screenshot association, and optional autosave/checkpoint policy. Never change
native slot bytes for these features; store host metadata separately.

**Exit:** malformed/host-metadata absence does not damage native saves, destructive actions are
confirmed, and original slots remain interoperable with the reconstruction.

### Modding and content-inspection hooks

Add an opt-in loose-file/resource-override provider or mount layer above SPK lookup, plus developer
viewers for models/animations, maps/entities, SDT tables, and SST tasks. Preserve archive fallback
and checked paths; do not modify archived original resources.

**Exit:** a content author can override a resource or inspect shipped content without rebuilding the
engine, while the default archive path and all fixture hashes remain unchanged.

---

## Execution order and review checkpoints

1. Prove continuous completability and walkthrough content through the human gates in Phase C. Use
   the completed parity ledgers and replay/coverage diagnostics for reproducible symptoms and retain
   resolved-path regressions.
2. Perform behavior-preserving structural cleanup in Phase E only against the strengthened
   regression suite.
3. Reconcile comments, active documentation, and Ghidra in Phase F; small documentation corrections
   also belong in every earlier change.
4. Add remaining developer tooling in Phase G after normal behavior is stable.
5. Treat Phase H as optional, individually selected polish rather than a parity requirement.

Do not mix categories: a correctness patch proves native behavior, a refactor proves unchanged
behavior, and an enhancement proves that the default remains faithful.
