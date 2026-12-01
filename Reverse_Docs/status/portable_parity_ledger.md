# Portable-to-ARM parity ledger

## Purpose and status

This is the scoped decompiled-code/disassembly parity ledger required by
`refactoring_polish_roadmap.md`. It is a working audit surface, not a declaration that the
reconstruction is already parity-complete. Native API ownership and recovery are complete; every
reachable portable implementation still needs revalidation, including uncalled branches inside
otherwise tested functions.

**State:** source-surface coverage is assigned; broad behavioral revalidation is not complete.
**Nearest blocker:** human-observed day-2 Bully cutscene hang **D2-B001**, recorded in
`human_validation.md`. The former first-room blocker is resolved, and the maintainer reports day 1's
main path human-completable at the recorded revision.

The recorded source, archive hash, build options, and reproduction baseline are maintained in
`human_validation.md`.

## Evidence and disposition rules

ARM disassembly is authoritative. Ghidra decompilation is an analysis aid and must be checked
against instructions when types, arithmetic, calls, or control flow are ambiguous. Shipped
resources, walkthroughs, and portable output supply scenarios, not semantic authority.

Every audited function or coherent inlined body gets one row with exactly one final disposition:

- **matches:** portable behavior agrees with native over the scoped inputs and side effects.
- **corrected:** a divergence was found and fixed; identify the fix commit and native-derived
  regression.
- **original no-op:** the native body is empty or an intentional shared empty implementation; keep
  it empty.
- **intentional portable safety difference:** valid native behavior is retained, while malformed
  input, host termination, bounds, allocation, ownership, or undefined behavior is deliberately
  guarded; state the observable boundary.
- **unresolved:** evidence is incomplete, behavior differs without a fix, or a hypothesis remains. A
  passing test cannot hide an unresolved row.

`pending` is allowed only as an initial workflow marker in the coverage matrix; it is **not** a
final function disposition. A function with several materially different branches may be split into
multiple rows. Original duplicate compiled bodies remain separate entries. Original empty methods
are not filled with invented behavior. Symbian shell/runtime/vendor code stays excluded unless it
has a portable platform contract.

For each correction, update Ghidra names, prototypes, variables, types, comments, and tags as
needed; save and read back the program. Derive expected test values from ARM or native data, not
from current portable output. Link exact source symbols and test names rather than relying on line
numbers alone.

## Function-entry template

Copy this table row into the relevant audit section and complete every field:

| Entry | Native address / symbol / variant | Portable symbol and file | Scoped native behavior and branches | Disposition | Native-derived test / real-frame scenario | Safety difference or remaining hypothesis | Fix / evidence / Ghidra readback |
|---|---|---|---|---|---|---|---|
| _pending_ | `0x........` / symbol / called or uncalled | `Type::Method`, `src/...` | Inputs, outputs, order, arithmetic, persistence, lifetime | pending | | | |

For a subsystem handoff, add: audited source revision, functions classified/total by disposition,
changed behavior, new regression tests, real engine-frame result, remaining hypotheses, next
blocking scenario, and explicit exclusions.

## Source-surface coverage matrix

Every portable implementation file is assigned to at least one audit row. Shared files appear in
more than one row where different consumers require separate evidence. The listed native references
are starting points, not substitutes for per-function entries. Existing tests are baselines to
retain and extend.

### Fixed-point arithmetic and geometry

| Scope ID | Portable files/symbols | Native starting points | Existing test baseline | Matrix state |
|---|---|---|---|---|
| P04-A | `Fixed.*`, `Color.hpp`, `Endian.hpp`, `s3dBaseMath.*`; scalar wrapping, tables, conversion, RNG/sort, vectors/quaternions | `../engine/soft3d_sdk_inventory.md`, `../formats/soft3d_models_animations.md`, `../formats/spl_format.md`; recovered native scalar/table addresses | `soft3d_math`, `soft3d_sdk_consumer`, `soft3d_spl` | session-04 scalar audit complete; remaining surfaces pending |
| P04-B | `Geometry.*`, `BezierCurve3.*`, `Camera.*`, `CameraSpot.*`; matrices, projections, Plane/Ray/frustum, bounds, path storage | `../engine/soft3d_geometry.md`, `../formats/spl_format.md`, `../game/symbian3rd_camera.md`; matrix/projection native ledger | `soft3d_math`, `soft3d_geometry`, `soft3d_spl`, `soft3d_effects` | pending scoped reachable-behavior audit |

### P04-A scalar fixed-point evidence

Native addresses below use the corrected `out.bin` offsets. "Differential" means execution of the
original ARM body under Unicorn against the compiled portable helper, after deriving the semantics
from the instruction listing. The fresh serial matrix passed: 44/44 default, 37/37 core, 44/44
STDIO, 44/44 host-math, 44/44 WAR, 37/37 ASan/UBSan, 23/23 applicable English-layout tests, and
6/6 SOJ plus 8/8 S3DTEX Python tests.

| Entry | Native address / symbol / variant | Portable symbol and file | Scoped native behavior and branches | Disposition | Native-derived test / real-frame scenario | Safety difference or remaining hypothesis | Fix / evidence / Ghidra readback |
|---|---|---|---|---|---|---|---|
| P04-S01 | `0x00011158`–`0x000111af` `FixedMultiply` | `FixedMultiply`, `src/soft3d/Fixed.hpp` | SMULL followed by LSR/OR selects product bits 16–47 with wrapping. | matches | Signed, fractional, overflow, `INT32_MIN/MAX` fixtures; 1,552 differential pairs. | None. | No code change; plate and `session04` tag saved/read back. |
| P04-S02 | `0x0001deac`–`0x0001dfb7`; `0x0009c608`; `0x0009b908` divider | `FixedDivide`, `src/soft3d/Fixed.hpp` | Zero denominator returns zero. Equal highest-set-bit positions suppress quotient 1; quotient bits use `index & 31` and fold into the low word with OR before sign wrapping. | corrected | Same-MSB and power-boundary ±1 cases, high-word folding, signs, extremes; 1,552 differential pairs plus 10,380 model checks; real frames. | None for 32-bit inputs. | Replaced conventional division with the native model. Divider renamed from `MultiplyDouble`; signatures, key locals, plates/EOLs saved/read back. |
| P04-S03 | `0x000111e4`–`0x0001122f` `FixedAdd` | `AddFixed`, `src/soft3d/Fixed.hpp` | 32-bit `add`, wrapping both signs. | matches | `INT32_MAX + 1 -> INT32_MIN`; differential pairs. | None. | No code change; plate saved/read back. |
| P04-S04 | `0x00011608`–`0x00011653` `FixedSubtract` | `SubtractFixed`, `src/soft3d/Fixed.hpp` | `rsb right,left` computes left-right with wrapping. | matches | `INT32_MIN - 1 -> INT32_MAX`; differential pairs. | None. | No code change; plate saved/read back. |
| P04-S05 | `0x000116c8`–`0x00011707` `FixedNegate` | `NegateFixed`, `src/soft3d/Fixed.hpp` | `rsb value,#0`; `INT32_MIN` is unchanged. | matches | Zero, signs, `INT32_MIN`; 99 differential inputs. | None. | No code change; plate saved/read back. |
| P04-S06 | `0x000115d0`–`0x00011607` `FixedAbsValue` | `AbsFixed`, `src/soft3d/Fixed.hpp` | `asr #31`, conditional XOR/subtract sign-mask idiom; `INT32_MIN` is unchanged. | matches | Positive, negative, zero, `INT32_MIN`; 99 differential inputs. | None. | No code change; plate saved/read back. |
| P04-S07 | `0x000114dc`, `0x0001151c`, `0x00011654`, `0x00013ab4`, `0x0001de6c` | Signed C++ comparisons used with `Fixed` | CMP followed by signed `lt/le/gt/ge`, never unsigned `lo/ls/hi/hs`. | matches | Instruction-by-instruction comparison of all five predicates and equality. | No separate portable helper exists to test. | Plates record signed conditions; no source change. |
| P04-S08 | `0x0009a170`–`0x0009a26f` `IntPow`, terminating/nonzero-divisor paths | `IntPow`, `src/soft3d/Fixed.cpp` | Exponent zero returns 1; positive exponents repeatedly wrap MUL; negative exponents return `1 / wrappedPower`, except explicit zero base returns 0. | matches | Positive/negative exponents, wrapped bases, explicit zero base; 104 differential cases. | Very large iteration counts were not exhaustively executed; semantics follow the loop instructions. | No code change; plate saved/read back. |
| P04-S09 | `0x0009a250` `IntPow`, wrapped zero divisor | `IntPow`, `src/soft3d/Fixed.cpp` | Native calls imported `__aeabi_idivmod` for `1 / 0`; portable returns 0. | unresolved | Portable safety fixture `IntPow(0x10000,-2) == 0`; native target outcome cannot be inferred from the thunk. | UNVERIFIED: capture the imported runtime's zero-divisor result/exception on Symbian. | `UNVERIFIED` bookmark with next step saved/read back. |
| P04-S10 | `0x000b5750`, `0x000b58ec`, `0x000cf168`, `0x00112054` | `FixedToInt`, `src/soft3d/Fixed.hpp` | ASR 16 floors negative fractions and preserves both signed extremes. | matches | `±0x18000`, `INT32_MIN/MAX`; 99 differential inputs. | None. | No code change; primary plate saved/read back. |
| P04-S11 | `0x000d7588`, `0x000d75ac` | `FixedToIntCeil`, `src/soft3d/Fixed.hpp` | Wrapped `value + 0xffff`, then ASR 16. | matches | Signs, exact integers, `INT32_MAX -> -32768`; 99 differential inputs. | None. | No code change; plate saved/read back. |
| P04-S12 | `0x000afcb8`–`0x000afce7` | `FixedToUnsignedByte`, `src/soft3d/Fixed.hpp` | ASR 16 then `& 0xff`. | matches | Positive high word, negative one, `INT32_MIN`; 99 differential inputs. | None. | No code change; plate saved/read back. |
| P04-S13 | `0x001258e0`–`0x00125913` `FixedToAngle` | `FixedToAngle`, `src/soft3d/Fixed.hpp` | Pointer input; ASR 16 then LSL/ASR 16 sign-extends a signed short. | matches | High-word signs, zero low word, `INT32_MIN`; 99 differential inputs. | None. | Corrected Ghidra value/int prototype to pointer/short; plate saved/read back. |
| P04-S14 | `0x000afce8`–`0x000afd37`, nonzero shifted divisor | `FixedReciprocalQuarter`, `src/soft3d/Fixed.cpp` | Signed `0x40000000 / (value >> 2)`, truncating toward zero. | matches | Unit, signs, small divisors, `INT32_MIN/MAX`; 95 differential inputs. | None on this branch. | No code change; plate saved/read back. |
| P04-S15 | `0x000afce8`, `(value >> 2) == 0` | `FixedReciprocalQuarter`, `src/soft3d/Fixed.cpp` | Native calls imported signed division with denominator zero; portable returns 0. | unresolved | Portable fixtures for 0 and 1; native target outcome remains external. | UNVERIFIED: execute on Symbian or recover the imported `__aeabi_idiv0` behavior. | `UNVERIFIED` bookmark with next step saved/read back. |
| P04-S16 | `0x00160080`–`0x001a007f` reciprocal table | `ReciprocalTable`, `src/soft3d/Fixed.cpp` | Entry 0 is `0x7fffffff`; entry i>0 is unsigned `0x40000000 / i`. | matches | Byte-for-byte comparison of all 65,536 entries / 262,144 bytes. | None. | Global named `g_lFixedReciprocalTable`, typed `int[65536]`, plated and read back. |
| P04-S17 | `0x001069f8`–`0x00106b8f` | `FixedReciprocalUnsigned16`, `src/soft3d/Fixed.cpp` | Seven unsigned range branches; 16-bit index truncation and arithmetic result shifts; zero produces `0xfffffffc`. | matches | Every threshold, just above threshold, zero and `UINT32_MAX`; 125 differential inputs. | None. | No code change; plate saved/read back. |
| P04-S18 | `0x001069a8`–`0x001069f7` | `FixedReciprocalSigned16`, `src/soft3d/Fixed.cpp` | `value <= 0` negates input and result with wrapping; zero produces 4. | matches | Zero, ±1, negative thresholds, `INT32_MIN`; 125 differential inputs. | None. | No code change; plate saved/read back. |
| P04-S19 | `0x00106b90`–`0x00106cc3` | `FixedReciprocalUnsigned17`, `src/soft3d/Fixed.cpp` | Five unsigned range branches with distinct 1/3/5/7/9-bit index shifts; zero produces `0xfffffffe`. | matches | Every threshold, just above threshold, zero and `UINT32_MAX`; 125 differential inputs. | None. | Added missing threshold fixtures; plate saved/read back. |
| P04-S20 | `0x00106d64`–`0x00106db3` | `FixedReciprocalSigned17`, `src/soft3d/Fixed.cpp` | `value <= 0` negates input and result with wrapping; zero produces 2. | matches | Zero, ±1, negative thresholds, `INT32_MIN`; 125 differential inputs. | None. | No code change; plate saved/read back. |
| P04-S21 | `0x000e7a88`–`0x000e7acf` `FixedShiftLeft` | `ShiftLeftFixed`, `src/soft3d/Fixed.hpp` | `mov r3,r2,lsl r3`: low eight count bits; 32–255 return zero, 256 wraps to zero count. | corrected | Counts 0–39, 255–257, 511, 512 across signs; 1,620 differential cases; real frames. | Removes host C++ shift UB without changing valid native behavior. | Added count guard; all central left-shift callers inherit it. Prototype/plate/EOL saved/read back. |
| P04-S22 | `0x00011230`–`0x00011277` `FixedShiftRight` | `ShiftRightFixed`, `ShiftRight`, `Normalize`, `src/soft3d/Fixed.hpp` | `mov r3,r2,asr r3`: low eight count bits; 32–255 sign-fill, 256 wraps to zero count. | corrected | Same count matrix for positive/negative inputs; 1,620 differential cases; vector wiring fixtures. | Removes the same host UB class at sibling call sites. | Added scalar helper and routed existing vector/normalization shifts through it. Prototype/plate/EOL saved/read back. |
| P04-S23 | `0x00124244`–`0x0012486f`; `0x00061c6c` wrapper | `FixedSqrt`, `src/soft3d/Fixed.hpp` | Sixteen signed trial stages from `0x40000000` to 1, final `root < remainder` rounding, LSL 8; negatives return 0. | matches | Zero, one, perfect squares, negative, large/overflow-prone inputs; 99 differential inputs. | None. | Added direct root fixtures; plate saved/read back. |
| P04-S24 | `0x00124870`–`0x00124e77`; `0x001279d0` wrapper | `FixedInverseSqrt`, `src/soft3d/Fixed.hpp` | Fourteen `trial <= 0x4000` stages with arithmetic shifts and wrapped sums; zero/negative inputs return `0x1fffc`. | matches | Thresholds, zero, one, negative and extreme inputs; 99 differential inputs. | None. | Added direct inverse-root fixtures; plate saved/read back. |
| P04-S25 | `0x00061b38`, `0x00124e78` `FixedSin` | `FixedSin`, `src/soft3d/Fixed.cpp` | Low 11-bit index, mirror on `0x800`, negate on `0x1000`; other high bits ignored. | matches | Every 16-bit angle / 65,536 differential cases plus directed quadrant fixtures. | `SOFT3D_TRIG_USE_MATH` remains an explicit nonfaithful host variant. | No code change; native signed-short prototype and plate saved/read back. |
| P04-S26 | `0x00061ac4`, `0x00061af4` `FixedCos` | `FixedCos`, `src/soft3d/Fixed.cpp` | Sine of `(angle + 0x800) & 0x1fff`. | matches | Every 16-bit angle / 65,536 differential cases plus directed quadrant fixtures. | Same host-math exclusion. | No code change; plate saved/read back. |
| P04-S27 | `0x00124fb0`, `0x001240e8` `FixedTan` | `FixedTan`, `src/soft3d/Fixed.cpp` | Low 11-bit index and mirror/negate on `0x800`; `0x1000` ignored; `0x800 -> 0x80000001`. | matches | Every 16-bit angle / 65,536 differential cases plus singular/mirror fixtures. | Same host-math exclusion. | No code change; native signed-short prototype and plate saved/read back. |
| P04-S28 | `0x001a0080`–`0x001a2083`, `0x001a2084`–`0x001a4087` | `FixedSinTable.inc`, `FixedTanTable.inc` | Each table has 2,049 little-endian signed 32-bit entries; sine peaks at 65535 and tangent entry 2048 is `0x7fffffff`. | matches | Byte-for-byte comparison of all 8,196 bytes per table. | None. | Both globals named/typed/plated; 179 stale code labels inside tangent data deleted; readback confirms arrays. |
| P04-S29 | `0x00125488`–`0x0012558b`; `0x0012558c`–`0x001258db` | `FixedArcTangent`, internal `FixedArcTangentUnit`, `src/soft3d/Fixed.cpp` | Pointer inputs. Outside [-1,1] uses reciprocal. Unit result is masked to 13 bits; value < -1 sign-extends a negative short. | corrected | Unit signs, both outer branches, `INT32_MIN/MAX`; 99 differential inputs. | Modulo-angle call sites retain explicit unsigned storage where required. | Portable returns `int16_t`; native pointer/short prototypes and plates saved/read back. |
| P04-S30 | `0x00125050`–`0x0012544f` `FixedArcSine` | `FixedArcSine`, `src/soft3d/Fixed.cpp` | Clamp, odd polynomial coefficients through `0x027f`, final `0x0517cc18`; negative original input returns signed short `(angle & 0x1fff)-0x2000`. | corrected | Negative tiny/unit/clamped inputs and boundaries; 99 differential inputs. | None. | Portable returns `int16_t`; native pointer/short prototype and plate saved/read back. |
| P04-S31 | `0x00125454`–`0x00125487`; `0x00061bcc` wrapper | `FixedArcCosine`, `src/soft3d/Fixed.cpp` | Signed short `0x800 - FixedArcSine(input)`; outputs remain nonnegative. | corrected | Zero, signs, clamped extremes; 99 differential inputs and map-direction real frames. | No numeric result changed. | Corrected declaration to `int16_t` and native pointer/short prototypes; plate saved/read back. |

#### Session-04 handoff and systemic sweep

- Audited source baseline: `00fce0ef670769f1d72d7d78baddb946b75ca697`, plus the uncommitted
  corrections in this ledger. All 26 public scalar helpers and two internal helpers have entries:
  20 match, six are corrected, and two have separately scoped unresolved external zero-divisor
  branches. Three native data tables match byte-for-byte.
- Changed behavior: native divider quotient suppression/folding, ARM shift-count boundaries, and
  signed arc returns. No human-observed issue (including D2-B001) is claimed fixed or root-caused by
  this arithmetic batch.
- All 80 `FixedDivide` call occurrences across the implementation were enumerated for dependent
  review. The complete default suite, including real integration/new-game frames, passes; this is a
  regression screen, not a native audit of every caller. Arc call sites retain explicit modulo-angle
  storage where needed.
- The shift idiom sweep removed every raw `shift & 0xff` right/left shift in `Fixed.*`. Other
  subsystem-local variable shifts in Object, BSP rendering/collision, raster, audio, and scripting
  remain assigned to their owning sessions; no unverified bulk rewrite was made.
- Coverage is 100% of the session-04 scalar surface only. Color, endian, base-math/RNG/sort,
  vectors/quaternions, matrices/geometry, and all non-P04 subsystems were not re-derived in this
  batch. No repository-wide parity percentage is inferred from this scoped completion.
- Validation: focused `soft3d_math` and the complete serial matrix pass: 44/44 default, 37/37 core,
  44/44 STDIO, 44/44 host-math, 44/44 WAR, 37/37 ASan/UBSan, 23/23 applicable English-layout tests,
  and 6/6 SOJ plus 8/8 S3DTEX Python tests. Next unresolved action is the imported runtime
  zero-divisor trace at P04-S09/P04-S15; otherwise the next roadmap batch is base IO/resources.

### Base IO, streams, archives, resources, and images

| Scope ID | Portable files/symbols | Native starting points | Existing test baseline | Matrix state |
|---|---|---|---|---|
| P05-A | `s3dBase.*`, `s3dCommon.hpp`, `s3dIO.*`, `s3dLog.*`; shared host `File.*`, `StdioLog.*` | `../engine/symbian3rd_io.md`, `../engine/symbian3rd_logging.md`, `../engine/soft3d_sdk_inventory.md` | `soft3d_io`, `soft3d_log`, `soft3d_stream` | pending |
| P05-B | `Stream.*`, `s3dMemory.hpp`, `s3dMemInfo.hpp`, `s3dExit.hpp`; Linux/Windows `Memory.cpp` | `../engine/symbian3rd_streams.md`, `../engine/symbian3rd_debug.md` | `soft3d_stream`, `soft3d_sdk_consumer` | pending |
| P05-C | `s3dFilePak.*`, `s3dResManager.*`, `Resource.*`; both SPK layouts and four cache levels | `../formats/filepak_api.md`, `../engine/resmanager_api.md` | `soft3d_filepak`, `soft3d_resmanager`, applicable English tests | pending |
| P05-D | `AudioData.*` compressed ownership/decode boundaries; `s3dImageLoader.*` STX/TGA paths | `../engine/symbian3rd_audio.md`, `../engine/symbian3rd_image.md`, `../engine/resource_parsing_api.md` | `soft3d_audio`, `soft3d_image`, WAR variant | pending; mixer remains P21-A |
| P05-E | `ObjectRes.*`, `Animation.*`, `TextureRes.*` resource parsing and ownership | `../engine/resource_parsing_api.md`, `../formats/soft3d_models_animations.md`, `../formats/s3dtex_format.md` | `soft3d_effects`, `soft3d_engine`, `soft3d_sdk_resource` | pending; model/animation behavior remains P19 |

### Lifecycle, input, timing, queues, video, and application

| Scope ID | Portable files/symbols | Native starting points | Existing test baseline | Matrix state |
|---|---|---|---|---|
| P06-A | `Engine.*`, `GameEngine.*`; construction, new-game/menu/quit/suspend/resume, queues, 17 FPS update order | `../engine/gameengine_api.md`, `../game/symbian3rd_game.md`, `../engine/symbian3rd_video.md` | `soft3d_engine`, `soft3d_menu`, `game_scene`, app smoke tests | pending |
| P06-B | `Input.*`, `EngineClock.hpp`; shared-host `SystemClock.*`; SDL `SdlInput.*`, `SdlClock.*` | `../engine/symbian3rd_input.md`, `../engine/symbian3rd_video.md`; any-key `0x000ef2a0` | `soft3d_input`, `soft3d_sdl_input`, QTE real frames | pending |
| P06-C | `VID_impl.*`, `Renderable.*` presentation-facing portions; dummy `DummyVideoBackend.*`; SDL `SdlVideoBackend.*` | `../engine/symbian3rd_video.md`, `../engine/symbian3rd_shaders.md` | `soft3d_vidimpl`, `soft3d_sdl_video`, exact engine frames | pending; `Renderable` ownership also P19 |
| P06-D | `src/app/Application.*`, `main.cpp`; resource/setup/orientation/frame-loop host contracts | Native entry/lifecycle references in `../analysis/entry_point_analysis.md`, `../game/symbian3rd_game.md`; distinguish app conveniences | Five `seven_days_*` smoke tests | pending |
| P21-C | `DebugConsole.*` and its opt-in SceneHost integration | `../engine/symbian3rd_debug.md`, native `0x00095730`-`0x000966c7` | `game_scene` real-key tests | scoped native recovery complete; integration revalidation pending with lifecycle/scene audit |

### SST VM and GameSI marshalling

| Scope ID | Portable files/symbols | Native starting points | Existing test baseline | Matrix state |
|---|---|---|---|---|
| P07-A | `SimpleScript.*`, generic `ScriptInterface`; parser, opcodes, references, continuations, tasks, calls, timers/state archives | `../formats/sst_format.md`: `0x00130780`, `0x00130a88`, `0x00131370`, `0x001318d8`, `0x00131c34`, `0x00132630`, `0x00134b58`, `0x001359e4` | `soft3d_script`, `game_integration` | pending |
| P07-B | `GameSI.*`; all 218 records, context pointers, argument/return conversions, unknown-command behavior | `../game/gamesi_matrix.md`, `GameSI_ExecuteCommand` `0x0006528c`; callback owner docs | `game_scene`, `game_integration`, every game fixture | pending; command semantics audited in owning rows |

### Scene, camera, units, collision, map units, and triggers

| Scope ID | Portable files/symbols | Native starting points | Existing test baseline | Matrix state |
|---|---|---|---|---|
| P08-A | `Scene.*`; day/episode/map lifecycle, doors, fades, titles, environment/listener, authorization integration | `../game/symbian3rd_game.md`, `../game/symbian3rd_camera.md`, `../game/symbian3rd_savegame.md` | `game_scene`, `game_integration`, app new-game smoke | pending |
| P08-B | `CameraController.*`, `MenuBackdrop.*`; eight game modes, triggers, orbit/SPL, menu path | `../game/symbian3rd_camera.md`, `../formats/spl_format.md` | `game_camera`, `soft3d_spl`, `game_scene` | pending |
| P09-A | `Units.*`, `StateMachine.hpp`; messaging, manager buckets, visual/physics/creature bases, state order | `../engine/symbian3rd_units.md`; `PhysicUnit_Update` `0x000e64b8`, slide/simple `0x000e6b78`/`0x000e74b4` | `soft3d_units`, real map-2019 movement | pending |
| P09-B | `Bsp.*`, `BspCollision.cpp`; collision, ground, brushes, path nodes/edges, dynamic-light queries | `../formats/sbp_format.md`, `../engine/symbian3rd_units.md`; `Bsp_Trace` `0x00011378` | `soft3d_bsp`, `soft3d_units`, `soft3d_bsp_render` | pending |
| P10-A | `MapUnits.*`; all Things variants, BspUnit, ElectricSaw, Trap, StayBox, lensflare submission | `../game/symbian3rd_mapunits.md` | `game_mapunits`, real maps 2008/2009/2019 | pending |
| P10-B | `Triggers.*`; all nine interaction trigger classes and interaction state | `../game/symbian3rd_triggers.md` | `game_triggers`, `game_scene`, `game_save` | pending |
| P10-C | `MyGameUnitMgr.*` entity factory, map finalization, item spawning, update ordering, door states | `../game/symbian3rd_game.md`, `../game/symbian3rd_mapunits.md`, `../game/symbian3rd_triggers.md` | `game_data`, `game_mapunits`, `game_triggers` | pending |

### Player and concrete enemies

| Scope ID | Portable files/symbols | Native starting points | Existing test baseline | Matrix state |
|---|---|---|---|---|
| P11 | `Player.*`, `PlayerStates.*`, `Sword.*`; all 20 states, combat/QTE/hide/FPS/push, inventory and commands | `../game/symbian3rd_player.md`, `../game/game_object_inventory.md` | `game_player`, `game_ui`, real map-2008 frames | pending |
| P12 | `Enemy.*` common AI/death/combat/blood/persistence; `MyGameUnitMgr.*` pools/spawn reuse | `../game/symbian3rd_enemy.md` | `game_enemy`, `soft3d_bsp_render`, real `einfo` encounters | pending |
| P13 | `MaidBully.*`; all seven classes and every override | `../game/symbian3rd_maidbully.md` | `game_enemy`, real map/SST encounters | **priority audit for D2-B001**, then complete the Maid/Bully audit |
| P14 | `SpecialEnemies.*`; Worm/Ghost/Lamper/Weed and RNG ordering | `../game/symbian3rd_specialenemies.md` | `game_enemy`, real native maps | pending |
| P15-A | `NamedEnemies.*`; Victor/Sam/Prisoner/Kate/DarkKen and linked actors | `../game/symbian3rd_namedenemies.md`, `../game/game_object_inventory.md` | `game_enemy`, real encounters | pending |
| P15-B | `Lord.*`, `Boss.*`; crystals/equipment/corpse and generic action sequences | `../game/symbian3rd_namedenemies.md` | `game_enemy`, real Lord map 1051 | pending |

### UI, progression, and persistence

| Scope ID | Portable files/symbols | Native starting points | Existing test baseline | Matrix state |
|---|---|---|---|---|
| P16-A | `Font.*`, `Dialog.*`, `ScreenBlitter.*`, `UiManager.*`; SBN/SDT parsing, interpolation, blits, text | `../formats/sbn_format.md`, `../formats/sdt_format.md` | `soft3d_font`, `soft3d_ui`, `soft3d_sdk_utility` | pending |
| P16-B | `MenuDialogs.*`, generic `GameUIDlg.*`, `GameConfig.*`, `GameContent.hpp`; menus/extras/config separation | `../formats/sdt_format.md`, `../game/symbian3rd_gameui.md` | `soft3d_menu`, `game_ui`, `game_save` | pending |
| P17 | `GameUiController.*`, `GameData.*`, `ResourceNames.cpp`; `MyGameUnitMgr.*` content ownership; HUD/items/maps/stats/unlocks | `../game/symbian3rd_gameui.md`, `../game/game_data_tables.md`, `../game/gamesi_matrix.md` | `game_ui`, `game_data`, real pickup/item frames | pending |
| P18 | `SaveGame.cpp` plus every portable Save/Load/ArchiveState method in Units, scripts, Scene, player, triggers, map units and enemies | `../game/symbian3rd_savegame.md`, `../engine/symbian3rd_streams.md`, owning subsystem docs | `game_save`, `game_integration`, `soft3d_stream`, all second-save fixtures | **pending and open H-PERSIST-001**; do not infer native byte parity from portable round trips |

### Objects, rendering, and effects

| Scope ID | Portable files/symbols | Native starting points | Existing test baseline | Matrix state |
|---|---|---|---|---|
| P19-A | `Object.*`, `ObjectRes.*`, `Animation.*`; streams/bones/materials/transforms/bounds/SAI | `../formats/soft3d_models_animations.md`, `../engine/resource_parsing_api.md` | `soft3d_engine`, `soft3d_effects`, exact animation boundaries | pending |
| P19-B | `Texture.*`, `TextureTarget.*`, `TextureRes.*`; loading, resize, tiling, ownership | `../engine/resource_parsing_api.md`, `../formats/s3dtex_format.md`, `../engine/soft3d_sdk_inventory.md` | `soft3d_sdk_resource`, `soft3d_effects` | pending |
| P19-C | `Renderer.*`, `Renderable.*`, `Effects.*`; queues/state, projection, Lensflare/BillboardGroup/FakeShadow/GunFire | `../engine/gameengine_api.md`, `../engine/symbian3rd_effects.md`; `Renderer_ProjectPoint` `0x000b3bb4` | `soft3d_effects`, `soft3d_raster`, real map 2009 | pending |
| P20-A | `Raster.*`, `BasicShader.*`; clipping, selectors, winding, lighting/depth/blending, presentation | `../engine/symbian3rd_raster.md`, `../engine/symbian3rd_video.md` | `soft3d_raster`, `soft3d_shaders` | pending |
| P20-B | `BspRender.cpp`, `BspEffects.cpp`, `Bsp.*` rendering portions; PVS/lightmaps/styles/blood/dynamic lights | `../formats/sbp_format.md`, `../engine/symbian3rd_raster.md` | `soft3d_bsp_render`, exact blood/lightmap pixels | pending |
| P20-C | `PresentationShaders.*`; all six effects, orientation, history, terminal states | `../engine/symbian3rd_shaders.md` | `soft3d_shaders`, scene ending/game-over frames | pending |

### Audio, license, and platform services

| Scope ID | Portable files/symbols | Native starting points | Existing test baseline | Matrix state |
|---|---|---|---|---|
| P21-A | `AudioDevice.*`, `AudioManager.*`, `SoundInstance.*`, `AudioData.*`; dummy `DummyAudioBackend.*`; SDL `SdlAudioBackend.*` | `../engine/symbian3rd_audio.md` | `soft3d_audio`, `game_scene`, `seven_days_audio_smoke` | pending |
| P21-B | `License.*`, `PlatformServices.hpp`, Linux `LinuxServices.hpp`, dummy `DummyServices.hpp`, SDL `SdlVibrationBackend.*` | `../game/symbian3rd_license.md`; map-2009 nag issue H-LICENSE-2009 | `game_license`, `game_scene`, app smoke | **pending and open H-LICENSE-2009**; audit expected trigger before policy work |

## Open observed divergences and audit routing

These are carried forward even though the default suite is green. Severity and repro details are
maintained in `human_validation.md`.

| Issue | Current knowledge | Required parity work | Close condition |
|---|---|---|---|
| **D2-B001** | Day-2 Bully appearance cutscene hangs indefinitely; wrong state transition suspected, exact encounter/state not yet captured. | Identify shipped episode/task/command and unit; audit concrete Bully override, common Enemy transitions, cutscene/player control masks, timers and VM waits. Add entries under P13 and every implicated row. | Human continues past the encounter; real shipped-script regression enters and leaves the state; no unresolved P0/P1 row remains on that path. |
| **H-GRAPHICS-001** | Minor graphics differences from original remain; not yet decomposed. | Split into P19/P20/P08/P16 issues with native frames and exact functions. | Each discrepancy corrected or explicitly accepted with native evidence; directed pixels plus human retest. |
| **H-PERSIST-001** | Native persistence format mismatches remain despite deterministic portable saves. | P18: compare native reader/writer sections and byte ranges, including second-save asymmetries and script sidecars. | Native-justified bytes and continued gameplay, or an explicit safety difference that cannot affect valid saves. |
| **H-LICENSE-2009** | Expected license nag absent at map 2009. | P08/P10/P21-B: identify native map/door/scene trigger and compare day-1 authorization phases and default cracked policy. | Expected screen appears under the correct conditions or native evidence disproves the expectation; human retest. |
| **H-CAMERA-INPUT-001** | Camera/controls slightly off; day-1 main path still completed. | P06/P08/P09/P11: capture concrete mode/map/input and compare fixed-point transforms, thresholds and key edges. | Directed native-derived values plus representative human controls; no required-action regression. |

## Phase-gate accounting

A coverage-matrix row can be marked complete only when every reachable function in its scope has a
final entry, uncalled and error branches are dispositioned, native-derived focused tests and real
engine frames pass, and no unresolved P0/P1 item remains. Static host-call counts and fixed episode
frame budgets remain separate from dynamic branch coverage. The full serial validation matrix is
required at each phase gate and after persistence, arithmetic, renderer, or build-option changes.
