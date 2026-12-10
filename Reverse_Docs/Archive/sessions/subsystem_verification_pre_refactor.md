# Subsystem verification sections before compaction

Historical snapshots; current facts and verification links remain in the named active documents.

# engine/gameengine_api.md — Portable reconstruction and tests

## Portable reconstruction and tests

`Reversed_Game/src/soft3d/` implements the engine lifecycle, input/timing, resource and stream
infrastructure, renderer/rasterizer, BSP/SPL, models/animation, effects, fonts/strings, SDT
dialogs/menu flow, SST VM, generic units, and audio. `SceneHost`, `GameplayHooks`, and
`ScriptInterface` are the reusable boundaries; the application installs concrete `game::Scene` and
`game::GameSI` implementations from `seven_days_game`.

Focused tests cover queue capacity/order, exact framebuffer conversion, real engine-to-dummy-video
frames, model rasterization and animation, real/synthetic maps, camera paths, fonts, every
dialog/blitter family, menu/configuration flows, scripts, units, input, and audio. Integration tests
exercise shipped episodes/maps and concrete gameplay through real engine frames. Exact counts and
historical milestone results are intentionally not duplicated here; use the current CTest suite for
verification.

The portable renderer implements the recovered sequential/indexed/secondary-stream entry points,
clipping, winding, affine attribute deltas, lighting, blending, texture offsets/wrapping, detail
alpha, and depth/specialized scanline behavior. `test_raster.cpp` supplies directed exact-pixel
coverage. SOJ UVs are affine; the separate BSP lightmap path is perspective-correct. See
`symbian3rd_raster.md` for the complete recovered behavior, `../formats/soft3d_models_animations.md`
for format details, and `symbian3rd_video.md` for platform video.

# engine/replay_diagnostics.md — Source ownership and verification

## Source ownership and verification

The binary codec is SDL-independent in `Reversed_Game/src/app/Movie.*`. SDL orchestration and host
controls live in `Application.*` and `main.cpp`; text output lives in `Trace.*`. The narrow engine
additions are input snapshots, an optional seed source, an optional limiter bypass, a
null-by-default `TraceSink`, and the opt-in frame-driven audio policy. Script and manager
instrumentation emits only when that sink is installed.

`seven_days_movie` checks the binary contract, malformed/truncated streams, SHA-256, input state,
real new-game and save-anchored replay, and baseline/record/replay fingerprints over presented
pixels, scene/player state, input, positions, and RNG state. It also rejects version 1 and a version
2 header without frame-driven audio. `seven_days_movie_smoke` exercises the executable's
record/replay/termination path, persistence isolation, and an SDL-audio recording replayed with
dummy output. The audio suite checks exact frame-paced sample totals, completion, and pause/resume;
the input suite checks limiter bypass and re-enablement.

# engine/resource_parsing_api.md — Reconstruction and verification

## Reconstruction and verification

Portable sources are under `Reversed_Game/src/soft3d/`: `Resource.*`, `AudioData.*`, `Texture.*`,
`TextureRes.*`, `ObjectRes.*`, and `Animation.*`. Tests in `tests/test_s3dresmanager.cpp` use
synthetic data to verify field conversions and real archive entries:

- `.\\audio\\7DaysPiano03.sau`
- `.\\common\\aj_zhiwu_a.stx`
- `.\\common\\cg_bully_tuomao_a.soj`
- `.\\common\\cg_bully_cc_aa.sai`

The real SAI asset was essential in confirming the 32-bit track-count slot. All four real resources
load successfully in the reconstruction.

# engine/soft3d_geometry.md — Verification

## Verification

`test_math.cpp` checks exact determinant/inverse entries, singular behavior, identity and
composition order, full and alias-dependent 3x3 transposes, unit/general quaternion matrices, both
look-at conventions and the signed fallback, every rotation/factory family, all projection/sign
variants, zero spans, odd viewport dimensions, reflection/projection construction, contiguous-row
inverse transforms, Project's initial zero W, deliberate non-round-tripping affine examples, and a
directed perspective projection.

`test_geometry.cpp` checks direct/reversed bounds storage, exact invalid sentinels,
inclusive/touching comparisons, center rounding and segment hits, plane/ray thresholds and optional
outputs, behind/parallel rays, the nested-root and slide quirks, each frustum plane and boundary,
every dominant plane-quad axis, deep/reversed ownership, allocation reuse,
winding/area/bounds/center, empty/degenerate clouds, repeated optimization, all classifications,
exact clip order and inside/outside/on-plane results, and every validation result 0 through 6.

# engine/symbian3rd_effects.md — Verification

## Verification

`test_effects.cpp` covers:

- exact sine/cosine, arctangent, and camera-roll values;
- texture extended-palette cleanup, type preservation, and allocation size;
- Lensflare exact additive pixels, placement, element lifetime, and depth rejection;
- billboard capacity, placement, and back-face rejection;
- shadow vertex layout, orientation, exact flat-color pixels, and scaling;
- GunFire UV layout, exact textured pixels, and two-frame countdown;
- Object animation pause/direction/loop state and exact palette composition;
- real `cg_bully_tuomao_a` SOJ loading/materials/rendering and `cg_bully_cc_aa` SAI playback through
  `Object`.

`test_raster.cpp` additionally covers an offscreen triangle spanning negative X, oversized X, and
out-of-range Y. The normal and sanitizer CTest suites and standalone SOJ converter suite cover this
area.

# engine/symbian3rd_image.md — Portable reconstruction and verification

## Portable reconstruction and verification

`Reversed_Game/src/soft3d/s3dImageLoader.*` implements the class, engine propagation, file entry
point, parser, and `ImageInfo::Free`. `ParseTga` exposes the memory parser for directed tests while
`LoadTGA` exercises the real `s3dIO` file path.

Unlike ARM, the reconstruction validates headers, dimensions, multiplication, packet lengths, and
source bounds, rejects zero-sized images and packets that exceed the declared pixel count, and
releases temporary/output storage on errors. These are memory-safety differences for malformed
inputs, not changes to valid decoding. Palette/color-mapped, grayscale, 15/16-bit, and origin-aware
variants remain unsupported because the original function rejects or does not implement them.

`tests/test_image.cpp` covers 24-bit vertical flipping and channel conversion, ID skipping, 32-bit
RLE across rows, mixed raw/repeated packet rules, actual file loading, missing files, unsupported
formats, truncation, and oversized packets. The full CTest and sanitizer suites exercise the
ownership and bounds behavior.

# engine/symbian3rd_io.md — Verification

## Verification

`Reversed_Game/tests/test_s3dio.cpp` is separate from the FilePak and logger tests. It covers:

- raw writes and reads;
- element reads, seek, and tell;
- reopening;
- `Printf` and `VPrintf`, including empty-output status;
- every recovered conversion family;
- prefixes, padding, truncation, precision, uppercase hexadecimal, and zero-value behavior.

The complete suite passes in both the default null-logging and `SOFT3D_LOG_BACKEND=STDIO`
configurations.

# engine/symbian3rd_raster.md — Portable verification

## Portable verification

`test_raster.cpp` checks exact span coverage, directed top- and bottom-plane clipping pixels,
post-sort winding for a positive-area flat-bottom triangle, original-triangle winding/culling,
near/far rejection, sequential/indexed/secondary-stream entry points, list/strip/fan topology,
reciprocal-depth packing, independent depth test/write behavior, signed optimized loops, all four
ordinary blend levels, texture wrapping and offsets, mode-3 UV generation, color keys, palette
lighting, detail alpha, the selected state matrix, and the negated global-light sign.
`test_sdk_resource.cpp` adds the public-consumer fixtures described above. Ordinary synthetic
projection fixtures use depth 3.0 so they do not accidentally collapse through the original
depth-2.0 reciprocal overflow. `test_effects.cpp` verifies the final direct-axis-column layout,
fourth-row palette depth, single-shift matrix/vector accumulation, normal versus secondary-stream
palette parity, the real lamp's five surfaces and intentional insect geometry, and portable
regression hashes `0xc6cfa92b` at time 0 and `0xe82e7658` at time 1200. `test_spl.cpp` checks both
the unprojected view and combined view-projection matrices. `test_bsprender.cpp` checks the exact
ARM matrix layout for all five serialized lamp instances. Fixed division uses multiplication by
`0x10000` rather than an undefined negative left shift while retaining the same quotient.

The supplied lossy `SymbianMenuFrames` sequence was compared visually without hashing it. The
corrected pipeline improves several views, but frame 181 still has a visible lamp-size/height
mismatch. Full pixel parity is therefore **not yet established**, despite the ARM-confirmed matrix
rules above.

# engine/symbian3rd_shaders.md — Portable verification

## Portable verification

`test_shaders.cpp` checks both orientations, inactive/initial/intermediate/terminal states, exact
packed arithmetic, Fade completion and renderer deselection, both Gray keys versus Fade's single
key, MotionBlur reset/history reuse/saturation, Ink threshold polarity/modes/history
alternation/engine hooks, Blind's 16-bit addressing and channel wrapping, and Twist's multi-frame
bounce/clamping.

The normal suite has 22 passing CTest tests, including the SDL application smoke tests. The
SDL-independent AddressSanitizer/UndefinedBehaviorSanitizer suite has 16 passing tests. Existing
real-resource BSP/SPL/menu/SOJ frames remain unchanged.

# engine/symbian3rd_streams.md — Reconstruction and verification

## Reconstruction and verification

`Reversed_Game/src/soft3d/Stream.*` implements all seven classes and vector/fixed helpers. `Units.*`
implements the generic state slots, `SimpleScript.*` implements archive sizing and file round trips,
`s3dIO.*` adds narrow overloads and shared widening, and `platform/linux/Memory.cpp`,
`platform/windows/Memory.cpp`, and `s3dMemory.hpp` implement RAM queries. The SDL app no longer
duplicates that widening logic. The game layer adds a sticky portable read-error query for checked
scene reconstruction without changing native size/cursor semantics.

`tests/test_stream.cpp` checks exact typed bytes, sentinel and EOF behavior, seeking,
growth/copying, file flush/reopen/truncation/error paths, narrow IO, RAM diagnostics, `GameUnit` and
empty/real `VisUnit` state, lifecycle persistence, quit, and fresh-engine restoration. The real
fixture uses `cg_bully_tuomao_a` and `cg_bully_cc_aa`. `tests/test_script.cpp` checks real SST
archive round trips, exact second serialization, typed globals/locals, shared words and task state,
and truncated/missing archives.

# engine/symbian3rd_units.md — Verification

## Verification

The unit suite uses synthetic message receivers, manager units, state chains, a six-plane solid
brush, physics units, and creature helpers. It checks virtual dispatch, message capacity, all three
query types, bucket ownership/removal, update ordering, transition order, swept collision and solid
flags, movement, destruction, hearing, and navigation.

Real-resource tests load `menu.sbp` without an episode and exercise leaf/point/swept queries, and
load `cg_bully_tuomao_a` twice through `VisUnit`, materials, transforms, direction, shadow creation,
and submission.

# formats/filepak_api.md — C++ reconstruction and verification

## C++ reconstruction and verification

The reconstructed classes live in `Reversed_Game/src/soft3d/`: `s3dBase.*`, `s3dIO.*`, `s3dLog.*`,
and `s3dFilePak.*`. The shared host file counterpart is in `Reversed_Game/src/platform/File.*`; it
accepts the original UTF-16-style path/mode arguments. Linux converts them bytewise and maps
backslashes to POSIX separators, while Windows uses wide stdio directly.

`Reversed_Game/tests/test_s3dfilepak.cpp` covers construction, open failures, selection,
case-sensitive lookup, seeking/clamping, telling, reading, closing/reopening, both storage modes,
selected layout constants/synthetic archive sizes, and the intentional boundary overread. The
default build also reads the real 3,322-entry `Reversed_Game/src/resources/res.spk` in both modes.
Build and run with:

```sh
cmake -S Reversed_Game -B Reversed_Game/build
cmake --build Reversed_Game/build --parallel
ctest --test-dir Reversed_Game/build --output-on-failure
```

The reconstructed archive is also the SAU resource source in the audio path documented by
`../engine/symbian3rd_audio.md`; `../engine/symbian3rd_video.md` covers the corresponding
software-rendering and presentation paths.

# formats/s3dsty_format.md — Reconstruction status

## Reconstruction status

The container, runtime ownership, update cadence, and lightmap consumer are implemented.
`Reversed_Game/tests/test_bsprender.cpp` validates the real records, disabled styles, a complete
20-frame cycle, lightmap output, and a real menu frame through dummy video. The full CTest suite and
sanitizer verification pass.

# formats/sbn_format.md — Portable implementation and verification

## Portable implementation and verification

`Reversed_Game/src/soft3d/Font.*` implements the recovered parsing and drawing. The native base
loader reports Boolean success; portable `StringManager::LoadBaseFont` is a checked `result`-status
adapter with input-size validation, not a claim that the host enum is the native ABI. Archive and
standalone-file loading share `StringManager::ParseSbnFont`, so the uncalled file path cannot drift
into a simplified parser. `tests/test_font.cpp` validates both real SBN resources, capacity-filled
blank codes, and `LoadSbnFontFromFile` with the actual 581-string `system.sbn`, and checks glyph
drawing, wrapping, anchoring, and ranged text.

# formats/sbp_format.md — Portable verification

## Portable verification

`Reversed_Game/tests/test_bsp.cpp` covers:

- the real `menu.sbp` directly from `res.spk`, reaching 100 in exactly 26 calls;
- all real chunk counts, 421 vertices, 718 edges, 316 faces, 281 textures, five animated models, six
  factory-created entities, 178 leaves, 176 nodes, and the 378-byte PVS;
- exact fixed-point, vertex-light, model-transform, and first-face lightmap calculations;
- entity-factory lifetime, cleanup, malformed record sizes, out-of-file chunks, bad versions,
  invalid indices, and missing factories;
- the original acceptance of arbitrary magic with a valid version.

Running `Tools/sbp.py` on the real map exports the same 421 vertices and 316 polygons used by the
portable checks.

`Reversed_Game/tests/test_game_scene.cpp` adds the concrete scene/factory path: real `day1/2008.sbp`
through the concrete scene and factory, nine camera triggers and two light triggers, the six
type-102 words, null non-renderable records, real `day2`→`day1` fallback for map 1001, finalization,
repeated unload/reload, and dummy/SDL frame-loop integration. The scene test also passes under
ASan+UBSan after restoring native `ClearBucket(..., true)` destruction before `ResetBuckets`.

`Reversed_Game/tests/test_bsprender.cpp` adds BSP rendering coverage:

- a one-face fixture verifies PVS selection, all 256 generated lightmap pixels, RGB565 value 31 from
  the correct palette byte address, nonzero packed depth, and the triangular coverage caused by
  face-edge index zero selecting the second vertex;
- an overlapping two-face fixture verifies that reciprocal depth keeps the nearer black face in
  front regardless of submission order;
- directed fixtures reject a node-owned face that has no current leaf mark and reject a PVS-visible
  node whose bounds are entirely outside the perspective frustum;
- an exact no-texinfo rectangle at the native half-pixel clamp limits covers every pixel in the
  320×240 target, including all four edges; the real startup test additionally requires complete
  top-row and nonzero left-column depth coverage;
- exact map-model checks cover every axis-matrix element and translation for all five lamps,
  including the non-axis-aligned orientations and serialized position/Z/X/Y order;
- the real S3DSTY resource verifies allocation sizes, exact sequences, disabled styles, and a
  complete 20-frame wrap;
- the real menu uses camera `(-66,-22,-43)` in cluster 18, decompresses PVS bytes `{1, 248, 47, 254,
  31}`, selects 68 visible faces, and submits three queue-3 map models in that view; with native
  half-pixel projection and edge-walking coverage its exact raw framebuffer and dummy-presented hashes
  are `0x5451ffa7` and `0x54984ac5`;
- blood-splat fixtures verify exact palette/blend pixels, transparency, U/V flips, edge clipping,
  and the native axis-plane Y behavior;
- the exact hashes above are covered in both the normal and combined ASan+UBSan configurations.

# formats/sdt_format.md — Portable implementation and verification

## Portable implementation and verification

`Reversed_Game/src/soft3d/UiManager.*` implements both parsers and manager ownership under a
portable functional name. RTTI identifies the original manager as `DialogManager`, with `Renderable`
as the primary base and `s3dBase` as a secondary base. Its virtual order is `Render`,
`Update(context)`, then `SetEngine`; `Render` calls `Update(0)`, and the secondary `s3dBase` vtable
uses an adjustment thunk for `SetEngine`.

`Dialog.*` supplies active flags, virtual derived handlers, state selection, exact/interpolated key
application, visibility, advancement, key accessors, and digit rendering. `MenuDialogs.*` implements
the six menu-family classes; `GameUIDlg.*` implements the in-game dialog and its resource/menu
lifecycle. `GameConfig.*` implements exact serialization and orientation-aware controls.
`GameEngine` constructs all seven classes before parsing `state.sdt`, dispatches input in the
recovered order, loads/saves configuration, and binds the actual UI audio names.

`tests/test_ui.cpp` validates the complete real archive, all 923 exact keys, all 30 state
selections, behavior counts, secondary resources, every blitter path, both generic-accessor and
SetElementTime interpolation rules, FillRect high words, clipping, the real logo's exact
secondary-alpha result, and handedness click/following-frame behavior. `test_sdk_utility.cpp` adds
behavior-zero state-end and native number-boundary cases. `test_input.cpp` covers exact constructor
tables, invalid orientations, and changed-state input clearing.
`tests/test_menu.cpp` drives the real startup through the sound prompt and main menu, every concrete
dialog family, model/document/photo navigation, native About Number9 exception, statistics score
branches, GameUI inventory/options/map behavior, UI voices, and a 1,252-byte configuration round trip
in a temporary directory. `tests/test_game_data.cpp` adds
all shipped item/day tables and their engine integration. `test_game_ui.cpp` covers concrete
HUD/dialog/QTE/map/inventory/extras behavior and exact frames. `test_game_enemy.cpp` adds common
enemy/pool/command coverage, and `test_bsprender.cpp` adds exact blood-splat pixels.
`test_game_scene.cpp` and `test_game_camera.cpp` cover camera/environment/presentation integration
and ending-title checks described in
`../game/symbian3rd_camera.md`.

# formats/spl_format.md — Portable verification

## Portable verification

`Reversed_Game/src/soft3d/BezierCurve3.*`, `Camera.*`, `CameraSpot.*`, and `MenuBackdrop.*`
implement the recovered path. `tests/test_spl.cpp` verifies:

- all 11 real records, fixed-point knots, binomial coefficients, differences, position/derivative
  samples, chord lengths, and cumulative times;
- synthetic linear evaluation and extrapolation, Reset's retained counts/empty storage, empty
  collections, malformed counts, inconsistent counts, truncation, trailing data, and deep-copy
  ownership;
- exact default projection values, look-at translation, all `DummySpot` accessors, 136-unit time
  steps, smoothing, endpoint clamping and wrapping, completion, and the original start-position
  polarity with a nonzero path origin;
- 484 complete real-menu frames through `GameEngine` and dummy video, including camera movement,
  exact visible BSP face counts, raw and presented pixel hashes, the reported 3–5 second cabinet
  interval, and two submitted models after wrapping into the second round.

The first menu frame has full 76,800-pixel depth coverage with the native half-pixel BSP projection.
Exact raw/presented hashes are `0x7b69898b`/`0xb30ab245` for that frame,
`0x87f97eef`/`0xc5fefa35` for the second, and `0x31944c79`/`0xe424a795` for frame 120. Frames 52 and
86 select 61 and 51 faces respectively and each submits three models; frame 484 selects 44 faces and
submits two models. Native differential checks also parse the complete real `1000.spl`, rebuild every
curve and timing array, and compare 60 curve objects plus 40 editable collections.

# game/game_data_tables.md — Portable validation and integration

## Portable validation and integration

The portable parsers preserve valid-file order, fixed-point words, duplicate groups, inactive
zero-item records, and runtime initial states. They additionally reject truncation, trailing data,
negative/overflowing counts, invalid item/text/map/sound IDs, more than 64 `einfo` groups, and more
than 32 spawns in one group. Parsing is transactional: malformed input does not partially replace
existing content. These are malformed-input safety checks, not changes to shipped-data behavior.

`MyGameUnitMgr::Initialize` loads item data and binds the full sound table. After
`GameEngine::Init`, the application creates `Scene`, which owns and initializes the manager.
`Scene::StartNewGame` selects day 1 through `Scene_LoadDay` and `MyGameUnitMgr::LoadDayContent`;
later-day scene commands use the same owner. `GameUIDlg` and `AboutDlg` continue to consume
`GameContent` and `GameConfiguration`, so item descriptions, model names, document/photo text, and
unlock arrays meet on the existing application path without duplicate persistent unlock ownership.
The smaller `GameEngine::InitializeUiSoundNames` fallback also includes reserved slot 0, keeping
core-only hosts consistent. `tests/test_game_scene.cpp` covers repeated day loading through this
concrete owner.

`tests/test_game_data.cpp` verifies the reserved index, shifted UI/door/high-index mappings, and
actual PCM output: playback through index 1 is compared sample-for-sample with playback through the
named `ui_select` resource. It also checks that the core-only fallback rejects index 0 and accepts
index 1.

# game/symbian3rd_camera.md — Portable integration and verification

## Portable integration and verification

The reusable menu `CameraPathController` remains unchanged. The game controller and triggers are
separate game classes. `SceneCameraSpot` delegates position and orientation to the concrete Player
while preserving the writable axes needed by native camera updates. Map triggers are destroyed
through `ClearBucket(..., true)` before `ResetBuckets`, preventing leaks and stale back-pointers;
the controller also clears its raw trigger list on unload as an explicit lifetime-safety boundary.

Native `Scene_LoadMenuBackdrop` (`0x0002c268`) reuses the persistent game controller, sets path speed
`0x1e0000` and loop=1, then starts mode 5. Portable `MenuBackdrop` uses the reusable path controller;
its normal path arithmetic and restart timing match. Arbitrary prior native orbit/right/up state is
UNVERIFIED until a native trace mutates it before repeated menu returns. This is not a claim that the
two controller state layouts are interchangeable.

`tests/test_game_camera.cpp` covers every mode, shared bind/snap/lock state, input cancellation,
binding/freeze, timed and projected SPL playback, completion/wrapping, deterministic shake, and
nested restoration. `tests/test_game_scene.cpp` adds real map and episode loading, direct-map/player
state resets, negative/special/standard door frames, the fog-dependent timer-31 branch, repeated
menu teardown/restart, ending-title hashes, and game-over restart.

# game/symbian3rd_enemy.md — Verification

## Verification

`Reversed_Game/tests/test_game_enemy.cpp` covers common behavior and every concrete family,
including every common config field, common virtual behavior and state transitions, perception,
attack/damage/death, statistics, waypoints, pause/stop, exact save/second-save bytes, pool
exhaustion/reuse, all commands above, real `einfo2` spawning and snapshotting, StayBox return state,
all 18 concrete enemy classes including Boss, real SST encounters, and real map combat.
`test_bsprender.cpp` adds directed blood-splat pixels for palette/blend arithmetic, transparency,
flips, clipping, the axis-plane quirk, and an asymmetric crossing where native reciprocal arithmetic
produces Y=0 while exact division would produce Y=1. The map-unit weapon tests prepare a real sword
and use its computed hit bounds rather than relying on the former invalid zero-initialized box.

# game/symbian3rd_gameui.md — Verification and Ghidra state

## Verification and Ghidra state

`test_game_ui.cpp` covers every command above, dialog state/result behavior, empty/invalid item
operations, health and directional combination through engine input, real map-2008 pickup and
unlocks, statistics/secrets, map bounds/door state, arc-cosine boundaries, and configuration output
in a temporary directory. Live soft-right and asterisk clicks open/close the gameplay menu and
direct map through `RunFrame`; opening requires the native idle condition `mapProgress < 0`, not the
former portable `>= 0`. `test_game_triggers.cpp` also drives shipped `day1/ep0` through the
introductory messages and timed text, verifies ground movement, and presses Enter to acquire the
real map-2008 papers.

Exact FNV-1a dummy-presented frame baselines are:

```text
HUD            0321b4f5    event          3c60644d
simple         cb27600d    choice         c7b3d79d
menu sliding   0a0b94e5
timed          1702992d    QTE            ada6a4ed
QTE failure    0b0b1cbd    subtitle       39eb31bd
hide mask      422209c5    menu           e5b708e5
inventory      bb3fc48d    item actions   a5093525
item examine   6fd1ff55    map            ac605735
map/other hand 96792195     About model    dbdfcee5
```

The event baseline includes visible dialogue text after correcting localized day-font loading and
the accept/number-6 action bindings. `TestGameplayMenuInput` drives health 100/20/10/21 to native
overlay elements 10/9/8/10 through real frames. The updated choice hash includes the ARM-established
`0x6fff0000` FillRect high word, and the five menu hashes include the restored health overlay. The
old item-examine hash `a31af135` was actually captured in inventory mode 2 because the fixture used
Right; native item actions increment with Down (`0x00058fec`–`0x00059050`), so the corrected fixture
uses Down twice, asserts genuine mode 6, and records `6fd1ff55`. It also verifies ordinary Back to
mode 2 before closing. The resulting corrected sequence's About model baseline is `dbdfcee5`; both
map hashes remain unchanged. These are native-derived portable regressions, not an
original-emulator frame comparison. HUD checks also assert that the danger animation remains at time
zero at full health and advances at 10 HP. Lit-model baselines include the native material-scale ×
global-directional-scale multiplication.

# game/symbian3rd_license.md — Verification

## Verification

`test_game_license.cpp` covers:

- independent libdes decryption/encryption fixtures, zero-key behavior, and round trips;
- real `message.sdt` and `domain.sdt` bytes;
- MD5 vectors, service/request framing, code-100/101 handling, malformed responses, and session-key
  installation;
- cracked, parameterized, and offline-authorized policy differences;
- SMS success, retry, failure, timeout, pending/cancel, and missing identity/network/SMS support;
- the Luhn-valid host test identity and vibration support results;
- real engine-frame day-1 nag, later-day gating, offline contrast, SMS completion/failure, menu
  connection failure, and exact framebuffer hashes.

Exact hashes are scene prompt/progress `0xd893fa55` (both screens currently produce the same
dummy-presented output), scene failure `0xbc523725`, and menu failure `0x4f70a5fd`. The direct menu
test clears the framebuffer before entering mode 4 because that mode preserves the previous startup
background.

Fresh validation for this correction passes 46/46 default, 38/38 SDL-independent, and 46/46 each
for STDIO, host-math, and WAR options. English real-resource validation is blocked by the lack of a
matching 32-byte-path archive. Strict sanitizer execution also exposes pre-existing unrelated UB;
those failures are not presented as passing license coverage. The native registration-reader harness
is diagnostic only; no real `7days.bin` or original phone-identity capture is available.

# game/symbian3rd_maidbully.md — Verification

## Verification

`test_game_enemy.cpp` compares every common/extra animation and sound slot against the real archive,
including intentional null entries. Directed cases cover Maid3 speed/death, Bully's two hit windows,
FatMaid attachment/chase, owner exclusion by bucket and projectile impact, Day3 mode-1 attack
selection, exact hurt/knockback RNG boundaries, initial/terminal QTE animation, repeated death, Day5
indexed saw animation, pickup interruption, thrown-saw query retention, and the ordinary encounter
transitions. Real map frames and shipped episode/daily continuation suites exercise these objects
through the engine rather than isolated models alone. Six targeted scenarios cover all seven classes
in native day/map contexts: day2 `ep1002`/`ep1007`, day3 `ep3008`, day4 `ep1031`, and day5
`ep1053`/`ep3051`. When passive execution has not reached a spawn, the test executes that episode's
exact command-180 argument record through GameSI, then checks the concrete class after save/reload and
40 further frames. This is directed branch coverage, not a natural-playthrough claim.
`test_game_data.cpp` checks the sound-block anchors.

# game/symbian3rd_mapunits.md — Verification

## Verification

`Reversed_Game/tests/test_game_mapunits.cpp` covers every command above, all four AddThing variants,
break hit latching and weapon gates, push velocity and threshold behavior, pickup and spawn-record
clearing, trap entry/exit/removal, destruction/removal, animation state, rotations and all
magic-cube orientations, movement/bounds asymmetry, lighting/depth/texture state, ElectricSaw
expansion, StayBox defaults/restoration, allowed/denied regions, enemy attachment, spawn/despawn,
and persistence second-save equality. The command-228 regression deliberately calls the missing
`r_bug_stand_a`, verifies that it remains nonfatal, clears animation/time, applies speed 123, and
leaves the prior nonlooping flag unchanged. A subsequent valid reload covers pause/time/completion.

Real map 2008 creates 15 `BspUnit` instances and exercises opaque/transparent submission. Real map
2009 creates and submits its shipped lensflare. Both paths run through incremental loading and the
real engine frame loop, followed by teardown. `TestParallelTraceGround` uses the exact map-2019
combined push bounds and verifies the ARM-confirmed parallel split: brush 16 is reached, fraction is
2620, the normal is +Y, and the epsilon-adjusted endpoint equals the start. `TestRealPushablePuzzle`
runs the actual `day1/ep2019` initialization to spawn unit 1, then drives the player into it through
real camera-relative input. The first small displacement continues for all 20 frames instead of
stalling when `Pushable_Update` receives sub-threshold motion. The real `day1/ep0` startup passes
the trigger commands and input command 47 (`0x00065560`), then continues through the running script.

# game/symbian3rd_namedenemies.md — Verification

## Verification

`test_game_enemy.cpp` covers common behavior and every concrete family. Named-enemy tests cover
every dynamic type/resource table, independent Victor movement/ground-trace cases, Sam
blend/death/reward behavior, all Prisoner idle ranges and corrected reward, Kate's linked-Bully
relay, and DarkKen's three-stage attack. The region test checks all 240 farthest-first neighbor
indices produced by executing the original ARM distance and Qsort routines, plus region-0 elevation,
shadow ownership, gun intensity/transforms, and taunt voices. Lord tests cover equipment impulses,
zero-extended attack limits, haste completion, the real phase-3 dialog loop, crystal sound lifetime,
and the final corpse. Boss tests cover delays/actions/death/statistics and wrapped random-delay
arithmetic. All six pooled variants run through the real engine frame loop.

Shipped SST `AddEnemy` commands run through production `GameSI` for all six pooled variants:

- Native maps 1051, 1060, and 2066 successfully run Lord (`ep1051`), Victor (`ep1060`), and DarkKen
  (`ep2066`).
- The episode integration test runs Prisoner (`ep1056`), Sam (`ep2052`), and Kate (`ep6004`) in
  their actual episode contexts through the production loader.
- Lord's real map-1051 encounter creates its native objects/triggers. Boss uses real model/animation
  resources and the real engine frame loop but has no shipped construction site.

# game/symbian3rd_player.md — Verification

## Verification

`Reversed_Game/tests/test_game_player.cpp` covers registration and every virtual enter/update/exit
path, all attack chains, hit windows and melee/gun damage, hurt/death variants, QTE
success/failure/timeout, hide/FPS, push attach/detach, inventory/use/combine/snapshot/save round
trips, every command above, and real `GameEngine::RunFrame` movement/combat input on map 2008.
Directed additions pin B2 phase 2, extended-range gating, dying-versus-removed gun targets,
no-attacker and young damage, selection/reset preservation, navigation-only pushing, Sword initial
history/culling, all Lord/Bully special-resource branches, and exact QTE seeds. The persistence
fixtures include the output sentinel (`GetSize()+1`); omitting it caused a false end-of-stream read.
Additional native-derived cases cover the per-state death-interrupt matrix, simultaneous hurt
priority, real-animation history clamps 3/-1, resource-failure returns, navigation-speed precedence,
and wrapping health/statistics/inventory counters. These are directed portable checks against ARM
semantics, not original-emulator or human-playthrough evidence.

Exact default dummy-presented FNV-1a hashes over 320×240 XRGB pixels are:

```text
stand  0x729a07b5
run    0x43ce512d
attack 0x4293f1dd
hurt   0xcf566fe5
QTE    0x73bbc745
```

The frame hashes above include the HUD and the ARM-confirmed CameraSpot/orbit-clipping,
ground/movement-trace, slide-dispatch, and global directional-scale corrections; map-only UI hashes
remained unchanged. The real `day1/ep0` application path executes input command 47 and continues
through the running script; real map-2008 engine frames also exercise ItemTrigger registration,
`Player_UseItem`, and common enemy combat. Directed synthetic coverage exercises every player
command and every other callback.

# game/symbian3rd_savegame.md — Verification

## Verification

`Reversed_Game/tests/test_game_save.cpp` covers:

- exact manager bytes and save → load → second-save equality;
- every native reconstruction type, linked pickup resolution, an embedded StayBox, and a concrete
  live enemy record;
- invalid types and linked-thing IDs, excessive/truncated manager sections, missing sidecars, and
  truncation across scene sections;
- header save-number/play-time mapping, both progression blocks, gun HUD, environment configuration,
  door state, and runtime item state;
- full scene and script-sidecar byte determinism from offset `0x2c` onward;
- resumed real script/map loading and subsequent engine frames with real player/BSP rendering.

# game/symbian3rd_specialenemies.md — Verification

## Verification

`test_game_enemy.cpp` covers these classes: concrete types/resources, Worm colour boundaries and
jump/death, Ghost effects/immunity/attack, Lamper perception/point hit/one-hit death, Weed
perception/custom damage, real content, and engine-frame encounters. Tests check every colour
threshold, exact three-draw RNG states, minimum/maximum reachable speed and scale remainders, landing
and damage, proximity voice/shader transitions, collision toggling, and blood-life clearing. Separate
regressions preserve ground-trace state across common and Lamper spawn while clearing movement-trace
collision, exercise zero-extended high-bit attack windows, and verify Weed's exact remainder 500/501
boundary and absence of a fatal-hit RNG draw.

The archived `common/einfo3.sdt` bytes contain two type-4 records at map 1008 (group offset `0x04`,
record offsets `0x0c` and `0x2c`) and one type-5 record at map 2001 (group offset `0x9c`, record offset
`0xa4`). Real-content tests load those native maps, verify the enemy counts, and advance subsequent
frames. They also execute every day-3 `einfo` group through scene updates. The shipped `day5/ep1053`
type-10 `AddEnemy` command objects run through production `GameSI` on native map 1053, creating worms
2, 3, and 5. The shipped `day3/ep1020` Ghost command runs through the same dispatcher on native map
1020. All four classes additionally run and attack through the real map-2008 engine frame loop. These
directed tests execute actual SST host commands or archived spawn records rather than synthesized
replacements. Integration coverage also runs every shipped episode in its own clean scene.

# game/symbian3rd_triggers.md — Verification

## Verification

`Reversed_Game/tests/test_game_triggers.cpp` covers every trigger command, finite/infinite event
entry and exit, pickup accept/cancel/full-inventory/disable behavior, door
item/lock/timer/tracking/authorization states, act choices and camera-warmup restoration, hide
confirmation/direct masks and player state, item capacity and paused registration, navigation/combat
gates, multi-line Talk camera/dialog timing and both completion paths, removal, and second-save byte
equality. Camera/Light fixtures also verify their native persistence fields without changing camera
behavior.

Real-resource tests verify map-2008 item creation, spawn-record clearing and non-respawn, the
no-spawn path for restored saves, and item-trigger use through `GameEngine::RunFrame`. A real
`day1/ep1013` regression loads map/script 1013, places Ken in the six-word region from `func_1`, and
verifies that script command 124 sets event flag 54 through the production VM. The same test
distinguishes full bounds intersection from the former minimum-point-only call. The real `day1/ep0`
engine-frame-loop path passes the trigger commands and input query 47 (`0x00065560`), then continues
execution.
