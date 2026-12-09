# Portable-to-ARM parity ledger

## Purpose and status

This is the scoped decompiled-code/disassembly parity ledger required by
`refactoring_polish_roadmap.md`. It is a working audit surface, not a declaration that the
reconstruction is already parity-complete. Native API ownership and recovery are complete; every
reachable portable implementation still needs revalidation, including uncalled branches inside
otherwise tested functions.

**State:** source-surface coverage is assigned; broad behavioral revalidation is not complete.
**Observed blockers:** **D2-B001, D2-B002, and D2-B003 are resolved** with maintainer confirmation.
D2-B004 is code-corrected by an explicit portable first-person operability correction. The native
isolated collapse remains recorded, while portable real-map/replay regressions require stable camera
separation and immediate model bounds. D2-B005 has a native-established unsafe voice edge and a
corrected host guard, with maintainer retest pending. See `human_validation.md`.
No continuous full-game completion is implied. Day 1's main path remains human-completable at its
recorded revision.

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
| P04-A | `Fixed.*`, `Color.hpp`, `Endian.hpp`, `s3dBaseMath.*`; scalar wrapping, tables, conversion, RNG/sort, vectors/quaternions | `../engine/soft3d_sdk_inventory.md`, `../formats/soft3d_models_animations.md`, `../formats/spl_format.md`; recovered native scalar/table addresses | `soft3d_math`, `soft3d_sdk_consumer`, `soft3d_spl` | session-04 P04-A complete: scalar, six recovered color APIs, endian/base-math/RNG/sort, vectors/quaternions |
| P04-B | `Geometry.*`, `BezierCurve3.*`, `Camera.*`, `CameraSpot.*`; matrices, projections, Plane/Ray/frustum, bounds, path storage | `../engine/soft3d_geometry.md`, `../formats/spl_format.md`, `../game/symbian3rd_camera.md`; matrix/projection native ledger | `soft3d_math`, `soft3d_geometry`, `soft3d_spl`, `soft3d_effects` | session-04 scoped audit complete: five recovered matrix APIs, bounds/Bezier corrections, native real-SPL validation; malformed float branch unresolved |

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

### P04-A color, endian, base-math, RNG, and sort evidence

The native bodies were re-derived from ARM listings before comparing portable code. Differential
checks execute the file-backed native instructions under Unicorn at their corrected addresses and
call the compiled portable helpers through a temporary C ABI wrapper in the ignored build tree.

| Entry | Native address / symbol / variant | Portable symbol and file | Scoped native behavior and branches | Disposition | Native-derived test / real-frame scenario | Safety difference or remaining hypothesis | Fix / evidence / Ghidra readback |
|---|---|---|---|---|---|---|---|
| P04-C01 | `0x00125914`–`0x00125bb7`; `0x001261f4`–`0x001263f3` | `Color4Clamp`, `Color4ClampRGB`, `src/soft3d/Color.hpp` | Repeated signed `FixedGreater`/`FixedLess` calls clamp X/Y/Z in offset order. Only the first body continues to W at `0x00125b04`; the second returns at `0x001263e4`. | corrected | 180 RGBA random cases, 250 recovered RGB random cases, aliasing, directed W-preservation fixture. | None. | Recovered `Color4ClampRGB`; second body renamed `Color4_ClampRGB`, typed, plated, tagged, saved/read back. |
| P04-C02 | `0x00125bb8`–`0x00125cc3`; `0x001263f4`–`0x001264c3` | `Color4Negate`, `Color4NegateRGB`, `src/soft3d/Color.hpp` | `FixedSubtract(0x10000, component)` writes XYZ in both bodies; only the first writes W at `0x00125c78`–`0x00125cb0`. No clamp. | corrected | Random/extreme differential corpus and aliasing; directed output-W sentinel. | None. | Recovered output-reference RGB API; renamed/prototyped/plated native body and read back. |
| P04-C03 | `0x00125cc4`–`0x00125e6f`; `0x001264c4`–`0x00126657` | `Color4AdjustContrast`, `Color4AdjustContrastRGB`, `src/soft3d/Color.hpp` | Each RGB term is wrapped `0x8000 + contrast*(input-0x8000)`. First body copies W and calls RGBA clamp; second has no W copy and calls RGB-only clamp at `0x00126644`. | corrected | 180 primary and 250 recovered random cases, aliasing, negative/over-unity contrast, W sentinel. | None. | Recovered distinct RGB variant instead of treating it as a duplicate; native rename/signature/plate read back. |
| P04-C04 | `0x00125e70`–`0x0012605f`; `0x00126658`–`0x0012682f` | `Color4AdjustSaturation`, `Color4AdjustSaturationRGB`, `src/soft3d/Color.hpp` | Literal constructions at `0x00125e8c`, `0x00125eb8`, `0x00125efc` yield `0x3666`, `0xb724`, `0x1275`; instructions form luma, then `luma + saturation*(component-luma)`. RGBA body copies W at `0x00126030`; RGB body does not. | corrected | 250 random cases per recovered body plus 40 aliasing cases; pure-red/green zero-saturation native-derived tests. | None. | These were false contrast duplicates. Added both portable saturation APIs with exact coefficient/add order; native names/prototypes/plates corrected and read back. |
| P04-C05 | `0x00126060`–`0x001261f3`; `0x00126830`–`0x00126967` | `Color4Lerp`, `Color4LerpRGB`, `src/soft3d/Color.hpp` | Wrapped delta, fixed multiply, wrapped add in component order. First body processes W and calls RGBA clamp; second stops after Z and calls RGB-only clamp at `0x00126954`. | corrected | Extrapolation, extremes, 250 recovered random cases, first-input aliasing, output-W sentinel. | None. | Recovered `Color4LerpRGB`; native body renamed/prototyped/plated and read back. |
| P04-C06 | `0x0001dda4`–`0x0001de6b`, `0x00061d0c`–`0x00061dcb`; `0x000e4990`–`0x000e49d7` | `PackRgb565`, `ExpandRgb565`, `src/soft3d/Color.hpp` | STRB narrows R/G/B before LSR 3/2/3 and shifts 11/5/0. Expansion masks `f800/07e0/001f` then shifts 8/5/3; no replicated low bits. | matches | 788 packing cases and all 65,536 expansion values differentially compared; direct portable fixtures. | None. | Added direct tests; pack prototypes named by argument, plates saved/read back. |
| P04-C07 | `0x00117d60`, `0x00117e18`, `0x00118eb8`, `0x00118fcc` | `Read16BE`, `Read32BE`, `Read32LE`, `Append16BE`, `src/soft3d/Endian.hpp` | Native typed streams use LDRB and shifts 24/16/8/0 for BE reads, ASR then STRB for BE writes. LE helper matches native ARM word consumers in license/save paths; no host-endian cast is used. | matches | Directed asymmetric byte fixture `80 01 23 45`, append preservation, existing stream/license/save suites. | Stream bounds/sentinel behavior remains owned by P05/P18, not reclassified here. | Added direct helper tests; four native endian plates saved/read back. |
| P04-C08 | `0x0012a0e4`–`0x0012a17b`; `0x0012a17c`–`0x0012a1f7` | `GetPow2`, `ConvPow2`, `src/soft3d/s3dBaseMath.cpp` | Unsigned `cmp/bcs` probes double from 2. Exact powers return exponent/value, zero and nonpowers follow native sentinel paths. Above `0x80000000`, the native probe wraps to zero and does not terminate. | intentional portable safety difference | Every exact power and 505 other terminating inputs per helper differentially checked; all 32 exponents in persistent tests. | Portable returns `-1`/`0` above `0x80000000` instead of hanging. | Existing guards retained; native plates already matched derived semantics. |
| P04-C09 | `0x0009a270`–`0x0009a30f` | `RandomGenerator::SetSeed/Next`, `src/soft3d/s3dBaseMath.cpp` | Shift/add network at `0x0009a2c0`–`0x0009a2e4` forms multiplier `0x343fd`; additions form `0x269ec3`; ASR/LSL/LSR yields `(state>>16)&0x7fff`. | matches | 100 seeds × 12 consecutive draws, comparing both returned values and wrapped state after every draw. | No extra or missing draw introduced by this audit. | No code change; native plates replaced with verified semantics and read back. |
| P04-C10 | `0x0009a0dc`; `0x0009a310`, `0x0009a734`, `0x0009ab70`; `0x0009afac`, `0x0009b0a8`, `0x0009b1a4`; swaps `0x0009b050`, `0x0009b14c`, `0x0009b248` | `Qsort`, internal `QsortWidth`/`SortSmall`/`SwapAt`, `src/soft3d/s3dBaseMath.cpp` | Signed `count<=1` and widths other than 1/2/4 return. Partitions <=8 select a strict-comparator maximum, swap to last, and decrement; larger partitions use signed comparator results and unsigned pointer guards exactly as listed. | corrected | 252 arrays across widths 1/2/4, sizes 0–14/16/17/31/32/63/64, duplicate-heavy random keys; exact final byte permutations match, not just sortedness. | Index-based portable traversal avoids native before-array pointer formation; valid comparisons/swaps are unchanged. | No algorithm change. Three falsely named `InsertionSort*` bodies renamed `SelectionSort*`, typed/plated/tagged/read back. |

#### P04-A1 handoff and systemic sweep

- Changed portable surface: six missing native color APIs were recovered, not merely relabeled.
  Existing RGBA behavior is unchanged; new RGB-only functions preserve output W exactly. Focused
  `soft3d_math` passes, as do 250 randomized native comparisons per recovered family and aliasing cases.
- The false-duplicate sweep covered every native `Color4_*Duplicate` body. It found five distinct
  RGB/RGB-saturation counterparts and two saturation routines mislabeled as contrast; all are now
  implemented. `PackRgb565Duplicate` was independently read and has identical pixel stores, differing
  only in the unused explicit return-pointer sequence, so no second packing algorithm is needed.
- Endian validation was limited to the standalone helpers and their direct native instruction/data
  counterparts. Full stream bounds and license protocol behavior remain in P05/P18/P21. RNG draw
  ordering in concrete enemies remains assigned to P14; this batch validates the generator itself.
- No observed game bug, including D2-B001 or camera/input differences, is claimed root-caused here.
  No unresolved P04-A1 item remains. The next batch applies the same duplicate/control-flow/arithmetic
  checks to all portable Vec2/Vec3/Vec4 and quaternion functions.

### P04-A vector and quaternion evidence

Each portable operation below was compared with native execution after reading its ARM body. The
random corpus includes signed extremes and overflow-heavy matrices; length/normalization uses an
additional bounded corpus that terminates every native range-reduction loop. Thirty-case aliasing
sweeps covered affine/projective/direction transforms, Vec2/Vec4 normalization, and Vec3 cross.

| Entry | Native address / symbol / variant | Portable symbol and file | Scoped native behavior and branches | Disposition | Native-derived test / real-frame scenario | Safety difference or remaining hypothesis | Fix / evidence / Ghidra readback |
|---|---|---|---|---|---|---|---|
| P04-V01 | `0x00061bf8`, `0x00061ca0`, `0x0012968c`, `0x00129200` | Vec2 `Dot`, `SquaredLength`, `Length`, `Normalize`, `src/soft3d/Fixed.hpp/.cpp` | Separate FixedMultiply results and wrapped adds feed sqrt/inverse-sqrt; normalization scales X then Y. | matches | 80 random/extreme cases per operation, zero and overflow-prone persistent fixtures. | None. | Generic native Vec2 prototypes corrected; plates saved/read back. |
| P04-V02 | `0x001292a0`, `0x001293c0`, `0x0012959c` | Vec2 `Transform`, `TransformPerspective`, `TransformDirection` | Native output/input/matrix order; affine rows include +12/+13, direction omits them, projective computes reciprocal W before affine outputs. | matches | 80 arbitrary 16-entry matrices plus zero/unit/nonunit-W directed fixtures and 30 aliasing cases. | None. | No code change; native plates saved/read back. |
| P04-V03 | `0x00010f08`, `0x00010ff0`, `0x000112c4`, `0x00011454`, `0x00011750`, `0x00013860`, `0x00013be0`, `0x00013c7c`, `0x0001dc70`; arithmetic `0x00010f6c`, `0x00011054`, `0x000110d8` | Vec3 value copy/zero/equality and `Add`, `Subtract`, `Scale`, `src/soft3d/Fixed.hpp` | Offset order is X/Y/Z. Copies and default initialization are ordinary value semantics; compound operations and equality short-circuit in component order. Arithmetic wraps per component. | matches | 80 random arithmetic cases, exact directed basis fixtures, component-wise source review of value operations. | No separate portable compound-assignment/copy wrappers are needed; no behavior is invented for them. | Vec3 subtract/scale prototypes corrected; native plates saved/read back. |
| P04-V04 | `0x00127e84`–`0x00127ebf`; `0x0012912c`–`0x001291c7`; `0x001296f4` | Vec3 `Dot`, `SquaredLength`, `SquaredDistance` | Dot uses `smull` + two `smlal` at `0x00127ea4`–`0x00127eac` and one final extraction. Squared length/distance use separately rounded FixedMultiply and wrapped adds. | matches | 80 extreme random pairs distinguish 64-bit accumulation from per-component rounding; directed 32*one/14*one/12*one tests. | None. | Added basic persistent fixtures; native plates make the arithmetic distinction explicit. |
| P04-V05 | `0x00127a04`–`0x00127b8f`; `0x00127b90`–`0x00127e83` | Vec3 `Length`, `Normalize`, `src/soft3d/Fixed.hpp` | Wrapped abs-sum, signed `>0xb50000` range loop, shift+=2. Normalize's `<0x4000` branch uses <<12/inverse-root/>>shift and input<<6; ordinary branch multiplies original input. | matches | 200 bounded range-reduction cases including zero/tiny/shift boundaries, plus directed 3-4-0 fixtures. | Native and portable both remain nonterminating when wrapped positive abs-sum exceeds `0x6a000000`: the doubling threshold wraps through zero. Derived from ARM; not executed as a hanging test. | No code change; key ARM loop/branch semantics plated and read back. |
| P04-V06 | `0x00127ec0`, `0x00127ffc`, `0x00128074`, `0x00128114` | `Cross`, `LerpVec3`, `MultiplyComponents`, `AddComponents` | Native cross minors/signs and per-component lerp product extraction match. Both component helpers deliberately repeat `input.x` for every output. | matches | 80 random/extreme cases; 30 left-input cross-alias cases; directed repeated-X and negative-fraction tests. | None. | No code change; native quirk plates saved/read back. |
| P04-V07 | `0x001281b4`, `0x001282cc`, `0x001283e4`, `0x001284fc`; `0x00128944`, `0x00128a1c`, `0x00128d5c` | Vec3 `RotateX/Y/Z`, `Rotate`, `Transform`, `TransformPerspective`, `TransformDirection` | Euler Z is the fifth stack argument; coefficient/sign grouping is native. Affine transform uses 64-bit dot rows, projective/direction use separate fixed products; direction has no translation. | matches | 80 random vectors/matrices/angle triples; native-derived Euler fixture `(-72702,186400,-141769)`; basis rotations and aliasing. | Host-math trigonometry remains the explicit nonfaithful variant. | Added missing basic rotation/affine fixtures; native plates saved/read back. |
| P04-V08 | `0x0012a1f8`–`0x0012a563` `FixedVec3_AngleXZ` | `Vec3AngleXZ`, `src/soft3d/Fixed.cpp` | Four sign quadrants use strict dominance; branches select asin/acos and offsets 0/0x1000/0x2000. Final `ldrsh` at `0x0012a554` sign-extends one signed-short result. | matches | 80 random plus every axis/quadrant/tie persistent fixture. | None. | Renamed from misleading `ComputeAngles`, corrected return to short, plated/tagged/read back. |
| P04-V09 | Normalize `0x00126c40`/`0x0012afa8`; length `0x00126e54`/`0x0012b0a0`; squared `0x00126f30`/`0x0012b17c`; dot `0x00127418`/`0x0012b24c` | Vec4 `NormalizeVec4`, `Length`, `SquaredLength`, `Dot` | Each alleged duplicate pair was independently executed. All use four separate fixed products, wrapped adds, and the same sqrt/inverse-sqrt behavior. | matches | 80 random/extreme cases against every body in every pair, not just one representative. | None. | False-duplicate sweep found no Vec4 sibling of the color defect. Generic duplicate prototypes corrected and plated. |
| P04-V10 | `0x00126d38`, `0x00127000`, `0x001274ec`, `0x001300cc`, `0x00127678` | `DivideVec4ByW`, `Cross3`, `LerpVec4`, `NormalizeRobust`, `TransformVec4` | W==1 leaves all output untouched; otherwise reciprocal/xyz/W=1. Robust range uses XYZ but scales W too. Lerp has no quaternion sign correction; matrix transform covers all four rows. | matches | 80 random cases, 200 bounded robust-normalization cases, preinitialized-output and zero/unit-W directed tests. | Empty/zero inputs follow native fixed helpers; no new guard added. | No code change; native plates saved/read back. |
| P04-V11 | `0x0012ad38`, `0x0012ade8`, `0x0012ae8c`, `0x0012b320` | `QuaternionIdentity`, `QuaternionConjugate`, `QuaternionInverse`, `QuaternionFromAxisAngle` | Identity (0,0,0,1), XYZ-only conjugation, normalized-conjugate inverse (not squared-norm inverse), and unnormalized-axis half-angle construction. | matches | 80 random/extreme cases plus identity/zero/nonunit/unnormalized-axis directed tests. | None. | No code change; native plates saved/read back. |
| P04-V12 | `0x0012b40c`, `0x0012bbe0`, `0x0012bf1c`, `0x0012c2a4`, `0x0012c47c` | `QuaternionFromMatrix`, `QuaternionFromEuler`, `QuaternionLerp`, `QuaternionToAxisAngle`, `QuaternionToMatrix` | Signed trace/diagonal branches and three >=0x28f root guards; native Euler products; negative-dot second-quaternion negation without normalize; axis fallback and doubled angle; doubled-product matrix entries. | matches | 80 arbitrary matrices/quats/angles per entry, directed all-four matrix branches/root guards/fallbacks and host-math-conditional fixtures. | None. | No code change; native plates saved/read back. |

#### P04-A2 handoff and systemic sweep

- No portable arithmetic or control-flow divergence was found in the scoped vector/quaternion
  surface. Added tests cover formerly indirect basic Vec3 arithmetic, cross/length/normalization,
  axis/Euler rotations, and affine transform. `soft3d_math` passes.
- Every native entry containing `Duplicate` in the Vec4 family was independently compared; all four
  pairs are true equivalents. No missing vector/quaternion API was falsely suppressed as a duplicate.
  Small native copy/zero/compound-assignment bodies remain represented by C++ value semantics rather
  than redundant public algorithms.
- Signedness and branch sweeps confirmed the angle's final signed-short reload, quaternion diagonal
  comparisons/root guards, strict Vec3 quadrant tests, DivideByW untouched-output branch, and all
  normalization range/small-value paths. Thirty-case output/input aliasing probes found no mismatch.
- Coverage is the complete currently implemented Vec2/Vec3/Vec4/quaternion helper surface, not every
  native vector-like API in the binary and not game-owned camera controllers. No observed game issue
  is claimed fixed. P04-A is now complete; matrices, bounds/geometry, SPL, and generic cameras remain.

### P04-B matrices, bounds, geometry, SPL, and camera evidence

All native calls in this section use the checked Unicorn harness: a call that exhausts its budget or
returns anywhere except the sentinel is a failed observation, not a numeric result. Imported runtime
stubs are limited to allocation, memory copy, signed integer division, and finite float conversion;
all scoped arithmetic/control flow executes original ARM instructions.

| Entry | Native address / symbol / variant | Portable symbol and file | Scoped native behavior and branches | Disposition | Native-derived test / real-frame scenario | Safety difference or remaining hypothesis | Fix / evidence / Ghidra readback |
|---|---|---|---|---|---|---|---|
| P04-M01 | `0x0011ac98`; `0x0011b110`; determinants `0x0011b804`, `0x0011b708`, `0x0011b370` | `Multiply`, `Matrix4::Identity`, determinant helpers, `src/soft3d/Fixed.hpp/.cpp` | Multiply accumulates signed 64-bit products once per output. Native determinant bodies are 2x2/nine-scalar-3x3/full-4x4 respectively, despite previous shifted names. | matches | 60 arbitrary matrix pairs and scalar minors/full determinants; exact directed entries. | None. | No arithmetic change; three determinant names/prototypes corrected, plated/read back. |
| P04-M02 | `0x0011b874`; `0x0011bbac` | `Transpose`, recovered `Transpose3x3` | Full transpose covers all 16. 3x3 separate output preserves entries 3/7/11/12/13/14/15; in-place swaps (1,4),(2,8),(6,9) and additionally (7,13). | corrected | 60 random matrices against every separate and alias path; exact 1–16 persistent fixtures. | None; extra in-place swap is intentionally reproduced. | Recovered missing native-style `Transpose3x3(output,input)`; false duplicate renamed/plated/tagged/read back. |
| P04-M03 | `0x00120344`–`0x00120c4f`; `0x00120c50`–`0x0012116b` | Recovered `RotateQuaternion`, `QuaternionRotationMatrix` | Not multiplies. Squared-norm diagonals, opposite skew signs, m15=norm². Mutation updates columns 0–2 across four rows, leaves m12–14 unchanged, and scales m15. | corrected | 300 random quaternion/matrix cases per body; nonunit W-only directed factory/mutation fixtures. | None. | Added both APIs; native names/prototypes/plates corrected from `Matrix4_Multiply*`, saved/read back. |
| P04-M04 | `0x0011be64`, `0x001291c8`, `0x0011cc90` | `Inverse`, `Inverse3x3` | Full cofactor/inverse determinant order and separate 3x3 threshold/copy behavior match. | intentional portable safety difference | 60 random matrices per full body/wrapper and 3x3 body; singular/general persistent fixtures. | Portable value return zero-initializes seven non-3x3 entries native leaves untouched. | No code change; native plates saved/read back. |
| P04-M05 | `0x00130414`–`0x0013077f` | `TransformInverse`, `src/soft3d/Fixed.cpp` | Inversion itself matched. Subsequent output X/Y/Z/W uses contiguous inverse entries 0–3/4–7/8–11/12–15, not strided `TransformVec4` rows. | corrected | 60 random matrix/vector cases; native translation result `(1,2,3,-13)*one`. | None. | Replaced delegated transform with native contiguous-row expression; prototype/plate saved/read back. |
| P04-M06 | Scale/translate `0x0011d2d4`–`0x0011d8d3`; rotations `0x0011d8d4`–`0x00120343`; `0x000ec4a4`; values/reflection/plane `0x00123820`–`0x001240e7` | Scale/translation/axis/Euler factories and mutators, `AxesMatrix`, `MatrixFromValues`, `ReflectionMatrix`, `PlaneProjectionMatrix` | Cached column pairs, individual fixed products/adds, native matrix signs/order and 16-scalar stack layout match. `0x0011d698` is translation factory; `0x0011e1bc` is Y factory. | matches | 60 random matrices/axes/angles per operation and 100 reflection/plane/axes/value cases; exact factory tests. | None. | Corrected two native names/signatures; comprehensive plates read back. |
| P04-M07 | `0x0012116c`; `0x001214b8` | `LookAt`, recovered `LookAtNegativeZ` | Positive-Z body uses target-position and raw signed right<=0x4000 fallback without abs; negative-Z body uses position-target and has no fallback. | corrected | 60 terminating random cases per body; native signed-fallback matrix `(-63488,-15872,...)`; identity/opposite-direction fixtures. | Both native/portable can enter nonterminating normalization after extreme fallback wrapping; not “fixed.” | Corrected fallback condition and recovered second convention; native names/plates saved/read back. |
| P04-M08 | Projection bodies `0x00121738`–`0x0012381f`; tangent bodies `0x001223ac`, `0x00122674` | All orthographic/perspective/frustum/viewport variants; recovered `PerspectiveTanMatrixPositiveDepth`; `Camera::ApplyProjection` | Every depth/W sign variant differs. Camera tangent body is positive far/(far-near), m11=+1; `0x00122674` is negative far/(near-far), m11=-1. Viewport truncates integer halves and uses raw far-near. | corrected | 100 random cases per factory plus 200 per tangent body; exact default/setter Camera scales/matrices. | None. | Recovered positive tangent factory and routed Camera through it without value/hash changes; native names/plates read back. |
| P04-M09 | `0x000e7980`; `0x00128f50`; `0x0012907c` | `Project`, `Unproject`, `src/soft3d/Fixed.cpp` | Vec4_FromVec3 explicitly stores W=0. Project applies world/view/projection, reciprocal W, viewport. Unproject applies inverse viewport/projection/view/world without final divide. | corrected | 60 random full transform chains; native identity/translation zero results, non-round-trip `(-2,-4,-6)*one`, perspective Z `0x14000`. | None. | Changed initial W from 1 to 0 and corrected tests; native plates document nonstandard behavior. |
| P04-G01 | `0x0006df60`; `0x00126968` | `Bounds`, `ResetBounds`, `src/soft3d/Geometry.hpp`; Enemy/Lord propagation | ObjectBounds_Set stores six scalars directly, no sorting. Invalid literals are +0x270f0000 minima and -0x270f0000 maxima. | corrected | 150 random bounds cases; reversed constructor and exact sentinel persistent fixtures. | None. | Removed component sorting and INT32 sentinels; propagated reset to five native-confirmed Enemy/Lord sites; prototypes/plates read back. |
| P04-G02 | `0x000139cc`, `0x00013b30`, `0x000223a0`, `0x00126a20`, `0x00126b6c`, `0x0012a564` | `Overlaps`, `Translate`, `Contains`, `Expand`, `Center`, `SegmentHitsBounds` | Inclusive comparisons, native point/bounds argument order, wrapped center sum/ASR1, strict segment rejection branches. | matches | 150 random and swapped bounds/segment cases plus touching, zero-length and reversed persistent tests. | None. | Added direct coverage; native plates saved/read back. |
| P04-G03 | Plane/Ray `0x00081298`, `0x0012ac38`, `0x00124118`–`0x001241bc`, `0x00129a0c`–`0x0012a0e3`, `0x0012acb4`, `0x0012ab14`, `0x000cf8ec` | Plane/Ray construction, distance/intersection, `Slide`, `OutsideFrustum` | Native direction-translation quirk, signed projection thresholds, nested root, parallel/behind behavior, 0x1028f slide factor and five-plane -W comparisons match. | matches | 150 small-finite random cases with preinitialized optional outputs; directed threshold/behind/frustum tests. | Extreme intermediate overflow can intentionally reach nonterminating Vec3 length loop; excluded only from random terminating corpus. | No code change; native plates saved/read back. |
| P04-G04 | FromPlane `0x0012c9d8`/`0x0012cdd0`; ownership `0x0012d1c8`, `0x0012d304`, `0x0012fefc`, `0x0012ffc8`; algorithms `0x0012d3bc`–`0x0012da7b`, `0x0012fb18` | PointCloud construction/copy/reverse/allocation, plane/area/bounds/center/optimize/classify/validate | Both FromPlane bodies are true equivalents. Exact point order/count, sentinel bounds, fixed average, cyclic optimize and native result/check order match for valid nonempty input. | intentional portable safety difference | 100 random clouds per operation plus all directed result codes/dominant axes. | Empty plane/center/optimize guards and vector ownership avoid native invalid access/leaks; valid outputs match. | Reset sentinel corrected; native plates saved/read back. |
| P04-G05 | `0x0012dbd4`, `0x0012e56c`, `0x0012ef20` | `ClipPositiveInPlace`, `ClippedPositive`; two-sided native omitted | Native in-place body returned count zero in every random valid case; allocating variants lose outputs/leak. Portable implements intended usable clipping. | intentional portable safety difference | 100 native/portable clip-count observations plus exact directed intersection order fixtures. | This is operability/ownership divergence, not a claim that native returned usable clouds. No reachable gameplay caller was rerouted. | Existing safety boundary retained and documented with stronger native evidence; plates read back. |
| P04-S32 | `0x00084380`, `0x000849f8`, `0x00085c00` | `BezierCurve3::Rebuild`, binomial coefficients, `Refine` | Triangular binomial matrix and difference arrays, allocation layout and degree-elevation weights match. | matches | 60 curves of degrees 1–5 comparing complete points/matrix rows/differences before/after refine. | None. | No code change; native plates saved/read back. |
| P04-S33 | `0x000854e4`, `0x00085738`, `0x00085994` | Bezier position/first/second evaluation | No native clamp in any evaluator; each computes 1-time directly. Native recurrence and derivative scales match. | corrected | 60 curves × 11 times including -2,-1,-1LSB,0,half,1,>1 × all three orders. | Collection-level clamps remain separate and correct. | Removed inner ClampTime; added negative/>1 linear fixtures; prototypes/plates read back. |
| P04-S34 | `0x00084b10` | `BezierCurve3::Reset` | Stores zero to offsets 0/0c/10/14 only; pointCount(+4) and segmentCount(+8) remain unchanged. | corrected | 60 native Reset observations checking all null pointers and retained counts; persistent empty-storage/count tests. | Portable post-reset evaluators return zero rather than native null dereference. | Retain counts while clearing vectors; added derivative/matrix guards; plate saved/read back. |
| P04-S35 | `0x00084c30`, `0x00085ecc`; actual `Tools/outdir/common/1000.spl` | `ParseSplCameraPaths`, `LoadSplCameraResource` | File is count 11 + eleven 180-byte cubic records = 1,984 bytes. Native cursor advances exactly 180 each time and returns boolean 1; Append rebuilds/discards serialized NaN matrix padding. Complete knots/matrix/differences/timing match. | intentional portable safety difference | Native parse/append of all 11 real records, byte offsets/count/hash, existing real resource test. | Native Parse returns bool and native loader is void; portable checked APIs expose `result`/error codes. Valid finite payload content matches; malformed float conversion is P04-S37. | No valid-file code change; real bytes and full native outputs match. |
| P04-S37 | `0x00084c30` calls imported `__aeabi_f2iz` `0x0013a05c` | `ReadFixedPoint`, `src/soft3d/BezierCurve3.cpp` | Portable rejects nonfinite/out-of-range knot floats. Native conversion result for NaN/Inf/overflow cannot be derived from the import thunk. | unresolved | Synthetic malformed knot fixtures cover portable rejection; native expected sentinel is unknown, so no native-derived expectation was invented. | UNVERIFIED: recover the Symbian soft-float runtime body or trace NaN/Inf/out-of-range `__aeabi_f2iz`; shipped unused NaN matrix padding is discarded and does not resolve knot behavior. | `UNVERIFIED` bookmark at `0x00084c30` saved/read back. |
| P04-S36 | `0x00086220`–`0x000883fc` | CameraPathCollection append/timing/evaluate/edit/transform/bounds/copy/reset | Control-polygon lengths, cumulative times, global/local clamps, endpoint propagation and no timing rebuild after translate/transform match. | matches | 40 collections × 11 global times for position/derivative plus complete contents after every edit/remove/reset/bounds operation. | Capacity/index guards remain portable safety boundaries; collection second derivative is a composition of verified selection plus native curve second derivative. | No code change; constructor duplicate streams match; plates saved/read back. |
| P04-C11 | `0x000fc238`/`0x000fc8c0`, `0x0006dc60`, `0x000fcf48`, `0x000fd138`, `0x000fd41c`, `0x000fd564` | `Camera`, `src/soft3d/Camera.cpp` | Constructor angle*aspect vs setter angle/aspect, ignored near/far, positive projection, roll branches and 16-bit narrowing match. Both tangent half angles use signed ASR 1 before narrowing. Native SetLookAt and UpdateRoll are separate; portable combines their resulting state. | corrected | Exact default/setter projection/scales, native high-bit angle `0xfedc` scales `(-123997612,-69941114,-34,-61)` and projection, signed fallback fixture, 484 real menu frames with unchanged hashes. | Renderer call ordering is wrapped, but resulting view/projection/position state and real frames agree. | Corrected unsigned-cast half-angle shifts; recovered positive factory routed into Camera; native plates and duplicate-stream proof saved/read back. |
| P04-C12 | Path `0x0007cc44`/`0x0007ec08`; spot `0x00022570`, `0x000226c8` | `CameraPathController`, `CameraSpot`, `DummySpot` | Start snap polarity, pre-increment desired position, post-increment target derivative, 136-unit step at speed 30, 0x1999 smoothing, loop/completion and spot offset stores match. | matches | Directed start/update/loop/completion tests and real menu wrap at 482/484 frames. | Game-owned eight-mode controller remains P08, not covered by this reusable wrapper entry. | No code change; native plates saved/read back. |

#### P04-B handoff and systemic sweep

- Recovered four missing native matrix operations (`Transpose3x3`, `QuaternionRotationMatrix`,
  `RotateQuaternion`, `LookAtNegativeZ`) and one positive tangent/aspect perspective factory. Corrected
  TransformInverse, Project W, LookAt's signed fallback, direct bounds construction, invalid-bounds
  sentinel and all five native-confirmed Enemy/Lord dependents, Bezier extrapolation, and Reset counts.
- False-duplicate sweep covered every scoped Color/Vec4/Matrix/PointCloud body and normalized every
  Bezier/collection/Camera constructor/destructor pair. True duplicates are identified; false ones are
  implemented. No unreviewed `Duplicate` label remains in the P04 surface.
- Matrix differential coverage: 60 random general cases plus 100 projection cases and 200 per tangent
  body. Geometry: 150 random cases; PointCloud: 100; Bezier: 60 complete curves and 40 collections;
  real SPL native parse covers all 1,984 bytes. Real menu frames remain exact after Camera routing.
- No human issue is claimed closed. The LookAt and bounds corrections are candidates for later
  camera/combat scenario review, but existing exact menu frames are unchanged and D2-B001 was not
  exercised to its failing encounter. The only new unresolved item is malformed nonfinite/out-of-range
  SPL soft-float conversion at P04-S37; it is below the two inherited scalar zero-divisor unknowns.
- P04-A and P04-B now cover their complete current portable math/geometry/SPL/generic-camera surface.
  Game camera modes, rendering consumers, enemy encounters, persistence, and all other matrix rows are
  not implicitly revalidated by this completion claim.

### Base IO, streams, archives, resources, and images

| Scope ID | Portable files/symbols | Native starting points | Existing test baseline | Matrix state |
|---|---|---|---|---|
| P05-A | `s3dBase.*`, `s3dCommon.hpp`, `s3dIO.*`, `s3dLog.*`; shared host `File.*`, `StdioLog.*` | `../engine/symbian3rd_io.md`, `../engine/symbian3rd_logging.md`, `../engine/soft3d_sdk_inventory.md` | `soft3d_io`, `soft3d_log`, `soft3d_stream` | session-05 complete: strict modes, octal ASR quirk, 6,642 native formatter comparisons |
| P05-B | `Stream.*`, `s3dMemory.hpp`, `s3dMemInfo.hpp`, `s3dExit.hpp`; Linux/Windows `Memory.cpp` | `../engine/symbian3rd_streams.md`, `../engine/symbian3rd_debug.md` | `soft3d_stream`, `soft3d_sdk_consumer` | session-05 complete: sentinel/growth/typed IO, exact assign/append, explicit unsafe-edge differences |
| P05-C | `s3dFilePak.*`, `s3dResManager.*`, `Resource.*`; both SPK layouts and four cache levels | `../formats/filepak_api.md`, `../engine/resmanager_api.md` | `soft3d_filepak`, `soft3d_resmanager`, applicable English tests | session-05 complete: real archive structure, both modes/layouts, cache lifecycle and duplicate-insert quirk |
| P05-D | `AudioData.*` compressed ownership/decode boundaries; `s3dImageLoader.*` STX/TGA paths | `../engine/symbian3rd_audio.md`, `../engine/symbian3rd_image.md`, `../engine/resource_parsing_api.md` | `soft3d_audio`, `soft3d_image`, WAR variant | session-05 complete: 419 SAU and 124 TGA native cases; mixer remains P21-A |
| P05-E | `ObjectRes.*`, `Animation.*`, `TextureRes.*` resource parsing and ownership | `../engine/resource_parsing_api.md`, `../formats/soft3d_models_animations.md`, `../formats/s3dtex_format.md` | `soft3d_effects`, `soft3d_engine`, `soft3d_sdk_resource` | session-05 complete: 12 full native parser cases; runtime model/animation behavior remains P19 |

### P05-A base IO, formatting, and logging evidence

Audited source baseline: `0777894a79aa545a8a80aa6af5cccae00df9577b`, plus the corrections below.
Native bodies were read as ARM listings before comparison. Formatter differential tests executed
`0x000acf60` under Unicorn, with only unsigned division and `memcpy` imports modeled, against the
compiled portable formatter.

| Entry | Native address / symbol / variant | Portable symbol and file | Scoped native behavior and branches | Disposition | Native-derived test / real-frame scenario | Safety difference or remaining hypothesis | Fix / evidence / Ghidra readback |
|---|---|---|---|---|---|---|---|
| P05-A01 | `0x0000f258`, `0x0000f350`; `0x0000f21c`, `0x0000f004` | `s3dBase`, `s3dIO` construction/destruction, `src/soft3d/s3dBase.*`, `s3dIO.*` | Base engine starts null and SetEngine stores offset +4. IO construction does not initialize its platform-file pointer and its destructor does not close it. | intentional portable safety difference | Focused IO lifecycle and close/reopen tests. | Portable null-initializes the file pointer; explicit Close deletes it and clears it. This avoids native uninitialized/null close faults without changing successful opens. | ARM stores/branches match; no public layout change. |
| P05-A02 | `0x000ac628`–`0x000ac787`, `0x000aad58`–`0x000aaf87`; narrow `0x000ab308`, `0x000aacdc`; reopen `0x000ac788`, `0x000ab464` | `s3dIO::Open/Reopen`, `platform::File::Open`, `src/soft3d/s3dIO.cpp`, `src/platform/File.cpp` | Mode parser accepts r/w/a/b/t/+ in any order and rejects every other character, including trailing characters. Empty and b-only modes select read. w truncates/creates; a creates if needed and seeks end **once**; + selects update. | corrected | Added wide `br+`, empty-mode, `rbjunk` rejection, initial append and post-seek overwrite tests; existing narrow invalid/reopen coverage. | Host canonicalizes native flags to stdio modes; POSIX separators and application-root mapping remain host path adaptations. | Replaced permissive direct `fopen` forwarding with native-flag validation. Native a uses nontruncating update/create plus initial end seek, not stdio forced-EOF append. |
| P05-A03 | `0x000ab4a8`, `0x000ab600`, `0x000ab69c`, `0x000ab7d0`, `0x000ab864`, `0x000ab8e4`, `0x000ab974` | IO Close/Seek/Tell/Read/Write, `src/soft3d/s3dIO.cpp`, `src/platform/File.cpp` | Read multiplies 32-bit size/count and returns bytes or -1 on platform read error; write returns 0/-1, not a byte count. Seek adds one to the public origin for the platform API. | matches | Raw/element reads, exact write bytes, seek/tell, reopen, append and truncation tests. | Portable Write now forms its byte count with unsigned multiplication, avoiding host signed-overflow UB while retaining ARM's low 32 bits. Null/unopened operations remain guarded only by normal host API preconditions. | Instruction-level match on valid files; write-product UB removed without a valid-input behavior change. |
| P05-A04 | `0x000975a4`, `0x00097614`; `0x00097680`, `0x00098b7c` | `ConvertAsciiToWide`, `ConvertUtf16ToAscii`, internal string lengths | LDRB zero-extends narrow bytes; reverse conversion stores each UTF-16 low byte; both copy the terminator and return the original output pointer. | matches | Public consumer high-byte truncation and narrow IO tests; formatter string corpus. | None for valid NUL-terminated inputs. | Native loads/stores and pointer increments match. |
| P05-A05 | `0x000aa3e4`–`0x000aa6a3`, `0x000aa6a4`–`0x000aacdb` | Wide format parser and field formatting, `src/soft3d/s3dIO.cpp` | One optional flag, decimal width/precision, conversion; width/precision may truncate. Only d zero-pads; i/u/S receive no field padding. # and + behavior is conversion-specific. | matches | 4,290 numeric and 2,352 string differential cases across flags, widths, precisions, signed extremes, empty/high-byte strings. | Fixed-size buffers remain a caller contract; malformed overlong output is not made safe. | Jump-table targets and signed comparisons checked; no field-format change. |
| P05-A06 | `0x000aa2dc`–`0x000aa3df` `OctalToWideString`; siblings `0x00099d0c`, `0x00099dcc`, `0x000aa1dc` | Numeric conversion, `src/soft3d/s3dIO.cpp` | Octal walks shifts 30,27,...,0 with **ASR**, masks 7, suppresses leading zeroes and emits none for zero. High-bit inputs therefore begin 6/7 rather than mathematical octal's 2/3. Hex ASR+mask is equivalent to unsigned grouping; signed decimal negation wraps. | corrected | Native `0x80000000 -> 60000000000`, `0xffffffff -> 77777777777`, prefixed variant, plus randomized differential corpus. | None. | Replaced generic base-8 division with native arithmetic-shift groups; `#` remains a separate prefix. |
| P05-A07 | `0x000acf60`–`0x000ad50b`, `0x000acee8`, `0x000aca80`, `0x000acca8` | `FormatWideString`, `WideSprintf`, `s3dIO::Printf/VPrintf` | Jump table covers S/X/c/d/i/o/s/u/x; unknown conversions emit nothing. VPrintf rejects formatted lengths <=0 and writes length*2 bytes. | intentional portable safety difference | Numeric/string differential corpus, every conversion family, literal percent, unknown conversion, empty VPrintf. | Portable terminates `%c` before native field-length calculation and stops a trailing bare `%`; native reads stale/out-of-range text in those malformed/uninitialized cases. | Valid conversion output matches; original unsafe `%c`/bare-percent behavior is not reproduced. |
| P05-A08 | `0x0009b2a0`, `0x0009b31c`, `0x0009b3ac`, `0x0000f298` | `s3dLog`, `StdioLog`, `NullLog`, `src/soft3d/s3dLog.*`, `src/platform/StdioLog.cpp` | Real log opens resolved log.log with w/a, writes/closes on success, drops open failures, and propagates engine to embedded IO then base. Release macro callee is empty. | matches | Default no-file test and STDIO header/append/format/missing-resource tests. | STDIO remains opt-in; relative host log.log replaces Symbian path resolution. | Call order and ignored write result match; no extra log messages added. |

P05-A systemic sweep: both wide and narrow opens use the corrected mode path; the sole `%o` call
site uses the recovered converter. No sibling numeric formatter mismatch remained in 6,642 native
comparisons. No observed game issue is claimed closed by this IO sub-batch.

### P05-B memory/file stream evidence

| Entry | Native address / symbol / variant | Portable symbol and file | Scoped native behavior and branches | Disposition | Native-derived test / real-frame scenario | Safety difference or remaining hypothesis | Fix / evidence / Ghidra readback |
|---|---|---|---|---|---|---|---|
| P05-B01 | `0x001171e8`, `0x00117298`, `0x00117388`, `0x001174b8`, `0x001175b0`; derived constructors | Stream construction/copy/destruction, `src/soft3d/Stream.cpp` | Default zeroes buffer/size/cursor; sized/from-memory constructors allocate only for positive size. Sized native construction clears four bytes, not the whole allocation; from-memory leaves cursor uninitialized. | intentional portable safety difference | Default, truncated raw input, copy, SetData and teardown tests. | Portable value-initializes cursor and allocations and checks allocation/copy pointers; native uninitialized cursor/sentinel bytes are not reproduced. | ARM field stores and positive-size branches checked. |
| P05-B02 | `0x0011773c`, `0x00117768`, `0x001177b8`, `0x001177f8`; `0x001179fc`, `0x00117a94` | Size/valid/end/seek, raw input and SetData | GetSize=size-1; IsEnd uses signed position>=size-1; valid means buffer!=null OR size==0. Seek origins 0/1/2 and strict destination<size. Raw read requires position+bytes<size; SetData stores bytes+1. | intentional portable safety difference | Exact seek boundaries, truncated reads, missing stream, 32-bit cursor/status checks. | Portable rejects negative bytes/null destinations and uses widened host arithmetic instead of ARM overflow then invalid access. | CMP/BLT/BLE branches match for valid sizes and positions. |
| P05-B03 | `0x00117c44`–`0x001183ab`; output `0x00118d18`–`0x00119653` | Typed bool/byte/int/fixed/string and vector/bounds IO | Big-endian integers, raw little-endian UTF-16 payload, first-error propagation, output sentinel maintenance. Native WriteBool writes its incoming byte directly. | intentional portable safety difference | Exact 20-byte mixed record, signed words, vectors/bounds and EOF nonmodification. | C++ bool API supplies normalized booleans; overlong UTF-16 and allocation errors are checked. Native WriteWideString ignores payload-write failure, while portable returns it. | LDRB/STRB shifts and offset order match all valid typed records. |
| P05-B04 | `0x00117f18`–`0x0011800b` | `InputStream::ReadWideString` | Signed byte count compared directly with character capacity; destination zeroed by capacity*2; zero count succeeds; payload copied without a serialized terminator. | intentional portable safety difference | Valid UTF-16 fixture plus negative, odd, over-capacity and truncated payload tests. | Portable adds null/negative-capacity, odd-byte and payload-bound checks before copying; native can overread. | LDRSH, signed BGT/BLT and capacity LSL1 verified. |
| P05-B05 | `0x001183ac`, `0x0011851c` InputFileStream constructors | `InputFileStream` | Both bodies resolve/open rb, seek end, store file length as stored size, allocate/read whole file and close immediately; last file byte is sentinel. Missing file remains valid with size zero/GetSize -1. | intentional portable safety difference | Exact file bytes `{12 34 56 78 00}`, readable size 4, missing-file status and truncation. | Portable records short reads and avoids native null allocation read; host path resolution is explicit. | Both duplicate bodies independently checked; no behavior difference found. |
| P05-B06 | `0x0011885c`, `0x00118a2c`, `0x00118b08`, `0x00118be4`; copy `0x00119dc0` | Output construction, Write/Reserve/Clear/copy | Grow while position+bytes>=capacity; new capacity=old+2*bytes, or +1 when unchanged; after write size=max(size,position+1). Clear retains allocation. | intentional portable safety difference | Mixed exact-byte record, overwrite/seek, growth and copy tests. | Portable checks negative/overflow sizes and preserves the old allocation on failure. Native replaces/leaks it and copies before null checking. | Native loop/back-branch and size CMP/BLT match successful writes. |
| P05-B07 | `0x00118c18`, `0x00118ccc` | `OutputStream::Assign/Append` | Assign clears then writes other's **stored** size. Append sets cursor=size-1 before that write. Empty+empty Append leaves size=0, cursor=-1, capacity=0; nonempty append to empty underflows native destination by one byte. | corrected | Native execution: append stored size 7/cursor 6 bytes `01 02 08 09 0a 00 00`; assign size 5/cursor 4 `08 09 0a 00 00`; empty+empty size 0/cursor `ffffffff`. Persistent exact fixtures added. | Empty+empty quirk now matches. Portable still clamps an empty destination before nonempty payload and before later writes, avoiding native underflow; status-returning APIs expose allocation failures native ignores. | Replaced empty cursor clamp with native size-1 plus a narrowly scoped safety guard. |
| P05-B08 | `0x00119654`–`0x001197bf`, `0x001197c8`–`0x00119933`; flush `0x00119cc4` | `OutputFileStream` construction/destruction/Flush | Constructors allocate the IO member even when wb open fails; open flag is +0x18. Flush checks only IO pointer +0x14, writes stored size including sentinel, ignores write result, and returns 0; null IO pointer returns 3. Destructor does not flush. | intentional portable safety difference | Exact truncation, sentinel flush, missing-open result and no implicit flush. | Portable tests the open flag and skips null/zero-size writes rather than calling native write through a failed-open IO object. | Deleted false `SoundInstance_StopFragment`/`FUN_001198e4`; recreated constructor body at `0x001197c8`–`0x00119933`, restored prototype/tags and read back full success/failure exits. |
| P05-B09 | `0x000a77ec`, `0x000a7840` | `MemTotal`, `MemRemain`, `src/platform/*/Memory.cpp`; empty `s3dMemInfo`/`s3dExit` shells | Native standalone queries return signed 32-bit total/free physical memory or -1; no methods are added to the empty shells. | intentional portable safety difference | Host total/free sanity test and engine-only consumer linkage. | Host returns 64-bit bytes to avoid modern-host overflow; platform APIs replace Symbian RMemoryInfoV1. | Native result offsets 0/+0xc and error MVN verified; no invented class behavior. |

P05-B duplicate sweep covered both InputFileStream constructors and both OutputFileStream constructors;
their ordinary behavior agrees. The false interior function was a database artifact and has been
removed. Exact native assign/append execution agrees with the new fixtures. No human-observed issue
is claimed closed by this sub-batch.

### P05-C SPK, resource paths, and cache evidence

| Entry | Native address / symbol / variant | Portable symbol and file | Scoped native behavior and branches | Disposition | Native-derived test / real-frame scenario | Safety difference or remaining hypothesis | Fix / evidence / Ghidra readback |
|---|---|---|---|---|---|---|---|
| P05-C01 | `0x0009f8bc`, `0x0009fbd8`–`0x0009fdf3`, `0x0009fdf8` | `s3dFilePak` construction/Open/Close | Signed 16-bit count; Chinese native record stride 68/path 64, absolute little-endian offsets. Streaming reads table and keeps file open; resident reads whole archive then closes. Status 3/4/8 and partial field reset match. | matches | Synthetic archives in both modes; real archive all 3,322 records checked: 51,984,563 bytes, table end and first payload 225,898, sorted names, monotonic in-range offsets. | Native streaming allocation/read checks remain absent; malformed negative/truncated counts are not made safe. Symbian path resolution is replaced by host path handling. | LDRSH, 68=((17*4)) stride and mode branches match; no parser correction. |
| P05-C02 | `0x0009fe60`–`0x000a00e4`, `0x000a00e8`, `0x000a01f0`, `0x000a0244`, `0x000a0348`, `0x000a0370` | Select/Seek/Tell/Read/count/SetEngine | Case-sensitive bytewise binary search; next offset/final archive size selects end. Seek uses three independent origin branches and unsigned pointer clamps, end inclusive. Read uses unsigned boundary compare and native end-current+1 when over end. | matches | Both modes: lookup case/missing, seek origins/invalid origin/clamps, exact payloads and intentional overread into next entry; real first/last entries. | Final-entry/memory overread remains original unsafe behavior; no extra guard added. Host-only GetEntryName is a checked inspection helper, not claimed native. | Native `0x000a02b0 add #1`, `bls/bcs` clamps and ignored underlying results verified. |
| P05-C03 | `0x0000f0c0`, `0x0000f3d4`, `0x000e4db8`, `0x000e555c`, `0x00026750`, `0x00026778` | `Resource`, `src/soft3d/Resource.*` | Zeroes path[64], name[32], directory[32], unknown; initialization copies directory/name/path then strips four extension characters and invokes virtual Load(path,filePak). Engine order IO, log, base. | matches | All four synthetic resource paths and real resources; path/name/directory exact values. | Fixed native buffer capacities remain caller contracts; no overlong-name hardening invented. | Address arithmetic at `0x000e4e28`–`0x000e4e40` independently confirms extension truncation at name[length-4]. |
| P05-C04 | `0x000e4e78`–`0x000e536b`; open wrapper `0x00071b5c` | `s3dResManager::GetResource`, `OpenGameResourceArchive` | Types 0–3 map sau/soj/sai/stx and allocation sizes; null/empty names fail. Directory normalization, ascending cache search, type-agnostic hit, lower-level promotion, load/delete-on-error match. | matches | Null/empty/invalid type/missing, all resource types, default/custom/dot/backslash directories, cache hit/promotion and reload after clear. | Invalid native type may search using an uninitialized local before its allocation default; portable returns null immediately. Portable open wrapper exposes native discarded status as a checked result. | Jump tables, signed cache-level BGE and call order checked. No valid-path divergence. |
| P05-C05 | `0x000f385c`, `0x000e5584`, `0x000e570c`, `0x000e5640`, `0x000e5b18`, `0x000e5bd0`, `0x000e5c5c` | Internal `s3dResManager::Cache` | Four caches of 256 native 0x108-byte bucket records; hash=(hash*33+UTF16)%count. Find/remove chain behavior and distinct-key tail insertion match. Native Insert compares bucket-record garbage and skips the last actual node's key, accepting duplicate keys. | intentional portable safety difference | Distinct keys/cache collisions exercised through resources; native execution inserted the same key twice, returned 1 both times and linked two nodes. | Portable rejects duplicates deterministically, avoiding ambiguous nodes and double resource deletion during cache clear. GetResource lookup-before-insert makes this helper edge unreachable through the valid public manager path. | Created/read back ResourceCache (8), ResourceCacheNode (0x108), PointerVector (0x10); corrected all helper prototypes. |
| P05-C06 | `0x000e5390`, `0x000e549c`, `0x000f3450`, `0x000f3bf4`; collector `0x000e5980` | ClearCache/ReleaseResource/manager lifecycle | Destructor clears levels 0–3, closes FilePak, destroys caches/base. Clear gathers resource pointers, deletes resources then nodes; release removes first matching path then deletes even if no node was found. | intentional portable safety difference | Every level cleared, null release, repeated reload/teardown and real resource manager destruction. ASan map-1004 enemy execution no longer dereferences freed pooled-enemy animations. | Portable `retiredResources` retains evicted/released objects until manager destruction, rather than reproducing native dangling pointers. Lookup/removal order and native deletion semantics remain documented separately. | `0x000e5980` was falsely named `Bsp_CollectDynamicLights`; renamed `CollectCacheResourcePointers`, typed/tagged and read back. P12 native ClearCache plate records the deliberate retirement boundary and is saved/read back. |
| P05-C07 | Native 68-byte body `0x0009fbd8`, `0x0009fe60`; portable English compile variant | Both SPK layouts | Examined native binary implements only 64-byte paths/68-byte records. Portable 32/36 layout is a separate packaging compatibility option, not runtime auto-detection. | intentional portable safety difference | English build synthetic FilePak/ResManager tests pass; 9/9 focused English P05 tests pass after excluding Chinese real-audio fixtures. | No English original archive/binary is available; native English behavior remains unclaimed. Chinese-archive audio tests were incorrectly running in English mode and are now guarded. | Shared constants drive allocation/traversal/offset reads; real Chinese tests still run only in default mode. |

P05-C systemic sweep covered lookup, insertion, removal, collection, all four clear levels and manager
teardown. No automatic LRU/eviction mechanism was found or invented. One native duplicate-key helper
quirk is retained as an explicit ownership difference. No observed game bug is claimed closed.

### P05-D SAU/WAR and TGA evidence

| Entry | Native address / symbol / variant | Portable symbol and file | Scoped native behavior and branches | Disposition | Native-derived test / real-frame scenario | Safety difference or remaining hypothesis | Fix / evidence / Ghidra readback |
|---|---|---|---|---|---|---|---|
| P05-D01 | `0x00114960`, `0x00114a30`, `0x00114b30`–`0x00114cd7`; getters `0x001145c8`, `0x001145f0` | `AudioData`, `src/soft3d/AudioData.*` | Count=compressedBytes*2; temporary compressed allocation, PCM allocation of count*2 bytes and zeroing; decode/free order, selection and allocation statuses. Destructor frees PCM and clears native pointer. | matches | Synthetic eight/four-byte SAU resources, real 7DaysPiano03 and ui_selectitem loading, missing resource/allocation paths and repeated manager teardown. | Host malloc/free replace Symbian allocation; zero-length allocation behavior remains an invalid-resource boundary. No extra PCM tail exists. | Native LSL1 count/allocation and failure frees match. |
| P05-D02 | `0x00114ce0`–`0x00114ec7`; tables `0x0015fa68`, `0x0015fa88` | `DecodeSauAdpcm`, `stepTable`, `indexTable` | Eight low-first nibbles per little-endian word, predictor/index start zero, ASR arithmetic, index clamp 0..88 and signed-16 saturation. Input advances on alternating nibble groups exactly as portable. | intentional portable safety difference | 419 differential inputs: every one-byte value, all lengths 2–64 and 100 random inputs through 128 bytes; both PCM tables byte-for-byte equal. Real one-byte/final-word cases. | Native final 32-bit load may read up to three bytes beyond compressed storage. Portable zero-pads only those final bytes, preserving every consumed code. | Named/typed `g_anSauAdpcmIndexAdjustments[8]` and `g_anSauAdpcmStepTable[89]`; readback confirms layouts. |
| P05-D03 | SAU body `0x00114ce0`; S2D high-first counterpart | `SOFT3D_AUDIO_REVERSE_NIBBLE_ORDER` WAR build | Examined Soft3D uses low nibble first; WAR host variant changes only bitOffset^4 code selection. | intentional portable safety difference | Default native differential corpus and directed SAU/WAR nibble fixture; WAR variant suite is required at closeout. | No examined Soft3D ARM body performs runtime order detection; WAR parity rests on the independently evidenced counterpart/compile variant, not this SAU function. | No runtime switch or extra decode call added. |
| P05-D04 | `0x0009ebac` file prologue/epilogue; `0x0009f69c` | `s3dImageLoader::LoadTGA`, engine propagation, `ImageInfo` ownership | Native zeroes 20-byte output, opens rb, obtains whole size, allocates/reads/closes, parses and frees temporary input. Supports status 3/8/4/6 on scoped branches. Engine order IO/log/base. | intentional portable safety difference | Actual file load, missing file, repeated Free/load and focused default/English tests. | Portable frees prior output on entry, checks short reads and output allocation, and closes on size failure; native can leak or continue with invalid storage. | ARM open/read/free order matched for successful valid files. |
| P05-D05 | `0x0009ecc4`–`0x0009f657` TGA parser in LoadTGA | `s3dImageLoader::ParseTga` | Types 2/10, colorMapType 0, 24/32 bits, ID skip, BGR(A)->RGB(A), bottom-up rows, raw/repeat RLE packets crossing rows; descriptor origin ignored. | intentional portable safety difference | 124 native full-loader differential images across dimensions, ID lengths, both depths/types, random raw/repeat packets and row crossings; existing mixed packet tests. | Portable rejects truncated headers/pixels, zero dimensions, overflow and packets exceeding declared pixels; native performs unchecked accesses/writes on those malformed inputs. | Valid output bytes, width, height and byte depth match all 124 cases. |
| P05-D06 | `0x000a76dc` `FillMemory`; wrappers `0x000a790c`, `0x000a7974`, `0x000a794c` | No portable wrapper; shared runtime support excluded | Actual order is FillMemory(destination,value,bytes). Second argument becomes memset's value and third becomes count; returns original destination. | DOC-WRONG | Cross-checked TGA 20-byte clear and Stream sized-constructor four-byte clear call sites. | Prior docs/Ghidra labels bytes/value were reversed; no reconstruction behavior used the wrong order. | Native prototype corrected to `(void *destination,int value,uint bytes)`; active stream/SDK docs corrected. |

P05-D sweep separated AudioData from mixer/voice ownership (P21-A) and TGA from STX resource parsing
(P05-E). No human-observed graphics/audio symptom is claimed fixed; the table address and FillMemory
changes are evidence corrections, while valid native decoding matched.

### P05-E SOJ/SAI/STX parser evidence

Canonical differential comparisons serialize every parsed field and payload from native and portable
objects, excluding allocator metadata and container layout. Native constructors and parsers execute
under Unicorn with allocation and memory imports modeled; portable comparisons call the compiled
parser implementations.

| Entry | Native address / symbol / variant | Portable symbol and file | Scoped native behavior and branches | Disposition | Native-derived test / real-frame scenario | Safety difference or remaining hypothesis | Fix / evidence / Ghidra readback |
|---|---|---|---|---|---|---|---|
| P05-E01 | `0x000e8198`, `0x000e829c`–`0x000e8bd3`; ctor `0x000e7c14` | `ObjectRes::Load/ParseSoj` | Whole-entry read/status mapping; material count/records, surface count/two unknown words, six bounds words. Frees prior arrays; zero surfaces frees both arrays after bounds but returns success and retains counts. | intentional portable safety difference | Synthetic SOJ canonical 152 bytes and real cg_bully_tuomao_a canonical 15,916 bytes match exactly; manager/real engine resource frames. | Native unchecked serialized reads/allocation null paths remain outside valid-input guarantees. Portable vector allocation failure may propagate bad_alloc instead of native invalid access; no bounds checks were invented. | Top-level offsets/counts and zero-surface cleanup match; no parser code change. |
| P05-E02 | `0x000ed990` material parser; `0x000dc31c` packed name | `ParseObject`, `DecodeSojTextureName` | 52 serialized bytes to 0x34 internal material; RGB565, cull offset, 0xff detail/blend behavior, low16 flags, four packed words, U/V and coordinate modes. 24 five-bit symbols with alphabet code 31 terminator. | matches | Every material field and packed payload compared in both SOJ cases; packed-name tests and real material loading. | Portable std::u16string manages the terminator by value semantics; native writes alphabet[31] into its output buffer before stopping. | LDRB/LDRH widths and all offsets verified independently. |
| P05-E03 | `0x000ecf44`, `0x000d78c0`, `0x000cf208` | Surface/vertex/index parsing, `src/soft3d/ObjectRes.cpp` | List index count=count*3, other topology=count+2. Copies dataByteSize then advances dataByteSize&~3 for both streams. Native stores stride/4; portable keeps byte stride and consumers index by bytes directly. Top level ignores surface statuses. | intentional portable safety difference | Both SOJ cases compare every surface header, derived count, vertex/index byte and bounds; synthetic list case and real 379-vertex streams. | Representation differs but effective addresses match. Native surface allocation failure can leave cursor/data inconsistent and be ignored; portable vector failures propagate instead. | No conventional round-up “fix” applied; floor-to-four quirk preserved. |
| P05-E04 | `0x00115184`, `0x001152b0`–`0x00115f2f`; reset `0x001169cc` | `Animation::Load/ParseSai` | Start/end/flags, bounds count and one-bounds duplication, signed track count+padding, 0x44 keyframes with nine signed magnitudes/translations/constants, optional two-target morph records. Reset frees arrays only, not counts. | intentional portable safety difference | Synthetic SAI canonical 176 bytes and real cg_bully_cc_aa canonical 78,964 bytes match every bounds/track/matrix/morph field. | Unchecked data and allocation behavior remain native-style for valid callers; portable zero-initializes native uninitialized constructor scalars. Runtime sampling/interpolation is explicitly P19, not covered here. | Both parser branches and actual 32-bit track-count slot verified; no code change. |
| P05-E05 | `0x0000f500`, `0x000d84a0`, `0x000d818c`–`0x000d849b` | `TextureRes::Load`, `Texture::LoadStx/ParseStx` | 12-byte header, signed16 transparency, independent depth bits 4–5 (zero=4), palette bits 6–7, zero palette count->256, 64/2-byte entries and round-up cursor, wrapped pixel size/alignment/copy/GetPow2. | intentional portable safety difference | Eight STX cases: four direct depths/transparency, three paletted variants including count zero/padding, real aj_zhiwu_a; all canonical fields/palette/pixels match (20,528 bytes for real case). Persistent 0x91 alignment test added. | Palette presence does not force one-byte pixels. Native unchecked palette allocation/input bounds remain outside malformed-input parity; portable still checks pixel allocation exactly as native. | Corrected two malformed 0x40 test fixtures to intended indexed 0x50; no parser behavior changed. |
| P05-E06 | `0x000d7aa8`, `0x000d7bb0`, `0x000d8744`; `0x0000f538` | Texture constructors/Reset and TextureRes engine propagation | Both Texture constructors have identical ordinary initialization. Reset frees allocations and clears width/height/depth/fixed dimensions only. TextureRes SetEngine targets embedded Texture +0x12c then Resource, not a duplicate Resource-only body. | intentional portable safety difference | Constructor duplicate listing review, STX reload/reset tests and real resource engine propagation. | Portable additionally clears aligned pixel pointer and pixel size to prevent stale access; native leaves them unchanged. | Renamed `Resource_SetEngineDuplicate` to `TextureRes_SetEngine`, corrected void prototype/tag and read back. True Texture constructor duplicate retained. |

P05-E false-duplicate sweep found the TextureRes engine-propagation mislabel and no false SOJ/SAI
parser duplicate. Twelve full native parser cases passed. Two invalid temporary STX fixtures and two
invalid persistent fixtures were corrected rather than used as evidence of engine divergence.
Coverage excludes SampleTransform/SampleMorph, Texture Resize/tiling, Object runtime and rendering,
which remain assigned to P19.


### Lifecycle, input, timing, queues, video, and application

| Scope ID | Portable files/symbols | Native starting points | Existing test baseline | Matrix state |
|---|---|---|---|---|
| P06-A | `Engine.*`, `GameEngine.*`; construction, new-game/menu/quit/suspend/resume, queues, 17 FPS update order | `../engine/gameengine_api.md`, `../game/symbian3rd_game.md`, `../engine/symbian3rd_video.md` | `soft3d_engine`, `soft3d_menu`, `game_scene`, app smoke tests | session-06 complete: frame lifecycle, transition resets, native Qsort order/capacities; zero-FPS import branch unresolved |
| P06-B | `Input.*`, `EngineClock.hpp`; shared-host `SystemClock.*`; SDL `SdlInput.*`, `SdlClock.*` | `../engine/symbian3rd_input.md`, `../engine/symbian3rd_video.md`; any-key `0x000ef2a0` | `soft3d_input`, `soft3d_sdl_input`, QTE real frames | session-06 complete: 2,055 native translations, 9,600 events, 115,200 queries matched; SDL release identity corrected |
| P06-C | `VID_impl.*`, `Renderable.*` presentation-facing portions; dummy `DummyVideoBackend.*`; SDL `SdlVideoBackend.*` | `../engine/symbian3rd_video.md`, `../engine/symbian3rd_shaders.md` | `soft3d_vidimpl`, `soft3d_sdl_video`, exact engine frames | session-06 complete: lifecycle/cached-address behavior classified; both shader modes matched native over 65,536 colors and 320×240 frames |
| P06-D | `src/app/Application.*`, `main.cpp`; resource/setup/orientation/frame-loop host contracts | Native entry/lifecycle references in `../analysis/entry_point_analysis.md`, `../game/symbian3rd_game.md`; distinguish app conveniences | Five `seven_days_*` smoke tests | session-06 complete: native setup/config order, focus Suspend/Start and retained-window restart corrected; live X11 focus cycle passed |
| P21-C | `DebugConsole.*` and its opt-in SceneHost integration | `../engine/symbian3rd_debug.md`, native `0x00095730`-`0x000966c7` | `game_scene` real-key tests | scoped native recovery complete; integration revalidation pending with lifecycle/scene audit |

### P06-A engine lifecycle, frame order, transition resets, and queues

Audited source baseline: `673829fd211575f19e2205d556bd18d81bff3b15`, plus the corrections below.
Native bodies were read as ARM listings before portable comparison. This scope covers generic
lifecycle/orchestration, not concrete scene rules, save schemas, UI configuration, or renderer internals.

| Entry | Native address / symbol / variant | Portable symbol and file | Scoped native behavior and branches | Disposition | Native-derived test / real-frame scenario | Safety difference or remaining hypothesis | Fix / evidence / Ghidra readback |
|---|---|---|---|---|---|---|---|
| P06-A01 | `0x000f1584`–`0x000f1bdf`; destructors `0x000f222c`, `0x000f2580`; GameEngine `0x0006e148`, `0x0006e4dc`, `0x0006e988` | `Engine`, `GameEngine` construction/destruction, `src/soft3d/Engine.*`, `GameEngine.*`; `game::Scene::~Scene` | ARM stores running=0, four hook halfwords=1 and presentation=1; allocates seven zeroed 0x194-byte queue records and reads initial tick. GameEngine destructor unloads scene before destroying owned subsystems. | intentional portable safety difference | Constructor/default-state checks; repeated real scene/map teardown under `game_scene`, `game_integration`; full default suite. | Portable value-initializes native uninitialized FPS/timing fields, composes native heap objects, stops video in the host destructor, and lets Scene RAII unload level. Allocation/failure behavior is not reproduced. | Constructor plate replaced/read back; no layout claim is inferred from C++ composition. |
| P06-A02 | `0x000f2ce0`–`0x000f2ec3` Start/Suspend/Resume | `Engine::Start/Suspend/Resume`, `src/soft3d/Engine.cpp` | Start acts only when running==0; Suspend only when nonzero; Resume unusually acts only when running!=0. Video, back-buffer, blitter, running and audio order matches; Start clears keys. | matches | Existing start/stop/suspend/resume and dummy-video tests; real application startup. | Symbian `CPhoneServices_HandleEvent` writes at `0x000ae9ac` are platform-service effects outside the portable engine contract. | ARM CMP/BNE/BEQ and stores verified; no condition inversion. |
| P06-A03 | `0x000f2ec4`–`0x000f31bb` RunFrame/UpdateFrame/RenderFrame | `Engine::RunFrame/UpdateFrame/RenderFrame`, `src/soft3d/Engine.cpp` | Back buffer, pre-update, clear+Update, submit, prepare, sort/render, post-render, conditional present, post-update, nonnull audio, video, input, limiter. No native null/status early exits or FPS call. | intentional portable safety difference | Order/capacity tests, exact dummy frames, real menu/new-game/application frames. | Portable returns false on null back buffer or failed host video update instead of continuing into native invalid presentation; default host FPS extension is off. | RunFrame/RenderFrame plates read back. |
| P06-A04 | `0x000f2c8c`–`0x000f2cdb`; `0x000f31bc`–`0x000f324b` | `Engine::StartGameEngineTimer/LimitFrameRate`, `src/soft3d/Engine.cpp` | Positive target FPS stores target and unsigned `1000000/fps`; 17 gives 58823. Limiter wraps 32-bit subtraction, signed-negative skip, unsigned interval compare, sleep remainder, fresh +0xc tick. | matches | Deterministic clock boundaries and 17 FPS checks in `soft3d_input`; frame-loop tests. | Zero target is separately unresolved at P06-A05. | Native numerator/RSB/BLT/BCS checked; limiter plate read back. |
| P06-A05 | `0x000f2ccc`, imported `0x0013a19c` | `Engine::StartGameEngineTimer(0)` | Native target FPS zero reaches the imported unsigned-division runtime; the result/exception is not in `out.bin`. | unresolved | No zero-FPS call exists in shipped initialization; valid 17 FPS path is tested. | UNVERIFIED: recover Symbian `__aeabi_uidiv0` or trace target FPS zero; do not invent a portable sentinel. | `UNVERIFIED` bookmark with next step saved/read back. |
| P06-A06 | `0x000f2c30`–`0x000f2c87`; `0x00070ab0`–`0x00070acb` | `Engine::DrawFPS`, `GameEngine::DrawFPS`, `src/soft3d/Engine.cpp`, `GameEngine.cpp` | Base formats stale +0x18 at (width-20,10); derived native override is empty and native RenderFrame never calls either body. | original no-op | Default-off and opt-in FPS dummy frames in `soft3d_input`. | `--show-fps` is an explicit host extension and calls the base helper directly; it is not claimed native. | Restored empty derived override; native void prototypes/plates read back. |
| P06-A07 | `0x0006ebc0`–`0x0006f36f`; Shutdown `0x000705b4`–`0x0007080b` | `GameEngine::Init/Shutdown`, `src/soft3d/GameEngine.cpp`; split `game::Scene::Initialize` | Opens archive, initializes script/UI/fonts/state, reads two 0x100-byte message chunks, binds scene, calls `InitializeGameState(0,0)`. Shutdown unloads level and deletes owned scene/UI objects. | intentional portable safety difference | Real archive startup, menu/new-game smoke, repeated map/menu/new-game teardown. | Host splits scene binding/initialization, checks resource statuses native ignores, and uses RAII deletion. Valid 512 message bytes and startup order outcomes match; malformed short-message behavior is not claimed. | Raw call sites `0x0006f204`–`0x0006f308` checked; no new game rules moved into `soft3d`. |
| P06-A08 | `0x0007080c`–`0x00070aaf` game hooks | `GameEngine::PreUpdate/PostUpdate/Update/PrepareRender/SubmitRenderables/PostRender`, `src/soft3d/GameEngine.cpp` | Menu camera update precedes in-game script+Scene update or non-game UI input. PostUpdate/PostRender are in-game gated; scene submission precedes overlay UI; native Update and PostRender callees are empty. PrepareRender selects in-game or active-menu scene work and always prepares About model. | matches | `game_scene`, menu frames, About/model tests, real integration frames. | `SceneHost`, `MenuBackdrop`, and authorization callbacks express host ownership; concrete scene semantics remain P08/P21. | Six native void prototypes corrected/read back; dead local gating does not suppress UI submission. |
| P06-A09 | `0x00070ee0`–`0x0007124f`; callers `0x00071250`, `0x0007143c`, `0x0002ec28` | `GameEngine::ResetFrameLifecycle` and StartNewGame/LoadSaveSlot/ReturnToMainMenu, `src/soft3d/GameEngine.cpp` | Shared transition reset enables actions 5,6,7,1,2,3,4, restores 17 FPS, pre-update, prepare and presentation, then clears global ControlMap suppression; it does not reset post-update/submit. | corrected | `TestMapFinishAndRepeatedStartup` forces global/action gates, pre/prepare and FPS off before menu return and repeated new game, then verifies native reset and real frames. | Portable presentation is always enabled, so no separate setter was needed. Concrete load-file semantics remain P18. | Added generic reset to all three transition wrappers; native setter `0x000f30bc` renamed `Engine_SetPresentationEnabled`, prototyped/plated/read back. |
| P06-A10 | Submit `0x0001e044`–`0x0001e10f`; Clear `0x00031874`; Render `0x000f7994`–`0x000f7b1f` | `RenderQueues::Clear/Submit/RenderSceneQueues/RenderOverlayQueue`, `src/soft3d/Renderable.cpp` | Seven 0x194-byte records; count 0–99 accepted, 100 drops. Clear indices 0–6. Render scene 0–5 then separate overlay 6, each entry 0..count-1. | intentional portable safety difference | Directed count/capacity/order tests including 100th accepted and 101st rejected; real rendering frames. | Portable rejects out-of-range queue indices and returns status; native performs unchecked scaled addressing and returns void. Null renderables remain unguarded. | ARM scaled stride, unsigned count bounds and loop exits verified; prototypes corrected/read back. |
| P06-A11 | `0x000f37c4`–`0x000f383f`; `0x000f78d8`–`0x000f798b`; comparators `0x000f77b0`, `0x000f7844`; Qsort/SelectionSort `0x0009a0dc`, `0x0009b1a4` | `RenderQueues::SortSceneQueues`, `QsortPointerArray`, `src/soft3d/Renderable.cpp`, `s3dBaseMath.*` | Sort call indices are exactly 0,1,3,4,5,6: queue 2 is unsorted and overlay 6 is sorted. reverse=0 yields larger signed keys first; reverse!=0 smaller first. Native Qsort fixes equal-key permutations. | corrected | Native-derived `{20,-10,5}` orders, reverse order, queue-2 submission order, sorted overlay, four equal keys `{1,2,3,0}`, full real-frame suite. | `QsortPointerArray` is a host-width adapter only; public native `Qsort` still ignores widths other than 1/2/4. | Replaced `std::sort`, inverted polarity and wrong index set. Native wrapper/comparators renamed, typed, plated; two EOL corrections read back. |
| P06-A12 | `0x0007143c`–`0x000715cf`; `0x00071884`–`0x0007192b`; `0x000719ac`–`0x00071a0f` | Load-slot lifecycle, `GameEngine::HasSaveSlots/SetControlOrientation`, `src/soft3d/GameEngine.cpp` | Native load-slot wrapper resets player/script/camera/header-derived state and returns 1; HasSaveSlots probes slots 1–3 and closes first success; orientation updates renderer then ControlMap. | intentional portable safety difference | Existing save lifecycle, repeated load/new-game frames and both control orientations. | Portable checks slot 1–3/file existence and delegates actual parsing to Scene; native unchecked header indexing and concrete writer/reader behavior remain P18. Host orientation name matches effective raster call. | Scoped lifecycle only; no native save-byte parity inferred. |

P06-A handoff: 12 scoped rows cover the generic lifecycle surface; two behavioral corrections were
made (frame queue sorting and transition reset), plus restoration of the native derived FPS no-op.
The full 44/44 default suite passed after queue correction; focused `soft3d_engine` and `game_scene`
passed after transition/FPS corrections. Systemic queue sweep enumerated every `SortSceneQueues`
caller and all production queue submissions; no second sorting implementation exists. InkShader
restores submit/prepare itself, while the newly corrected transition reset deliberately matches
`InitializeGameState` and does not add post-update/submit resets. No observed issue is claimed closed.
Residual P06-A risk is only the uncalled zero-target-FPS imported division at P06-A05; concrete camera,
scene, persistence, UI, and render internals remain in their owning rows.

### P06-B input state machines, host key identity, and clocks

Native differential checks execute the file-backed ARM bodies at their `0x8000`-biased addresses under
Unicorn. Only the `memset` import used by ClearKey is modeled. The compiled portable implementation is
called through a temporary C ABI wrapper in the ignored build tree; no expected values are copied from
portable output.

| Entry | Native address / symbol / variant | Portable symbol and file | Scoped native behavior and branches | Disposition | Native-derived test / real-frame scenario | Safety difference or remaining hypothesis | Fix / evidence / Ghidra readback |
|---|---|---|---|---|---|---|---|
| P06-B01 | `0x000ad658`–`0x000ad9df` TranslateKey | `TranslateSymbianKey`, `src/soft3d/Input.cpp` | Unsigned `(scanCode-0x0e)<=0x99` jump table; exact 19 primary keys and ten aliases; all other signed inputs return zero. | matches | 2,055 differential inputs including every relevant byte, negative values and signed extremes; persistent aliases/unknowns. | None. | Native jump-table semantics and return widths matched; prototype/plate read back. |
| P06-B02 | Ctor `0x000eec68`; Clear `0x000eecec`; Update `0x000eed30` | `Input::Input/ClearKey/Update`, `src/soft3d/Input.cpp` | Any-key byte starts zero; Clear zeroes exactly 24 state bytes at +1 and 24 repeats at +0x19 without changing gate. Update indices 1–23 uses BIC 0x0a. | matches | 9,600-event randomized native differential includes construction, Clear and Update; directed transient-persistence tests. | None. | FillMemory destinations/lengths and signed loop endpoint checked; prototypes/plates read back. |
| P06-B03 | `0x000eeda4`–`0x000eef5f`; `0x000eef64`–`0x000eefff`; `0x000ef004`–`0x000ef0ef` | `Input::KeyDown/KeyPress/KeyUp`, `src/soft3d/Input.cpp` | Common hardware gate; first down=3, held 8-bit repeat increment, unsigned >5 sets PRESS and resets, explicit press ORs 4, release writes exactly 8 or 0 and clears repeat. | matches | Native/portable state bytes after every one of 9,600 randomized events across all 23 keys, both hardware flags and gate values. | Keys outside native storage are rejected by portable instead of unchecked writes; differential corpus stays on valid keys 1–23 plus persistent invalid-index safety tests. | No production change; native key-zero/gate BLE/BGT and counter BLS verified; prototypes/plates read back. |
| P06-B04 | `0x000eeca0`–`0x000eeceb` SetAnyKeyDown | `Input::SetAnyKeyDown`, hardware gate in `AcceptsEvent`, `src/soft3d/Input.cpp` | Raw byte inequality clears both arrays; same byte preserves them; distinct nonzero values still reset. Hardware gate admits 17–19 when gate nonzero; programmatic events bypass. | matches | Gate values 0,1,2,255 in native differential; focused same/different-byte reset and gate-bypass tests. | None for valid keys. | LDRB byte comparison and signed 16/19 bounds checked; prototype/plate read back. |
| P06-B05 | `0x000ef378`–`0x000ef53b` six single-key queries | `Input::IsKeyFirstDown/Down/Press/Up/Click/DownOrClick`, `src/soft3d/Input.cpp` | Bit tests and short-circuit Down OR Click; UP is inverse DOWN, not a separate stored flag. | matches | 57,600 native single-key query comparisons after arbitrary event sequences; persistent bit-state tests. | Invalid portable key queries return UP/zero rather than native unchecked access. | All six functions included in compiled/native differential; no code change. |
| P06-B06 | `0x000ef0f0`–`0x000ef377` six any-key scans | Six `Input::IsAnyKey*` methods, `src/soft3d/Input.cpp` | Each scans 1–23 and returns immediately on first true. AnyUp is true on fresh input and only false when all 23 are down. | matches | 57,600 native any-key query comparisons after arbitrary event sequences; every key exercised by persistent loops. | None. | BGT 0x17 loop exits and early returns checked; no extra slot-0 scan. |
| P06-B07 | `0x00137fcc`–`0x00138103` GameView_OfferKeyEvent; TranslateKey above | `SdlInput::ProcessEvent`, `src/platform/sdl/SdlInput.*`; app event routing | Native event type 2 releases, type 1/repeats==1 presses, type 3 downs, all with hardwareEvent=true. SDL has a desktop mapping and intentionally routes initial/repeat downs to KeyDown. | intentional portable safety difference | `soft3d_sdl_input` covers aliases, simultaneous keys, six-event repeat threshold, unknown/non-key events; real QTE/player frames cover engine-level behavior. | SDL does not reproduce Symbian EKeyDown/EEventKey delivery or Escape quit; these are application contracts, not native Input semantics. | Native event dispatch read directly; no engine KeyPress synthesis added to SDL. |
| P06-B08 | Same native physical scan-code contract at `0x00137fcc`; no native SDL body | Stateful `soft3d::platform::SdlInput`, `src/platform/sdl/SdlInput.*`, `src/app/Application.*` | Native release uses the same translated scan-code identity as down. Former SDL host code recomputed identity from current Shift/orientation, leaving a different key down. | corrected | Shift released before `8`; orientation 1 down/repeat followed by orientation 2 repeat/up; simultaneous keys; focus-loss clear; application smoke. | This fixes host-only stuck keys, not a native `Input` discrepancy. Focus-loss clearing is an intentional desktop safety behavior. | Added per-scancode latch shared by app/tests; removed stateless production path; focused tests pass. |
| P06-B09 | `0x000a72ac`–`0x000a7307`; Sleep `0x000a73a8`; limiter `0x000f31bc` | `EngineClock`, `SystemClock`, `SdlClock`, `Engine::LimitFrameRate` | Native clock returns low 32 microseconds; sleep receives unsigned remainder. Host monotonic clocks truncate to uint32 and use host microsecond sleep without a second limiter. | matches | New `0xfffffff0 -> 20` wrap sleeps 58787; signed-negative elapsed and exact 58823 skip; existing 53000/58823 sleeps. | Epochs differ, but only wrapping differences drive frame limiting. SDL/SystemClock scheduling precision is host-defined. | Native two-word copy/low-word load and limiter arithmetic checked; GetCurTime/Sleep prototypes and clock plate read back. |

P06-B handoff: all nine scoped rows are final. Native Input and clock semantics matched without a core
code correction. One SDL host defect was corrected. Systemic sweep covered all six single-key and six
any-key queries, all three event methods, Clear/SetAny/Update and every SDL production caller; only the
application routes host events, and it now uses the stateful adapter. Two temporary harness failures
were diagnosed before evidence was accepted: the first used the wrong image base, and the second packed
portable key slots one byte early. Neither produced a native finding. The final differential passed
2,055 translations, 9,600 events and 115,200 queries. No P06-B item remains unresolved.

### P06-C video lifecycle, presentation, and backend contracts

| Entry | Native address / symbol / variant | Portable symbol and file | Scoped native behavior and branches | Disposition | Native-derived test / real-frame scenario | Safety difference or remaining hypothesis | Fix / evidence / Ghidra readback |
|---|---|---|---|---|---|---|---|
| P06-C01 | `0x000a6378`–`0x000a65ab`, `0x000a65b4`–`0x000a67e7`; destructors `0x000a6904`, `0x000a6a1c` | `VID_impl` construction/destruction, `src/soft3d/VID_impl.*` | Both native constructors have 141 corresponding instructions: platform access/bitmap setup and initial StartL, but public started remains zero and bufferReady is zero. Destructor releases platform state; bitmap Close belongs to Stop. | intentional portable safety difference | Dummy construction starts backend once while public IsStarted remains false; repeated destruction/start/stop under sanitizer/default suites. | Portable owns CPU storage/backend by RAII and exposes failure/status. Native allocation/exception behavior is not reproduced. | Both bodies independently read; semantic duplicate confirmed, not raw-byte identity. Two plates read back. |
| P06-C02 | Start `0x000a6b34`–`0x000a6c87`; Stop `0x000a6c88`–`0x000a6cf3` | `VID_impl::Start/Stop`, `src/soft3d/VID_impl.cpp` | Start no-ops when started, otherwise successful platform setup stores 1; Stop only closes/clears when started. Native returns void. | intentional portable safety difference | Constructor start, second Start, idempotent Start/Stop, restart and failed-start recovery in `soft3d_vidimpl`; engine Suspend/Resume. | Portable stores backend Start's Boolean result and SDL Stop destroys/recreates host resources; native Symbian exceptions/resources are platform-specific. | Native +0x40 guards and stores verified; plates read back. |
| P06-C03 | `0x000a6de0`–`0x000a6e73` GetBackBufferPtr | `VID_impl::GetBackBufferPtr`, `src/soft3d/VID_impl.cpp` | BeginUpdate whenever bufferReady==0, logs nonzero error, then always caches and returns bitmapInfo.iAddress even after error. No started guard; no local path sets bufferReady. | matches | Repeated calls invoke BeginUpdate twice; forced -17 preserves cached nonnull address; exact writes/pixels. | Host bufferInfo supplies CPU address rather than Symbian bitmap memory. | Native +0x74/+0x78/+0x4c offsets and unconditional copy verified; plate read back. |
| P06-C04 | `0x000a6cf4`–`0x000a6d6b` Update | `VID_impl::Update`, `src/soft3d/VID_impl.cpp` | Cancel still-active request, EndUpdate(iStatus), mark active, clear bufferReady; no started guard and void result. | intentional portable safety difference | Update without started guard, bufferReady reset, forced failure and successful pixel/text presentation. | Portable returns host success so Engine can terminate cleanly; native ignores platform completion result. Active-object cancellation has no SDL/dummy counterpart. | ARM CActive_IsActive branch and EndUpdate slot +0x14 verified; plate read back. |
| P06-C05 | DrawText `0x000a6d6c`, `0x000a708c`; empty callbacks `0x000a6340`, `0x000a635c`, `0x000a6e78`, `0x000a6e98`; SetTextColor `0x000a70d4` | `VID_impl::DrawText`, dummy/SDL DrawText; no portable active callbacks or SetTextColor implementation | Native DrawText wraps UTF-16 and forwards x/y; RunL/RunError/restart/abort and SetTextColor are original empty methods. | intentional portable safety difference | Dummy pending/presented text and opt-in FPS coordinates; SDL host debug text. | SDL converts non-ASCII to `?` and uses SDL debug glyphs, explicitly not a native font rasterizer. No behavior invented for original empty methods. | Const-qualified prototype attempts failed on unresolved Ghidra datatypes; readable ushort* prototypes succeeded. Read-only contract and native body plated/read back. |
| P06-C06 | Forwarders `0x000a6f68`–`0x000a70f3`; Create `0x000a6eb8` | `VideoBackend` dispatch in `VID_impl`, dummy/SDL implementations | Thin s3dVideo Start/Stop/Get/Update/DrawText forwarders preserve argument order and return only back-buffer pointer; implementation pointer lives at s3dVideo +8. | matches | Dummy lifecycle and exact buffers; real Engine-to-dummy and Engine-to-SDL frames. | C++ virtual backend replaces native platform implementation pointer; normal call order unchanged. | Raw forwarder signatures/callees inspected; no phantom return values or extra calls attributed to native. |
| P06-C07 | `0x000aec98`–`0x000aeee3` BasicShader_Render | `BasicShader::Render`, `src/soft3d/BasicShader.cpp` | Reads low RGB565 per 4-byte source, expands without low-bit replication. enabled==1 maps source (x,y) to height*(width-1-x)+y; other values to height*x+(height-1-y). Native unrolls four pixels and frame width 320 is divisible by four. | matches | Native differential: both enabled modes for 256×256 covering every 65,536 RGB565 value and randomized 320×240; persistent exact 2×2/3×2 host fixtures. | Portable scalar loops also support synthetic non-multiple-of-four widths; no parity claim for native invalid descriptor dimensions. | Four native/portable complete buffers matched; source type/prototype/plate read back. |
| P06-C08 | `0x000ca118` Raster_Present; `0x000f3794` Renderer_Present; SDL inverse `0x000aec98`; Stop `0x000a6c88` | `Renderer::Present`, `RestoreLandscapeFrame`, `SdlVideoBackend`, dummy backend | Native presents current texture through the active shader then VidImpl_Update. Bitmap Close does not destroy the app-view-owned window. SDL uploads portrait directly or applies the exact landscape inverse; Stop must similarly permit later Start. | corrected | Both inverse modes restore exact source; portrait↔landscape reconfiguration; Stop→Start→present regression; live X11 focus loss/refocus exits normally. | SDL renderer/texture and nearest letterboxing remain host presentation. Raster/effect internals remain P19/P20. | Retain SDL window across Stop, destroy only in backend destructor, and reacquire renderer/texture on Start. Discovered through P06-D focus propagation. |

P06-C handoff: eight scoped rows are final. Four native shader buffers matched exactly (two
orientations × exhaustive-color and real-size random cases). One SDL window-lifetime defect was found
and corrected during the P06-D focus propagation check. Focused video/engine/application tests passed.
The false-duplicate sweep found a true semantic VID_impl constructor pair; docs now avoid false raw-byte
identity. Systemic backend sweep covered every VideoBackend virtual implementation and all Engine
forwarders; no third production backend or hidden second frame limiter exists. `Renderable` queue
behavior is ledgered at P06-A10/A11 and is not counted again. Native empty callbacks remain
empty/unimplemented rather than acquiring invented host behavior. No P06-C item remains unresolved.

### P06-D application startup, focus lifecycle, frame loop, and host options

| Entry | Native address / symbol / variant | Portable symbol and file | Scoped native behavior and branches | Disposition | Native-derived test / real-frame scenario | Safety difference or remaining hypothesis | Fix / evidence / Ghidra readback |
|---|---|---|---|---|---|---|---|
| P06-D01 | E32 startup in `../analysis/entry_point_analysis.md`; AppUi `0x00138198`; GameView `0x00137704`–`0x001378d3`; GameEngine Init `0x0006ebc0` | `Application::Run/InitializeVideo`, `GameEngine::Init`, `src/app/Application.cpp`, `src/soft3d/GameEngine.cpp` | Native constructs fixed 320×240 descriptor/GameEngine, calls virtual Init, then LoadConfigSdt, then starts engine timer path. Config is not loaded inside GameEngine_Init. | corrected | Menu/UI/scene and normal/new-game real-resource application smoke after moving config load; every existing Init caller updated to explicit public LoadGameState. | Portable reports Init/scene failures and cleans up rather than reproducing native failed-Init unsafe cleanup/null path. Symbian startup boilerplate remains excluded. | Removed implicit Init load; app calls LoadGameState after Scene/GameSI/hook binding and before Start. Native plate read back. |
| P06-D02 | `0x000f2d84` Engine_IsRunning; app callback `0x00137f78`–`0x00137fcb`; Start `0x00137e38` | `Application::Run`, `Engine::IsRunning/RunFrame`, `src/app/Application.cpp` | Native periodic callback checks nonnull engine and running word, resets inactivity, calls exactly one Engine_RunFrame, returns 1 even when skipped. Timer Start calls Engine_Start and starts periodic source. | matches | Normal/fixed-frame runs, deterministic 17 FPS sleeps, no extra update in app; live focus/refocus run completes all 180 requested frames. | SDL polling replaces periodic Symbian callback; `--frames` is a host termination limit. No second 60 Hz simulation limiter exists. | Renamed false `Engine_GetResourceManager` to `Engine_IsRunning`; callback/wrapper prototypes and plates read back. |
| P06-D03 | `AppUi_HandleWsEventL` `0x001387d4`; app wrappers `0x00137e38`, `0x00137e9c`, `0x00137efc`; Engine Start/Suspend/Resume | `Application::Run`, `SdlInput::ProcessEvent`, `SdlVideoBackend::Start/Stop`, `src/app/*`, `src/platform/sdl/*` | Native event 10=FocusLost→timer cancel+virtual Suspend; 11=FocusGained→Engine_Start+timer restart; 1000=User→running-only Resume. Base UI handler always follows. Portable focus gain additionally resumes the audio stream that its Suspend paused. | corrected host lifecycle | Start→Suspend→Start leaves audio stopped; following with running-only Resume reopens it. `soft3d_input` checks this sequence with deterministic audio plus SDL restart tests and real frames. | SDL_Delay(1) only paces the stopped event loop. Focus-loss input clearing is desktop safety; no native user-event-1000 SDL mapping is invented. Native Engine Start/Resume semantics are unchanged. | App skips frames while retaining event processing; Start then Resume on focus gain fixes permanent post-focus silence. SDL window retained across Stop. Native renames/prototypes/plates read back. |
| P06-D04 | Native destructor `0x00137b48`; GameEngine Shutdown `0x000705b4`; Engine process exit `0x000f324c` | `Application::Shutdown`, destructor, menu RequestExit/Escape/SDL_QUIT, `src/app/Application.cpp`, `src/soft3d/GameEngine.cpp` | Native view destruction suspends a running engine, deletes engine/timer; menu exit saves configuration. Host quit uses running flag/event loop and explicit teardown. | intentional portable safety difference | Repeated Shutdown via Run and destructor, menu/config tests, application fixed-frame exits and sanitizer suites. | Escape/SDL_QUIT, status-returning failures, SDL_Quit and RAII are desktop policies; native process termination/runtime services are not reused. | Interface/authorization pointers cleared before engine reset; no new native exit API invented. |
| P06-D05 | Fixed descriptor `0x00137738`–`0x00137740`; orientation propagation `0x000719ac`; shader `0x000aec98` | `Application::IsLandscapeDisplay`, `SdlVideoBackend::ConfigureDisplay`, `RestoreLandscapeFrame`, `src/app/Application.cpp` | Native logical framebuffer is 320×240; handedness drives native shader orientation. Portable explicit portrait/landscape and automatic portrait-handedness→landscape are host presentation policies over the same pixels. | intentional portable safety difference | Exact both-orientation shader/inverse buffers; landscape/portrait smoke; handedness menu tests; live reconfiguration. | Automatic screen-relative desktop controls and resizable letterboxed window are application conveniences, not claimed Symbian behavior. | No engine width/height swap or second orientation transform introduced. |
| P06-D06 | Native archive open `0x0006ebc0`; fixed resource bytes under `Tools/outdir` and `res.spk`; descriptor setup above | `FindResourceArchive`, resource override, `src/app/Application.cpp`, `main.cpp` | Native opens res.spk during GameEngine_Init. Host resolves explicit path, executable-adjacent archive, then known working-directory candidates and initializes with actual archive bytes. | intentional portable safety difference | Five real application smoke tests and full real-resource integration; P05 archive's 3,322 records/bytes independently checked. | Host path lookup and diagnostics differ from Symbian ResolveGamePath; missing resources fail cleanly. | No resource layout change in P06; host ASCII→UTF16 conversion occurs before Init. |
| P06-D07 | Native boundary `0x00137704`; no native SDL command-line parser | `PrintUsage`, `ParseInteger`, `main`, `src/app/main.cpp`; `--show-fps`, `--new-game`, frame/window options | Desktop-only options control renderer, scale, orientation, resources, audio, FPS text, new-game skip and frame termination. Defaults preserve normal native startup path. | intentional portable safety difference | Real CLI calls: help=0; scale 0/5, frames -1, invalid orientation, missing value and unknown option all=2; five smoke variants. | These options and errors are host conveniences, not native game behavior. `--show-fps` remains explicit nonnative instrumentation and real-FPS data remains stale. | No defaults changed; README and active docs distinguish host policies. |

P06-D handoff: seven scoped rows are final. Corrections cover native configuration-call ownership,
focus Suspend/Start handling, and SDL window retention across video Stop. A real X11 focus cycle now
suspends without running engine frames, accepts refocus through the retained window, resumes, and exits
normally after 180 frames. Five focused setup/menu/application tests and all CLI status checks passed.
Systemic caller sweep updated every existing `GameEngine::Init` test caller to make LoadGameState
explicit; production performs it after scene/GameSI binding. Every SDL event producer/consumer was
checked; only Application drives engine focus lifecycle. No P06-D item remains unresolved. The human
camera/control symptom remains open pending human retest; the SDL stuck-key/focus corrections are
candidate causes, not claimed closure.

### SST VM and GameSI marshalling

| Scope ID | Portable files/symbols | Native starting points | Existing test baseline | Matrix state |
|---|---|---|---|---|
| P07-A | `SimpleScript.*`, generic `ScriptInterface`; parser, opcodes, references, continuations, tasks, calls, timers/state archives | `../formats/sst_format.md`: `0x00130780`, `0x00130a88`, `0x00131370`, `0x001318d8`, `0x00131c34`, `0x00132630`, `0x00134b58`, `0x001359e4` | `soft3d_script`, `game_integration` | session-07 complete: references, ordinals, continuations, raw values and sidecars corrected; dynamic branch census unresolved |
| P07-B | `GameSI.*`; all 218 records, context pointers, argument/return conversions, unknown-command behavior | `../game/gamesi_matrix.md`, `GameSI_ExecuteCommand` `0x0006528c`; callback owner docs | `game_scene`, `game_integration`, every game fixture | session-07 complete: all 218 slots classified; signed-byte marshalling, camera warmup and BSP fog state corrected; command semantics audited in owning rows |

### Scene, camera, units, collision, map units, and triggers

| Scope ID | Portable files/symbols | Native starting points | Existing test baseline | Matrix state |
|---|---|---|---|---|
| P08-A | `Scene.*`; day/episode/map lifecycle, doors, fades, titles, environment/listener, authorization integration | `../game/symbian3rd_game.md`, `../game/symbian3rd_camera.md`, `../game/symbian3rd_savegame.md` | `game_scene`, `game_integration`, app new-game smoke | session-08 scoped audit complete: lifecycle/visibility/fog/UI/door-ID corrections; native-menu and persistence exclusions recorded below |
| P08-B | `CameraController.*`, `MenuBackdrop.*`; eight game modes, triggers, orbit/SPL, menu path | `../game/symbian3rd_camera.md`, `../formats/spl_format.md` | `game_camera`, `soft3d_spl`, `game_scene` | session-08 scoped audit complete: all eight modes and triggers re-derived; arbitrary prior native menu-controller state remains a scoped unresolved item |
| P09-A | `Units.*`, `StateMachine.hpp`; messaging, manager buckets, visual/physics/creature bases, state order | `../engine/symbian3rd_units.md`; `PhysicUnit_Update` `0x000e64b8`, slide/simple `0x000e6b78`/`0x000e74b4` | `soft3d_units`, real map-2019 movement | session-09 scoped audit complete: navigation, reuse, LOD/transform, animation and signed-destruction corrections; Bully and heavy-attack residuals below |
| P09-B | `Bsp.*`, `BspCollision.cpp`; collision, ground, brushes, path nodes/edges, dynamic-light queries | `../formats/sbp_format.md`, `../engine/symbian3rd_units.md`; `Bsp_Trace` `0x00011378` | `soft3d_bsp`, `soft3d_units`, `soft3d_bsp_render` | session-09 scoped audit complete: collision/path behavior classified; light-sampler reciprocal and return corrected; real-map native-trace harness failure disclosed below |
| P10-A | `MapUnits.*`; all Things variants, BspUnit, ElectricSaw, Trap, StayBox, lensflare submission | `../game/symbian3rd_mapunits.md` | `game_mapunits`, real maps 2008/2009/2019 | session-10 complete: external-transform BspUnit culling corrected; safety boundaries recorded below |
| P10-B | `Triggers.*`; all nine interaction trigger classes and interaction state | `../game/symbian3rd_triggers.md` | `game_triggers`, `game_scene`, `game_save` | session-10 complete: Pickup/Door persistence and Talk entry corrected; all nine classes/no-op slots classified below |
| P10-C | `MyGameUnitMgr.*` entity factory, map finalization, item spawning, update ordering, door states | `../game/symbian3rd_game.md`, `../game/symbian3rd_mapunits.md`, `../game/symbian3rd_triggers.md` | `game_data`, `game_mapunits`, `game_triggers` | session-10 complete: command-225 raw period corrected; false Talk helper renamed; imported zero-divisor edge remains bookmarked |

### Player and concrete enemies

| Scope ID | Portable files/symbols | Native starting points | Existing test baseline | Matrix state |
|---|---|---|---|---|
| P11 | `Player.*`, `PlayerStates.*`, `Sword.*`; all 20 states, combat/QTE/hide/FPS/push, inventory and commands | `../game/symbian3rd_player.md`, `../game/game_object_inventory.md` | `game_player`, `game_ui`, real map-2008 frames | session-11 instruction audit complete: all states/functions grouped below; weapon-4 heavy-attack stack value remains UNVERIFIED; no human-playthrough claim |
| P12 | `Enemy.*` common AI/death/combat/blood/persistence; `MyGameUnitMgr.*` pools/spawn reuse | `../game/symbian3rd_enemy.md` | `game_enemy`, `soft3d_bsp_render`, real `einfo` encounters | pending |
| P13 | `MaidBully.*`; all seven classes and every override | `../game/symbian3rd_maidbully.md` | `game_enemy`, real map/SST encounters | session-13 complete: all seven classes, native vtable slots through 0xc4 and every override classified below |
| P14 | `SpecialEnemies.*`; Worm/Ghost/Lamper/Weed and RNG ordering | `../game/symbian3rd_specialenemies.md` | `game_enemy`, real native maps | session-14 complete: all 46 functions and four vtables through `0xc4`; spawn-trace and unsigned-window corrections propagated to common Enemy |
| P15-A | `NamedEnemies.*`; Victor/Sam/Prisoner/Kate/DarkKen and linked actors | `../game/symbian3rd_namedenemies.md`, `../game/game_object_inventory.md` | `game_enemy`, real encounters | session-15 complete: all 72 functions/five vtables; movement-trace, shadow, region-order/elevation, intensity and taunt corrections; coincident trace unresolved |
| P15-B | `Lord.*`, `Boss.*`; crystals/equipment/corpse and generic action sequences | `../game/symbian3rd_namedenemies.md` | `game_enemy`, real Lord map 1051 | session-15 complete: all 35 functions/two vtables/full encounter; haste, impulse, phase-3, sound/render order and wrapping corrections; shifted zero divisor unresolved |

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
| P21-B | `License.*`, `PlatformServices.hpp`, Linux `LinuxServices.hpp`, dummy `DummyServices.hpp`, SDL `SdlVibrationBackend.*` | `../game/symbian3rd_license.md`; map-2009 nag issue H-LICENSE-2009 | `game_license`, `game_scene`, app smoke | **pending protocol/policy audit**; P08 corrected and human-confirmed the map-2009 trigger, but other binaries and full license behavior remain unaudited here |

## Open observed divergences and audit routing

These are carried forward even though the default suite is green. Severity and repro details are
maintained in `human_validation.md`.

| Issue | Current knowledge | Required parity work | Close condition |
|---|---|---|---|
| **D2-B001** | Day-2 Bully appearance cutscene hangs indefinitely; wrong state transition suspected, exact encounter/state not yet captured. | Identify shipped episode/task/command and unit; audit concrete Bully override, common Enemy transitions, cutscene/player control masks, timers and VM waits. Add entries under P13 and every implicated row. | Human continues past the encounter; real shipped-script regression enters and leaves the state; no unresolved P0/P1 row remains on that path. |
| **H-GRAPHICS-001** | Minor graphics differences from original remain; not yet decomposed. | Split into P19/P20/P08/P16 issues with native frames and exact functions. | Each discrepancy corrected or explicitly accepted with native evidence; directed pixels plus human retest. |
| **H-PERSIST-001** | Native persistence format mismatches remain despite deterministic portable saves. | P18: compare native reader/writer sections and byte ranges, including second-save asymmetries and script sidecars. | Native-justified bytes and continued gameplay, or an explicit safety difference that cannot affect valid saves. |

Session 08 resolved the reported map-2009 license trigger, manual/pickup world leakage and camera
aiming discrepancy; the maintainer confirmed those corrections. They are no longer carried as open
observed divergences. Full P21-B license protocol/policy coverage, arbitrary pre-menu camera state,
other native variants and the tentative late-fog result remain separately scoped below.

## Phase-gate accounting

A coverage-matrix row can be marked complete only when every reachable function in its scope has a
final entry, uncalled and error branches are dispositioned, native-derived focused tests and real
engine frames pass, and no unresolved P0/P1 item remains. Static host-call counts and fixed episode
frame budgets remain separate from dynamic branch coverage. The full serial validation matrix is
required at each phase gate and after persistence, arithmetic, renderer, or build-option changes.

## Session-04 closeout

### Coverage and observed-issue parity

This continuation re-derived every current non-scalar P04-A/P04-B portable helper and completed the
two scope rows. That is **2 of 39 source-surface scope rows (5.1% by row count)**, not a claim about
5% of repository code: rows have very different sizes. Enemy/Lord files were touched only at five
native-confirmed bounds-sentinel sites; their complete behaviors remain P12/P15. No other matrix row
was implicitly audited.

| Observed issue | Root cause established by P04 | Disposition after this pass |
|---|---|---|
| D2-B001 | None; the failing encounter was not reached and no Bully state-machine claim was made. | Resolved by later P12-A01 with maintainer confirmation; this earlier scope did not establish the root cause. |
| H-GRAPHICS-001 | Multiple math/view defects were proved, but the human report is not decomposed into comparable native frames. | Open; use the corrected view path when capturing concrete P08/P16/P19/P20 comparisons. |
| H-PERSIST-001 | None; persistence was not audited. | Open for P18. |
| H-LICENSE-2009 | None; license trigger/policy was not audited. | Open for P08/P10/P21-B. |
| H-CAMERA-INPUT-001 | LookAt used abs() where ARM compares raw signed components, and Camera shifted high-bit angles after an unsigned cast. Native matrices now match captured player/UI states. | Code corrections verified; human symptom still open pending representative controls/camera retest. |

### Systemic sweeps and remaining uncertainty

- Every scoped `Duplicate` body was checked. Six color and five matrix APIs were recovered; true
  Vec4, PointCloud, Bezier/collection/Camera lifecycle duplicates were confirmed. The three sort
  helpers mislabeled insertion sort were corrected to selection sort without changing ordering.
- The invalid-bounds sentinel sweep replaced all five native-confirmed `INT32_MAX/MIN` initializers in
  common Enemy, shared volume attacks, and Lord attack/leap. Other large-number uses were left alone.
  Shift/signedness sweeps also covered Camera tangent half angles and signed-short angle returns.
- Native arithmetic/branch aliasing, RNG state/draw results, exact sort permutations, tables/data,
  bounds sentinels, PointCloud valid inputs, and actual SPL bytes were compared directly. Portable
  safety/operability differences remain explicit for malformed inputs, invalid empty accesses,
  uninitialized native output, broken allocating PointCloud clips, and parser status conventions.

Residual `UNVERIFIED` items, ranked by potential valid-input impact:

1. **P04-S15** (`0x000afce8`): tiny `FixedReciprocalQuarter` inputs reach imported signed division by
   zero. Next: run those exact values on Symbian or recover `__aeabi_idiv0`.
2. **P04-S09** (`0x0009a250`): a negative IntPow exponent whose wrapped power is zero reaches the same
   external runtime. Next: capture the original target's result/exception.
3. **P04-S37** (`0x00084c30`/`0x0013a05c`): malformed nonfinite/out-of-range SPL knot conversion is
   unknown; shipped finite knots and discarded NaN padding are verified. Next: recover/trace
   `__aeabi_f2iz` for NaN/Inf/overflow.

### Fresh validation

The final source passed 44/44 default, 37/37 core, 44/44 STDIO, 44/44 host-math, 44/44 WAR, and
37/37 ASan/UBSan tests. The English-layout build passed 23/23 applicable tests; the other 14 require
the bundled Chinese archive and are not claimed as English-resource validation. Python suites passed
6/6 SOJ and 8/8 S3DTEX. Real application/new-game smoke and 484 menu frames passed. Five player and
ten world-backed UI/menu hashes were updated only after their captured view matrices matched native
`0x0012116c`; non-world rendering and reusable menu-backdrop hashes remained unchanged.

## Session-05 closeout

### Coverage and observed-issue parity

P05-A through P05-E are complete at portable function-family granularity. Together with session 04,
this is **7 of 39 source-surface scope rows (17.9% by row count)**, not a claim about 17.9% of
repository code. Runtime Object/Animation/Texture behavior remains P19, mixer/voices P21-A, concrete
save schemas P18, and every unrelated matrix row remains open. No P05 valid-input behavior is left
UNVERIFIED.

| Observed issue | Root cause established by P05 | Disposition after this pass |
|---|---|---|
| D2-B001 | None; Bully encounter/VM behavior was outside this resource and IO scope. | Resolved by later P12-A01 with maintainer confirmation; this earlier scope did not establish the root cause. |
| H-GRAPHICS-001 | STX/TGA valid decoding matched native. Two malformed portable STX test fixtures were corrected, but no human graphics discrepancy was reproduced. | Open for concrete P08/P16/P19/P20 frame comparisons; fixture corrections are not claimed as the human fix. |
| H-PERSIST-001 | Stream sentinel, growth, append and file-open primitives were revalidated, but concrete save sections were not audited. | Open for P18; no native save-byte parity is inferred from this session. |
| H-LICENSE-2009 | None; license triggers/policy were not audited. | Open for P08/P10/P21-B. |
| H-CAMERA-INPUT-001 | None beyond the P04 view-matrix corrections; camera/input behavior was not re-audited. | Open for P06/P08/P09/P11 and human retest. |

### Systemic sweeps and native differential evidence

- Wide and narrow opens share strict native flag parsing. Every production open was enumerated;
  normal game paths use rb/wb, while real append output uses the corrected one-shot-end-seek path.
  Post-seek overwrite and missing-file create were exercised directly. No caller compensation was
  required.
- The sole `%o` conversion site uses native ASR groups. All numeric/string conversion families were
  compared in 4,290 numeric and 2,352 string cases; no sibling formatter mismatch remained.
- OutputStream Assign/Append were executed natively with exact bytes and cursor/size state. No
  production OutputStream Assign/Append caller was found, so no dependent workaround remained. Both
  InputFileStream and OutputFileStream constructor pairs were checked; the false interior
  `SoundInstance_StopFragment` function was removed and OutputFileStream's body repaired.
- SPK lookup/read/clamp paths, all four cache levels, clear/release/destruction and both archive
  modes were swept. The real 51,984,563-byte archive's 3,322 entries all have sorted names and
  monotonic in-range offsets. Native duplicate cache insertion was reproduced; portable rejection is
  an explicit ownership-safety difference. No automatic eviction/LRU mechanism was found.
- Both ADPCM tables match all native bytes; 419 compressed inputs matched. TGA matched 124 complete
  native files. SOJ/SAI/STX matched 12 canonical full-parser cases, including real model, animation
  and texture resources.
- STX fixture builders were swept for independent palette/depth handling. Two persistent fixtures
  declared four-byte pixels while supplying one-byte indexed payloads; both were corrected, and a
  native-derived palette-alignment test was added. English audio no longer attempts to load the
  bundled Chinese archive.
- False-duplicate/database sweeps corrected `CollectCacheResourcePointers`, `TextureRes_SetEngine`,
  `FillMemory(destination,value,bytes)`, ADPCM table addresses/types and ResourceCache layouts.
  Twenty-six plate and eight EOL comments were replaced/written and read back; Ghidra saves report
  `unsaved_changes=false`. An attempted inline body-repair script was refused because scripting is
  disabled; the body was instead recreated through function tools and verified.

### Residual risk and explicit safety boundaries

1. **External variant parity, medium uncertainty:** English SPK and WAR host variants pass their
   synthetic/internal suites, but no matching original English/WAR binary and resource set was
   available. Next: acquire those originals and repeat archive/decoder comparisons before claiming
   native variant parity.
2. **Inherited P04 runtime unknowns:** P04-S15, P04-S09 and P04-S37 remain unchanged and outside
   P05. Their next actions remain Symbian/runtime traces for signed division by zero and malformed
   soft-float conversion.
3. **Accepted safety differences, not unresolved valid-input defects:** portable code does not
   reproduce native uninitialized stream/IO state, failed-allocation leaks/null copies, empty-target
   append underflow, duplicate-cache-node double deletion, final SAU overread, malformed TGA
   overread/overwrite, or stale Texture reset pointers. SPK's selected-entry `+1` read quirk and
   zero-surface SOJ cleanup are preserved, not hardened away.

### Fresh validation

After the final append-mode correction, the serial matrix passed 44/44 default, 37/37 core, 44/44
STDIO, 44/44 host-math, 44/44 WAR, and 37/37 ASan/UBSan tests. The English build passed 24/24
applicable tests; 13 suites requiring the bundled Chinese archive were explicitly excluded and are
not claimed as English-resource validation. Python suites passed 6/6 SOJ and 8/8 S3DTEX. Real
application and 83-frame new-game smoke tests passed in the default matrix. No sanitizer lifetime or
bounds failure was reported.

## Session-06 closeout

### Coverage and observed-issue parity

P06-A through P06-D are complete at portable function-family granularity: **36 scoped evidence rows**
(14 match, six corrected, 14 intentional portable safety/platform differences, one original no-op, and
one unresolved external runtime branch). This session completes 4 of 39 source-surface scope rows;
together with sessions 04–05, **11 of 39 rows (28.2% by row count)** are complete. This is not a claim
about 28.2% of repository lines or behavior: rows have different sizes and shared files retain owning
scope boundaries.

Not rechecked against instructions in this session: SST/GameSI, concrete scene/camera modes, units/BSP
collision, map units/triggers, player and enemy behavior, generic/concrete UI and progression, concrete
save schemas, runtime object/animation/texture/render effects, raster/BSP/presentation effect internals,
and audio/license services beyond their lifecycle calls. No original Symbian runtime trace was used;
native evidence is ARM/data plus Unicorn execution and real portable frames.

| Observed issue | Root cause established by P06 | Disposition after this pass |
|---|---|---|
| **D2-B001** | None; Bully, VM and encounter behavior were outside scope. | Resolved by later P12-A01 with maintainer confirmation; this lifecycle scope did not establish the root cause. |
| **H-GRAPHICS-001** | Portable frame queues used the wrong queue set, key polarity and sort algorithm. This is a confirmed code defect, but no decomposed human frame proves it caused the reported issue. | Queue code corrected and native-derived tests pass; human graphics issue remains open for P08/P16/P19/P20 comparisons. |
| **H-PERSIST-001** | Configuration-load call ownership/order was corrected; concrete save bytes and sections were not audited. | Lifecycle correction verified; native persistence-format issue remains open for P18. |
| **H-LICENSE-2009** | None; authorization polling was only bounded as a host lifecycle call. | Open for P08/P10/P21-B. |
| **H-CAMERA-INPUT-001** | Native Input matched exhaustively in the differential corpus. Separate SDL modifier/orientation release and focus lifecycle defects were confirmed and corrected. | Candidate host causes fixed; the human camera/control symptom remains open pending representative human retest and P08/P09/P11 work. |

### Corrections, systemic sweeps, and native write-back

- **Queues:** native sorts 0,1,3,4,5,6; queue 2 retains submission order and overlay 6 is sorted.
  Normal rendering uses larger signed keys first, reverse uses smaller first, and equal keys follow
  native Qsort. Replaced `std::sort`, inverted polarity and the wrong index set; added whole-host-pointer
  adaptation without changing public native Qsort width behavior. Swept all 18 production submission
  sites and every sort caller. The only remaining `std::sort` is unrelated DarkKen neighbor ordering.
- **Transitions:** `InitializeGameState` action/global-input/hook/17-FPS resets are now reproduced by
  new-game/load/menu wrappers. InkShader retains its separate submit/prepare behavior; no post-update or
  submit reset was invented. Forced-state repeated real-scene transitions pass.
- **Input/clocks:** all native translation, event, gate, clear/update, single-query and any-query paths
  matched. SDL now latches physical scancode identity across modifiers, repeats and orientation changes;
  focus loss clears host key state. Every SDL producer/consumer was swept. Clock wrap, signed-negative
  and exact-interval branches are pinned. Only SystemClock/SdlClock production timing backends exist;
  the one-millisecond suspended event wait is not simulation timing.
- **Video/application:** native focus loss Suspend and focus gain Start now drive the SDL loop, which
  skips engine frames but keeps polling. SDL Stop retains the native-equivalent app window and only
  releases renderer/texture; destructor owns window destruction. Both VideoBackend implementations and
  all forwarders were swept. VID_impl constructor duplicates are true semantic duplicates, not raw-byte
  identical bodies. Native empty callbacks/FPS override remain empty.
- **Setup:** configuration load moved out of GameEngine_Init to the native post-binding/pre-Start
  application position. All 13 existing test Init call sites were updated to explicit LoadGameState;
  a new regression proves Init alone does not consume config. No resource layout changed.
- **Ghidra:** corrected `RenderQueues_SortFrameQueues`, both key-polarity comparator names,
  `Engine_SetPresentationEnabled`, `Engine_IsRunning`, `AppUi_HandleWsEventL`, and the app-view
  Suspend/Resume wrappers; applied verified prototypes and 18 `session06` tags. Thirty-six plate/EOL
  comments were replaced or created and read back. The zero-FPS bookmark and final
  `unsaved_changes=false` state were read back. Three const-qualified prototype attempts failed because
  Ghidra could not resolve those datatypes; equivalent readable prototypes succeeded and the read-only
  contracts were documented rather than claimed as const-typed writes.

### Residual risk and explicit boundaries

1. **P04-S15, inherited highest potential valid-input uncertainty:** tiny reciprocal inputs reach
   imported signed division by zero. Next: recover/trace Symbian `__aeabi_idiv0`.
2. **P04-S09, inherited:** wrapped zero power in negative IntPow reaches the same external runtime.
   Next: capture the original target result/exception.
3. **P06-A05, low shipped-path risk:** `StartGameEngineTimer(0)` reaches imported unsigned division;
   valid initialization and transitions always use 17. Next: recover `__aeabi_uidiv0` or trace FPS zero.
4. **P04-S37, inherited malformed-input risk:** nonfinite/out-of-range SPL float conversion remains
   external. Next: recover/trace `__aeabi_f2iz`; shipped finite knots are verified.
5. **External variant parity:** English-layout and WAR host variants pass applicable tests, but matching
   original binaries/resources remain unavailable; native English/WAR parity is not claimed.

Accepted P06 platform/safety boundaries are explicit: null back-buffer/update failure early returns,
invalid queue/key guards, initialized native-indeterminate fields, RAII ownership, host status results,
SDL path/window/text/option policies, and clean initialization failure handling. Valid 320×240, 17-FPS,
23-key, queue, focus and presentation paths retain native behavior. No unresolved P0/P1 row was added,
and no human-observed issue is declared closed.

### Fresh validation

The final production source passed **44/44 default, 37/37 core, 44/44 STDIO, 44/44 host-math, 44/44
WAR, and 37/37 ASan/UBSan** tests. English layout passed **24/24 applicable** tests; 13 Chinese-archive
suites were explicitly excluded and are not claimed as English-resource validation. Python suites
passed **6/6 SOJ and 8/8 S3DTEX**. After the final Init/Load separation regression was added,
`soft3d_menu` was rebuilt and passed in default, core, STDIO, host-math, WAR and ASan/UBSan builds.

Native differentials passed 2,055 translations, 9,600 input events, 115,200 queries, and four complete
shader buffers covering both orientations/all 65,536 colors plus randomized 320×240 frames. Five
application smoke variants, CLI success/error statuses, and a real X11 focus-loss/refocus 180-frame run
passed. The live focus run exited zero and used one CPU tick during the one-second suspended interval.
No sanitizer failure was reported.


## Session-07 closeout

### P07-A SST parser, VM, task lifecycle, timers, and sidecars

Audited source baseline: `e604131b57964ad95712cc2934cac681f3d4dda7`, plus the corrections below.
Every `SimpleScript` function family was re-derived from ARM listings before comparing the portable
code. Native differential checks execute the original bodies under Unicorn with only allocation,
copy/fill, and signed-division imports modeled. Shipped-resource parsing used the actual SST bytes in
`Tools/outdir`, not archive documentation as authority.

| Entry | Native address / symbol / variant | Portable symbol and file | Scoped native behavior and branches | Disposition | Native-derived test / real-frame scenario | Safety difference or remaining hypothesis | Fix / evidence / Ghidra readback |
|---|---|---|---|---|---|---|---|
| P07-A01 | `0x00134b58` LoadFromPak; `0x00132630` Function_Read; `0x00131370` Command_Read; `0x001362f0` ReadArgument | `SimpleScript::Parser`, `src/soft3d/SimpleScript.cpp` | LE globals/initializer/functions; local types, entry and primary trees; up to 32 args; signed type/size and cursor `size&~1`; narrow string becomes size*2 UTF-16. | intentional portable safety difference | All 217 SST files parsed: 27,190 commands, 81,249 arguments, 956 functions; zero errors, odd strings, bad termination, non-four-byte nonstrings or trailing data. Real `soft3d_script` counts pass. | Portable validates capacities, truncation, types, argument count, references and trailing data instead of native invalid access. | No valid-file parser correction beyond A02/A03; plates at all four addresses saved/read back. |
| P07-A02 | `0x001314fc`–`0x0013150c`; `0x00131590`–`0x001315b0`; resolver `0x0013230c`; SetCalledTask `0x00136148` | `ScriptCommand::GetArgument/GetOutput`, `SimpleScript::ResolveReference` | Type-6 args and outputs are resolved during load to pointers in the owning function's locals. Borrowed execution does not rebind them. | **corrected** | Native parser probe returns the exact owning-local pointer. `TestTasksCallsAndGenericCommands`: called local becomes 2 and observation is 2; caller is cleared on completion, not read as 7. | No dynamic caller-local behavior remains. | Resolver now uses `function->locals`. Plate replaces the false caller-local claim and was read back. |
| P07-A03 | `0x001329c0` entry counter reset; `0x00132c04` primary counter reset; `0x0013189c`–`0x001318bc` post-order store/increment | `SimpleScript::Parser::ReadFunction` | Entry and primary trees independently number commands in post-order from zero. Zero is also the sidecar null sentinel. | **corrected** | Native function-read probe gives entry ordinal 0 and primary ordinal 0. `TestFunctionOrdinals` checks both plus another function. | Native first-primary ordinal 0 is intentionally not changed to avoid its save ambiguity. | Added counter reset between entry and primary parsing. Plate read back. |
| P07-A04 | Jump table `0x00131c70`; opcode 14 `0x00131fe0`–`0x00131fe8`; common `0x00132190`–`0x001321a4`; empty-if `0x00131d50`–`0x00131d68` | `SimpleScript::ExecuteCommand` | Opcode 14 clears local next then uses continuation. Empty true if/else/case/while bodies supply null and also use continuation, not next. | **corrected** | Native returns continuation and ignores next when continuation is null. `TestStructuredControlAndSuspension` covers nested 14, empty if, and empty matching case; top-level 10/14 remain distinguished. | Unimplemented IDs and unmatched switch have an indeterminate native local; see residual risk below. | Replaced direct null return and empty-body next fallbacks. Jump-table/plate read back. |
| P07-A05 | `0x001318d8`–`0x00131c33` LinkContinuations | `SimpleScript::LinkCommand` | If skips one else; else inherits next/continuation; while returns to itself; case skips other cases. Linking starts only when bodyCount>0. Switch itself does not recurse into cases. | matches | Existing structured tests plus new empty-case regression preserve the native unlinked-case termination quirk. | None for valid parsed trees. | No source change; native control-flow plate read back. |
| P07-A06 | `0x001364c0`–`0x001371fb`; helper getters at `0x0006db9c`, `0x0006dbc8`, `0x0006dbfc`, `0x0006dc28` | `SimpleScript::Evaluate`, arithmetic/comparison fixtures | Left type selects operation. Signed integer compare/wrap, fixed helpers, bool normalization, wcscmp, unsupported types leave output unchanged. In-place operations map to 31–35. | matches | Existing integer/fixed/string comparisons, arithmetic extremes and `INT_MIN/-1`, logic, assignment and in-place cases pass. | Zero signed division is P07-A07; malformed raw overreads are guarded. | Evaluator plate with exact type behavior saved/read back. |
| P07-A07 | Division `0x00137104`; modulus `0x001371b4`; imported `0x00139ffc` | `WrapDivide`, `WrapModulo` | Nonzero divisors use quotient/remainder truncation toward zero. Zero divisor reaches the external Symbian signed-division runtime, whose outcome is absent from `out.bin`. | **unresolved** | Nonzero native division semantics are covered; portable zero-divisor fixtures return 0 but are not claimed native. | UNVERIFIED: recover the runtime or capture a Symbian trace for zero divisor. | `UNVERIFIED` bookmark at `0x00139ffc` saved/read back. |
| P07-A08 | `0x00133108` Start; `0x0013318c`–`0x001333c7` Step; reset `0x001310ac` | `StartFunction`, `Step`, `ResetFunction` | Entry null result starts immediately; borrowed stream runs first; type-0/nested/wait/runTask branches match. Called completion clears caller locals; primary completion resets only without a borrowed cursor. | matches | Task calls, waits, nested calls, enable/disable/interrupt and reset tests pass. | Native invalid pointer/index behavior is not reproduced. | Step and reset plates saved/read back. |
| P07-A09 | `0x00135948` Start; `0x001359e4` Update; `0x00031bd0` StartTasks; menu `0x00061b68`/`0x00061b94` | `Start`, `StartTasks`, `Update`, `SuspendForMenu`, `ResumeAfterMenu` | Initializer ordinal<=2 takes one Step, otherwise loops to completion. Tasks update in index order; later enabled tasks run in the same update. Menu saves/restores state. | matches | Initializer, waiting initializer, start/reset and real map-load frames pass. | Deferred runScript is separately scoped at P07-A10. | Lifecycle comments/prototypes read back. |
| P07-A10 | `0x00130e0c`, `0x00130f50`, `0x00131040`, `0x00135d10`, `0x00135d90`, shared helpers `0x00135f4c`–`0x00135fcc` | Task/shared methods and `LoadScript` | Enable/disable/runTask/intermit and shared words work on valid indices. Native enable/disable allows index==count out of bounds. Native runScript immediately reloads active pools. | intentional portable safety difference | Generic commands and `TestRunScriptCommand` pass. | Portable rejects invalid indices and defers active runScript until Update unwinds. | Off-by-one and immediate-load plates saved/read back. |
| P07-A11 | `0x00130a88` generic dispatcher | `ScriptInterface::Execute` | Signed id>42 invokes game virtual. Otherwise r0 adjusted this, r1 args, r2 count, r3 output; seven generic IDs have the recovered meanings. | matches | runScript/enable/disable/runTask/intermit/setVar/getVar and ID 259 shared-word 255 tests pass. | Null interface/output accesses are guarded. | Prototype/plate saved/read back. |
| P07-A12 | `0x0006db40` AsChar; `0x00133718` SetByte; `0x001334c4` SetString; `0x00131184` ClearData; `0x00132390` Assign | `ScriptValue`, `src/soft3d/SimpleScript.hpp/.cpp` | Byte is signed. Values are raw buffers with stored sizes; cross-type Assign copies bytes. Shorter SetString writes no new terminator; ClearData zeroes without shrinking. | **corrected** | Native: byte `0xab -> -85`; `hello` then `ab -> abllo`; ClearData size 6 writes six zero bytes plus padding. Persistent signed-byte, string-reuse and cross-type tests pass. | Portable bounds malformed short/unterminated raw reads instead of reading beyond storage. | Replaced split logical fields with an owned raw byte buffer. Prototypes and five plates read back. |
| P07-A13 | `0x001371fc`, `0x001372a0`, `0x001373a8`; archive `0x00135268`, `0x00135560`, `0x00135804` | Archive size/save/load and serialized values | Records are size + exact raw payload + four-byte padding. Cleared strings retain size. Entry/primary ordinals restart independently. Native nested ordinal lookup is broken. | **corrected** | Native ClearData/WriteState exact record matched. `TestClearedStringArchive` expects size 12 and all-zero payload; real archive second-save fixture passes. | Working portable ordinal lookup and checked malformed input are intentional operability/safety differences; full native save behavior remains P18. | Raw sidecar plates and broken-lookup plate saved/read back. |
| P07-A14 | `0x00043a20`, `0x00043a80`, `0x00043ae0`; update `0x0004519c`–`0x000452c8` | `MyGameUnitMgr` timer methods/update | 32 start/current pairs. Start {0,0}, stop {-1,-1}, elapsed current-start; only unpaused active timers increment. | matches | Timer start/elapsed/pause/resume/stop sequence and `0x100` index truncation to timer 0 pass. | Native timer index is unchecked; portable throws out_of_range only for invalid indices. | Timer plates and prototypes read back. |
| P07-A15 | Constructors `0x00133810` and `0x00133aa0` | `SimpleScript::SimpleScript` | Both constructor bodies produce identical inline task/shared/pool/current-variable state. | matches | Native execution compared complete object state and vtable. No false duplicate recovery needed. | RAII/vector ownership replaces native pools. | Both duplicate plates saved/read back. |
| P07-A16 | Replay/dynamic branch coverage | `TraceSink`, `SimpleScript::ExecuteCommand`, `src/app/Trace.*` | Static resources prove which records exist, not which branches execute. Frame/task/command/ordinal tracing and coverage totals now exist, but no complete shipped-script trace comparison has been performed. | **unresolved** | `seven_days_movie` checks real trace events and deterministic record/replay; directed synthetic tests cover every implemented VM opcode and all generic commands. | UNVERIFIED: record targeted movies and compare per-episode dynamic coverage with static records; do not infer branch coverage from tracer availability. | Application-only instrumentation; no native VM behavior changed. |

### P07-B GameSI table, marshalling, contexts, and errors

The raw Capstone/dataflow census decoded every callback body and recovered every
`ScriptValue_Get*/Set*` access. It leaves two fade output paths to manual stack review; both were
confirmed from ARM to call `SetBool`. The 218 native context-word uses were checked independently.

| Entry | Native address / symbol / variant | Portable symbol and file | Scoped native behavior and branches | Disposition | Native-derived test / real-frame scenario | Safety difference or remaining hypothesis | Fix / evidence / Ghidra readback |
|---|---|---|---|---|---|---|---|
| P07-B01 | Table `0x00140cc0`; dispatcher `0x0006528c`; constructors `0x00061df0`/`0x000636e0` | `armHandlers`, `GameSI::GameSI`, `ExecuteGameCommand` | 218 handler/zero-adjustment records. Dispatcher indexes id-43 with no range check and passes this,args,count,output. Both constructors install the exact same table. | intentional portable safety difference | Table bytes and both native constructor outputs match exactly. All 218 callback signatures read back with common ABI. | Portable throws for unknown/out-of-range IDs instead of native out-of-bounds dispatch. | Table/plate and duplicate plates saved/read back. |
| P07-B02 | IDs 43–47 `0x000653c0`–`0x00065560`; 51–52 `0x000656dc`/`0x00065820`; 66 `0x000660b4`; 86–87 `0x00066ae8`/`0x00066b80`; 93–95 `0x00066d94`–`0x00066e34`; 103 `0x000672e4`; 134 `0x000684f8`; 149–150 `0x00068b78`/`0x00068cbc`; 160–161 `0x00069450`/`0x000694b8`; 180 `0x0006a298`; 189 `0x0006a8a8`; 221 `0x0006c08c`; 228 `0x0006c63c` | Corresponding 23 handlers, `src/game/GameSI.cpp` | These slots use signed-byte `ScriptValue_AsChar`, not GetInt. Duration/mode/type/index and playback Boolean values truncate before use. | **corrected** | Accessor census flags every old getter. `0x105` action 5, `0x100` timer 0 and `0x101` weapon 1 pass. | Existing full-int values outside signed-byte range intentionally change to native truncation; this is parity, not hardening. | All 23 getters replaced; per-slot plates and matrix saved/read back. |
| P07-B03 | ID 152 `0x00068d8c`, SetInt `0x0006dcd0` | `GameSI::IsEventTriggerActive` | Result is full integer `EventTrigger_IsInside()` through SetInt, not SetBool. | **corrected** | Trigger inside true/false coverage and accessor census pass. | Numeric results remain 0/1 for ordinary inputs; the correction is the native write contract. | Handler changed and plate replaces the incorrect old result comment. |
| P07-B04 | ID 63 `0x00065d84`, scene store `0x00065e0c`–`0x00065e20`, instant `0x0007932c` | `GameSI::SetCameraFrozen` | Unfreeze clears `Scene+0x1af8` cameraWarmupCounter and sets instant. | **corrected** | Real map-load frames reach warmup 2; command resets it to 0. Existing Lord/Trigger reset paths already used the same helper. | No extra reset on frozen=true was added. | Added `Scene::ResetCameraWarmup`; plate read back. |
| P07-B05 | ID 100 `0x00066fc8`; writer `0x0006de24`; consumer `0x00102f80` | `GameSI::SetFog`, `Bsp::SetFogColorPacked`, `src/soft3d/Bsp.hpp` | Positive end configures/enables renderer fog and stores packed color at BSP+0x2a2a8. Nonpositive end only disables renderer fog and preserves color. | **corrected** | Command sets color 0xfc08 and retains it after disable; native span consumer verified at 0x00102f80. | Actual fog rasterization remains P20; only missing native state ownership is corrected here. | Added BSP storage and setter call; prototypes/plates read back. |
| P07-B06 | All remaining callback bodies in `gamesi_matrix.md`, including no-ops 69/82/83/258/260 and shared-word 259 | Other 192 portable handlers | Argument/result conversions and command-scoped side effects match the scoped native marshalling. Empty callbacks remain empty; 259 writes shared word 255. | matches | Accessor census plus existing synthetic slot and real episode tests. | Command-specific algorithms are not reclassified by P07 and remain in owner sessions. | Complete matrix and common callback ABI read back. |
| P07-B07 | Context words `0x40`–`0x64`, script back-pointer `0x3c` | `GameSIContext`, `Bind`, camera path owner | scene 40, unitManager 44, camera 48, player 4c, GameUI 50, audio 54, resources 58, BSP 5c, ControlMap 60, paths 64, script 3c. | matches | All 218 context checks pass after accounting for portable wrappers that reach identical objects through Scene. Note/secret stores independently match. | These are ownership adaptations, not extra command-side effects. | Context map and note/secret plates saved/read back. |
| P07-B08 | `GameSI_ExecuteCommand`, handlers with outputs/contexts/resources | `GetCallback`, `RequireArguments`, `RequireContext`, output checks | Native invalid ID, missing argument, null output/context and missing object/resource paths generally continue into invalid accesses. | intentional portable safety difference | IDs 42 and 261 throw `std::out_of_range`; incomplete context and missing-argument tests pass; no silent unknown command path. | Do not infer command-specific valid behavior from these guards. | Dispatcher plate documents native no-check behavior. |
| P07-B09 | Prototype/database corrections for 37 callback bodies | Ghidra only | 181 slots already had the correct common callback prototype; 37 incomplete/guessed prototypes were corrected during the first write pass. | DOC-WRONG | Final readback: all 218 have `void(GameSI*,ScriptValue**,int,ScriptValue*)`; 60 evidence plates and two bookmarks landed, `unsaved_changes=false`. GameSI `pCameraPaths` and BSP `dwFogColorPacked` are present at 0x64 and 0x2a2a8 with split padding; `pScene` is `Scene*`. | No portable behavior changed by prototype/layout edits. | `session07` tags, prototypes, layouts, plates and save token read back. |

### Coverage, observed-issue parity, and systemic sweeps

P07-A/P07-B are complete at portable function-family granularity. Together with sessions 04–06 this
is **13 of 39 source-surface scope rows (33.3% by row count)**, not a claim about one-third of the
repository's instructions or runtime behavior. Full scene/camera algorithms, renderer fog spans,
concrete save schema and concrete command behavior remain in their owning rows.

| Observed issue | Root cause established by P07 | Disposition after this pass |
|---|---|---|
| **D2-B001** | VM/reference/continuation defects are real and could affect script progress, but the failing Bully encounter was not captured and no causal link was proved. | Resolved by later P12-A01 with maintainer confirmation; the VM fixes were not used to claim closure. |
| **H-GRAPHICS-001** | Missing BSP fog state was corrected, but native fog rendering was not compared with a human frame. | Open for P20 pixel comparison and concrete human retest. |
| **H-PERSIST-001** | Raw value sizes, ordinals and cleared-string sidecars were corrected. Full native scene/save writer/reader parity was not audited. | Open for P18; portable round trips still are not native proof. |
| **H-LICENSE-2009** | None; license trigger/policy was outside scope. | Open for P08/P10/P21-B. |
| **H-CAMERA-INPUT-001** | Unfreeze omitted native warmup reset; signed-byte action conversion was wrong. These are confirmed code defects, not proof of the human symptom's cause. | Corrections verified; human camera/control issue remains open for P08/P09/P11 and representative retest. |

Systemic sweeps performed:

- **All 217 SST resources:** 27,190 commands, 81,249 arguments, 956 functions. Found 463 one-entry
  functions affected by the ordinal defect and six empty `if` bodies in `day4/ep1031` and
  `day7/ep2002`. No shipped opcode 14, unimplemented IDs, cross-type assignment, switch, odd string
  record, bad string terminator, high-bit byte literal or trailing data was found. Synthetic tests
  therefore cover the unshipped branches rather than assuming they are impossible.
- **All 218 callbacks:** raw address table and zero adjustments match; accessor, output, context and
  common-ABI censuses are complete. Corrected 23 getter mismatches, one result-writer mismatch, and
  two missing side effects. The other 192 handlers match at P07 scope. Thirty-seven stale Ghidra
  prototypes were corrected and all 218 read back.
- **False duplicates and timers:** both GameSI constructors install identical tables; both
  SimpleScript constructors produce identical state. Native timer layout/update ordering matches.
- **VM control/data idioms:** nested continuation fallbacks, independent counters, load-time
  references, raw string assignment/clear, and signed bytes were swept through production code and
  tests. Existing tests that asserted caller-local capture or top-level-only termination were
  corrected rather than preserved as expectations.
- **Native differentials:** original instructions confirmed nested 14, owning-local references,
  independent ordinals, signed byte `0xab`, cleared string size and short SetString reuse. No
  expected values were copied from portable output.

Residual risk, ranked:

1. **P07-A16 dynamic branch coverage:** exact shipped conditionals and task entry branches not hit
   by fixed-frame runs remain UNVERIFIED. Next: use the existing replay/task/command trace to emit
   and compare a per-episode dynamic ledger; synthetic dispatch coverage is not a substitute.
2. **P07-A07 signed division/modulus by zero:** external `__aeabi_idivmod` outcome is unknown and
   portable returns zero. Next: recover the Symbian runtime or capture a target trace.
3. **P07-A04 malformed next-local behavior:** unimplemented IDs and unmatched switch use an
   indeterminate native stack local; shipped resources do not contain them. Next: if exact malformed
   behavior matters, capture native stack history. Portable deterministic fallback is documented.
4. **Inherited runtime/format work:** P04 external zero-divisor/float cases, P06 zero-FPS division,
   P18 complete native persistence, and P20 fog-span rendering remain outside this closeout.

### Fresh validation

The final production source passed **44/44 default, 37/37 core, 44/44 STDIO, 44/44 host-math, 44/44
WAR, and 37/37 ASan/UBSan** tests. English layout passed **24/24 applicable** tests; the other 13
Chinese-archive suites were explicitly excluded and are not claimed as English-resource validation.
Python suites passed **6/6 SOJ and 8/8 S3DTEX**. Real new-game/map-load, camera warmup, timer and
all-episode integration scenarios passed. No sanitizer failure was reported.


## Session-08 closeout

### P08-A scene, transitions, presentation, and authorization integration

Audited source baseline: `07cda6d344646fd220324041a95e8c46e9aead9d`, plus the uncommitted
corrections below. Native addresses refer to the corrected `out.bin` image. Raw ARM listings were
read before the corresponding portable code; Ghidra output was used only to locate bodies and check
write-back. Save schema is P18 except for the explicitly scoped load-lifecycle RNG call.

| Entry | Native address / symbol / variant | Portable symbol and file | Scoped native behavior and branches | Disposition | Native-derived test / real-frame scenario | Safety difference or remaining hypothesis | Fix / evidence / Ghidra readback |
|---|---|---|---|---|---|---|---|
| P08-A01 | `0x00029abc`–`0x0002a0ef`; `0x0002a0f4`–`0x0002a71f`, Scene constructors | `Scene::Scene`, `src/game/Scene.cpp/.hpp` | Both compiled bodies store initial day 1 at Scene+0x38. | **corrected** | New fixture asserts initial day 1 before callback 53; real new-game frames. | None. | Changed initial day 0 to 1; both plates and duplicate signature saved/read back. |
| P08-A02 | `0x0002c3e0`–`0x0002c67f` LoadDay; RNG `0x00043e38`–`0x00043e7b` | `Scene::LoadDay`, `MyGameUnitMgr::ResetRandomSeed`, `src/game/Scene.cpp`, `MyGameUnitMgr.hpp`, `Engine.hpp` | Prompt=-1; content load precedes platform-clock RNG seed; manager+0x194 pause is cleared directly; shared variables then clear. | **corrected** | All seven days loaded; resource group counts are 9,13,13,18,14,4,3; prompt/pause/zero-clock seed checked. | Host clock supplies a different time source by design; malformed day/resource errors remain checked. | Added missing prompt/RNG/pause effects; prototypes, field split and plate read back. |
| P08-A03 | `0x0002c900`–`0x0002c983` LoadNextLevel | `Scene::LoadNextLevel`, `src/game/Scene.cpp` | Clear triggers/unfreeze, queue map/episode, then clear player fpsActive(+0x9e0) and hideReturnFPS(+0xa04). | **corrected** | `TestNextLevelClearsFpsReturn`: enter FPS, hide, queue next level, exit hide goes to stand. | Does not prove saved-FPS behavior, which remains P18. | Added both direct clears; plate read back. |
| P08-A04 | `0x0002c984`–`0x0002ca4f`; Player vtable bytes `0x0013db64` -> `0x0003b2b0` | `Scene::LoadMap`, `Player::LoadMaterials`, `src/game/Scene.cpp` | Vtable+0x34 is LoadMaterials, not visibility. The later store at `0x2ca20` clears presentationVisible only. | **corrected** | Direct map load preserves generic visibility and reloads materials; real subsequent frames. | Loader error is deliberately ignored like native; material/object internals remain P19. | Replaced `SetVisible(false)` with ignored LoadMaterials plus `SetPresentationVisible(false)`; prototype/EOL/plate read back. |
| P08-A05 | `0x0002ca50`–`0x0002d017`, especially `0x2cab0`–`0x2cd64`, `0x2cf44`–`0x2cf78` | `Scene::BeginMapLoad`, `src/game/Scene.cpp` | Door zero directly seeds desired/current camera fields, then computes transition target; no fixed-mode setup. Nonnegative door calls navigation=true. | **corrected** | `TestMapResetAndDoorZero`: exact desired target, final transition target and position through real map frames. | Transition speed/vector helpers remain dependent on P04/P09 evidence already recorded. | Removed fixed setup and visibility substitution; plate/EOL read back. |
| P08-A06 | `0x000395dc`–`0x0003972b`; state reset `0x0003e884`; CFPS exit `0x0003684c` | `Player::ResetForMap`, `src/game/Player.cpp/.hpp` | Preserve health, generic visibility and other unwritten fields; reset transient combat/QTE/death/path state. Active FPS exits and clears itself. | **corrected** | Real direct load preserves health=37, generic visibility=false, clears used item/QTE/attacks; active FPS exits to stand; debug healing survives a separate reset. | Saved FPS restoration was not inferred from the active-state path and remains P18. | Removed healing/health/FPS writes; restored native usedItem/QTE/attacker/target resets. Plates read back. |
| P08-A07 | Unload `0x0002c700`–`0x0002c877`; manager reset `0x00043b40`–`0x00043c33` | `Scene::UnloadLevel`, `MyGameUnitMgr::Reset`, `src/game/Scene.cpp`, `MyGameUnitMgr.cpp` | Unload calls navigation=true. Manager reset clears buckets/lensflares/timers only; no pause or interaction reset exists. | **corrected** | GDB call trace isolated the compensating false write; real map load now leaves the native final navigation state until progress/transition disables it. | Trigger clearing, mapReady status and pushTarget clearing are portable lifetime/host boundaries; valid native logic does not depend on dangling pointers. | Removed `paused=false` and `interactionState.Reset`; manager plate/prototype/fields read back. |
| P08-A08 | Incremental loading in `0x0002d100`–`0x0002e633` | `Scene::UpdateMapLoad`, `LoadNextScript`, `src/game/Scene.cpp` | 26 chunk steps, current-day then day-1 fallback, delay 1/2 selection, 102->103 and finalization order match. | matches | Real map 2008 startup, day-2 map-1001 fallback, repeated map finish and subsequent frames. | Portable checked loader status and allocation failures are explicit host boundaries. | No code change; native call/branch sequence retained. |
| P08-A09 | Transition body within `0x0002d100`–`0x0002e633`; timer 28 `0x2dc00`–`0x2dc88`; timer 31 `0x2dc8c`–`0x2dd98` | `Scene::UpdateTransition`, `src/game/Scene.cpp`, `Raster.hpp` | Timer 28 disables navigation, not visibility. Timer 31 calls StartFade only when Renderer_IsFogEnabled()==0; stage 4/close sound still occur. | **corrected** | `TestTransitionFogGate` drives both branches at the same real frame and continues through timer 36; user reports late fog appears resolved, pending broader retest. | No original emulator trace was available; code parity is established independently of that observation. | Added fog getter and conditional; replaced visibility calls; plate/EOL read back. |
| P08-A10 | `0x0002ec28`–`0x0002edeb` ReturnToMainMenu | `Scene::ReturnToMainMenu`, `src/game/Scene.cpp` | Clear only native pending/transition/day/authorization stores; do not reset mapId/progress/timer/gameOver/specialDoor. | **corrected** | Repeated real menu return, three path updates to time 408, reload to zero, then one update to 136. | Host wrapper still owns menu resource reload/lifecycle; native arbitrary controller history is P08-B16. | Removed invented stores; plate read back. |
| P08-A11 | `0x0002e634`–`0x0002ec1f`; BSP loop `0x0010702c`–`0x001070c7` | `Scene::PostUpdate`, `Bsp::PostUpdateEntities`, `src/game/Scene.cpp`, `soft3d/BspRender.cpp` | Door post-update has no special-door high-word exclusion; ordinary order is BSP virtual+0x24, player, then manager units. | **corrected** | Standard/special/negative door scenarios continue through post-update and completion; real entity null slots are skipped. | Reachable BspUnit bodies at `0xfd904`/`0xfd920` are original no-ops; no new unit behavior was invented. | Removed extra exclusion and added dispatch loop; renamed/prototyped/plated native loop and read back. |
| P08-A12 | `0x0002ee0c`–`0x0002f087`; caller `0x00070958`–`0x000709df` | `Scene::PrepareRender`, `GameEngine::PrepareRender`, `src/game/Scene.cpp` | BSP prepare/render/visible submission precede engine+0xca34 gate on player/units. No GameUI-mode switch exists in the scene body. | **corrected** | Full UI exact hashes and real scene frames; inventory coverage comes from A13/A14 rather than a fictitious early return. | Native menu-main-dialog condition remains generic lifecycle ownership; no broader renderer claim is made. | Removed nonnative early return and retained native order; corrected stale Ghidra plate read back. |
| P08-A13 | `0x00056a14`–`0x00056a68`; shared close `0x00056478`–`0x000566cb`; getter `0x000b4cdc` | `GameUIDlg::Render/OpenMenu/CloseMenu`, `src/soft3d/GameUIDlg.cpp/.hpp` | Mode-0 completion saves/disables fog and disables preparation; close restores preparation, saved non-fade shader and conditionally saved fog. | **corrected** | `TestGameplayMenuInput`: unchanged opening hash, fog off/basic while open, BSP frame counter frozen, fog restored on close, gray shader restored in a second cycle. | Other generic menu internals remain P16/P17; this row covers the native scene-presentation lifecycle only. | Added saved state and calls; renamed getter, corrected its prototype, plates/EOLs read back. |
| P08-A14 | Direct selected-item branch `0x00059e58`–`0x00059eb0`, call `0x00059e9c` | `GameUIDlg::OpenItemDescription`, `src/soft3d/GameUIDlg.cpp`; HUD caller `GameUiController::RenderHud` | Pickup selects mode 6, clears error timer and disables scene preparation without executing mode 0. | **corrected; maintainer-confirmed** | `TestPickupExamineSuppressesWorldPreparation`: real AddItem(true), examine mode 6, item resource exists, BSP frame counter unchanged over subsequent frames. | Maintainer confirms the pickup correction; this branch does not claim mode-0 fog semantics. | Added native prepare call and EOL read back. |
| P08-A15 | `0x00075fbc`–`0x00076483`, compare `0x000761fc`–`0x00076264` | `DoorTrigger::Update`, `src/game/Triggers.cpp` | Native constant is 10056 from 0x2740+8, not 10000. Slot-7 failure begins authorization and clears input; normal door handling then continues. | **corrected; maintainer-confirmed** | Negative-control ID 10000 does not trigger; ID 10056 does. Real `day1/ep2009.sst` load creates 10056 and 10057; actual map 2009 has no serialized door record. | Other retail/demo/uncracked hook IDs are UNVERIFIED without their binaries. | Corrected ID and fixture; plate/EOL and variant bookmark read back. |
| P08-A16 | Environment `0x0002f3d0`, `0x0002f590`, `0x0002f6bc`; scheduler in Scene_Update | `Scene::{AddEnvironmentSound,ClearEnvironmentChannel,ResetEnvironmentAudio,UpdateWorld}`, `src/game/Scene.cpp` | Four resources/channel, next-delay=-1 selection, finished-voice gate, elapsed>=delay, random ranges and player/camera listener selection match. | matches | Seeded delay/playback/clear, camera listener override, teardown and subsequent real frames. | Native invalid resource/index accesses remain guarded where portable exposes checked APIs. | No new behavior; existing native algorithm retained. |
| P08-A17 | `0x0002f088`–`0x0002f39c`; fade/shader GameSI bodies already mapped in P07 | `Scene::SubmitRenderables/RenderDayTitle/SelectPresentationShader/FadeCommand` | Day-7 `7nd_a` selection, centered blits, fade polling and shader choices match. | matches | Exact two title hashes, all shader selections and active/completed fade sequences through real frames. | Pixel algorithms themselves remain P20; this row is scene sequencing only. | No new source change; stale behavior was not invented. |
| P08-A18 | Restart path in `0x0002e634`–`0x0002ec1f` | `Scene::RestartAfterGameOver`, `src/game/Scene.cpp` | Restore day-start player state, reset player, reset script/camera, set manager map=-1, restore event snapshot, reload current day. | **corrected** | Real game-over accept restarts day 1 with health 100, map=-1, unpaused manager and pending day intro. | No human full-death-path claim beyond this directed scenario. | Removed extra full manager reset and restored native ordering; manager field evidence saved. |
| P08-A19 | `0x0007143c`–`0x000715cf` load-slot lifecycle | `Scene::LoadSaveSlot`, `src/game/SaveGame.cpp` | Successful native load lifecycle resets manager RNG from platform clock and directly clears pause. | **corrected** | Existing real save/load and second-save suites pass; zero-clock reset is also covered by A02's shared helper. | Full native reader/writer bytes and failed-load recovery remain P18, not claimed here. | Added the scoped successful-load reset; plate read back. |
| P08-A20 | Door table initializer `0x0002b554`; actual `Tools/outdir/common/gameitem1.sdt`–`gameitem7.sdt` | `ResourceNames.cpp`, day-loading fixtures | All 22 door model/open/close entries match native-initialized memory. Actual day resource counts are 9,13,13,18,14,4,3. | matches | Native initializer executed under Unicorn; table bytes and resource first words compared directly; all-day real content loads pass. | No object/model parser coverage is inferred from the table match. | Corrected day-2 callback fixture from day-1 count 9 to native-selected count 13. |
| P08-A21 | Empty helpers `0x00043a04`, `0x000563fc`, `0x0002edf0`, `0x0002f3b4`; BspUnit `0x000fd904`/`0x000fd920` | Original no-op/duplicate bodies | These bodies are intentionally empty or true compiled duplicates. | original no-op | Scoped call graph and raw return bodies checked; no missing behavior was invented. | Host debug-console post-render remains an explicit opt-in extension, not native reachability. | Native plates retained/corrected; no recovery into empty bodies. |
| P08-A22 | Null/bounds/RAII and resource-status guards across scoped scene/UI code | Scoped portable scene/UI methods | Native unchecked malformed pointers, resource errors and stale trigger pointers can fault; portable guards valid behavior while preventing those faults. | intentional portable safety difference | Real valid resources and synthetic invalid indices/requests pass; sanitizers are part of the final matrix. | This is not a claim that malformed native input is equivalent. Trigger-list clearing and checked resource status are retained deliberately. | Boundaries recorded in source owners and Ghidra plates; no broad rewrite performed. |

### P08-B camera, triggers, and menu path

| Entry | Native address / symbol / variant | Portable symbol and file | Scoped native behavior and branches | Disposition | Native-derived test / real-frame scenario | Safety difference or remaining hypothesis | Fix / evidence / Ghidra readback |
|---|---|---|---|---|---|---|---|
| P08-B01 | Constructor `0x0007984c`; true duplicate `0x00079384`; field consumers throughout | `CameraController` layout/services, `src/game/CameraController.hpp/.cpp` | 0x208-byte controller; trigger list, current/desired/history vectors and service pointers mapped by offset. +0x1b8 is snap/preserve, +0x1c4 is shared lock, +0x1e0/+0x1e4 are limits. | **corrected** | Default construction, service wiring and every-mode tests; field reads checked against raw offsets. | Ghidra type edits do not change portable C++ layout. | Renamed `bBound`->`bSnapMode`, lock to `bFreeLookLocked`; Scene embeds typed controller; layout read back. |
| P08-B02 | `0x00078fa4`–`0x0007904f` Bind | `CameraController::Bind` | Shared byte stores the preserve argument; false also writes desiredPosition and current target from spot position. | **corrected** | `TestBind...` cases verify current target and shared state, including null bind used by transitions. | Native false bind assumes nonnull spot; portable callers preserve that valid contract. | Removed previous-target write and corrected `IsBound` source; plate read back. |
| P08-B03 | `0x00079d14`–`0x00079e37` SetFrozen | `CameraController::SetFrozen` | Frozen->false always sets resume state; nonempty stack reapplies its last trigger first. | **corrected** | Empty-stack unfreeze and held-key/last-trigger cases pass. | None for valid stack contents. | Added missing empty-stack state; plate read back. |
| P08-B04 | `0x0007b608`–`0x0007b92f` Reset; dispatch `0x0007b930`–`0x0007bb23`; table `0x0007b964` | `Reset`, `BeginMode`, `SetMode`, all eight setup callbacks | Native default orbit reset and unsigned eight-entry dispatch match; mode history and follow distance are stored before setup. | matches | All mode IDs, fixed/path state and real reset frames. Three Unicorn Reset cases with distinct position/right inputs matched all 18 compiled observable fields, including history, path and orbit flags. | Invalid mode IDs remain native no-ops through default dispatch; portable switch has the same effect. | Jump-table/plate read back; no tail-call targets were misclassified. |
| P08-B05 | Fixed `0x0007bb24`/`0x0007db20`; front `0x0007bdbc`/`0x0007dcac`; orbit `0x0007c06c`/`0x0007dd9c`; orbit update at `0x00079e38` | `UpdateFixed`, `UpdateFrontFollow`, `UpdateOrbitFollow`, `ConfigureOrbit`, `UpdateOrbit` | Fixed target selection, projection-aware follow, orbit blending/terminal priority and native orbit center/target semantics match after the earlier native corrections. | matches | Every fixed/front/orbit branch, disabled/enabled rotation, <=8 terminal case, 16-frame orbits, real player wrappers. | B17/B18 and the subsequent maintainer retest address the reported aiming symptom; this row alone does not prove arbitrary camera histories. | Native conditions and constant order retained; no new divergence in this pass. |
| P08-B06 | Setup `0x0007c34c`; update `0x0007e040`–`0x0007e143` | `SetMode(OffsetFollow)`, `UpdateOffsetFollow` | No ClipCamera call; desired position remains unchanged. Previous target adds only `{previousBound.y-previousDesiredPosition.y,0,0}`. | **corrected** | Repeated offset frames check desired position and exact previous-target delta. | None. | Removed invented clip and corrected destination; plate read back. |
| P08-B07 | Setup `0x0007c904`; update `0x0007e144`–`0x0007e2ef` | `SetMode(SideFollow)`, `UpdateSideFollow` | Candidate is written to previousDesiredTarget for clipping; desired position is not directly replaced by the candidate. | **corrected** | Side-follow with collision disabled and empty BSP checks candidate/target separation across updates. | Null-spot fallback remains a portable host guard. | Corrected store destination; plate read back. |
| P08-B08 | Setup `0x0007c5c0`; update `0x0007e2f0`–`0x0007e6c7`; main update `0x0007a1ac` | `SetFirstPerson`, `UpdateFirstPerson` | Native rotates current position-target after the main target overwrite; position=target+rotatedDelta. Post-clip spot forward is target-position, and final previousDirection=previousDesiredTarget. Portable matches those operands but intentionally rotates the previous-pose delta to prevent zero separation. | intentional portable operability difference plus corrected operands | Eight idle updates preserve separation; real map-1004 hidden view and immediate model bounds, real map-5001 movement, pitch clamp, spot axes and explicit limits. | The native isolated collapse is established in P12-K01 and not mislabeled a match. Portable setup initializes previousPosition/previousTarget; no random, collision or timing rule changes. | Corrected target-position spot forward and previousDirection propagation; stabilized the playable hidden/FPS path. Native plates updated to distinguish this boundary. |
| P08-B09 | Setup `0x0007cb84`; update `0x0007e6c8`–`0x0007ec07` | `UpdateFreeLook`, `SetMode(FreeLook)` | Lateral=Normalize(Cross(worldUp,target-position)); lock is shared with FPS; horizontal dot uses saved right at +0x1c8. | **corrected** | Free-look lock/default-limit and nonconstant-right-vector cases pass through real controller updates. | No invented input path remains. | Corrected cross order, shared lock and dot operand; plate read back. |
| P08-B10 | Start `0x0007cc44`–`0x0007db1f`; update `0x0007ec08`–`0x0007fad3` | `ProjectOntoPath`, `SetMode(Path)`, `UpdatePath` | Zero-speed projection and timed playback share endpoint/discriminant logic with different nonpositive fallbacks (setup 0, update 1). Target mode 3 drops its setup +2 on update. | **corrected** | Zero/nonzero speeds, endpoint/root direction, nonpositive discriminants, pre/post-increment targets, loop/completion and target-mode-3 tests. | Empty paths return completion through the portable guard rather than native invalid access. | Corrected fallback/time commit and target semantics; plates read back. |
| P08-B11 | `0x00078b08`–`0x00078c5f`, called only by path start/update | `PathMultiply`, `src/game/CameraController.cpp` | Signed ASR 2, 14-bit low/truncated-high split, cross products, low>>18, high low16<<14, clear bit31, reapply sign; wrapping is intentional. | **corrected** | Independent instruction model matched 3,392 native executions including extremes; example 0x12345678*0x10203040 -> 0x23d82741. | It is not standard FixedMultiply; do not replace it with the ordinary helper. | Recovered the algorithm; renamed/prototyped `CameraController_MultiplyPathApprox` and read back. |
| P08-B12 | Trigger update `0x000782d4`; save `0x0008039c`; restore `0x000804cc`; indexed stack/update helpers | `CameraTrigger::Update`, `SaveForTrigger`, `RestoreForTrigger`, `UpdateTriggers` | Inclusive overlap uses push bounds when pushing; entry/exit order and first-trigger post-setup snapshot match. Restore uses current paths, saved current target/direction and exact target mode after its temporary Boolean use. | **corrected** | Pushing/nonpushing overlap, nested entry/exit, current-path restore, non-top removal, frozen updates and real map triggers. | Raw-pointer trigger clearing on teardown remains an intentional safety boundary. | Corrected player bounds and restore state; plates read back. |
| P08-B13 | `0x000807cc`–`0x00080977` movement query | `CameraController::MovementInput` | ActionClick 1..4 then ActionFirstDown 1..4, all primaryOnly=false with enabled gate; no ActionDown query exists. | **corrected** | Held-key cancellation and click/first-down combinations pass through actual ControlMap/Input. | No host keyboard-specific mapping is introduced here. | Replaced the former ActionDown/Click mix; plate read back. |
| P08-B14 | Main update `0x0007a1ac`; ClipCamera `0x0007fad4`; MoveCamera `0x00080978`; component Near `0x00081190`; orbit/shake bodies | `Update`, `ClipCamera`, `MoveCamera`, `UpdateSmoothing`, `UpdateOrientation`, `UpdateOrbit`, `RandomShakeComponent` | Bound refresh, callback, smoothing/orientation/orbit/shake and LookAt order match after B17/B18. Near is component-wise <=0x28f; MoveCamera returns position-arrival only; shake draws exactly three mapped random components. | **corrected** | Collision clipping candidates/opposing planes, direct-follow threshold, component thresholds, deterministic shake and all-mode subsequent frames. Native Reset/update differential is detailed in B17/B18. | Host vector/RAII adaptations preserve the derived arithmetic; no additional random draw was found. | Corrected target inputs and direct-follow operation order; main plate and five EOLs saved/read back. |
| P08-B15 | Reusable path helper and real `common/menu.sbp`/`1000.spl`; native menu loader `0x0002c268`–`0x0002c3d7` | `MenuBackdrop`, `src/soft3d/MenuBackdrop.cpp`, `CameraPathController`, `src/soft3d/Camera.cpp` | Native loads menu into scene BSP, sets speed 0x1e0000/loop=1 and starts mode 5. Portable reusable controller matches normal position/derivative/step/wrap output and restart timing. | matches | Existing 484-frame path/hash test plus repeated menu return: time 0 -> 408 -> reload 0 -> 136; actual resources used. | The native persistent controller is not the same object/layout as the portable helper; see B16 for the remaining state scope. | No source change to working path arithmetic; resource bytes and real frames checked. |
| P08-B16 | Same native menu loader and persistent controller state | `MenuBackdrop` integration | Native can retain prior orbit/right/up/other controller fields that the portable helper does not represent. Ordinary tested path state does not prove those arbitrary histories. | **unresolved** | Existing tests prove only the ordinary path and repeated restart, not arbitrary pre-menu native state. | UNVERIFIED: execute native menu load/update after mutating prior orbit/right/up state, then compare repeated return/real frames. This is a P2 residual, not a hidden passing-test claim. | `UNVERIFIED` bookmark at `0x0002c268` saved/read back; no speculative controller merge was made. |
| P08-B17 | Main update `0x0007a984`–`0x0007a9e0`; non-direct `snap!=0 && !instant` branch | `CameraController::Update`, `src/game/CameraController.cpp` | `0x7a98c: add r2,r3,#0xac` selects desiredTarget and `0x7a994: add r3,r3,#0x40` selects desiredPosition before the vector subtraction at `0x7a9a0`; current position is used only for the separate currentForward calculation beginning at `0x7a9a4`. | **corrected; maintainer-confirmed symptom** | Portable used current position for desiredForward. `TestNativeSmoothingAndDirectFollow` checks native fixed-mode position/target/right across two updates; all non-direct cases in the 108-frame differential now match exactly. Maintainer can no longer reproduce the aiming discrepancy. | The differential stubs collision, input and the final Camera sink; those services are not covered by this result. | Changed only the desiredForward subtrahend to desiredPosition. Main plate, distinct desired/current EOLs and verified camera bookmark saved/read back. |
| P08-B18 | Direct-follow sequence `0x0007a874`–`0x0007a8a4`; reciprocal helper `0x0008106c`–`0x0008110c` | `CameraController::Update` direct-follow target step | ARM first calls vector FixedMultiply at `0x7a890`, then `0x8106c` computes `FixedDivide(0x10000,distance)` at `0x810a4` and multiplies XYZ at `0x810b8`/`0x810d0`/`0x810e8`. Target step is `Scale(Scale(targetDelta,speed),1.0/distance)`, not `Scale(targetDelta,speed/distance)` or three direct component divisions. | **corrected** | Direct case initially diverged by small target amounts; 24 moving-target frames now match exactly, including native targets at frames 0,1,3,5,11 asserted by `TestNativeSmoothingAndDirectFollow`. All 108 updates across six scenarios pass. | Native fixed-point overflow/zero-distance safety remains inherited; no tolerance-based comparison was used. | Restored reciprocal/multiply order. Renamed/prototyped `ScaleVectorByInverseDenominator`, replaced its generic plate and added three operation-order EOLs; all read back. |

### Parity ledger for observed bugs

| Observed bug | Native root cause established this pass | Status |
|---|---|---|
| Fog appears only after several clear post-load frames | Timer 31 unconditionally started a fade even when fog was already enabled, replacing its shader; native skips that fade when fog is enabled. | **Corrected in code.** Both real-frame branches pass. Maintainer reports the symptom seems gone; broader human retest remains open. |
| Garbage/world geometry and green fog in manual inventory | Portable omitted native mode-0 fog save/disable and Engine prepare suppression. Removing the old scene-local guard exposed the missing native caller mechanism. | **Corrected and maintainer-confirmed.** State/hash/BSP-freezing tests pass. |
| Same geometry leak in the large post-pickup item view | Direct selected-item mode 6 bypasses mode 0 and has its own `Engine_SetPrepareEnabled(false)` at `0x59e9c`; portable omitted it. | **Corrected, real-frame-tested and maintainer-confirmed.** The direct mode-6 path remains distinct from mode 0. |
| Map-2009 authorization hook absent/wrong | Portable and docs used door 10000; native compares 10056 and shipped `ep2009` creates it. | **Corrected and maintainer-confirmed.** Negative control and real episode creation pass. Other binaries remain unverified. |
| Camera/control discrepancy H-CAMERA-INPUT-001 | Initial corrections covered shared bind/lock state, FPS/free-look math, path projection/multiply, trigger restore and movement queries. Follow-up differential then proved the desiredForward current-position defect and direct-follow reciprocal/multiply-order defect (B17/B18). | **Corrected; maintainer can no longer reproduce the aiming discrepancy.** Three Reset cases matched 18 fields and 108 controlled updates matched native exactly. Arbitrary pre-menu history remains separately unresolved in B16. |
| D2-B001 Bully hang | No scene/camera root cause was established and the encounter was not captured. | Resolved by later P12-A01 with maintainer confirmation; the scene/camera audit did not claim the root cause. |
| H-PERSIST-001 | Only load-lifecycle RNG was scoped here. | Full native save format remains open for P18. |
| H-GRAPHICS-001 | Fog/UI sequencing defects are now separately explained; other graphics differences were not decomposed here. | Remaining umbrella issue stays open for P19/P20 and other owner rows. |

### Systemic sweeps

- **Visibility/navigation virtual calls:** every production `player->SetVisible` call was enumerated.
  Scene load/transition, Lord encounter and ActTrigger paths were checked against direct `+0x9dc`
  stores or actual vtable entries. The Scene and five Lord/ActTrigger generic-write substitutions were
  corrected; trigger tests now distinguish generic and presentation visibility. No sibling was left
  changed solely because its field name looked similar.
- **Manager reset compensation:** traced every navigation call during the failing real load. Removed
  the nonnative pause/interaction calls rather than moving the native enable call to mask them.
- **Path arithmetic:** all callers of the path-only multiply were checked; only path start/update use
  it. Ordinary FixedMultiply was not substituted. The 3,392-execution differential covers sign and
  overflow extremes. Root-selection, discriminant and target-mode idioms were swept together.
- **Input and shared fields:** all movement actions 1–4, snap/preserve and first-person/free-look
  lock/limits were swept through their native readers and portable consumers. No extra ActionDown or
  constant-right-vector use remains in the corrected bodies.
- **Smoothing operands and division order:** searched all reconstruction sources for normalized
  target/position differences, directFollowSpeed uses and distance-division idioms. The two wrong
  expressions were unique to the controller's smoothed/direct branches. Other target/position vector
  uses in Units, Fixed and Triggers have different semantics and were not changed. The reciprocal
  helper was renamed by its actual operation, not by the guessed length parameter.
- **Native controller differential:** Reset matched three distinct position/right cases across all 18
  compiled observable fields. Six controlled scenarios covered 108 updates, including 24 direct-follow
  and the fixed/front/offset smoothed paths; current position/target/up/right, desired pose, direction,
  mode and snap state now match exactly. Input, collision and the final Camera sink were stubs, so this
  is not a claim of exhaustive controller/service coverage.
- **Resource bytes:** all seven game-item counts were read from actual little-endian data. All 22
  door model/sound entries were compared with native initializer execution. Map 2009 was parsed with
  its actual 16-byte entity and 32-byte pair records; no door entity was invented from a wrong stride.
- **Duplicates/no-ops:** both Scene constructors were compared, the native BSP loop was separated
  from visible submission, and original empty BspUnit/manager/UI methods remain empty. No false
  duplicate received invented behavior.
- **UI prepare/fog idiom:** native `Engine_SetPrepareEnabled` calls were enumerated around opening,
  closing and direct selection. The manual and direct-pickup paths implicated by observed captures
  were corrected independently. Other generic menu/document/map internals remain explicitly assigned
  to P16/P17 and are not declared fully audited by this sweep.

### Residual risk and coverage

1. **P08-B16 native menu history (P2):** arbitrary prior controller state is unresolved. Next action
   is the native mutated-state menu trace described in the row and bookmark.
2. **Retail/demo/uncracked variants:** only this Symbian3rd image proves door 10056 and hard-coded
   verification index 9. Next action is to obtain the other binaries before claiming their hooks.
3. **P18 persistence:** complete native save/load bytes and saved-FPS restoration were not re-derived
   here. Next action is the dedicated persistence audit; successful current round trips are not
   native proof.
4. **P16/P17 UI internals:** only scene-presentation lifecycle and the two observed entry paths were
   audited here. Remaining generic menu paths need their owning sessions, not an assumed blanket fix.
5. **Fog and unrelated camera histories:** license, pickup/manual inventory and the reported camera
   aiming discrepancy have maintainer confirmations. Fog is only reported improved; next action is
   repeated human map-load testing with fog/no-fog and shader/menu transitions. B16 remains separate.

P08-A/P08-B complete the scoped source audit at grouped-function granularity. With earlier sessions,
this is **15 of 39 source-surface rows (38.5% by row count)**. This is not a claim about 38.5% of
repository code, native instructions, runtime frames, or human gameplay. Generic Units/collision,
map-unit/trigger internals beyond the camera/door findings, full Player/Enemy bodies, object/raster
internals, and all unlisted subsystems were not re-derived in this pass.

### Ghidra write-back

The session's REST write passes saved and read back **4 renames, 12 prototypes, 48 plate comments,
20 address-anchored EOL comments and 2 remaining UNVERIFIED bookmarks**. Follow-up work renamed and
prototyped `ScaleVectorByInverseDenominator`, replaced the main/helper plates and added five EOLs;
two annotation anchors were then re-read against ARM and corrected. The provisional camera
UNVERIFIED bookmark was replaced with a Verified bookmark after the maintainer's retest.
`GameCameraController`, `Scene`, `MyGameUnitMgr` and `GameUIDlgLayout` field/type changes also read
back, including snap/lock, pause/random state, saved fog and typed embedded camera fields. Final
change token was `1796244666130:0ee504b4:4354` with `unsaved_changes=false`. An earlier verification
script failure was diagnosed and corrected: rename REST uses `old_name`, and readback keys were
normalized through `entry_point`. No failed write is being reported as successful.

### Fresh validation

The final source passed **44/44 default, 37/37 core, 44/44 STDIO, 44/44 host-math, 44/44 WAR,
37/37 ASan/UBSan, and 24/24 applicable English-layout** tests. The other 13 English-build entrypoints
require Chinese archives and were explicitly excluded; they are not claimed as English-resource
validation. Python suites passed **6/6 SOJ and 8/8 S3DTEX**. Real new-game/map-load, manual and
pickup UI, camera, license, integration and application scenarios passed; no sanitizer failure was
reported.

The native follow-up differential matched three Reset cases across 18 compiled observable fields and
108 controlled updates across six scenarios, including the new native-valued fixed/direct regression
expectations. Early concurrent variant runs reported menu/save failures from fixed temporary paths;
each failed case passed serially, and the full final matrix above was then run serially without changing
native behavior to accommodate those artifacts.


## Session-09 closeout

### P09-A generic units, state machines, and physics

Audited source baseline: `69dbe84f26abc8aabe68ad0b4429630f58d8155d`, plus the corrections below.
Native addresses refer to the corrected `out.bin` image. Every scoped portable family was compared
with raw ARM listings; no pseudocode-only claim is used. Real-resource cases execute the compiled
portable implementation. Direct native execution was used for the radius query and reciprocal helper
comparison. The maintainer reports that the day-2 Bully symptom still reproduces after these generic
navigation corrections, so no causal closure is claimed.

| Entry | Native address / symbol / variant | Portable symbol and file | Scoped native behavior and branches | Disposition | Native-derived test / real-frame scenario | Safety difference or remaining hypothesis | Fix / evidence / Ghidra readback |
|---|---|---|---|---|---|---|---|
| P09-A01 | `0x000119ac`, `0x000119c8`, `0x000ecb98`, `0x000ecc8c`, `0x000ece68` | `MsgReceiver*`, `SendUnitMessage`, `src/soft3d/Units.cpp` | Default null/empty methods; append `{type,value,data}` at `count*12+4`; sender uses virtual slot 2 and appends only a nonnull queue. Native has no 20-message bound. | intentional portable safety difference | `TestMessagingAndGeometry`; order/data and 21st-message cap. | Portable drops overflow and rejects null receiver; native overwrites/faults. | Native prototypes/plates checked; no behavior change. |
| P09-A02 | `0x00026ba4`, `0x00049924`; queries `0x00026914`, `0x0002689c`, `0x0002682c`; state `0x000267a0`/`0x00026334` | `GameUnit`, `src/soft3d/Units.cpp` | Type/id/zero bounds/link defaults; 32-bit visible/collision flags; inclusive point/AABB helpers and collision-gated virtual query results. Save omits collision-enabled; load starts after consumed type. | matches | `TestMessagingAndGeometry`, stream exact records, disabled/touching/segment cases. | Portable Boolean setters normalize noncanonical host values; valid native 0/1 records are unchanged. | Both constructor bodies independently match; duplicate prototype corrected/read back. |
| P09-A03 | `0x000ef95c`–`0x000efa73`, `0x000efa74`–`0x000efb8f` | `GameUnitManager::RemoveUnit/RemoveUnitById` | Unlink head/predecessor, decrement count, optionally invoke deleting destructor. No native store clears removed `unit+0x48`. | corrected | `TestManager` removes a head with a successor by identity and ID with `destroy=false`; retained `GetNextUnit()` is asserted. | Null/invalid-bucket guards are portable safety boundaries. | Removed both invented clears; plates and EOLs at `0xef9f4`/`0xefb10` saved/read back. |
| P09-A04 | Constructors `0x000ef53c`/`0x000ef6d0`; `0x00049860`, `0x000ef854`, `0x000ef8dc`, `0x000efb90`, `0x000f0274`–`0x000f03b3`, `0x000f03b4` | Manager buckets, `src/soft3d/Units.cpp` | Eight `{count,head}` buckets; head insertion; reset/clear distinction; update saves next before virtual dispatch, post-update does not; submission checks visible. | matches | `TestManager`, self-destruction, repeated reset/teardown and real scene frames. | Portable validates buckets and uses RAII destruction. | Both constructors match; no false duplicate recovered. |
| P09-A05 | `0x000efc60`, `0x000efe64`, `0x000f0070` | Manager point/segment/bounds queries | Bucket -1 visits 0..2 and checks visible in **all three** bodies; specific bucket omits that check. Exclusion and native unbounded result writes match by branch. | matches; DOC-WRONG corrected | `TestManager` covers generic-bucket versus specific-bucket visibility for all query families. | Portable result cap 64 and invalid-bucket guard are intentional safety differences. | Bounds EOL at `0xf00fc` supersedes the false documentation claim. |
| P09-A06 | `0x00032148`, `0x00032194`, `0x00036f14`; machine `0x0003e730`–`0x0003eb53` | `State*`, `StateSet`, `StateMachine`, `src/soft3d/StateMachine.hpp` | State size 12, enabled at +4, next at +8; reset exits old chain/gets initial/enters new; enter child-first, exit outer-first, first nonnull child transition wins; pending deletion follows transition. | matches | `TestStateMachine` exact event order; all 20 registered game states. | Portable dynamic registration bounds and null guards avoid native invalid accesses; ownership containers replace raw deletes. | Corrected `State_Player` size 9 -> 12 and next +5 -> +8; repaired dependent pointers/arrays and typed state methods, all read back. |
| P09-A07 | `0x00032204`, uncalled virtual state-link body | No used portable counterpart; plain `State::SetNext` is unused by game states | Native stores argument 3 into `this+8`, tests target enabled byte, and may invoke target virtual slot `0x0c` with argument 2. Only data/vtable references were found. | unresolved | No direct native call or portable game-state use was found; no behavior was invented. | UNVERIFIED: identify an indirect player-state caller before assigning a source-level signature or changing `SetNext`. | UNVERIFIED bookmark with next step saved/read back. |
| P09-A08 | `0x000d9374`, `0x000edcb0`, `0x000edd70`, `0x000ee484`; `0x000dbac0`; null clear `0x000ea05c`; playback `0x0001dbe8`; opcode 228 `0x0006c63c` | `VisUnit::LoadObjects/LoadAnimation`, `Object::SetAnimation`, `src/soft3d/Units.cpp`, `Object.cpp` | Group allocation occurs only when absent; reload clears objects but retains current LOD/depth until update. Name construction is ineffective. Main Things animation accepts null/missing resource, applies it with direction=loop=1, and returns zero. Native null clear sets animation null/time 0 and restores primary model bounds without changing direction, loop or pause; the group helper subsequently clears pause. Opcode 228 still sets speed, but playback with null leaves direction/loop unchanged. | corrected | `TestRealResources` forces LOD 1, reloads the same real model, and checks retained index; null-load clears every object animation. `soft3d_effects` verifies direct null-clear time/pause behavior. `game_mapunits` deliberately retains nonexistent `r_bug_stand_a`: map 1010 references it; the command is nonfatal, clears animation/time, applies speed 123, and retains the prior nonlooping flag before a valid reload restores downstream coverage. | Portable invalid-count/null-manager and checked-resource boundaries remain explicit. Portable logically clears the matrix-palette container on null instead of retaining the native stale allocation. | Preserved group cache and corrected animation application; null clear now resets time without directly changing pause. Native prototypes/plates plus corrected null-clear plate/EOL saved/read back. |
| P09-A09 | `0x000d9c54`, `0x000ee190`, `0x000ee0a8`, `0x000d98c0`; `0x000e7848` | `VisUnit::UpdateVisuals/SetDirection`, `PhysicUnit::SetAnimation` | Build/transpose object-zero axis matrix, add position, update every matrix and world bound, sample depth, then select LOD. Direction and animation bounds use object zero; rendering/post-update use current primary. | corrected | Real two-LOD case selects 1, then checks slot-0 forward and identical matrices/all six world-bound components. | `Object::UpdateWorldBounds` is a portable composition helper; native plain Object matrix setter remains copy-only. | Matrix/bounds/LOD order corrected; native plate/prototypes saved/read back. |
| P09-A10 | `0x000d9780`, `0x00037058`; `0x000d9fdc`, `0x000dc07c`; callers `0x0006d06c`/`0x0006d498` | Visual animation pause/playback, `VisUnit::SetDepthBias`, new `SetLightingEnabled`; `GameSI::SetThingLighting` | Native animation handling does not force time zero: playback sets native start/end and the final helper clears pause. Depth bias and lighting each process slots 0 and 1. Both command callers verified. | corrected | Real animation pause/start-time checks; both real LOD objects receive bias/lighting; command 251 routes through the visual helper. | Portable skips absent slots and null resources rather than native invalid access. | Renamed `Player_SetAnimationPaused` -> `VisUnit_SetAnimationPaused`; prototypes/plates/EOLs saved/read back. |
| P09-A11 | `0x000da08c`, `0x000da218`, `0x000da37c`; visual update `0x000d9d58`–`0x000d9dac` | `VisUnit::PlaySound/StopSound`, `src/soft3d/Units.cpp`, `SoundInstance.hpp` | Existing positional instance receives direct data/looping stores; Initialize is new-allocation-only. Stop uses list index for positional sound and voice for direct sound. Position update requires listIndex!=-1 and nonnull manager. | corrected | `TestSoundReuse` preserves exact distance `5<<16` and volume 255 over changed data/looping while acquiring a valid list slot; it explicitly stops the positional instance before manager teardown so the native dangling-registration bug is not turned into an ASan fixture failure. | Null audio/data guards and owned C++ lifetime are safety adaptations; mixer internals remain P21. | Native replay plates saved/read back. |
| P09-A12 | `0x000e5f10`, `0x000e74b4`, `0x000e6b78`, `0x000e768c`, `0x000e77b4`; slide helper `0x0012ab14` | `PhysicUnit` constructor, `MoveSimple`, `MoveSlide`, collision query | Near-zero uses signed <=0x28f and optional Y bit 9; per-axis candidate order X,Y(if enabled),Z; all-blocked/partial rules, scale-by-100/normalize/original length; at most five traces, remaining -= hit fraction, slide multiplier 0x1028f. | matches | `TestPhysics`; real map-2019 `TestRealWallSlide` exact position `(-4992678,-606963,9586205)` and velocity `(1757,0,54986)`. | Null BSP/manager fallbacks and bounded result storage are portable safety differences. | No new arithmetic change; native branch/slot polarity confirmed. |
| P09-A13 | `0x000e64b8`, ground `0x000e75f4`, shadow `0x000e6238`, `0x000e78a8` | `PhysicUnit::Update/CheckGround/UpdateShadow` | Clear axis flags/save old position/friction/direction/yaw/movement/restore/step-ground/visual-light/shadow/bounds order. Yaw uses signed halfword and current primary stored axis Z at Object+0x24, not matrix/fallback. Ground and shadow traces remain distinct. | corrected | `TestRealResources` zero-axis and external-matrix quarter-turn cases use native `Normalize(RotateY(...))` expectations; real map-2019 update covers movement/ground. | Null primary/BSP guards remain safety differences; external malformed extremes are not made safe. | Removed model-matrix/fallback expression; EOL at `0xe65a8` saved/read back. |
| P09-A14 | `0x000db5e0`/`0x000db698`; queries `0x00032a7c`–`0x00032b73`; helpers `0x000db9e0`, `0x000dbac0`, `0x000dbb70`, `0x000dbf90` | `Things` construction/query/load/move helpers | Type 4/flags 0x1e0; destroying suppresses all three queries; alternate loaders return zero; current leaf is native pointer/null while portable uses checked index/sentinel; MoveTowards signed-overflow guard and snap threshold match. | intentional portable safety difference | `TestPhysics`, `TestCreature`, map-unit real resource loads and MoveTowards arrival/non-arrival. | Native uninitialized duration/timer storage is zero-initialized in portable; null object/manager accesses are guarded. Pointer leaf cache is represented by an index without changing valid visibility tests. | Constructor duplicates match; no false duplicate behavior added. |
| P09-A15 | `0x000dbc18`, start `0x000dbf3c`; state `0x0003261c`/`0x0003276c` | `Things::Update/StartDestruction/SaveState/LoadState` | Timer increments as 16 bits, then timer and duration use signed LDRSH for thresholds/equality. Destruction copies object-zero position/X/Y/Z/model matrix to alternate, then selected primary world bounds to collision bounds. | corrected | `TestRealResources` verifies full alternate transform and the `0x7fff -> 0x8000` signed-threshold boundary with real models. | Test uses no manager so portable avoids native deletion at the earlier duration; production removal order is unchanged. | Signed comparisons and slot-0 restore corrected; native plate/EOL saved/read back. |
| P09-A16 | `0x00076698`, `0x00076a98`, `0x00076aec`, `0x00077818`, query wrappers `0x000778f0`–`0x00077a83` | `Creature` construction, navigation gate, hearing, ground snap, query wrappers | Navigation enable clears destination state/velocity when true; hearing has position versus ID dedupe/clear behavior; snap traces down 0xa0000 into movement trace and updates previous position; query wrappers use virtual hits. | matches | `TestCreature`, real encounter/common-enemy frames; no RNG reordering introduced. | Null BSP is a portable fallback; native null trace would fault. | No source change; native conditions/offsets verified. |
| P09-A17 | `0x00076c94`–`0x00077817`; corrected nearest-node stores `0x00076fe8`–`0x00077088` | `Creature::NavigateTo`, `src/soft3d/Units.cpp` | Most direct/retry/fallback paths always normalize/scale; only final unobstructed next-node branch applies >=0x28f guard. P12-H01 establishes that nearest-node X/Z bounds are overwritten with absolute ±0x11999, not expanded from actor bounds. Next trace retains the Y-shrunk path bounds. Current-node arrival requires distance>=0 and <1.0. | corrected; initial P09 bounds interpretation superseded by P12-H01 | `TestCreature` plus real map-1004 nodes 1→0, exact route position/velocity, grounded arrival and despawn. D2-B003 is resolved with maintainer confirmation; D2-B001 was separately resolved by P12-A01. | Null BSP and checked path indices are safety boundaries. The native route harness is diagnostic rather than complete game emulation. | Corrected helper variants, absolute node bounds and signed arrival guard; replacement native plate/EOLs saved/read back at P12-H01. |
| P09-A18 | `0x00077a18`; gun caller `0x0003d984` | `Creature::IsWithinRadius`, `Player::SelectGunTarget`, `src/game/Player.cpp` | Native computes distance but compares with `center+0x0c`; third register is ignored. Gun caller passes embedded position, making the following localBounds.minimum.x the effective threshold. | corrected with portable safety adaptation | Native execution returns 1/0 for adjacent 0x5000/0x100 independently of the ignored argument. `game_player` verifies the actual negative-bound fixture produces zero gun damage. | Portable passes the adjacent field explicitly instead of reading out of the Vec3. The still-computed native far vector has no consumer. | Corrected gun argument and test; native plate/EOL/prototype saved/read back. |
| P09-A19 | Heavy-attack caller `0x0003bd80`, virtual call `0x0003bea8`; callee `0x00077a18` | `Player::GetAttackDamage` weapon-4 branch | This caller passes a stack-local start. The native callee's `center+0x0c` therefore reads an indeterminate adjacent stack word, not a stable object bound or the supplied end vector. | unresolved | No native stack history is available; current portable branch is not claimed native-equivalent. | UNVERIFIED: capture the native frame/stack word at the virtual call before choosing any portable adaptation. No guess-patch was made. | UNVERIFIED bookmark with exact next step saved/read back. |
| P09-A20 | Destructors and constructor duplicates across GameUnit/VisUnit/PhysicUnit/Things/Creature/manager | Scoped destructors, `src/soft3d/Units.cpp` | Native destruction releases group/shadow/alternate/sound objects and manager subobjects; duplicate constructors inspected independently have matching stores. | intentional portable safety difference | Repeated unit/group reload and real map teardown under the focused/default suites; sanitizer closeout required below. | RAII/vector/unique_ptr ownership replaces native allocation leaks and invalid malformed lifetimes. | No falsely marked behavioral duplicate was found in this scope. |

### P09-B BSP collision, paths, and dynamic-light queries

| Entry | Native address / symbol / variant | Portable symbol and file | Scoped native behavior and branches | Disposition | Native-derived test / real-frame scenario | Safety difference or remaining hypothesis | Fix / evidence / Ghidra readback |
|---|---|---|---|---|---|---|---|
| P09-B01 | `0x00011378`, equal `0x00011400`/`0x00107d10`, traversal `0x00109288` | `Bsp::Trace` equal-endpoint path, `src/soft3d/BspCollision.cpp` | Exact vector equality dispatches to point traversal; native classifies start+minimum, returns start as end, and sets all three solid flags on a solid leaf. Split classification/near-then-far behavior matches. | matches | `TestBspCollision` equal empty/solid, offset minimum, nonzero end-preservation; real menu point query. | Empty/no-node fallback and checked indices are portable safety boundaries. | No code change; raw dispatch and field stores verified. |
| P09-B02 | `0x00107db4`–`0x0010816f` | `Bsp::Trace` swept initialization/finalization | Result zero/default fraction 1; extents=max(-min,max) with wrapping; allSolid forces fraction 0; fraction<1 sets startSolid and adds plane normal*0x51e to interpolated endpoint. | matches | `TestBspCollision` hit fraction/normal/end/solid flags; real map-2019 movement. | Portable per-call brush-mark storage avoids native persistent counter wrap; this is an explicit long-run safety difference. | Native plate saved/read back; no formula change. |
| P09-B03 | `0x00108170`, `0x00108944` | `ClipBrush`, `ClipLeaf` | Low16 plane index and signed high16 side index; nonstandard early-out `(first>0 && (last>=0 || last>=first))`; start inside does not itself force fraction zero; allSolid requires no endpoint outside; enter/leave/current-fraction bounds match. Brush once-per-trace and fraction-zero exit match. | matches | Six-plane synthetic brush, exact side 11, start-inside/all-solid/empty cases and real map loading. | Portable skips invalid plane/brush indices and clamps storage; native faults/reads invalid data. | Native plates saved/read back; no conventional Q2 substitution. |
| P09-B04 | `0x00108a78`–`0x00109287` | `TraceNode` split traversal | Initial result.fraction<=firstFraction prune; signed plane comparisons; nonaxis offset adds 0x50000; difference branches <-0xff, parallel, >0xff; parallel near uses 1 and far starts at 0; native enter/leave order and interpolation match. | matches | Synthetic split/parallel ground cases, real map-2019 `TestParallelTraceGround` and wall slide. | Node/leaf indices and recursion inputs are checked in portable code. | Parallel-case native plate saved/read back; no branch swap remains. |
| P09-B05 | `0x00109e28`, `0x00109e78`, table reader `0x00124214` | `TraceReciprocal`, `ReciprocalMagnitude` | Signed <=0 uses wrapped negation around magnitude; unsigned thresholds 0x20000/0x80000/... select shifts; each table index truncates to 16 bits. Native zero produces wrapped 2 through this path. | matches | Native direct calls across negative/zero/threshold/extreme inputs and existing synthetic trace cases. | None for native 32-bit inputs beyond the intentional host-safe arithmetic already present. | No code change; table semantics confirmed from ARM/data. |
| P09-B06 | `0x0010f160`, `0x0010f298`, `0x00110b54`, `0x00110e28`, `0x00110f54`, `0x00111190`, `0x001115ac` | BSP brush/path/leaf/node loaders, `src/soft3d/Bsp.cpp` | Raw little-endian records and native strides match. Path pair is nextNode+weight; path node count raw halfword/first-pair link/zero-based index; leaf contents and cluster remain distinct; negative child -n resolves leaf n. | intentional portable safety difference | Synthetic fixtures plus real menu/all-map loader coverage. Actual `Tools/outdir/day1/2019.sbp` bytes were used for the attempted differential setup. | Portable rejects negative counts, invalid ranges, cycles and missing arrays where native may fault/read stale data; valid record values are unchanged. | Corrected native path-node pair pointer/count and loader prototypes/plates saved/read back. |
| P09-B07 | `0x00106dd8`, `0x001070c8`, `0x00077c4c` | `FindNearestPathNode`, `FindLeaf`, `GetPathNode` | Nearest starts best=0x7fff0000, excludes pointer, requires nonnegative nearer squared distance and startSolid==0. FindLeaf distance>0 selects child 0. 0xffff returns null; other native path indices are unchecked. | matches | `TestBspCollision`, synthetic solid/empty leaves 1/2, nearest exclusion and real menu cluster coverage. | Portable returns leaf indices/null sentinels rather than native pointers and checks out-of-range path indices. | Native plate saved/read back; no semantic change. |
| P09-B08 | `0x000fe03c`, `0x000fe248`, `0x000fe2cc` | Dynamic-light ownership and `Bsp::GetLightIntensity`, `Bsp.cpp`, `BspCollision.cpp` | 32-record cap, zero Plane, previous/next insertion and clear; no numeric ID. No lightmap returns 1.0 before lights; otherwise sample<<16, positive radius-distance additions newest first, threshold 0xff0000 and arithmetic >>8. | intentional portable safety difference | `soft3d_sdk_resource` 0/1/32/33 records/topology/reuse and exact radius case; `TestLightIntensitySampling` real synthetic face. | unique_ptr/vector ownership replaces raw allocation; malformed native links are not reproduced. | Typed native previous/next pointers and plates saved/read back. |
| P09-B09 | `0x00105940`–`0x00105f5b`; consumer `0x000fe2cc` | Internal `SampleLightFace`, `src/soft3d/BspCollision.cpp` | Nonaxis split calls Fixed_ReciprocalSigned17, not TraceReciprocal; axis split always writes middle.y=-distance. UV/lightmap bounds/style shift order matches. Successful face returns constant 1, not index. | corrected | Native differential: input 0x02000000 gives trace 0x80 versus light 0x00ffffff. Persistent `soft3d_math` fixtures assert native Signed17 results 0x00ffffff, 0xe3 at 0x03200000, and 0x80 at INT32_MAX; `TestLightIntensitySampling` and BSP render frames pass after correction. | Checked lightmap/style accesses are safety differences. No shipped large-coordinate native frame was identified; evidence is direct native execution plus instruction comparison. | Changed helper and return constant; EOLs at `0x105b10`/`0x105ed4` saved/read back. |

### Parity ledger for observed bugs

| Observed bug | Native root cause established this pass | Status |
|---|---|---|
| D2-B001 Bully appearance/watch-to-walk hang or stand/walk cycling | P12-A01 later established the erroneous common movement-mode rejection; P09 did not establish that cause. | **Resolved by P12-A01 with maintainer confirmation.** P09's interim retest result is superseded. |
| Generic incorrect/low movement and path selection | Portable used one threshold rule for different native navigation branches and accepted negative wrapped current-node distance. P12-H01 later corrected the initial nearest-node interpretation: native overwrites X/Z with absolute ±0x11999 rather than expanding actor bounds. | **Corrected at code level.** Focused and real-map tests pass. P12-H01 resolves D2-B003 with maintainer confirmation; no other human symptom is inferred. |
| Stale links during nondeleting pooled-unit reuse | Portable cleared `next` after native removal; native retains it in both removal variants. | **Corrected.** Both direct regression forms pass. No compensating caller rewrite was needed. |
| Incorrect LOD-dependent transform/collision state | Portable copied only a matrix and used selected-LOD state where native uses object zero; world bounds and cached reload state diverged. | **Corrected.** Real two-LOD direction/reload/bounds checks pass. |
| Native gun-target radius anomaly | The native callee reads the word following center; the portable caller had supplied an unrelated computed vector component. | **Native gun outcome restored through an explicit safe field.** Heavy-attack stack-local variant remains separately unresolved. |

### Systemic sweeps

- **Removal/link consumers:** every production `RemoveUnit`/`RemoveUnitById` call and every
  `GetNextUnit` traversal was enumerated. The nondeleting common-enemy pool path is the direct
  dependent; no caller needed a compensating clear. Both native removal bodies were corrected as one
  bug class.
- **Manager query visibility:** all three native query bodies and all production bounds consumers
  were compared. Bounds queries already matched ARM; only the active document was wrong. No global
  visibility-gate edit was made.
- **Group/selected-object uses:** direction, axis setters, animation bounds, transform/LOD, post-update,
  submission, depth bias, lighting and sound reuse were separated by native offset. The P19 audit must
  still cover Object internals themselves; this session does not claim them wholesale.
- **Navigation branch idioms:** every portable `SetNavigationVelocity` call was mapped to its native
  branch. Only the final unobstructed next-node path retains the threshold. Path-pair accumulation,
  previous/current exclusions and sentinel handling were swept without introducing A*. A repository-wide
  `Scale(Normalize(...))`/`Normalize(Subtract(...))` sweep found no concrete-enemy sibling; other
  matches are unrelated geometry/camera/object operations owned by their existing audit rows.
- **Radius callers:** both portable `IsWithinRadius` consumers were traced. Gun targeting was corrected
  with an explicit adjacent field; the heavy-attack stack case remains unresolved instead of receiving
  the same assumption.
- **Trace reciprocals:** all three trace/brush uses retain `TraceReciprocal`; only light sampling uses
  native `FixedReciprocalSigned17`. No broad reciprocal rewrite was performed.
- **Duplicates/no-ops:** GameUnit, manager, VisUnit and Things constructor duplicates and scoped
  destructor bodies were read independently. No behavioral duplicate was suppressed or invented.
- **Resource bytes and malformed inputs:** serialized path/brush/leaf/node records were checked against
  actual loaders. Native invalid counts, pointers, recursion cycles and lightmap accesses remain
  intentional checked portable boundaries, not claims of malformed-input parity.

### Residual risk and coverage

1. **D2-B001 resolution note:** later P12-A01 resolved the blocker with maintainer confirmation;
   this P09 interim reproducibility note is superseded, not a current residual risk.
2. **P09-A19 heavy-attack stack read (UNVERIFIED):** capture the native word adjacent to the stack-local
   start at `0x0003bea8`; no stable radius can be inferred statically.
3. **P09-A07 uncalled state-link helper (UNVERIFIED, no current caller):** identify an indirect virtual
   caller before changing portable `SetNext`; current reset/update order itself is verified.
4. **Real-map native trace coverage:** a new `day1/2019.sbp` loader harness did not produce valid trace
   observations because its execution state became invalid before loader completion. This is a failed
   test harness, not a native divergence. Next action is to repair its runtime/interworking stubs and
   compare complete 48-byte results; do not count it as differential coverage.
5. **Safety/ownership edges:** message/result capacities, invalid buckets/path indices, null BSP/audio
   services, malformed resource links and native allocation failures remain deliberate portable safety
   differences. Native trace-mark counter wrap is avoided by per-call storage and is documented rather
   than silently claimed identical.

P09-A/P09-B complete their scoped source audit at grouped-function granularity. With earlier sessions,
this is **17 of 39 source-surface rows (43.6% by row count)**. This is not a claim about 43.6% of code,
ARM instructions, runtime frames, or human gameplay. Player internals, concrete Enemy/Bully variants,
Object internals beyond the required group consumers, renderer internals and persistence remain with
their owning sessions.

### Ghidra write-back

The REST write/read passes corrected **36 prototypes**, renamed `Player_SetAnimationPaused` to
`VisUnit_SetAnimationPaused`, saved/read back **33 plate comments, 12 EOL comments and two UNVERIFIED
bookmarks**, and attached `session09` tags. Structure work corrected `State_Player` from 9 to 12 bytes
and moved `next` to +8, typed path-node pair/count fields, native pointer fields and 15 scoped field
entries. The readback also caught and repaired dependent state-machine/state-set pointers invalidated
by the replacement. The initial closeout change token was `1796288647179:ea8bef9d:10193`, with
`unsaved_changes=false`. Initial REST failures (`name` versus `struct_name`, idempotent rename,
prototype ordering, bulk paging and Hungarian field renaming) were corrected and re-read; no failed
write is counted as successful above. The missing-resource follow-up corrected the
`Object_SetAnimation` plate at `0x000ea05c` and added the null-branch EOL at `0x000ea094`; both were
read back. Its final token was `1796293237371:ea8bef9d:10197`, with `unsaved_changes=false`.

### Session-09 validation

The focused `soft3d_units`, `soft3d_stream`, `soft3d_audio`, `soft3d_bsp`, `soft3d_bsp_render`,
`soft3d_effects`, `game_mapunits`, and `game_player` suites passed before the full matrix. The final
source passed
**44/44 default, 37/37 core, 44/44 STDIO, 44/44 host-math, 44/44 WAR, 37/37 ASan/UBSan, and 24/24
applicable English-layout** tests. The same 13 Chinese-resource entry points were excluded from the
English build; those exclusions are not claimed as English-resource validation. The Python suites
passed **6/6 SOJ and 8/8 S3DTEX**.

Variants were built sequentially in separate build directories to avoid competing for an already
saturated CPU. Their CTest invocations were then run concurrently across those directories, with
`--parallel` within each suite. These are fresh results for the final session-09 source, not a
human playthrough or a claim of repository-wide behavioral parity.


## Session-10 map units and interaction triggers

Audited source baseline: `b93dac79a2fcd6ed356bf1a3439c34c06fd55537`, plus the uncommitted
corrections below. Addresses refer to the existing corrected `out.bin` view; no additional `0x8000`
bias was applied. Native semantics below were derived from the ARM listings before comparing source.
The initial focused baseline passed `game_mapunits`, `game_triggers`, `game_scene`, `game_save`, and
`game_data`; those results are a regression baseline, not evidence of native parity.

### P10-A map-unit evidence

| Entry | Native address / symbol / variant | Portable symbol and file | Scoped native behavior and branches | Disposition | Native-derived test / real-frame scenario | Safety difference or remaining hypothesis | Fix / evidence / Ghidra readback |
|---|---|---|---|---|---|---|---|
| P10-A01 | `0x000825dc`–`0x0008299b`; Breakable update `0x00082688`–`0x000827fb` | `Breakable`, `src/game/MapUnits.cpp` | Constructor clears sound/player/event/latch and sets type 0x1c. Update uses signed attack/halfword event/latch tests, strict hit-latch gate, signed weapon `blt`, sound, alternate speed 300, event 1, destruction 32, then base update. Save/load appends weapon and sound name. | intentional portable safety difference | Existing break hit/latch/weapon gates and second-save tests; source instruction diff covers the zero-attack reset and required-weapon -1 path. | Portable guards null player/sword/alternate and validates audio type; native dereferences those pointers. | No valid-input behavior change; native field offsets and branches independently checked. |
| P10-A02 | Ctors `0x00032298`/`0x00032338`; setter `0x000323d8`; update `0x0003246c`–`0x00032543`; persistence `0x00032544`/`0x000325ac` | `Pushable`, `src/game/MapUnits.cpp/.hpp` | Both constructor bodies store enabled=1, sound/pusher=null, type 0x1d, physics 0x100. Enabled update derives current-minus-previous player position, signed squared-length `<0x28f` clears velocity, calls base update, then clears native leaf pointer. Null pusher assignment also clears velocity. | matches | `game_mapunits`, real map-2019 push puzzle and release-without-coasting regression; persistence second-save equality. | Portable leaf index -1 represents native null; RAII replaces native deletion. | No correction; both constructor duplicates independently match. |
| P10-A03 | Ctors `0x0003f824`/`0x0003f8d0`; update/pickup `0x0003f97c`/`0x0003f9c8`; persistence `0x0003fa1c`/`0x0003fa94`; item predicate `0x0003f7c8` | `Pickable`, `src/game/MapUnits.cpp` | Type 0x1e/physics 0x1e0/item -1; update forces object intensity zero after base update. Pickup calls `Player_AddItem(item,1)` before clearing the linked spawn record's first word. Item availability is exactly `itemId != -1`. | intentional portable safety difference | Pickup/spawn-record clearing, real map-2008 acquisition/non-respawn and second-save tests. | Portable permits a null player without the native invalid call and type-checks the resource/manager links. Valid calls retain native ordering. | No correction; both constructor bodies match. |
| P10-A04 | `0x000529d0`; `0x000fd5c0`–`0x000fd78f`; model loader `0x0010f838`–`0x00110083` | `BspUnit::BspUnit/LoadEntity`, `src/game/MapUnits.cpp` | Unit ID is the entity type. Six `ldrsh`/`lsl #16` pairs fill local bounds when the brush pointer is nonnull. Model pointers are copied only when the model pointer is nonnull; entity state is cleared last. The model loader leaves secondary pointer null unless mode 1/count/vertex storage satisfy its branches. | matches | Real map-2008 creates 15 units; loader tests cover signed brushes and valid/missing model/brush records. Actual SBP records are 16 bytes and native model records are 88 bytes. | Portable checked indices stand in for native pointers and reject malformed indices. Empty secondary streams map to the native null pointer. | No correction; pointer-versus-index representation and secondary-stream condition verified from native stores. |
| P10-A05 | `0x000fd790`–`0x000fd8bf` `BspUnit_Submit` | `BspUnit::Submit`, `src/game/MapUnits.cpp` | `ldrsb Object+0x6b` selects external transform. External calls update at `0xfd7bc`–`0xfd7c4` and branches directly to animation at `0xfd800`. Only non-external code calls visibility at `0xfd7e4`, reads `Object+0x68` at `0xfd7f0`, and returns on nonzero. Opaque sort is `rsb depth,0`; transparent sort is positive depth. | corrected | `TestRealMapEntities` now forces every real map-2008 external-transform object's culled byte true and still requires all 15 submissions. Focused `game_mapunits` passes after the fix. | Null-object guard remains portable safety; no other behavioral exception is claimed. | Moved the culled test into the non-external branch. Native plate/EOL at `0xfd790`/`0xfd7e8` replaced, `bugfix-verified`/`session10` tags added, saved and read back. |
| P10-A06 | Ctors `0x00022800`/`0x0002285c`; update `0x00022c04`–`0x00022d33`; animation loads `0x000229bc`–`0x00022c03` | `ElectricSaw`, `src/game/MapUnits.cpp`; `BullySaw::InitializeAnimations`, `src/game/MaidBully.cpp` | Both constructors only initialize the VisUnit base/vtable. Update performs visual update, translates local bounds by position, then expands X/Z by 0x20000 and Y by 0xa0000 in native store order. Eleven animation lookups use 128-byte name strides corresponding to IDs 223,224,224,225,226,227,228,229,230,231,232. | matches | Existing exact ElectricSaw expansion test; BullySaw resource-table test covers all eleven pointers. Day-5 encounter behavior remains outside this row. | Null/resource failure checks remain portable host adaptations. | No correction; duplicate constructors are equivalent and the repeated ID 224 lookup is preserved. |
| P10-A07 | Ctors `0x000269c0`/`0x00026a20`; update `0x00026a80`–`0x00026b23`; persistence `0x00026b24`/`0x00026b64` | `Trap`, `src/game/MapUnits.cpp` | Type 0x1f and zero impulse/player. Overlap copies impulse to player external velocity; outside clears it only when all three components still equal this trap's impulse. Persistence appends XYZ to GameUnit. | intentional portable safety difference | Entry/exit, another trap's velocity preservation, removal and exact second-save tests. | Portable returns for null player; native dereferences it. | No correction; both constructor bodies match. |
| P10-A08 | `0x00029078`–`0x00029abb` StayBox and support records | `StayBox`, `src/game/MapUnits.cpp/.hpp` | Defaults are outside=0/spawned=1. Region/record insertion is head-first. Update tests enemy against local bounds, then allowed/spawn and denied/despawn in that order. Spawn consumes active bytes and restores spawn state/return position; despawn snapshots configured return position/type/health/spawn state before removal and clears active on missing or state>14. Only outside/spawned words persist. | intentional portable safety difference | Synthetic allowed/denied, active-record, removal/state and persistence boundaries; real command consumers. | Portable null/type guards avoid native invalid accesses; value initialization replaces the native record constructor's uninitialized type/active/spawn bytes. Host calls express native enemy->manager operations. | No valid-input correction; list order and both same-frame allow/deny branches match. |
| P10-A09 | BspUnit `0x000fd544`, `0x000fd904`, `0x000fd920`; Trap `0x00026984`, `0x000269a0` | Empty/inherited virtual slots, `src/game/MapUnits.hpp` | Bodies contain no semantic stores or calls; BspUnit update/post-update and Trap submit/post-update remain empty. | original no-op | Vtable/native body inspection and ordinary frame tests ensure no replacement behavior was invented. | None. | No implementation added. |
| P10-A10 | Scoped destructors, including BspUnit `0x000fd93c`/`0x000fda48` and StayBox `0x00029210`/`0x0002931c` | Destruction/ownership in `MapUnits.hpp`, `Bsp.cpp` and manager containers | Native destructors release owned extension storage; BspUnit deletes its object and secondary stream. StayBox frees record, allowed and denied lists in that order. Inspected duplicate destructor bodies differ only in their deletion flag path. | intentional portable safety difference | Repeated real map teardown, pool/box destruction and focused/default regression frames. | Portable Bsp owns model storage and destroys entities before models; vectors/unique_ptr replace native manual deletes. Valid teardown ordering avoids dangling submissions and double deletion. | No falsely marked behavioral duplicate found in the scoped constructor/destructor sweep. |

P10-A systemic sweep: every scoped `CtorDuplicate`/destructor pair was read independently; no hidden
behavioral variant was found. All production `IsExternalTransformEnabled` uses were enumerated. The
stale-cull divergence was unique to `BspUnit::Submit`; the other visibility/cull call sites do not
implement this external-transform branch and were not changed. Native null dereferences and
uninitialized allocation contents remain documented safety differences, not silent parity claims.
P10-A covers its map-unit families only; lensflare orchestration and entity creation are classified
with P10-C, and concrete BullyDay5 behavior remains P13. No observed bug, including D2-B001, is
claimed closed by this batch.


### P10-B interaction-trigger evidence

| Entry | Native address / symbol / variant | Portable symbol and file | Scoped native behavior and branches | Disposition | Native-derived test / real-frame scenario | Safety difference or remaining hypothesis | Fix / evidence / Ghidra readback |
|---|---|---|---|---|---|---|---|
| P10-B00 | Proximity blocks in `0x00071dd8`, `0x0003ef90`, `0x00075fbc`, `0x0008ae18`, `0x00054ad8`, `0x0008f13c`, `0x00093b70`; click helper `0x00053dc0` | Shared helpers in `src/game/Triggers.cpp`; production `GameUiController` host | Non-pushing queries use player bounds +0x30; pushing translates saved push-local bounds at +0x98c by current position. Prompt writes and attack-disable stores occur before click processing. Native click receives primaryOnly=0 and respectActionGate=1; portable's fourth default argument supplies that gate. | intentional portable safety difference | Existing trigger tests exercise both bounds paths, prompts, disabled/dead exits and actual ControlMap input. | Null player/UI/control guards and class-checked dynamic casts avoid native invalid accesses. `InteractionState` is explicitly a portable fallback/test host, not a fabricated native class. | No shared-condition change; the native fourth click argument was checked rather than inferred from the three-argument portable call. |
| P10-B01 | `0x00071cd0`–`0x00071fff` EventTrigger | `EventTrigger`, `src/game/Triggers.cpp` | Count zero returns. Entry shows event text, decrements only signed-positive count, clears outside; exit sets outside=1. Final finite activation remains latched inside after exit. Persistence is signed16 count, int32 text, signed16 outside. | matches | Finite zero/one/negative counts, entry/exit/reentry, paused dialog and exact second save. Real map-1013 VM scenario reaches an event consumer. | Null player/UI guards are portable safety. Both constructor bodies match; post/message slots are empty. | No correction; native `ldrsh`, `ldrh` decrement and branch targets checked. |
| P10-B02 | `0x0003eea4`–`0x0003f693`; link setters `0x000498cc`/`0x000498f8` | `PickTrigger`, `src/game/Triggers.cpp` | Availability requires enabled, linked Pickable and item!=-1. Action 5 uses full-inventory rejection below 1000, otherwise two choices and item/document/photo title lookup. Native TryPickUp's final store is `str zero,[this+0x60]` at `0x3f434`; there is no store to prompt-active +0x5c. | corrected | `TestPickTrigger` now requires prompt/attack disable to survive the pickup update, dialog-active to clear immediately, and the next unavailable update to clear both prompt and attack disable. Full inventory, cancel, disable and persistence cases pass. | Invalid item-table indices and null links are guarded in portable code. Production CloseDialog preserves result; the fallback host is not claimed native. | Changed `promptActive=0` to `dialogActive=0`; stale plate replaced, EOL at `0x3f434`, tags saved/read back. |
| P10-B03 | `0x00075df8`–`0x00076697`; tracked-state indexing `0x00076268`–`0x0007639c` | `DoorTrigger`, `src/game/Triggers.cpp` | Eight-frame unlock opens only at equality 8. Tracked index is signed `unitId-10000`; negative IDs disable tracking, while IDs >=10000 have no native upper-bound check. Authorization compare constructs 10056. Save/load begins with enabled at +0x5c before resource/map/episode/spawn/item/text. | corrected; intentional safety difference for out-of-range IDs | Existing disabled tracked door now restores `enabled==0` and produces byte-identical second save. Item/lock/timer/state/authorization and real 10056 paths pass. | Portable ignores IDs outside 10000..11023 instead of native out-of-bounds array access. Native constructor leaves several scalar fields uninitialized; portable zero initialization is a safety boundary. | Added enabled to both streams. Replaced incorrect save/load plates and stale active-docs exclusions; tags/readback saved. No retail/demo variant inference beyond examined out.bin. |
| P10-B04 | `0x0008ac24`–`0x0008b53b` ActTrigger | `ActTrigger`, `src/game/Triggers.cpp` | Prompt 3 is combat-suppressed only with zero options. Camera override compares all components, freezes/normalizes/updates/hides on entry, then restores freeze/warmup/instant/visibility on any nonpending result before storing result+1. Enabled setter always clears both camera vectors. Seven words persist: enabled/count/four options/title. | intentional portable safety difference | Choice accept/cancel, zero-option combat gate, camera override/FPS visibility, string indices 0..6 and exact second save. | Option count/index and null camera/scene guards replace native invalid accesses. | No correction; constructor duplicates and native componentwise comparator checked. |
| P10-B05 | `0x0005488c`–`0x00054faff`; update `0x00054ad8`–`0x00054de7` | `HideTrigger`, `src/game/Triggers.cpp` | Hidden/FPS/dead/disabled paths clear active prompt/attack state. Mask -1 enters only with no attacking enemy; other masks use title 24/options 3,4 or busy text 25. EnterHide leaves dialog-active unchanged. Enabled, two vectors, prompt/dialog and mask persist; angular limits do not. | matches | Direct/confirmed hide, attack suppression, cancel, limits reset after load and exact second save. | Null guards avoid native invalid accesses. Both constructors and all destructor variants agree on ordinary state. | No correction. |
| P10-B06 | `0x0008eff4`–`0x0008f49b` ItemTrigger | `ItemTrigger`, `src/game/Triggers.cpp` | Eight slots start -1; AddItem takes the first signed-negative slot and stops. Update registers itself while enabled and overlapping, with no death check. AcceptsItem scans all eight; persistence stores enabled then eight 32-bit IDs. | intentional portable safety difference | Full capacity, paused registration, item use without consumption, disabled update and second save. | Portable player list/capacity and null guards avoid native unchecked writes. | No correction; constructor loop endpoints are `cmp index,#7/bgt`, not an eight-versus-nine error. |
| P10-B07 | `0x00093818`–`0x00094c17`; update `0x00093b70`–`0x000941ab` | `TalkTrigger`, `src/game/Triggers.cpp` | Entry checks prompt, active==0, running==0, action-5 and navigation==0; native has no phase test there. Start snapshots actors, sets axis/updates, fixes camera, opens first line, adds five to nonzero byte duration. Advance/final phases, control restoration and persistence field/narrowing order match. | corrected; intentional safety difference for malformed empty/index cases | Existing two-line and fade-at-end suites run through real manager pre-pass/double updates, exact timers, dialogs, camera state, duration 7->12 and second save. | Portable guards missing actors/scenes and empty lines; native current-line/vector helper can access or grow invalid records. Those malformed states are not made parity claims. | Removed the unsupported `phase==0` entry predicate. No normal state-machine output change is claimed because native completion leaves phase zero. Plate/tags saved/read back. |
| P10-B08 | `0x00077cc0`–`0x00078b07`; update `0x000782d4`–`0x00078618` | `CameraTrigger`, `src/game/Triggers.cpp`; camera controller helpers | Frozen controller returns. Entry applies mode, saves only at trigger count zero, appends and clears outside. Exit with <=1 restores snapshot; top-of-stack exit restores previous mode; non-top exit only unlinks. Mode 5 loads a 64-capacity SPL collection. Persistence order is mode/two vectors/time/snap/pathSpeed/active/outside/targetMode. | intentional portable safety difference | Real map-2012 entry/exit/nesting and subsequent frames; exact save/load field fixtures. | Native loader is void and unchecked; portable returns checked status and owns SPL with unique_ptr. Null/index guards protect native invalid accesses. | No new correction beyond prior P08 controller evidence; loader/persistence and duplicate bodies rechecked from ARM here. |
| P10-B09 | `0x00052a3c`–`0x00053053` LightTrigger | `LightTrigger`, `src/game/Triggers.cpp` | On ordinary collision overlap, obtains renderer and selects normalized(player position-trigger position) when usePlayerDirection is nonzero, else stored direction. Loads three entity pairs and six signed brush shorts. Persistence writes 32-bit direction-source word then XYZ; position is not serialized. | intentional portable safety difference | Both direction sources and exact second-save fixtures; real map integration supplies entity records. | Portable null renderer/player checks and zero initialization replace native invalid access/uninitialized direction-source state before a valid load. | No correction. |
| P10-B10 | Scoped no-op/post/message/submit and destructor bodies across all nine classes | Inherited/default virtual behavior and C++ ownership in `Triggers.hpp/.cpp` | Listed post/message/submit bodies have no semantic calls/stores. Destructors release native vector/path storage where present; other classes only run GameUnit teardown. Constructor/destructor duplicates differ only in ABI deletion path, not game state. | original no-op; intentional portable safety difference for ownership | Trigger removal, repeated scene teardown and focused/default frames; every listed native body inspected as instructions. | vector/unique_ptr/host ownership replaces native manual allocation and invalid malformed-lifetime behavior. | No false behavioral duplicate or invented virtual behavior found. |

P10-B systemic sweep enumerated all prompt-active writes, all trigger action-5 calls, every scoped
persistence reader/writer and all constructor/destructor duplicates. The `phase==0` sweep leaves the
remaining active-dialogue condition intact because native `0x00093f20`–`0x00093f68` explicitly
requires it there. No sibling trigger shares Pickup's mistaken final-store target after the fix.
Focused `game_triggers` passed after each independent correction; `game_save` and `game_scene` also
passed after the door stream correction. No observed issue is claimed closed solely by these static
and portable-runtime checks.


### P10-C manager, factory, command-consumer, and map-integration evidence

| Entry | Native address / symbol / variant | Portable symbol and file | Scoped native behavior and branches | Disposition | Native-derived test / real-frame scenario | Safety difference or remaining hypothesis | Fix / evidence / Ghidra readback |
|---|---|---|---|---|---|---|---|
| P10-C00 | `0x00043b40`–`0x00043c33`; day clear `0x00043de4`–`0x00043e2f` | `MyGameUnitMgr::Reset/LoadDayContent`, `src/game/MyGameUnitMgr.cpp`, `SaveGame.cpp` | Reset destroys buckets 1,2,4,5,6,7, resets bucket heads, clears lensflare count and writes 32 timer pairs to -1. It does not clear pause or StayBox count. Day loading derives numbered resources from scene day and zeroes exactly 0x1000 door-state bytes. Manager save/load transfers that raw block. | intentional portable safety difference | New game/map/day teardown, all-day content loading, exact second saves and real frames. | Portable `mapReady`/`pushTarget` bookkeeping and day result propagation are host state/error adaptations. Door indices outside 0..1023 are rejected rather than native out-of-bounds accesses. | Native plates corrected and read back; no valid-content source correction. Full byte schema remains P18 beyond these scoped fields. |
| P10-C01 | `0x00043c34`–`0x00043de3`; pause `0x00045cc8`–`0x00045d97`; getter `0x0003fcb0` | `SetMapId`, `SetPaused`, `IsPaused`, `src/game/MyGameUnitMgr.cpp` | Map assignment snapshots old spawn records, stores map, and resets one slot for singleton types 1,2,3,8,12,13,14,15,16 versus eight otherwise. Pause invokes native slot-0x5c on bucket-0 enemies then player, then stores the flag. | matches | Real map transitions, repeated day preparation, enemy/player pause propagation and Item/Talk pause behavior. | Portable nonnull/type checks avoid native invalid virtual calls; valid pool counts match. | No correction; pool branch list and virtual ordering checked from ARM. Concrete enemy reset internals remain P12–P15. |
| P10-C02 | `0x00043e80`–`0x00043ed7` | `FinishMapLoad`, `src/game/MyGameUnitMgr.cpp` | restoreSavedState==0 calls SpawnMapItems then SpawnMapEnemies. Both paths clear pause and StayBox count. | matches | Real new-map versus restored-save spawning/non-respawn and continued frames. | Portable `mapReady=true` is application state, not a claimed extra native field. | Plate completed with pause/StayBox stores and read back. |
| P10-C03 | `0x000528ec`–`0x000529cf`; `0x00043ed8`–`0x000442af`; vector helpers `0x0003fb1c`/`0x00052a3c`/`0x00077cc0` | `Scene::CreateGameEntity`, `MyGameUnitMgr::HandleMapEntity`, `src/game/Scene.cpp`, `MyGameUnitMgr.cpp`, `Triggers.cpp` | Types -1/0 allocate/load BspUnit; all others forward to manager and return null. Manager handles camera 10/bucket6, light 11/bucket7, six signed header words 102 and lensflare 202. Type 202 skips exactly count==16, loads three elements and parses pair zero. | intentional portable safety difference | Real maps 2008/2009/2012 and all-map loader coverage; real SBP 16-byte entity and 88-byte model records used. | Portable checked loaders return status/throw where native dereferences invalid records. Portable rejects count>16 too; native's equality-only guard is safe only for valid count<=16. | No valid-path correction. Native pointers map to checked record indices without changing field order. |
| P10-C04 | `0x00044b74`–`0x00045043`; `GameSI_AddThing` `0x0006c08c`–`0x0006c31b`; override `0x00010dd0`–`0x00010e4b` | `MyGameUnitMgr::AddThing`, `GameSI::AddThing`, `src/game/MyGameUnitMgr.cpp`, `GameSI.cpp` | Signed-byte variant selects ordinary/Breakable/Pushable/Pickable. Loads model/materials, applies native option-dependent material-0 replacements, sets ID/position/axes, updates object zero, stores collision, sets manager/leaf and inserts bucket 2. Pickable then receives bounce and collision=0. Command hardcodes collision=1 and writes inverted Boolean to render mode 0/1. | intentional portable safety difference | All four variants, real models/axes, real script AddThing and subsequent frames. Native strings confirm dj_ken_ab/bb/ac/bc. | Invalid variant/resource/null results fail explicitly rather than native uninitialized/dereference paths. Returning the created pointer is a portable convenience; native command re-finds it with equivalent valid result. | No correction. `VisUnit_LoadTextureOverride` iterates native object group, so the portable per-LOD loop is not an extra behavior. |
| P10-C05 | Helpers `0x000442bc`–`0x000449ff`, `0x00044a00`–`0x00044b73`, `0x0004505c`–`0x0004519b` | AddEvent/Pick/Door/Act/Hide/Item/Talk/Collision/Trap/StayBox and FindStayBox, `src/game/MyGameUnitMgr.cpp` | Each body allocates the confirmed native layout, installs player/control/UI/manager links, copies fields/bounds and inserts bucket 4, 1, or 5 respectively. Hide subtracts one from script mask. Talk snapshots the controller position. FindStayBox scans active 0x6c-byte slots in ascending index order. | intentional portable safety difference | Every command constructor and state consumer; real map-item pairs and save reconstruction. | Portable returns pointers, type-checks links and caps 100 StayBoxes; native uses unchecked allocation/pointers and no StayBox capacity branch. | No valid-path correction. The manager's native methods return void; portable pointer returns do not add game behavior. |
| P10-C06 | `0x0004519c`–`0x00045413`; helper `0x00047cb0`–`0x00047cdb`; bucket accessor `0x0003e6f8` | `MyGameUnitMgr::Update`, `src/game/MyGameUnitMgr.cpp` | Type-0x28 bucket-4 pre-pass always runs. Unpaused path increments active timer pairs, updates active StayBoxes, then all units. Paused path updates bucket 1 then only Item type 0x27. Final unpaused helper returns bucket 0 and is discarded; it does not update Talk. | matches | Talk timing through real manager calls proves the intentional unpaused double update; paused Item registration and paused Talk progress are covered. | Native count/list mismatch can fault where portable linked traversal remains safe. No call was invented for the discarded bucket lookup. | Renamed `UpdateTalkPrepass` to `MyGameUnitMgr_GetEnemyBucket`, fixed signature/plate/tag and read back; Update plate also records the discarded call. |
| P10-C07 | `0x00045414`–`0x000454a3` | `MyGameUnitMgr::SubmitRenderables`, `src/game/MyGameUnitMgr.cpp` | Base unit submission precedes active lensflares; each active lensflare enters queue 6 in ascending slot order. | matches | Real map-2009 produces one queue-6 flare and repeated menu/map teardown clears active count. | Portable unique_ptr storage and index bounds replace native fixed-record addressing. | No correction. |
| P10-C08 | `0x00047198`–`0x0004746f`; gameitem loader `0x00046288` | `SpawnMapItems`, `src/game/MyGameUnitMgr.cpp`; real `gameitem%d.sdt` data | First map-ID group wins; zero item IDs are skipped. Each 0x60 record creates Pickable/PickTrigger with descending IDs from 9999, links the mutable item ID, then forwards title text and pickup bounds. | matches | Real map-2008 creates unit 9999/item 1005/title 26, pickup suppresses respawn, restored saves skip spawning. Group bytes and offsets were checked against actual resources. | Invalid groups/models and null allocations fail explicitly; no duplicate-group reordering was introduced. | No correction; descending decrement occurs only after a nonzero-item pair, matching the branch. |
| P10-C09 | Trigger handlers `0x00068b78`–`0x0006a297`; StayBox/collision handlers `0x0006b3bc`–`0x0006b883`, `0x0006bd78`–`0x0006becb` | GameSI commands 149–179, 204–208, 217–218, `src/game/GameSI.cpp` | IDs and special missing-ID results follow native branches. Event count uses sign-extended low byte; Act index 0/5 aliases title and 6 targets prompt. Talk line reads signed shorts then stores text16/duration8/camera8. StayBox attaches before prepending the record. | intentional portable safety difference | All command consumers have directed tests; real episode startup and map-1013/2008 paths exercise production VM calls. | Portable argument-count/class/null checks replace native invalid accesses. Native handlers often omit output-null guards; portable checks are host safety. | Corrected Event-count docs/Ghidra semantics; no portable behavior change was needed in this family. |
| P10-C10 | Thing handlers `0x0006becc`–`0x0006d987`, except the separately scoped period edge below | GameSI commands 219–254, `src/game/GameSI.cpp` | Trap/thing creation and removal buckets, direction/collision/visibility, animation playback order, alternate model/material/animation calls, rotations, position-versus-move bounds asymmetry, depth/lighting/texture and break event all match native consumers. Bounds Outside swaps native result predicates exactly. Magic-cube probes native X/Y/Z offsets +0x30/+0x3c/+0x24 with strict 0x1999 and signed-Y result order. | intentional portable safety difference | Every command plus all six magic-cube orientations, movement/bounds and real-resource animation tests. | Null/class/index checks replace native invalid accesses; native soft-float extremes retain their existing imported-runtime limits. | No additional correction. Native setter offsets independently corroborate the magic-cube order; no x/y/z relabeling was inferred from portable names. |
| P10-C11 | `GameSI_SetThingIntensityBounce` `0x0006c4c0`–`0x0006c563`; material `0x000ed5bc`–`0x000ed6d3` | `GameSI::SetThingIntensityBounce`, `src/game/GameSI.cpp` | Argument 3 calls `ScriptValue_GetFixed` at `0x6c544`, preserving 32 bits into the material's period parameter. The material tests raw period!=0 before LSL16 and reciprocal/multiply. Portable formerly called GetShort. | corrected | Existing command fixture period 10 and real material frames pass after correction; instruction-level comparison supplies the width evidence. | For nonzero low16, the following LSL16 makes the old truncation invisible. No new high-period numeric expectation was fabricated where the native zero-divisor edge is unresolved. | Changed to `GetFixed()`. Plate/EOL/tags saved/read back; matrix and map-unit docs now say raw 32-bit period. |
| P10-C12 | `0x000ed62c`–`0x000ed6a0`, call `0x000ed69c`; imported runtime through P04-S15 | Same command/material path | Raw period values such as 0x10000 are nonzero before LSL16 but produce a zero divisor. Native outcome belongs to unavailable Symbian division runtime; portable currently returns zero through its guarded arithmetic. | unresolved | No native-derived result is asserted for this edge. Ordinary nonzero periods remain covered. | UNVERIFIED: recover/trace Symbian `__aeabi_idiv0` for this exact path. This is a low-priority malformed/custom-script edge, not a claimed shipped-content failure. | `UNVERIFIED` bookmark at `0x000ed69c` with next step saved/read back. No guess-patch. |
| P10-C13 | Manager ctor `0x0003fce4`/`0x00040490`; ClearDayResources `0x00043a04`; scoped destructor/support bodies | Manager construction and no-op slots, `src/game/MyGameUnitMgr.*` | Both manager constructors contain 200 corresponding instructions with identical callee sequence and field effects. Four textual differences are literal addressing/register allocation around the same vtable and +0x2d4 stores; both literal pools point to `0x13e298`. ClearDayResources is empty. | matches; original no-op for empty body | Real construction/teardown and focused frames. | Portable composition/RAII does not imply native ABI layout equality. | False-duplicate concern resolved by relocation-aware instruction diff plus direct readback; no second implementation was invented. |

P10-C systemic command sweep covered all GameSI IDs 149–179, 204–208, 217–218, and 219–254,
including the native conversion helpers `AsChar`, `GetShort`, `GetInt`, `GetFixed`, `GetBool`, and
`GetString`. The only portable source correction in this family was command 225's raw period
converter. A source-wide search found no surviving `UpdateTalkPrepass` reference. Active docs and
Ghidra now identify the actual bucket getter and preserve the confirmed double-Talk update rather
than adding another one. Focused `game_mapunits` and `game_triggers` passed after the correction.


### Session-10 disposition census

The three scoped batches contain **35 evidence entries**: 11 matches, five corrected behaviors, 16
intentional portable safety differences, two original no-op groups, and one unresolved imported
runtime edge. These are grouped evidence rows, not a count of every native function or instruction.
The source changes are deliberately limited to P10-A05, P10-B02/B03/B07, and P10-C11. P10-C06 is a
native naming/documentation correction: its discarded bucket-zero lookup was not a missing Talk
update. No duplicate constructor/destructor received invented behavior.

Documentation corrections also record the signed-low-byte Event count, the native unchecked upper
bound for tracked Door IDs, the actual 10056 authorization hook, the native manager reset/finalize
fields, and the two distinct Talk update sites. Existing portable null, type, bounds, allocation,
and ownership guards remain explicit safety adaptations; they are not evidence that malformed native
inputs have identical results.

### Parity ledger for observed bugs

| Observed bug or audit finding | Native-derived root cause | Status |
|---|---|---|
| Externally transformed BSP objects could inherit stale culling | Portable tested `IsFrustumCulled` after both branches; native `BspUnit_Submit` bypasses that byte on the external-transform path. | **Corrected in code.** Real map-2008 entities all submit with a deliberately stale culled byte. No human graphics symptom is thereby declared closed. |
| Pickup cleared the wrong state word | Portable cleared prompt-active; native `0x0003f434` clears dialog-active only. | **Corrected.** Prompt and attack disable persist through the successful pickup update and clear on the following unavailable update. No separate human report was supplied. |
| Disabled Door state was omitted from persistence | Both portable stream methods skipped native enabled `+0x5c`, the first derived 32-bit field. | **Corrected.** Disabled state survives load and the second save is byte-identical. The complete native save schema remains assigned to P18. |
| Talk entry had an extra `phase==0` condition | Native entry checks prompt, active, running, click, and navigation, but not phase. | **Corrected.** Existing ordinary Talk scenarios still pass; normal completion already leaves phase zero, so no observed gameplay symptom is assigned to this correction. |
| Command 225 narrowed its period before the material call | Portable used `GetShort`; native calls `ScriptValue_GetFixed` at `0x0006c544`. | **Corrected at the conversion boundary.** Ordinary material results are unchanged. The raw-nonzero/low16-zero branch remains separately unresolved below. |
| Manager appeared to need another Talk pre-pass | The native helper at `0x00047cb0` merely returns bucket zero, and its caller discards the result. | **DOC-WRONG/native label corrected; code matches.** The genuine Talk pre-pass and intentional unpaused double update remain in place. |
| D2-B001 Bully hang | No P10 map-unit, trigger, or manager finding establishes the encounter's root cause. | **Resolved by later P12-A01 with maintainer confirmation.** P10 did not exercise the failing encounter or claim its root cause. |
| Human graphics, persistence, or camera symptoms | P10 proves only its listed instruction/state branches, not an umbrella symptom or a full playthrough. | **No new closure claimed.** Existing human-validation statuses remain unchanged; renderer/UI internals, full persistence, and arbitrary pre-menu camera history retain their owning audits. |

### Session-10 systemic sweeps

- **External-transform/culling idiom:** every production `IsExternalTransformEnabled` use and the
  associated cull calls were enumerated. Only `BspUnit::Submit` incorrectly applied stale culling to
  the external path. Other render paths have different native branches and were not changed.
- **Trigger state stores:** every scoped prompt-active/dialog-active write and action-5 interaction
  was compared with native offsets and argument order. Pickup's final store was the sole wrong target.
  The remaining Talk active-dialogue `phase==0` condition is native (`0x00093f20`–`0x00093f68`) and
  was retained; only the entry-gate invention was removed.
- **Persistence:** all nine triggers' stream readers/writers, field widths/order, second-save paths,
  and the manager's 0x1000-byte door-state block were swept. Door enabled was the only new portable
  stream omission corrected. Out-of-range door tracking remains an intentional checked safety
  boundary, not a claim that native out-of-bounds data is reproducible.
- **Commands and conversions:** all GameSI handlers 149–179, 204–208, 217–218, and 219–254 were
  checked with their native argument conversions and consumers. Command 225 was the only source
  correction in this family. Event's signed low-byte count and the magic-cube X/Y/Z field offsets
  were independently confirmed; no x/y/z renaming was inferred from portable labels.
- **Update order and no-op bodies:** all scoped virtual/post/message/submit bodies were checked.
  Talk still updates in the type-0x28 pre-pass and again during the ordinary unpaused unit pass.
  Paused Item registration remains enabled. Original empty methods remain empty; the discarded
  bucket-zero helper was not replaced with an invented update.
- **Factories/resources/lifetimes:** real SBP 16-byte entity and 88-byte model records, map-item
  0x60-byte records, door table bytes, and actual map-2008/2009/2012/2019 fixtures were used. Scoped
  constructor/destructor duplicates were read independently. In particular, both manager constructors
  contain 200 corresponding instructions with identical effects; four textual register/literal
  addressing differences share the literal target `0x13e298`. No hidden behavioral variant was found.
- **Dependents:** real map submission, item pickup/non-respawn, door restore/transition, Talk timing,
  manager reset/finalization and GameSI consumers were rerun. No caller required a compensating
  rewrite after the five corrections.

### Residual risk, ranked

1. **D2-B001 resolution note:** later P12-A01 established the common-gate root cause and has
   maintainer confirmation. This P10-era unresolved entry is superseded, not a current residual risk.
2. **P09-A19 heavy-attack adjacent-stack read (UNVERIFIED, potential combat outcome):** capture the
   stack word read through the callee at native call `0x0003bea8`. Static instructions cannot supply
   its runtime value, so no portable constant was chosen.
3. **P09-A07 uncalled state-link helper (UNVERIFIED):** identify an indirect virtual caller before
   assigning source-level behavior to the currently unused helper. No game-state behavior was changed.
4. **P10-C12 command-225 zero-divisor edge (UNVERIFIED, low-priority custom/malformed-script case):**
   a raw nonzero period such as `0x10000` becomes zero after the material's LSL16. Recover or trace
   Symbian `__aeabi_idiv0` for the call at `0x000ed69c`; the current guarded portable zero is not a
   native-proven result.
5. **P08-B16 arbitrary native pre-menu camera history (P2):** mutate prior orbit/right/up state in a
   native menu-load/update trace before comparing repeated return paths. P10 did not improve this
   coverage. Retail/demo/uncracked binaries and native English resources likewise remain unverified
   without their actual bytes.

Null guards, portable result/record limits, checked resource indices, RAII ownership, and initialized
storage are documented safety differences rather than unresolved valid-content behavior. Full save
format parity (P18), generic UI internals (P16/P17), Object/renderer internals (P19/P20), and concrete
enemy encounters (P12–P15) were not silently reclassified by this session.

### Session-10 coverage statement

P10-A/P10-B/P10-C complete their assigned source-family rows at grouped-function granularity. The
fresh matrix count is **20 of 39 source-surface rows (51.3% by row count)**, up from 17 after P09.
This is not 51.3% of repository code, native instructions, runtime frames, or human gameplay. It is
not a native differential execution of the P10 functions: semantic evidence came from raw ARM and
resource bytes, while the compiled portable implementation supplied the runtime regression checks.

Not re-derived here: player/sword states, concrete common/variant enemy internals, generic and concrete
UI internals, complete native save serialization, Object/renderer/raster/shader internals, mixer and
license protocols, and unlisted host services. Tests with real maps are real portable engine frames,
not original-emulator traces. No continuous human new-game-to-ending run, failing Bully encounter, or
comparable human graphics/persistence/camera frame was performed in this pass.

### Session-10 Ghidra write-back and readback

Corrected plates/EOLs were saved and read back for BspUnit submission (`0x000fd790`, `0x000fd7d0`,
`0x000fd7e8`), Pickup (`0x0003f3a4`, `0x0003f434`), Door save/load
(`0x00076518`/`0x000765cc`), Talk update (`0x00093b70`), command 225 (`0x0006c4c0`, `0x0006c544`),
manager reset/finalization/update, and Event creation. `0x00047cb0` was renamed from
`MyGameUnitMgr_UpdateTalkPrepass` to `MyGameUnitMgr_GetEnemyBucket`, prototyped as returning
`GameUnitManagerBucket*`, and read back with its discarded-result call-site evidence. Final raw-ARM
readback corrected the call instruction address to `0x00045408`, typed `MyGameUnitMgr_Update` and
`MyGameUnitMgr_SubmitRenderables` as void methods with the derived manager receiver, and documented
lensflare record address `+0x2e0+0x74*i`. The RSB idiom yields a positive stride; the interim negative
interpretation was rejected before being written as a finding. `bugfix-verified`/`session10` tags were
applied to the six native functions in the five correction groups. The UNVERIFIED bookmark at
`0x000ed69c` records the imported-runtime question and next action.

The final save succeeded. Readback token was `1796310880505:ea8bef9d:10291`, with
`unsaved_changes=false`. One bulk-tag request failed with `Item 0 must be an object`; subsequent
individual tag calls succeeded and were read back. The failed bulk call is not counted as a successful
write.

### Session-10 fresh validation

Focused tests passed after each independent correction, including `game_mapunits`, `game_triggers`,
`game_scene`, `game_save`, and `game_data`. `TestRealMapEntities`, `TestPickTrigger`, and
`TestDoorTrigger` now assert the corrected stale-cull, post-pickup, and disabled-door behavior.
`TestTalkTrigger`/`TestTalkTriggerFadeAtEnd` exercise the real manager update paths; the command-225
fixture and real material frames pass without inventing an expectation for the unresolved divisor
edge.

The final source passed **44/44 default, 37/37 core, 44/44 STDIO, 44/44 host-math, 44/44 WAR, 37/37
ASan/UBSan, and 24/24 applicable English-layout** tests. Thirteen English-build entrypoints require
the Chinese archive and were explicitly excluded; their initial failures are not counted as native
English validation. Python suites passed **6/6 SOJ and 8/8 S3DTEX**. All variant builds succeeded;
clock-skew warnings and the pre-existing unused-function warning in `test_game_enemy.cpp` did not
block them. These green suites are regression and scenario evidence, not a human-completability or
whole-game behavioral-equivalence claim.


## P11 — Player, Sword, and all player states (session 11, in progress)

Audited source baseline: `16fd3b64e5c3c299d8305826a926b41877e8bcec`, plus the corrections below.
This initial correction batch is not a claim that every P11 function has already been classified.
Native listings were captured independently before consulting the current documents. The focused
`game_player` and `game_triggers` suites pass after the corrections and new directed tests.

### P11 initial correction evidence

| Entry | Native address / symbol / variant | Portable symbol and file | Scoped native behavior and branches | Disposition | Native-derived test / real-frame scenario | Safety difference or remaining hypothesis | Fix / evidence / Ghidra readback |
|---|---|---|---|---|---|---|---|
| P11-A01 | `0x00027228`–`0x00027417`, `0x00027420`–`0x0002760f` Sword constructors | `Sword::Sword`, `src/game/Sword.*` | Both constructors store signed halfword history index -1 at `+0x6e`, clear active, create inverted bounds, and initialize four interleaved point pairs. | corrected | `TestSwordConstructionAndCulling` checks initial -1; both native bodies read independently. | `Sword_Reset` intentionally writes zero, so constructor/reset remain distinct. | Portable initializer changed 0 to -1. Native constructor plates/EOL/prototypes/tags read back. |
| P11-A02 | `0x000287e4`–`0x000288bf` `Sword_SubmitRenderables` | `Sword::SubmitRenderables`, `src/game/Sword.cpp` | Calls `Object_UpdateFrustumVisibility` at `0x28810`, rejects nonzero culled byte, then computes signed sort depth and submits queues 3/2. | corrected | Secondary-stream refresh clears a forced cull and submits both; far normal geometry rejects both. | Object/frustum internals remain P19; this row verifies Sword's calls and gate. | Added refresh/cull before depth. Plate/EOL/tag saved/read back. |
| P11-A03 | `0x000289c8`–`0x00028dcf` `Sword_UpdateHitBounds` | `Sword::UpdateHitBounds`, `src/game/Sword.cpp` | Changed first point computes normalized `(first-previous)*10`, expands current/history points, preincrements/clamps 3; inactive decrements/clamps -1. Native history is four interleaved `{first,second}` pairs at `+0xdc`, stride 24. | matches; DOC-WRONG for old layout | Existing real attack/hit paths plus constructor boundary. | Portable separate arrays preserve effective indexing/shifts; native null accesses are not claimed safe. | Created/read back `SwordHitHistoryEntry` (24 bytes) and `aHitHistory[4]` at `0xdc`; plate corrected. |
| P11-A04 | Lord `0x0003b0b8`–`0x0003b1db`; Sword helper `0x000281e8`–`0x00028243` | `Player::LoadSpecialAnimations`, `Sword::LoadQteAnimations`, Lord caller | Lord always loads base action 12/name 34. Event clear: type-3 player action 12/name 34 and sword action 0/name 77. Event set: type-4 player action 12/name 40 and sword action 0/name 85 at `0x3b17c`. | corrected | `TestSpecialAnimationPaths` checks real resource identity for both branches and action slots. | Native helpers return zero; portable callers ignore the result. | Replaced the conflated names/slots and removed Lord's stand copy. Lord/Sword plates, EOLs, prototypes/tags read back. |
| P11-A05 | BullyDay5 `0x0003b1dc`–`0x0003b2af`; caller `0x00023edc` | `Player::SelectSpecialAnimation`, BullyDay5 caller in `MaidBully.cpp` | Loads selected player type 3/4 action 12/name 36, copies existing sword action 0 to action 12, and never writes base-player action 12. | corrected | Both branches of `TestSpecialAnimationPaths`; base action 12 remains null in a fresh state. | Portable `LoadQteAnimations` groups native resource assignment but final effective slots are tested. | Added the separate portable selector and rerouted BullyDay5. Plates/EOL/prototype/tags read back. |
| P11-B01 | `0x00033ff4`–`0x000340fb` `CAttackB2::Enter` | `CAttackB2::Enter` macro instantiation, `src/game/PlayerStates.cpp` | `str 2,[owner+0x7f8]` at `0x34020`; timer/counter and hit window match A2, but B2 sounds cover only types 1/2. | corrected | `TestAttackRangeAndTargetFiltering`: B2 phase 2 and type-2 damage 50, not phase-1 damage 20. | No native invalid weapon/type bounds are made safe by this finding. | Macro argument changed to phase 2; its phase-sensitive sound condition now also matches native B2. Plate/EOL/prototype/tags read back. |
| P11-B02 | `0x00036158`–`0x00036477` `CQTE::Update`, key block `0x3621c`–`0x36248` | `CQTE::Update`, `src/game/PlayerStates.cpp` | Native sequence forms `(Random_Next()%1024)>>8` then +1. Wrong/correct click, mash timeout and death branches otherwise match. | corrected | Seed 0 -> draw 38/key 1; seed `0x12345678` -> draw 13289/key 4; real map-2008 QTE frame hash `0x73bbc745`. | Other four real-frame hashes remain unchanged. No extra RNG draw was introduced. | Replaced `%4+1`; replaced stale Ghidra plate and added exact EOL, prototype/tag readback. |
| P11-B03 | `0x0003c08c`–`0x0003c163` `Player_Damage` | `Player::Damage`, `src/game/Player.cpp` | Nonpositive amount with null attacker branches directly to return at `0x3c0e0`; no fallback 1 is applied. Valid attacker ATK clamps to >=1 and health subtraction wraps. | corrected | `TestDamageAndResetBoundaries` checks `Damage(0)` and `DamageFrom(nullptr)` preserve 100 HP and stand. | Portable dynamic-cast fallback for a non-CombatTarget attacker remains a host safety boundary. | Added null-attacker return and wrapping subtraction. Plate/EOL/tags read back. |
| P11-B04 | `0x0003b9c0`–`0x0003ba0b` `Player_DamageFrom` | `Player::DamageFrom`, `src/game/Player.cpp` | Only `usedItemHealing` suppresses damage; young flag is never read. Stores attacker then calls Damage(0). | corrected | Young Ken takes the test attacker's 7 damage, 100 -> 93; healing behavior remains covered by existing tests. | None for valid attacker input. | Removed invented young immunity. Plate/EOL/tag read back. |
| P11-B05 | `0x0003ba0c`–`0x0003bd7f` `Player_SelectAttackTarget` | `Player::SelectAttackTarget`, `src/game/Player.cpp` | Extended range requires weapon>2 AND gunAttackActive!=0 at `0x3ba34`–`0x3ba50`, otherwise `0xf0000`; no gun-level read. Removed and dying targets are rejected. | corrected | Held C1 accepts a synthetic long-range target at level 0; level-1 A1 outside active gun attack rejects it. Real map geometry remains visible in the fixture. | Existing adjacent-stack special-weapon-4 branch remains separately unresolved at P09-A19. | Replaced gun-level gate; plate/EOL/prototype/tag read back. |
| P11-B06 | `0x0003db24`–`0x0003dd1b` `Player_UpdateGunTargets`; `Enemy_IsRemoved` `0x000720e4` | `Player::UpdateGunTargets`, `CombatTarget`, `src/game/Player.*` | Gun refresh excludes only removed states 16/17; dying state 15 is not rejected. Melee uses the separate state-15 filter. | corrected | Dying/nonremoved target with controlled native adjacency bound receives level-1 gun damage 40; removed case remains filtered. | `CombatTarget::IsRemoved` is a portable adapter to the native enemy predicate, not a claimed extra native virtual slot. | Replaced `IsAttackable` only in gun refresh; melee unchanged. Native plate/EOL/prototype/tag read back. |
| P11-B07 | Reset `0x00039084`–`0x000395d7`; ResetAll `0x00038f64`–`0x00038ffb`; constructors `0x0003867c`, `0x00038234` | `Player::Reset/ResetAll`, `src/game/Player.*` | Reset clears navigating `+0x6d0`; neither reset writes selections. Both constructors initialize selectedNote/selectedItem to -1. | corrected | New-game selections are -1; selections survive ResetAll; movement works after resetting an active navigation request. | Portable statistics initialization is not misrepresented as native ResetAll stores. | Removed selection writes, initialized selectedItem=-1, cleared navigating. Native constructor/reset plates and prototypes/tags read back. |
| P11-B08 | `0x0003b4a4`–`0x0003b727` `Player_Update`, navigation branch `0x3b51c`–`0x3b56c` | `Player::Update`, `src/game/Player.cpp` | Navigation-only branch clears velocity, conditionally updates shadow, clears item-trigger count and returns; no `pushing` store exists. | corrected | Push + hurt2 + navigation followed by Update retains `IsPushing()`. | This does not assert that all other states ignore navigation; only this branch was changed. | Removed the extra store. Plate/EOL/prototype/tag read back. |
| P11-B09 | Save `0x0003d4f4`–`0x0003d70f`; load `0x0003d278`–`0x0003d4f3`; ResetAll `0x38f64`; `GameEngine_LoadSaveSlot` `0x7143c` | `Player::SaveState/LoadState`, `src/game/Player.cpp` | Serialized word is day-start healthPackDayStart `+0xb30`, loaded back into that field; live manager count is not written by these bodies or native ResetAll. | corrected | `TestHealthPackSnapshotPersistence`: distinct live count survives reset/load, then RestoreDayState installs serialized snapshot. | Full save schema and visual replay remain P18; this row does not claim complete persistence parity. | Save/load now use `healthPackDayStart`; ResetAll no longer clears live count. Plates/EOL/prototypes/tags read back. |
| P11-T01 | Stream sentinel consumers in both inventory fixtures; native stream rules at P05-B | `test_game_player.cpp` fixture construction | Output GetSize excludes the stored sentinel; constructing input without it makes the final derived read fail. Debugger first located the same pre-existing error in the older test. | corrected test fixture | Both fixtures now copy `GetSize()+1`; new loader no-error assertion passes and second-save comparison remains exact. | This is test-fixture correction, not a native gameplay behavior change. | Both copies corrected; temporary diagnostics removed. |
| P11-D01 | Player table `0x824`; Sword table `0x13c`; load/set indexing at `0x3a050`, `0x3a1d4`, `0x288c0` | Animation arrays in `Player.hpp`, `Sword.hpp` | Both native tables contain five rows of 16 pointers, not 20. Portable row length 20 is an internal representation only and is not exposed as native layout. | DOC-WRONG; intentional representation difference | Real resource-identity tests across all four special branches and existing weapon loads. | No native ABI layout is inferred from host `std::array` layout. | Created/read back `PlayerAnimationSlots` (five 16-pointer rows, 320 bytes) and embedded it at both exact native offsets. Active docs corrected. |

### Initial P11 write-back and unresolved boundary

Ghidra readback covered 21 replacement plates, 15 address-anchored EOL comments, 13 corrected
prototypes, and `session11`/`bugfix-verified` tags. `PlayerAnimationSlots` and
`SwordHitHistoryEntry` were created and read back. The first Sword structure edit exposed a tool
layout failure: the animation tail disappeared and size became 540, and the first add/resize attempts
reported errors. The tail was then restored at `0x13c`, total size verified as native 636, and the
program saved again. Those failed/intermediate writes are not counted as successful evidence.

The final initial-batch save succeeded; token after the first save was
`1796315349035:ea8bef9d:10657`, followed by the repaired structure save. Full P11 audit coverage,
remaining state bodies, all commands, complete validation, and the final change token are still
pending. P09-A19's adjacent-stack special-heavy-attack value remains unresolved and has not been
patched.


### P11 second correction batch: virtual slots and material/speed propagation

| Entry | Native address / symbol / variant | Portable symbol and file | Scoped native behavior and branches | Disposition | Native-derived test / real-frame scenario | Safety difference or remaining hypothesis | Fix / evidence / Ghidra readback |
|---|---|---|---|---|---|---|---|
| P11-C01 | `0x0003cce0`–`0x0003cd93`, formerly generic `Function` | `Player::SetAction`, `src/game/Player.cpp` | Stores action/direction/loop, indexes `weapon*16+action` at `0x3cd38`–`0x3cd58`, calls PhysicUnit then Sword with stack time zero. | matches | All state-entry and special-animation resource tests exercise it. | Native unchecked indices remain a caller contract; portable guards are a safety boundary. | Renamed to `Player_SetAction`, prototyped/plated/tagged and read back. |
| P11-C02 | `0x0003b2b0`–`0x0003b363` `Player_LoadMaterials`; Scene virtual call at `0x0002ca14` | `Player::LoadMaterials`, `Scene::LoadMap`, `src/game/Player.*`, `Scene.cpp` | Base materials first; adult event 1000 -> `dj_ken_ab`, else event 1001 -> `dj_ken_ac`; young suppresses overrides. Scene uses native vtable slot `0x34`. | corrected | `TestMaterialAndAnimationOverrides` uses a VisUnit base pointer, real textures, both events together for priority, and young suppression. | Native return is ignored by Scene; portable initializes the young success result instead of returning an uninitialized local. | Added the missing virtual override and event mapping. Native plate/prototype/tags saved/read back. |
| P11-C03 | Adult `0x0003ad28`–`0x0003af83`; young `0x0003aaa4`–`0x0003ad1f` | `LoadAdultModel/LoadYoungModel`, `src/game/Player.cpp` | Adult directly applies event-1000/1001 texture selection regardless of previous young state; young directly calls base materials and loads names 41/42/43. | corrected | Both model directions and event-priority real-resource checks pass. | No direct use of `NewGameOptions::outfit` remains in these native event-driven paths. | Replaced the option-value branch and prevented accidental virtual dispatch during young loading. Plates/tags read back. |
| P11-C04 | `0x000138a4`–`0x0001393b` `VisUnit_SetAnimationSpeed`; C1 `0x345c4`, C3 `0x34b10` | `Player::SetAnimationSpeed`, `src/game/Player.cpp` | Every primary object updates; shadow updates only when shadowEnabled and nonnull. | corrected | `TestMaterialAndAnimationOverrides`: disabled shadow retains 300 while primary becomes `0x1c2`; enabled shadow then follows. | Null primary-object behavior remains a native caller contract; generic helper body otherwise matches. | Player delegates to the native-equivalent VisUnit helper. Plate/prototype/tags read back. |

Second-batch focused `game_player` and `game_triggers` pass. Ghidra writes were saved and read back;
token after this batch is `1796316784001:ea8bef9d:10761` with `unsaved_changes=false`. Rename-quality
warnings for the established `Player_SetAction` spelling were reported by the tool; the verified name
was nevertheless written and read back correctly. The audit remains in progress for the complete P11
surface and systemic sweep.


### P11 third correction batch: reset inventory and push cache ordering

| Entry | Native address / symbol / variant | Portable symbol and file | Scoped native behavior and branches | Disposition | Native-derived test / real-frame scenario | Safety difference or remaining hypothesis | Fix / evidence / Ghidra readback |
|---|---|---|---|---|---|---|---|
| P11-R01 | `Player_Reset` inventory loop `0x000394ac`–`0x000394e8` | `Player::Reset`, `src/game/Player.cpp` | Signed index starts 1, continues while <=8, stores zero to current inventory; slot 0, notes, and day-start arrays are not cleared by this loop. | corrected | Reset with health pack/item/note preserves only slot 0 and note among those three; navigation/selection regressions also pass. | ResetAll separately clears all current/day-start arrays; this row concerns Reset's own additional loop. | Added the eight-slot loop at native order before Sword reset. Reset plate/EOL/tag read back. |
| P11-R02 | `CRun_Update` `0x000334b4`–`0x00033500`, accepted store `0x33624` | `CRun::Update`, `src/game/PlayerStates.cpp` | Sole type-0x1d hit is written to manager+0x08 before push-enabled/displacement/dot filters; Player+0x9bc is written only after acceptance. | corrected | `TestPushDetection` accepts both axes, then rejects opposite alignment while requiring the manager cache to contain the rejected target. | Portable manager cache accessor expresses the native cached pointer; no extra push transition occurs on rejection. | Moved cache assignment before filters and removed the later duplicate store. Plate/EOL/tags read back. |
| P11-R03 | Player constructors `0x38234`/`0x3867c`; command 117 `0x679a4`–`0x67a5c` | Player constructor adapter and `GameSI::SetPlayerDirection` | Alternate constructor has the primary parameter order and no distinct game behavior. Command 117 directly calls Creature_SetDirection; current SceneCameraSpot forwards the same axis to the same player, making its adapter write effectively neutral. | matches; corrected Ghidra prototype | Both constructors' selected-index stores and complete scoped call sequences reviewed; command 117 real script call passes. | No native scene helper is claimed; no source change was made for the neutral adapter. | Duplicate prototype, command prototype/plate/EOL and tags read back. |

Third-batch focused `game_player` and `game_triggers` pass. The Ghidra save/readback token was
`1796317539375:ea8bef9d:10864` before one EOL address correction. A mistyped EOL initially targeted
`0x3cc24`; that record was cleared and read back as absent, then the correct command-call comment was
written at `0x67a54` and saved. The failed/mistyped write is not counted as evidence. Full
instruction-to-source and validation work continues.


### P11 propagation correction: new-game versus load health-pack ownership

| Entry | Native address / symbol / variant | Portable symbol and file | Scoped native behavior and branches | Disposition | Native-derived test / real-frame scenario | Safety difference or remaining hypothesis | Fix / evidence / Ghidra readback |
|---|---|---|---|---|---|---|---|
| P11-R04 | `GameEngine_StartNewGame` `0x00071250`–`0x00071353`, live clear `0x71284` | `Scene::StartNewGame`, `src/game/Scene.cpp`; depends on P11-B09 | Native new game clears the live manager health-pack count before `Player_ResetAll`; native load has no equivalent clear. Removing the clear from ResetAll therefore required a new-game caller correction. | corrected | `TestHealthPackSnapshotPersistence` now covers load-style preservation, explicit day restore, and a repeated new game clearing the count. | Scene owns the portable manager-facing equivalent because generic `soft3d::GameEngine` must not acquire a game-specific health-pack rule. | Added the clear at the portable new-game entry. Native plate/EOL/tags saved/read back. |

Normalized Capstone comparison independently decoded the raw binary at native-minus-`0x8000` file
offsets. Both Player constructor pairs and both Sword constructor pairs have zero normalized semantic
differences after resolving local branches and literal-pool contents. Player/Sword destructor pairs
differ only in `1&2` versus `1&3`; both yield zero before the same conditional-delete branch. Scoped
secondary thunks target their respective real destructors. No falsely suppressed behavioral variant
was found in this sweep, and no new portable implementation was invented for a true duplicate.


### P11 fourth batch: native wrapping arithmetic and inventory counters

| Entry | Native address / symbol / variant | Portable symbol and file | Scoped native behavior and branches | Disposition | Native-derived test / real-frame scenario | Safety difference or remaining hypothesis | Fix / evidence / Ghidra readback |
|---|---|---|---|---|---|---|---|
| P11-M01 | `GameSI_AddPlayerHealth` `0x000683c4`–`0x000684a8`; add at `0x6840c` | `Player::AddHealth`, `src/game/Player.cpp`; command 132 | Sign-extend the short delta, add modulo 2^32, clamp negative then above-maximum, and set death fields only at exactly zero. | corrected host arithmetic | Raw saved health `INT32_MAX`, then command 132(+1), wraps negative and clamps to zero/death. | Native command deltas are signed16; the extreme health is introduced through a crafted raw state to exercise the confirmed instruction edge. | Use `AddFixed` before the unchanged clamps. Plate/EOL/tags saved and read back. |
| P11-M02 | `Player_DamageHurt2` `0x3d030`–`0x3d0c8`; `Player_DamageHurt3` `0x3d0cc`–`0x3d1b8` | Same methods in `Player.cpp` | Subtract 30 or clamped attacker power with 32-bit wrap, then use signed `health<=0`; request and death stores remain in native order. | corrected host arithmetic | Initial `INT32_MIN` survives as `INT32_MAX-29` and `INT32_MAX-6`; Hurt2 still enters its state. Ordinary hurt/death suites pass. | Native Hurt3 dereferences attacker+`0x6fc`; portable type/null fallback is a safety boundary. | Use `SubtractFixed`; replacement plates/EOLs/prototypes/tags read back. |
| P11-M03 | `Player_UseItem` `0x3c76c`–`0x3c93c`; updates at `0x3c7e4`, `0x3c804`, `0x3c858` | `Player::UseItem`, `src/game/Player.cpp` | Health-pack success requires `health!=maxHealth`, increments item-use count, adds `maxHealth ASR 1`, clamps only signed `health>maxHealth`, decrements live packs, and compacts at signed packs<=0. | corrected host arithmetic; DOC-WRONG for old “below max” wording | Health `INT32_MAX-10` heals to `INT32_MIN+39`; item-use count `INT32_MAX` wraps to `INT32_MIN`; the last pack is consumed. | Native has no slot bounds check; portable retains its guard. | Use wrapping helpers for count, health, and pack decrement without changing valid-input results. Plate/EOLs/tags read back. |
| P11-M04 | `Player_AddGunExperience` `0x3dd1c`–`0x3de48`; add at `0x3dd70`; `Player_AddItem` pack add `0x3c404` | `AddGunExperience`, `AddItem`, `src/game/Player.cpp` | Both counters add modulo 2^32. Gun addition occurs before gun-level-2 return and signed 50/100 checks; both upgrades can run sequentially. | corrected host arithmetic | `INT32_MAX` experience selects level 2, then +1 wraps to `INT32_MIN` without lowering the level. Existing ordinary 49/50/100 thresholds pass. | Extreme values are synthetic instruction-edge coverage, not observed retail progression. | Use `AddFixed`; corrected generic AddItem receiver to `Player*`; plates/EOLs/tags read back. |
| P11-M05 | Common `Enemy_Damage` `0x752f0`–`0x75614`, subtraction `0x75320`; Victor `0x12744`, Lord `0x1c954`, BullyDay3 `0x8d29c`, BullyDay5 `0x248a4`, Lamper `0x90ac4`, Weed `0x91680` | Health subtraction in `Enemy.cpp`, `NamedEnemies.cpp`, `Lord.cpp`, `MaidBully.cpp`, `SpecialEnemies.cpp` | Every discovered inline/common health subtraction is a 32-bit `rsb`/wrap before its signed death or stage tests. Enemy dispatcher itself does not subtract. | corrected host arithmetic across the sibling sweep | Common health 50 damaged by `INT32_MIN` becomes `INT32_MIN+50` and enters dying; all ordinary enemy encounter tests pass. | This is not a reclassification of whole concrete enemy encounters, which retain their P12–P15 owners. | Replaced all seven raw sites; no remaining `health -=`/`health +=` in `src/game`. Corrected Enemy_Damage return to void; 13-function comment/tag/prototype readback saved. |
| P11-T02 | Native stream byte order at the existing `Read/WriteUInt32` implementation; player field order `0x3d4f4` | `TestNativeWrappingArithmetic`, `test_game_player.cpp` | The first fixture wrote little-endian health into the big-endian save-stream field and read -129. The field offset itself was confirmed by debugger at the native-equivalent load read. | corrected test fixture | Write the crafted words most-significant byte first; both focused suites then pass. | This is test-only correction, not a game behavior change. | Temporary debugger inspection only; no diagnostic source remains. |

The fourth-batch Ghidra save/readback token is `1796319385509:ea8bef9d:10967`, with
`unsaved_changes=false`. Twenty-two plate/EOL comments were re-read exactly across 13 functions;
both corrected prototypes and all requested tags were also read back. An initial localhost schema
request went through the configured proxy and failed; direct no-proxy REST access then succeeded.
The failed request made no writes. Fresh focused `game_player` and `game_enemy` tests pass after the
fixture correction. Full-scope classification and variant validation remain pending.


### P11 fifth batch: resource failure and Sword history boundaries

| Entry | Native address / symbol / variant | Portable symbol and file | Scoped native behavior and branches | Disposition | Native-derived test / real-frame scenario | Safety difference or remaining hypothesis | Fix / evidence / Ghidra readback |
|---|---|---|---|---|---|---|---|
| P11-F01 | `Sword_LoadModel` `0x28244`–`0x2857c`; ignored loads `0x283a8`/`0x28568`; material `0x28400` | `Sword::LoadModel`, `src/game/Sword.cpp` | Native discards both Object_Load results, returns FILE for null primary Object allocation, propagates primary material failure, attempts shadow only after material success, then returns zero. | corrected resource-call semantics | Real weapon load still succeeds; missing primary returns FILE with an allocated Object whose model is null. Existing real-map/player/enemy frames pass. | Portable allocation throws instead of native null-return and retains type guards. No isolated shadow-only failure injector exists; static branch evidence covers its discarded return. | Ignore primary/shadow load statuses and return OK after shadow attempt; propagate only material status. Replacement plate/EOLs/tags saved/read back. |
| P11-F02 | `Player_PrepareWeaponModel` `0x3b370`–`0x3b48f`; representative gate `0x3b3b8`; manager call sites including `0x42dcc`/`0x42df4` | `Player::PrepareWeapon`, `src/game/Player.cpp`; caller in `MyGameUnitMgr.cpp` | Model failure skips only Sword_LoadAnimations inside the helper. Native manager discards that return and still calls Player_LoadWeaponAnimations. | corrected failure branch | All four real weapon resource paths and day-preparation scene/enemy tests pass after propagation review. | No current fixture removes one shipped weapon from the real archive; the missing-model direct test covers terminal state, not the manager's full malformed-archive path. | Gate Sword animations on LoadModel==OK, but keep player animation loading. Plates/EOLs/tags read back. |
| P11-F03 | `Player_LoadWeaponAnimations` `0x3a1d4`–`0x3aa9f`; GunFire calls `0x3a8d8`/`0x3aa94`; direct DarkKen caller `0x1fdbc` | `LoadWeaponAnimations`, `PrepareWeapon`, `src/game/Player.cpp`; `DarkKen::Spawn` dependent | Native player loader itself calls GunFire_LoadTextures for types 3/4; its direct DarkKen type-1 call does not. | corrected native call ownership | Ordinary PrepareWeapon order remains model, Sword animations, player animations, then gunfire for guns; existing special-animation identity and real encounter tests pass. | Portable GunFire loader takes an explicit manager as a host adapter. | Moved the existing call into LoadWeaponAnimations and removed the duplicate outer responsibility. Plate/EOLs/tags read back. |
| P11-F04 | `Sword_UpdateHitBounds` `0x289c8`–`0x28dcc`; active `0x28bdc`, inactive `0x28d00` | `Sword::UpdateHitBounds`, `src/game/Sword.cpp` | Active changed samples preincrement/clamp signed halfword index to 3, shift six interleaved vectors at overflow, then store. Inactive decrements, shifts when signed >0, and clamps below -1. | matches; added missing boundary coverage | Six updates cycling through three real attack morph keyframes produce 0,1,2,3,3,3; inactive updates produce 2,1,0,-1,-1 and inverted/empty bounds; Reset yields zero. | Separate portable arrays preserve effective native indexing. Null shadow behavior is not made a parity claim. | No source correction; new EOLs/tags read back. |
| P11-T03 | Real weapon animation data, three morph keyframes at times 0/300/600 | `TestSwordConstructionAndCulling`, `test_game_player.cpp` | Initial fixture wrongly demanded six keyframes; cycling the actual three supplies six changed samples without weakening the native index assertions. | corrected test fixture | Focused game_player passes; scene and enemy dependents also pass after the production correction. | Resource keyframe count is actual shipped-data evidence, not a native code assumption. | Temporary debugger count inspection only; no diagnostic source remains. |


### P11 sixth batch: navigation, complete state interruption matrix, and counter sweep

The fifth-batch Ghidra token was `1796320988615:ea8bef9d:10988`, saved with no pending changes.

| Entry | Native address / symbol / variant | Portable symbol and file | Scoped native behavior and branches | Disposition | Native-derived test / real-frame scenario | Safety difference or remaining hypothesis | Fix / evidence / Ghidra readback |
|---|---|---|---|---|---|---|---|
| P11-N01 | `Player_NavigateTo` `0x38ffc`–`0x39080`, call `0x39050`; `GameSI_NavigatePlayer` `0x67cb0`–`0x67da4` | `Player::NavigateTo`, `src/game/Player.cpp`; command 122 | Incoming r2 is never saved/read. Native accepts target only and always passes navigation speed +`0x6b4` to Creature_NavigateTo. First call sets navigating; arrival clears it. | corrected | Close target `x=0x100`, caller radius 1 reaches through native speed and moves to target; distant target remains unresolved. Game SI has only XYZ and passes portable zero adapter. | Portable retains an unnamed radius only to satisfy the generic Creature virtual interface; no native radius behavior is claimed. | Always use GetNavigationSpeed. Native plate/EOL and corrected tags saved/read back. |
| P11-S01 | All 20 native state enter/update/exit bodies in `0x32dfc`–`0x36920`; exact address table in active player doc | `PlayerStateSet`, `src/game/PlayerStates.cpp` | Independently checked all state actions, loop flags, physics masks, attack counters/windows, hurt/death timers, push geometry, QTE/hide/FPS and registration. A/B duplicates differ only in verified action/blend/next-state constants; B2 remains the separately corrected phase-2 case. | matches after prior B2/QTE corrections | Existing enter/update/exit and attack-chain tests plus new interruption matrix; every ID 0..19 remains registered and enabled. | Native null/type/unchecked-index cases are not made safe parity claims. Portable macros do not imply native deduplication. | 79 native enter/exit/update/register prototypes corrected from undefined where needed and read back; session tags applied. |
| P11-S02 | Stand representative `0x32e88`; Hurt4 `0x354a8`; Hurt2 `0x35088`; Hurt3 `0x35270`; Push `0x35ea0`; QTE `0x36158`; Hide `0x36688`; FPS `0x368dc`; Die `0x356f0` | `CommonTransition` and state updates, `Player.cpp`, `PlayerStates.cpp` | Common order is death,hurt1,hurt2,hurt3,hurt4. Hurt4 omits self; Hurt2/3 and Push do not test death; QTE tests death only; Hide/FPS have no damage interrupt; Die returns no next state. | matches; intentional original asymmetry | Direct native-derived matrix: stand/run/A1..C3/hurt1/hurt4/QTE return Die after lethal damage; hurt2/hurt3/push/hide/FPS return null. Simultaneous hurt requests peel off in 1/2/3/4 order, then death wins. | Tests call the native-equivalent state update directly to isolate branch priority; full engine frames separately cover normal integration. | No source policy change. Address-anchored EOLs and state prototypes saved/read back. |
| P11-S03 | `CRun_Update` `0x3315c`–`0x3365c`; comparisons `0x33554`/`0x33590`; helpers `FixedLess` `0x1de6c`, `FixedGreater` `0x1151c` | `CRun::Update`, `CPush::Update`, `PlayerStates.cpp` | FixedLess is signed `<`, FixedGreater signed `>`. Run accepts push only when either absolute displacement is `<0x20000`, normalized velocity/target dot is `>0x9999`, and earlier gates pass. Push completion uses `!moving||turning` -> Stand and dot<=`0x9999` -> Run. | matches | Both axes, rejected-alignment cache, interruption and real-input tests pass. | The comparison helpers were read because their names alone were not treated as evidence. | Added exact EOLs; no source correction. |
| P11-M06 | Player update adds `0x3b4e4`/`0x3b514`; Enemy_Die kill add `0x75664`; damage death add `0x3c14c`; gun sum `0x3bfe8`; native state/QTE add/sub sites | Statistics and state arithmetic in `Player.cpp`, `PlayerStates.cpp`; `NotifyEnemyKilled` dependent | Native counters/timers use wrapping 32-bit adds/subs. Run's four query-bound expansions are wrapping fixed operations. | corrected host arithmetic | Existing statistic restoration sets kill/death/play time to INT32_MAX; kill notification, lethal damage and 16 player updates produce INT32_MIN. All ordinary state/QTE/real-map tests retain their results. | Bounded host loop indices were left alone. Sword's signed-halfword history uses explicit truncating stores in native and existing host representation. | Replaced raw scoped increments/dec/sums/query expansion with wrapping helpers at the same sequence points. Exact EOLs read back. |
| P11-V01 | `Sword_Render_Empty` `0x26f6c`, CStand exit `0x32e30`, scoped constructors/destructors/thunks and Player/Sword virtual helpers | Virtual/no-op/ownership surfaces in `Player.*`, `Sword.*`, `PlayerStates.cpp` | Original empty bodies stay empty; constructor pairs have no normalized semantic difference; destructor flag differences are equivalent before conditional deletion. Simple getters/axes/navigation/reset/post/submit calls match their native targets. | matches / intentional portable safety difference | Construction, registration, all-state, teardown and real-resource tests. | RAII, fallback axes, null/type/bounds guards and initialized storage are deliberate host safety. Push's no-outside-branch native direction is indeterminate; portable zeroes it. | No false behavioral duplicate or invented no-op implementation found. Ghidra plates/EOLs document the gunfire and push representations. |
| P11-K01 | Commands 114–148 and 255–257 at `0x678ac`–`0x68b74`, `0x6d988`–`0x6da70`; representative converters `0x6db40`, `0x6dbc8`, `0x6db9c`, `0x6dbfc`, `0x6dc28` | Handlers in `src/game/GameSI.cpp`; inventory in `Player.cpp` | Rechecked argument counts/order, signed-byte weapon, signed-short health/QTE/item IDs, full fixed coordinates/speed, output predicates, missing-unit hearing, item loops, native combination stride and snapshot ownership. | matches | Existing every-command script fixtures plus navigation and overflow edge tests; real VM startup/map paths remain integration evidence. | Portable RequireArguments/null/class/bounds guards remain safety differences. Native UseItem still has no slot bounds check. | Session tags applied to the scoped native handlers; no additional source correction beyond navigation/arithmetic. |

Sixth-batch Ghidra write-back saved and read back 21 new/replacement comments and 79 state
prototypes, then applied session tags to 252 Player/PlayerStateSet/Sword/GameSI functions. This
includes matches as audit coverage, not an assertion that every function required a bug fix. The
complete validation matrix and final P11 coverage/residual-risk census remain pending.


### Session-11 parity ledger for observed and audit-found defects

No new human symptom was supplied or reproduced for these corrections. “Corrected” below means the
native-derived portable defect was fixed and exercised by the stated tests; it does not assign an
unrelated human symptom to that root cause.

| Observed bug or audit finding | Native-derived root cause | Status |
|---|---|---|
| Sword began with history index 0 | Both constructors store signed halfword -1; only Reset stores zero. | **Corrected**; constructor and Reset remain distinct. |
| Sword submitted stale/culled geometry | Native submission refreshes visibility and rejects a culled primary before depth/queue work (`0x28810`). | **Corrected and real-resource tested.** |
| Lord special animations used conflated resources | Native Lord helper loads base/name 34, event-specific player name 34/40 and sword action-0 name 77/85; no stand copy. | **Corrected** with resource-identity tests for both branches. |
| BullyDay5 shared Lord's helper | Native selector loads player type-3/4 action 12/name 36 and copies existing sword action 0 to action 12 only. | **Corrected** through a separate portable selector. |
| B2 used attack phase 1 | Native stores phase 2 at `0x34020`; its sound branch excludes weapon 3. | **Corrected**; damage and sound conditions match. |
| QTE key used `%4+1` | Native computes `((NextRandom()%1024)>>8)+1` at `0x3621c`–`0x36248`. | **Corrected**; seeds 0/`0x12345678` yield keys 1/4 and real QTE frame hash is `0x73bbc745`. |
| Long-range targeting depended on gun level | Native requires weapon>2 and gunAttackActive!=0, not gun level (`0x3ba34`–`0x3ba50`). | **Corrected**; held-C1 level-0 and non-gun-attack controls pass. |
| Gun refresh incorrectly rejected dying targets | Native excludes only removed states 16/17; melee separately excludes dying state 15. | **Corrected** with a portable CombatTarget adapter and controlled target test. |
| Nonpositive damage without attacker invented fallback damage | Native returns before attacker-power lookup at `0x3c0d0`–`0x3c0e0`. | **Corrected**; health/state remain unchanged. |
| Young mode incorrectly granted damage immunity | Native DamageFrom checks only the healing flag at `0x3b9d8`. | **Corrected**; young player takes the same 7 damage. |
| Reset left active script navigation and current slots 1–8 | Native clears navigating and loops signed slots 1 through 8, preserving slot 0/notes/day-start arrays. | **Corrected**; movement, item and note preservation tests pass. |
| Constructors/Reset paths rewrote selected indices | Both native constructors initialize -1; neither Reset nor ResetAll rewrites selections. | **Corrected**; initial and preserved selections are tested. |
| Navigation-only update cleared pushing | Native branch has no pushing store at `0x3b53c`–`0x3b56c`. | **Corrected**; simultaneous push+hurt2+navigation remains pushing. |
| Run cached a push candidate only after acceptance | Native stores the sole type-0x1d hit to manager+8 before later filters (`0x334d0`). | **Corrected**; rejected alignment still leaves the manager cache. |
| Player save/load used live health-pack count | Native serializes day-start +`0xb30`, preserves live count on load/ResetAll, and clears it only in new-game caller `0x71284`. | **Corrected**, including portable Scene::StartNewGame propagation; load, day restore and repeated-new-game cases pass. |
| Scene map load missed Player material override | Native virtual Player_LoadMaterials applies base then event 1000 `dj_ken_ab`, else event 1001 `dj_ken_ac`, with young suppression. | **Corrected**; virtual dispatch, event priority, both model directions and young suppression are tested. |
| Disabled shadow received animation-speed changes | Native VisUnit helper updates shadow only when enabled and present. | **Corrected** by delegating Player::SetAnimationSpeed. |
| Host signed overflow could replace ARM health/stat results with UB | Native health, counters, attack/QTE timers and Run bounds use wrapping 32-bit operations and signed branches. | **Corrected** through wrapping helpers at the verified sites; directed INT32 edges and ordinary suites pass. |
| Sword model loading returned too early/propagated shadow status | Native discards primary/shadow Object_Load results and propagates only primary material failure (`0x283a8`, `0x28400`, `0x28568`). | **Corrected**; missing-model and real-load tests pass. Isolated shadow-only dynamic injection remains unavailable. |
| Weapon preparation loaded Sword animations after model failure | Native Player_PrepareWeaponModel gates that call, while manager ignores the return and still loads player animations. | **Corrected**; ordinary call order and real day preparation pass. |
| Gunfire textures lived only in combined portable preparation | Native Player_LoadWeaponAnimations loads them for types 3/4, including its direct-call semantics (`0x3a8d8`/`0x3aa94`). | **Corrected**; DarkKen's direct type-1 dependent remains unchanged. |
| Player navigation honored an invented nonzero radius | Native Player_NavigateTo has target only and always supplies navigation speed at `0x39050`; command 122 has only XYZ. | **Corrected**; close target with caller radius 1 now reaches exactly as native instructions require. |
| Inventory fixtures omitted the stream sentinel | Output GetSize excludes the sentinel; final derived reads failed without it. | **Corrected test fixtures**, including the older persistence case. The crafted arithmetic fixture also had to use the stream's big-endian words. |
| D2-B001 Bully appearance/cutscene hang | No P11 player/Sword correction establishes the concrete Bully encounter root cause; no failing native/portable encounter trace was captured here. | **Resolved by later P12-A01 with maintainer confirmation.** P11 did not capture the encounter or claim its root cause. |
| Weapon-4 heavy-attack radius | Native caller `0x3bd80` passes a stack-local start at `0x3bea8`; callee `0x77a18` reads the following indeterminate stack word. | **UNVERIFIED, not patched.** Capture the actual native stack word/history at that call before selecting a portable adaptation. |
| Uncalled state-link helper P09-A07 | Native body exists at `0x32204`, but no direct or identified indirect game-state caller exists and portable SetNext is unused here. | **UNVERIFIED with no behavior change.** Find an indirect caller before assigning portable semantics. |
| Human graphics, persistence and camera umbrella issues | P11 does not decompose or reproduce those frames/saves; full native save format and renderer/UI internals remain outside this scope. | **Still open under their existing owners.** No closure inferred from green player tests. |

### Session-11 systemic sweeps

- **State/control-flow sweep:** all 20 enter/update/exit bodies, registration bodies, native A/B
  duplicates, hurt/death interruption combinations, push/QTE/hide/FPS and original empty virtuals were
  classified from instructions. The per-state death matrix and simultaneous-hurt priority tests pass.
  No duplicate-looking native function with different unimplemented behavior was found.
- **Constructor/destructor sweep:** normalized raw Capstone comparison found zero semantic differences
  in both Player and Sword constructor pairs. Destructor `1&2` versus `1&3` differences both produce
  zero before the same conditional-delete branch; secondary thunks target the expected destructors.
- **Health arithmetic sweep:** all raw `health +=`/`health -=` occurrences in `src/game` were enumerated
  and replaced only after reading their exact native add/sub sites. No raw health compound assignment
  remains. Common Enemy_Damage plus Victor/Lord/BullyDay3/BullyDay5/Lamper/Weed inline siblings were
  covered without claiming their whole encounters audited.
- **Counter/timer sweep:** native-visible play/kill/death/item/gun counters, dual-gun damage sum,
  attack/Hurt3/Hurt4/QTE timers and Run push-query expansions now use explicit wrapping at the same
  sequence points. Remaining Player `++` sites are bounded loop indices or the capacity-bounded item
  trigger insertion; PlayerStates has no remaining raw compound increment/decrement. Sword history
  retains native signed-halfword decrement/increment and clamp semantics.
- **RNG sweep:** no other player QTE `%4+1` sibling exists. The only related game result is DarkKen's
  distinct native `%4096` taunt calculation, which was not changed. QTE still consumes exactly one draw
  when the delay reaches zero.
- **Target filtering sweep:** CombatTarget removal/attackability uses were enumerated. Only gun refresh
  moved to the removed predicate; melee dying rejection remains intact. No other `%4` QTE or target
  sibling was patched speculatively.
- **Resource/caller propagation:** real SPK resources, exact animation identities and the real attack's
  three morph keyframes were used. Sword model/material/shadow returns, Player model caller, manager
  day preparation, GunFire ownership, DarkKen direct loader, Scene new-game health packs, and trigger
  combat stubs were checked. Full malformed-archive and isolated shadow-failure runtime harnesses are
  not present; that limitation is not hidden by the valid-resource tests.
- **Inventory/commands:** all commands 114–148/255–257 were checked for argument order, conversion
  width/sign, outputs and consumers. Inventory slot/note endpoints, health-pack ownership, native
  combination record stride, snapshots and second-save fixtures were swept. Portable null/type/index/
  argument guards remain explicit safety differences.
- **Dependents:** focused player, trigger, scene and enemy suites were rerun after their respective
  corrections before the full matrix. No caller needed an additional compensating rewrite beyond the
  documented Scene new-game clear and native GunFire call ownership.

### Session-11 residual risk, ranked

1. **D2-B001 resolution note:** later P12-A01 resolved the blocker with maintainer confirmation;
   this P11-era unresolved entry is superseded, not a current residual risk.
2. **P09-A19, potential special-heavy-attack outcome:** capture native stack history at call
   `0x0003bea8` and the exact word consumed through `Creature_IsWithinRadius` `0x77a18`. The existing
   UNVERIFIED bookmark is anchored at function `0x0003bd80` and was read back. Until then the current
   portable weapon-4 branch is not claimed native-equivalent.
3. **P09-A07, currently unreachable state-link helper:** identify an indirect player-state caller for
   native `0x00032204`; its bookmark and next step were read back. No unused portable behavior was
   invented, so this is lower immediate risk than the two items above.
4. **Resource-error runtime coverage:** construct a failing allocation or resource-manager harness that
   can fail only the shadow load and a malformed-archive day-preparation case. Static call/return
   semantics are verified, but those dynamic branches were not differentially executed.
5. **Other platform/resource variants and human umbrellas:** matching English resources, other native
   binaries, full persistence bytes, arbitrary camera/renderer/UI frames, and live Symbian runtime
   behavior remain unverified in their owning rows. P11 does not lower those existing risks.

### Session-11 coverage statement

The source-surface matrix advances from 20 to **21 of 39 rows (53.8% by row count)**. This is not a
percentage of repository code, ARM instructions, runtime frames, or human gameplay. Within P11, all
20 states and the captured Player/PlayerStateSet/Sword bodies, virtual/no-op slots, inventory paths,
and commands 114–148/255–257 have grouped instruction-derived ledger classifications. Two inherited
items remain explicitly unresolved: the weapon-4 heavy-attack stack value and the uncalled state-link
helper. Generic Object/renderer/raster/mixer internals, concrete enemy encounters, full save schemas,
and unrelated UI/camera/platform surfaces were not silently re-derived.

The native evidence in this pass is raw ARM instruction listings, literal data, and actual resource
content. No new original-emulator differential trace was obtained. Portable runtime
checks include real resources and real engine frames, but no continuous human new-game-to-ending run,
no failing Bully encounter, and no exhaustive audiovisual comparison was performed. The P11 static
audit is complete; whole-game behavioral equivalence is not thereby established.

### Session-11 final Ghidra and validation record

Ghidra writes were saved and read back after each batch. This includes corrected names, receivers,
return types, native structure layouts, plates, EOLs, tags, and the retained UNVERIFIED bookmarks.
The fifth-batch token was `1796320988615:ea8bef9d:10988`; the sixth-batch token was
`1796322598882:ea8bef9d:12809`. After replacing the stale weapon-4 plate with its explicit native
stack warning, the final token is `1796324944431:ea8bef9d:12811` with `unsaved_changes=false`.
Seventy-nine state enter/exit/update/register prototypes were written and read back without residual
undefined signatures, and all 20 state updates were additionally read back as a complete group.
Comment verification compared exact stored text. The existing A19/A07 bookmarks were re-read rather
than assumed present.

Earlier tool failures remain documented: the Sword structure tail was repaired and resized to native
636, the mistyped EOL was cleared and rewritten at its intended address, and the failed bulk tag/proxy
requests were not counted as writes. No failed operation is represented as a successful update.

Fresh final validation after a complete default rebuild: **44/44 default, 37/37 core, 44/44 STDIO,
44/44 host-math, 44/44 WAR, and 37/37 ASan/UBSan** tests pass. The sanitizer run includes the new
wrapped health/statistics/inventory cases. Python suites pass **6/6 SOJ and 8/8 S3DTEX**. Clock-skew
warnings did not block the builds or tests.

The unrestricted English-layout run passed 26 and failed 18 entrypoints. Every failure was inspected
at its initialization/direct bundled-Chinese-archive dependency; five application failures explicitly
reported resource initialization failure. The remaining **26/26 applicable English-layout** tests pass
with exactly those 18 entrypoints excluded. This is not successful English real-resource validation;
no matching English archive exists in the repository. Variant build directories created for this
validation were removed after recording results. These suites are regression/scenario evidence, not a
human completability or native full-parity claim.


### P12-A movement-gate correction (session 12)

Audited source baseline: `42f0da922b421c543244d2e87a1e9f635cac2cd1`, plus the correction below.
Native semantics were derived from the ARM listing before changing the portable guard or its test.

| Entry | Native address / symbol / variant | Portable symbol and file | Scoped native behavior and branches | Disposition | Native-derived test / real-frame scenario | Safety difference or remaining hypothesis | Fix / evidence / Ghidra readback |
|---|---|---|---|---|---|---|---|
| P12-A01 | `Enemy_MoveTo` `0x00072a8c`–`0x00072bd7`; gate `0x00072aa4`–`0x00072ac0` | `Enemy::MoveTo`, `src/game/Enemy.cpp` | Reject `navigationEnabled != 0` or signed `state > 14`. Otherwise replace an existing move target; stopped stops/returns 1. Close horizontal target stops, snaps and returns 1; negative wrapped distance or distance >= chaseSpeed returns 0 with move mode retained. | corrected; D2-B001 resolved | `game_enemy` retargets an already moving enemy to Y=`0x40000`, expects success/snap, and separately proves navigation-enabled rejection. Focused 1/1 passes. **Maintainer confirms the Bully movement blocker is fixed.** | No native emulator run; this confirmation does not audit every concrete Bully override or complete a full playthrough. | Replaced the erroneous `moveMode != 0` gate with `IsNavigationEnabled()`. ARM `ldr [this,#0x6c4]`/`cmp`/`bne`, then signed `bgt`, are decisive. Native prototype, replacement plate/EOL and `session12`/`bugfix-verified` tags saved/read back; token `1796326007573:ea8bef9d:12834`, no pending changes. |


### P12-B resource replacement on repeated preparation

| Entry | Native address / symbol / variant | Portable symbol and file | Scoped native behavior and branches | Disposition | Native-derived test / real-frame scenario | Safety difference or remaining hypothesis | Fix / evidence / Ghidra readback |
|---|---|---|---|---|---|---|---|
| P12-B01 | `Enemy_SetAnimationResource` `0x0007376c`–`0x00073817`; null branch `0x00073788`–`0x00073790` | `Enemy::SetAnimationResource`, `src/game/Enemy.cpp` | Null name returns before any slot/state access. Nonnull name replaces the slot through resource type 2, cache level 3; state==index reapplies forward looping animation. | corrected | Existing command 214 loads a real animation, then a direct null call must preserve its exact pointer; focused `game_enemy` 1/1 passes. | Portable retains null/index/manager guards. Fixed native level 3 versus portable serialized `cacheLevel` still needs a directed cache observation. | Removed null clearing. Native void prototype, plate/EOL and tags saved/read back. |
| P12-B02 | `Enemy_SetSoundResource` `0x00073818`–`0x00073887`; null branch `0x00073834`–`0x0007383c` | `Enemy::SetSoundResource`, `src/game/Enemy.cpp` | Null name is a no-op; nonnull name replaces the slot with type 0, level 3, `.\audio\`, without restarting sound. | corrected | Existing command 215 loads a real sound, then null preserves its exact pointer; same focused pass. | Same safety guards and cache-level follow-up as B01. | Removed null clearing. Native void prototype, plate/EOL and tags saved/read back. |

Systemic sweep: these are the only two portable indexed enemy resource replacement methods; all
variant loaders and commands 214/215 route through them. A bulk-tag request using schema-shaped
strings failed and was not counted; individual tag writes succeeded. Ghidra token after save/readback
is `1796326300240:ea8bef9d:12891`, with no pending changes.


### P12-C pooled knockback-state retention

| Entry | Native address / symbol / variant | Portable symbol and file | Scoped native behavior and branches | Disposition | Native-derived test / real-frame scenario | Safety difference or remaining hypothesis | Fix / evidence / Ghidra readback |
|---|---|---|---|---|---|---|---|
| P12-C01 | `Enemy_Reset` `0x00072cf0`–`0x00072dc3`; `Enemy_Spawn` `0x00072dc4`–`0x0007324b`, blood RNG bind `0x00073190`–`0x0007319c` | `Enemy::Reset/Spawn`, `src/game/Enemy.cpp` | Complete Reset/Spawn field/call listing checked. Neither body writes `knockbackPending` (`+0x7f4`); Spawn binds blood RNG to manager `+0x198`, does not reset blood life, and restores the documented defaults/state. | corrected | Common AI test creates pending knockback, executes Reset→Spawn, and requires the flag to remain set before continuing combat; focused `game_enemy` 1/1 passes. | Portable vector ownership frees native-leaked Spawn waypoint nodes; null player/BSP/object/manager guards remain safety differences. | Removed Spawn's invented pending-clear. Reset/Spawn void prototypes, replacement plates/EOL and tags saved/read back; token `1796327011793:ea8bef9d:12925`, no pending changes. |

Systemic sweep: all writes to native `+0x7f4` in Reset/Spawn were checked in the complete listings;
no hidden clear exists. Portable pending writes remain at Damage, attack completion, and initial
zero-initialization only. This finding is independent of D2-B001 and is not assigned a human symptom.


### P12-D direct base sound-stop sweep

| Entry | Native address / symbol / variant | Portable symbol and file | Scoped native behavior and branches | Disposition | Native-derived test / real-frame scenario | Safety difference or remaining hypothesis | Fix / evidence / Ghidra readback |
|---|---|---|---|---|---|---|---|
| P12-D01 | Direct `bl VisUnit_StopSound`: `0x00072d3c` Reset, `0x00073170` Spawn, `0x00074078` StopMotion, `0x00075890` SetNavigationEnabled, `0x00074ce8` BeginAttack, `0x0007530c` Damage, `0x00075670` Die, `0x000746f0` UpdateIdle, `0x000738b4` Update; virtual hook `0x00072304` | Nine calls in `src/game/Enemy.cpp`; `Enemy::StopSound` | Every internal common-Enemy call bypasses the Enemy virtual override and invokes VisUnit directly. The virtual hook remains available to actual virtual callers. | corrected | Probe override proves an explicit virtual call increments once; all common spawn/update/attack/damage/death/reset/navigation/stop paths then retain zero override calls. Focused `game_enemy` 1/1 passes. | Concrete overrides themselves remain P13–P15; this correction establishes common callers, not their extra-sound internals. | Qualified exactly nine sites; no production virtual hook removal. Nine EOLs, hook plate, seven void/bool prototypes and all tags saved/read back; token `1796327246326:ea8bef9d:13022`, no pending changes. |

Systemic sweep found nine unqualified portable calls and nine corresponding native direct branches;
the already qualified body of `Enemy::StopSound` was not rewritten. No common internal virtual
StopSound call remains. No additional human symptom is inferred from this audio-lifetime correction.


### P12-E blood update/commit ordering and configuration gate

| Entry | Native address / symbol / variant | Portable symbol and file | Scoped native behavior and branches | Disposition | Native-derived test / real-frame scenario | Safety difference or remaining hypothesis | Fix / evidence / Ghidra readback |
|---|---|---|---|---|---|---|---|
| P12-E01 | `EnemyBloodSplat_Update` `0x0005436c`–`0x0005443b`; `EnemyBloodSplat_BlendLightmap` `0x0005443c`–`0x0005463b`; caller `Enemy_Update` `0x0007388c`–`0x00073dd7` | `Enemy::BloodSplat::Update/BlendLightmap`, `Enemy::Update`, `src/game/Enemy.cpp` | Update does movement/damping/life only. At life 1, Blend draws U,V,selection in that order; <=500 flips, <=555 selects B. Update runs before attack/wait/hit decrements; Blend runs after them and only when manager+0x2d4 is nonzero. | corrected | New `blood vibration gate`: disabled eight-update sequence reaches life 1 with zero post-hit draws; enabled sequence consumes exactly three final draws. Focused `game_enemy` 1/1 passes; real map combat remains in the suite. | Portable null manager/BSP guards remain. Native manager default is 1; equivalence of every initial/config-loading path to the host configuration default remains for P16, not guessed here. | Split the native Blend body out of Update, moved it after counters, and added the gate. Typed/prototyped both native bodies and Enemy_Update; plates/EOL saved/read back. |
| P12-E02 | `MyGameUnitMgr_Ctor` store `0x0003fd50`; setter `0x000713c8`–`0x000713ff`; getter `0x00071400`–`0x0007143b`; restore `0x0002bfc8` | `MyGameUnitMgr::IsVibrationEnabled`, `src/game/MyGameUnitMgr.cpp`; `GameEngine::SetVibrationEnabled` | Manager+0x2d4 is vibrationEnabled, default 1, restored from Scene+0x2c. Native setter performs no vibration call; Enemy_Update shares the field. Portable reads the synchronized engine configuration at the native decision point. | corrected / scoped host mapping | Directed test toggles the real GameEngine setter and observes native-required RNG suppression/resumption. | Native Scene+0x2c/default-config derivation belongs to P16/P18; no new native vibration event is invented. | Added `nVibrationEnabled:int` at MyGameUnitMgr+0x2d4; completed 116-byte EnemyBloodSplatLayout with Texture/Resource/RandomGenerator/Vec3/Matrix4 fields. Setter/getter/restore comments and tags read back. |

Final blood-batch token is `1796327757304:ea8bef9d:13217`, no pending changes. A retype initially
left the two Resource fields unnamed; an explicit offset/name correction fixed and re-read both before
the recorded save. The complete update jump table at `0x00073bd4` was also read: entries 0..5 and 15
select their handlers; 6..14 and negative/out-of-range states take the default path.


### P12-F hidden-player perception, route control, and real map 1004

| Entry | Native address / symbol / variant | Portable symbol and file | Scoped native behavior and branches | Disposition | Native-derived test / real-frame scenario | Safety difference or remaining hypothesis | Fix / evidence / Ghidra readback |
|---|---|---|---|---|---|---|---|
| P12-F01 | `Enemy_UpdatePerception` `0x00074300`–`0x0007463f`; `Player_IsHiddenOrFPS` `0x00038010`; `GameSI_IsPlayerHidden` `0x000687d0` | `Enemy::UpdatePerception`, `Player::IsHiddenOrFPS`, command 137 | Healing clears latch; existing latch returns true before state/hidden test; new acquisition rejects hidden/FPS, then range/darkness/facing/BSP checks follow. Command 137 directly returns hidden OR FPS. | matches | Existing synthetic perception plus new real ep1004 hidden/nonhidden task polarity. No source change. | Original latch-before-hidden quirk must remain; it can still matter if the human scenario acquires before hiding. | Native prototypes, replacement plates/EOL, tags saved/read back. D2-B003 bookmark at `0x74300` read back with capture plan. |
| P12-F02 | `Enemy_UpdateChase` `0x00074784`–`0x00074a63`; `Enemy_UpdateAlert` `0x00074a68`–`0x00074bc7`; `Enemy_SelectAttack` `0x00074bc8`–`0x00074ccb` | `Enemy::UpdateChase/UpdateAlert/SelectAttack`, `src/game/Enemy.cpp` | MoveToTarget/FollowPlayer/ordinary chase ordering, alert wait/waypoint order, attack -1/0/1 results and signed bounds match. | matches | New map-1004 test compares first move target to command-192 resource argument words and checks hidden task 7 running/task 9 enabled; unhiding suspends route. | Null player/BSP guards and SelectAttack's safe fallback remain host differences for invalid contexts. | No source change. Native prototypes/plates/tags read back. |
| P12-F03 | `PlayerStateSet_CHide_Update` `0x00036670`–`0x00036733`; `ControlMap_IsActionClicked` `0x00053dc0`–`0x00053ecf`; HideTrigger `0x00054ad8` | `CHide::Update`, `ControlMap::ActionClick`, `test_game_triggers.cpp`, `test_game_enemy.cpp` | Action 5/7 click exits Hide; direction actions drive first-person view; disabled global/action gates reject. Native ControlMap layout is 0x68 bytes with disabled, input, action-disabled[8], configured[8], primary[8]. | input path matches; later defects corrected in P12-H01/H02 | Real map-1004 tests cover control re-enable, cupboard entry, view turn, soft-right exit and route polarity. | This row initially missed the later-confirmed EnterHide dialog latch and absolute navigation-bound divergences. D2-B004's separate portable operability correction is recorded in P12-K01; D2-B005 has the host guard in P12-J and awaits live re-entry retest. | Replaced test-only ExitHide shortcut. CHide plate and typed ControlMap read back; see P12-H for resolved human confirmation and corrected EnterHide stores. |

Actual resource evidence is `Tools/outdir/day2/ep1004.sst`: unit 1/type 1 is spawned by command
180; function 7 uses command 192 for four targets; function 9 cancels that scripted route for a
nonhidden player. The temporary managed decompiler and text output live only in the ignored build
tree. No preserved executable was run. Ghidra final token for this batch is
`1796329524014:ea8bef9d:13329`, no pending changes.


### P12-G combat bodies and death/reward ordering

| Entry | Native address / symbol / variant | Portable symbol and file | Scoped native behavior and branches | Disposition | Native-derived test / real-frame scenario | Safety difference or remaining hypothesis | Fix / evidence / Ghidra readback |
|---|---|---|---|---|---|---|---|
| P12-G01 | TestAttackHit `0x74dc8`–`0x74f63`; UpdateAttack `0x74f64`–`0x7507b`; ReceivePlayerAttack `0x7507c`–`0x7510f`; Hurt/Knockback `0x75110`/`0x75200`; UpdateDeath `0x7570c`–`0x757ff` | Common methods in `src/game/Enemy.cpp` | Inclusive attack window, forward-point AABB, one hit latch, virtual damage calls, wrapping 16-bit state time, cooldown install, hurt>5/knockback>4 motion clears, death countdown only on animation completion and exact-zero terminal state match. | matches | Existing common attack/damage/death tests and real combat frames; no source change. | Native null/index accesses remain guarded in portable code; valid behavior is unchanged. | Raw listings classified; all six detailed combat plates saved/read back at token `1796368596202:8c9230fc:38`, no pending changes. |
| P12-G02 | Common `Enemy_Die` `0x7561c`–`0x7570b`; `Sam_Die` `0x143f0`–`0x14477`; `Lord_Die` `0x1d974`–`0x1d9f7`; `BullyDay3_Die` `0x8ed8c`–`0x8ee0f` | `Player::NotifyEnemyKilled`, `Enemy::Die`, `Sam::Die`, `Lord::Die`, `BullyDay3::Die` | Common/Sam increment kills before death setup but call AddGunExperience after it. Lord/BullyDay3 have no reward call. Common clears spawn active last. | corrected | Focused `game_player` and `game_enemy` 2/2 pass, including common/Sam rewards, Lord/Bully lifecycle and kill-counter overflow. | Final state tests do not independently timestamp audio/tutorial calls; native call order is established directly from instructions. The former P13 guard/animation residuals were corrected at P13-D308 after re-reading +0x50/+0x68. | Split kill notification from reward and placed only native reward calls. Four plates/two EOLs/tags saved/read back; token `1796332639540:ea8bef9d:13342`, no pending changes. |

P13 subsequently corrected this residual's field interpretation: native Die has no reentry guard and
writes zero to collisionEnabled at `+0x50`, not animation at `+0x68`. Portable had both the guard and
wrong field write. P13-D308 removes the guard, disables collision and preserves the animation pointer;
the native-derived repeated-death regression passes.


### P12-H map-1004 blocker corrections and unresolved follow-ups

| Entry | Native address / symbol / variant | Portable symbol and file | Scoped native behavior and branches | Disposition | Native-derived test / real-frame scenario | Safety difference or remaining hypothesis | Fix / evidence / Ghidra readback |
|---|---|---|---|---|---|---|---|
| P12-H01 | `Creature_NavigateTo` `0x00076c94`–`0x00077817`; nearest-node bounds `0x00076fe8`–`0x00077088` | `Creature::NavigateTo`, `src/soft3d/Units.cpp` | Overwrite copied nearest-node X/Z minima/maxima with absolute `-0x11999/+0x11999`; do not expand existing actor bounds. | corrected; D2-B003 resolved | Real map 1004 selects nodes 1→0; directed path positions and velocity match the native harness, Bully reaches the grounded second target and despawns. Maintainer confirms the subsequent exit prompt. | The Unicorn route harness is diagnostic, not complete native game emulation. No whole-route original audiovisual capture is claimed. | Replaced relative expansion with native absolute stores. Corrected plate/EOLs saved/read back at token `1796368256037:8c9230fc:31`. |
| P12-H02 | `HideTrigger_EnterHide` `0x00054de8`–`0x00054e93`; `IsPromptActive` `0x0005481c`; `CHide_Update` `0x00036670`–`0x00036733`; `GameUI_CloseDialog` `0x0005ded4` | `HideTrigger::EnterHide/Update`, `src/game/Triggers.cpp` | EnterHide clears dialogActive `+0x74`, not promptActive `+0x70`; hidden/disabled update clears the latter later. Close preserves result 0. CHide action-5/7 return and state-machine delivery match. | corrected; D2-B002 resolved | Live trace reaches CHide with the accepted click. Trigger/player/enemy focused tests pass; both real-route variants exit from an actually overlapping position, remain unhidden, and complete two further entry/exit cycles. Maintainer confirms exit now works. | The old Ghidra plate and docs reversed the two stores. The new visual and assertion reports are not attributed to this correction without evidence. | Replacement plates/EOLs and resolved bookmark saved/read back. Latest bookmark token `1796367809775:8c9230fc:9`, no pending changes. |
| P12-K01 | `CameraController_SetFirstPersonMode` `0x0007c5c0`; `UpdateFirstPerson` `0x0007e2f0`–`0x0007e6c4`; `ClipCamera` `0x0007fad4`–`0x00080394`; `CHide_Exit` `0x0003659c`–`0x0003666c`; `FixedMat4_LookAt` `0x0012116c` | Native first-person camera and Player CameraSpot path in `CameraController.cpp`, `PlayerStates.cpp`, `Scene.cpp` | Native map-1004 +Z/no-input execution still establishes view Z `9350733,9350732,9350731,9350730,9350729,9350729`, zero separation, zero orientation and zero axes. Exit does not restore axes. Portable deliberately uses the previous-pose delta so the playable route does not enter this state. | intentional portable operability difference; D2-B004 code-corrected | Real map-1004 test requires nonzero separation, rotating hidden view, and nonzero X/Z model extent immediately after exit. Replay frames 8890/8891 and 13920/13921 show Ken without a movement key. Map-5001 covers FPS movement. | The Unicorn differential is native evidence, not proof of retail audiovisual acceptability. Human retest remains pending. No zero-camera reset, collision bypass, input mask change or extra RNG draw is used. | Portable stabilizes previousPosition/previousTarget at setup and rotates their delta. Native plate distinguishes native collapse from the portable correction and is saved/read back. |
| P12-K02 | `Player_SetRight/SetUp/SetForward` `0x00038180`/`0x000381bc`/`0x000381f8`; `VisUnit_SetDirection` `0x000d98c0`–`0x000d9c4c` | Player CameraSpot setters in `src/game/Player.cpp`; `SceneCameraSpot` forwarding; `VisUnit::SetDirection` in `src/soft3d/Units.cpp`; `Object::RestoreAxes` and length accessors | Player setters copy only object-zero axis vectors and retain stored lengths. SetDirection preserves axes for near-zero input; otherwise it scales normalized forward/right/up by prior stored Z/X/Y lengths, copies results without recomputing lengths, then updates primary and shadow transforms. | corrected | Player API test uses retained lengths 2/1/3 across zero vector writes, then expects scaled axes `(2,0,0)`, `(0,1,0)`, `(0,0,3)` after a +Z direction. Real-map idle-hide confirms retained unit lengths and immediate nonzero bounds after the camera stabilization. `game_player`, `soft3d_unit`, `game_camera`, `game_scene`, and `game_enemy` pass. | Existing null guards remain portable safety behavior. `enemySpot` uses DummySpot fields, not object lengths; no sibling change. | Replaced wrapper recompute calls and lost direction scaling with copy-only RestoreAxes; routed SceneCameraSpot through CameraSpot setters with its non-camera fallback. Plates saved/read back in the P12-K batch. |

Systemic sweep for H02 covered every portable `dialogActive` and `promptActive` store in the
trigger implementations. HideTrigger's accepted-entry path was the only one that left its own
accepted dialog latched; the existing pickup/door/act completion paths clear theirs. No second
production hide-entry helper exists. D2-B005 was independently isolated to environment-audio voice
failure and is recorded in P12-J.

### P12-I pool placement, spawn reuse, and common helper completion

| Entry | Native address / symbol / variant | Portable symbol and file | Scoped native behavior and branches | Disposition | Native-derived test / real-frame scenario | Safety difference or remaining hypothesis | Fix / evidence / Ghidra readback |
|---|---|---|---|---|---|---|---|
| P12-I01 | `MyGameUnitMgr_AddEnemy` `0x000454a4`–`0x00045c6b`; extra probe `0x000457bc`–`0x000458a8` | `MyGameUnitMgr::AddEnemy`, `src/game/MyGameUnitMgr.cpp` | Failed initial placement probes requested X-0x40000 with Z unchanged before the nested X/Z search; successful probe updates the requested-position output. | corrected | Pool, command, real-map spawn and route tests pass. | Null/BSP/type guards remain host safety boundaries. | Added the omitted native pre-probe. Plate/EOL saved/read back at token `1796368256037:8c9230fc:31`. |
| P12-I02 | `MyGameUnitMgr_SpawnMapEnemies` `0x00047470`–`0x00047983`; call `0x000476cc`, lookup `0x000476d0`–`0x000476dc` | `MyGameUnitMgr::SpawnMapEnemies` | Drop AddEnemy's return; immediately look up the requested ID and configure any nonnull existing unit. Decrement next ID under the nonnull guard. | corrected | Exhausted type-0 pool test proves an existing unit receives the record link and waypoint without increasing bucket count. | Native invalid accesses remain guarded where portable inputs can be null. | Removed the invented early skip on false. Plate/EOL saved/read back in the same batch. |
| P12-I03 | `Enemy_UpdateWaitTimer` `0x00074204`–`0x000742ff`; `UpdateAlertDelay` `0x00074090`–`0x00074203`; division `0x00074264`/`0x00074118` | Both timer methods, `src/game/Enemy.cpp` | Delay loads are unsigned 16-bit; remainder and delay+remainder are truncated to 16 bits. Exact-zero completion branches match. | corrected; zero-divisor outcome UNVERIFIED | With delay `0x8001` and seed `0x12345678`, both methods produce remainder 13289 and wait sum `0xb3ea`; focused enemy test passes. | Portable zero/null guards remain deliberate safety behavior. Native imported signed-division zero outcome requires a Symbian runtime capture, not an invented guard result. | Replaced signed promotion with `uint16_t` conversion. Systemic sweep found exactly these two delay reads. Plates/EOLs and zero-divisor bookmarks saved/read back. |
| P12-I04 | `Enemy_HasLoopingSound` `0x000720b0`–`0x000720e3`; caller `0x00073fa8`–`0x00073fc8` | `Enemy::BeginChase` | Test `soundVoice != -1`; only a same-type unit already in chase state 2 suppresses the new looping sound. | matches | Existing common/variant sound tests and real-map route; no source change. | Invalid manager/unit guards remain host differences. | Native helper/caller plates saved/read back. |
| P12-I05 | `Enemy_EnsureSpawnRecord` `0x00075b5c`–`0x00075be7`; append `0x00047aa0`–`0x00047caf`; record/group ctors `0x000497bc`/`0x00049754` | `Enemy::EnsureSpawnRecord`, `MyGameUnitMgr::CreateEnemySpawnRecord`, `GameData::AddEnemySpawnRecord` | Native writes type, unit ID, zero waypoint count and null pointer; append uses 32×0x24 records in a 0x484 group. It does not initialize appended active/position/direction and has no capacity checks. | intentional portable safety difference; appended active UNVERIFIED | Existing persist/map-spawn and pool-reuse tests cover valid paths. | Portable deterministic defaults and null/capacity guards avoid native uninitialized/out-of-bounds behavior. Native appended-active value needs allocator/runtime evidence; do not infer it from `active=-1` defaults. | Native plates and unresolved bookmark saved/read back. Prisoner boundary limitation separately bookmarked at `0x149f8`; body still ends at `0x149f7`. |

The pool sweep covered script creation, map-info spawning, StayBox creation, and exhausted-pool reuse.
All spawn paths converge on `AddEnemy`; no second portable placement loop needs the extra probe.
The active-field uncertainty is deliberately excluded from claims that map persistence is fully
native-equivalent.


### P12 fresh validation and coverage limits

- Default, STDIO, host-math, WAR, and full-application ASan/UBSan: **44/44 tests pass in each
  variant**. SDL-independent core: **37/37**. The sanitizer run includes the real map-1004 routes,
  idle-hide stabilization, repeated entry/exit, pool exhaustion, resource retirement, and application
  tests; its final output contains no sanitizer error reports.
- The unrestricted English-layout run passed 26 tests and failed 18 on their bundled Chinese-archive
  dependencies. Exactly those 18 were excluded after inspection; the remaining **26/26 applicable
  tests pass**. No matching English archive exists, so this is not English real-resource validation.
- Python validation passes **6/6 SOJ conversion** and **8/8 S3DTEX** tests.
- D2-B004 is code-corrected by the portable first-person stabilization; the exact native lookup-table
  sequence remains evidence for the explicit operability difference rather than retained portable
  behavior. D2-B005 is code-corrected with maintainer re-entry retest pending. Imported division and
  appended-active uncertainty remain open. This is not whole-game or bug-for-bug parity. Temporary
  variant directories and diagnostic logs created for this validation were removed after recording
  the results; the pre-existing default/sanitizer builds and audit harness remain.


### P12-J failed environment-voice allocation and host array safety

| Entry | Native address / symbol / variant | Portable symbol and file | Scoped native behavior and branches | Disposition | Native-derived test / real-frame scenario | Safety difference or remaining hypothesis | Fix / evidence / Ghidra readback |
|---|---|---|---|---|---|---|---|
| P12-J01 | `AudioManager_PlaySoundData` `0x00113b84`–`0x00113c67`; scene query `0x0002e298`–`0x0002e2d0`; `IsAudioVoiceFinished` `0x000a5e78`–`0x000a5eb7` | `Scene::UpdateEnvironmentAudio`, `src/game/Scene.cpp`; `AudioManager`/`s3dAudioDevice` | PlaySound returns -1 for zero effects volume, null data, or exhausted voices 1–15. Native scene stores -1 and queries any nonzero voice. The device helper reads `this+0x154+(voice<<2)` without sign/range checks, so -1 reads outside the finished array. | intentional portable safety difference; D2-B005 code-corrected | ASan stack identifies Scene→AudioManager→AudioDevice and the 16-element array assertion. Production test starts environment audio, stops voices, forces zero-volume allocation failure, and advances through the following scheduling/query cycle. Default and ASan/UBSan focused tests pass. | Native does not define a meaningful result for its invalid read. Portable queries only `voice>0`, retains -1, and does not invent a native completion value. Maintainer re-entry retest is pending. | Minimal callsite guard; no lower-level audio change. Native plates/EOL and updated D2-B005 bookmark saved/read back at token `1796370969633:8c9230fc:45`. |

Systemic sweep covered every `IsVoiceFinished` caller. The manager's instance-retirement path already
excludes voice -1; music uses fixed voice 0; allocation scans only 1–15. The environment channel was
the sole invalid-failure consumer, so no sibling guard was added.

## P13 Maid and Bully families (session 13)

Audited source baseline: `a83972224`, plus the corrections below. Native bodies were re-derived from
ARM instructions before consulting the existing Maid/Bully notes. The vtable sweep compares every
slot through `0xc4` against common `Enemy` for all seven classes; the listed differences are complete,
including destructors and the formerly mislabeled Day5 indexed override. All addresses below are the
current corrected Ghidra/native offsets.

### Maid, Maid2, Maid3, and Bully

| Entry | Native address / symbol / variant | Portable symbol and file | Scoped native behavior and branches | Disposition | Native-derived test / real-frame scenario | Safety difference or remaining hypothesis | Fix / evidence / Ghidra readback |
|---|---|---|---|---|---|---|---|
| P13-M01 | Maid ctor `0x5116c`/`0x5138c`; InitializeAnimations `0x515ac`–`0x516ef`; InitializeSounds `0x516f0`–`0x51803`; dtor `0x526dc` | `Maid`, `src/game/MaidBully.cpp/.hpp` | Type 0/configuration stores match; animation IDs 87–92 use cache 2; sounds are reserved slot 0 plus 33–37. Both constructor bodies are true equivalents; destruction adds no owned variant resource. | matches | `stage 10 types and resources` checks every real resource pointer and all eight pool slots; real engine frames. | Checked host getters/RAII replace native invalid access/manual lifetime only. | No correction or native rename needed. |
| P13-M02 | Maid2 ctor `0x51a28`–`0x51c43`; InitializeAnimations `0x51c48`–`0x51d97`; InitializeSounds `0x51d98`–`0x51eab`; dtor `0x5278c` | `Maid2`, same files | Type 7/configuration match; animation IDs 130–135 and reserved sound 0 plus 71–75. No other virtual difference from common Enemy through slot `0xc4`. | matches | Same real-resource identity checks and day preparation; subsequent frames. | Same host guards only. | No correction. |
| P13-M03 | Maid3 ctor `0x520dc`–`0x52303`; InitializeAnimations `0x52308`–`0x52457`; InitializeSounds `0x52458`–`0x5256b`; dtor `0x5283c` | `Maid3`, same files | Type 9/configuration and reward 2 at `+0x838`; animation IDs 184–189 and reserved sound 0 plus 77–81. | matches | Real pointers, constructor defaults, and `Maid3 and Bully attacks` reward path. | Same host guards only. | No correction. |
| P13-M04 | `Maid3_Spawn` `0x52570`–`0x52643` | `Maid3::Spawn` | Common spawn, chaseSpeed=`0x1999`, exactly one RNG draw, signed remainder `%0x199a`, then wrapping 32-bit add. | matches | Seed/range and repeated-spawn coverage; no extra draw. | Null manager fallback is portable-only; valid native calls have a manager. | No correction. |
| P13-M05 | `Maid3_UpdateDeath` `0x52644`–`0x526db` | `Maid3::UpdateDeath` | Common death first; finished animation subtracts `0x1999` from Y and clears physics bit 2; exact countdown zero calls manager removal. | matches | Finished/countdown/removal path in `Maid3 and Bully attacks`. | Null manager guard retained. | No correction. |
| P13-B01 | Bully ctor duplicate `0x81884`, ctor `0x81ac8`–`0x81d07`; InitializeAnimations `0x81d0c`; InitializeSounds `0x81e50`; dtor `0x8237c` | `Bully`, same files | Type 1/configuration, second window words 23/25 at `+0x83c/+0x840`, nonpositional audio, animation IDs 93–98 and sounds 0/39–43. The constructor duplicate has the same stores. | matches | Constructor defaults and complete real resource tables. | Native allocation/lifetime replaced by host ownership. | No correction. |
| P13-B02 | `Bully_TestAttackHit` `0x81f68`–`0x8237b` | `Bully::TestAttackHit` | Inclusive 11–14 and 23–25 windows; entering 23 clears hit latch. Bounds use position/forward endpoint, half local Y height, half X width along object X, plus fixedOne only for Bully. | matches | Both hits and intervening frames in `Maid3 and Bully attacks`; common volume helper used by Day3/Day5 sibling sweep. | Null player/object guards do not alter valid hits. | No correction. |

### FatMaid

| Entry | Native address / symbol / variant | Portable symbol and file | Scoped native behavior and branches | Disposition | Native-derived test / real-frame scenario | Safety difference or remaining hypothesis | Fix / evidence / Ghidra readback |
|---|---|---|---|---|---|---|---|
| P13-F01 | Ctor `0x91c84`–`0x91f0b`; dtor `0x91fd4`; LoadResources `0x92454`–`0x92567`; Spawn `0x9256c`–`0x925af`; both resource initializers `0x92164`/`0x9230c` | `FatMaid` construction/resource/spawn | Type 6/configuration, projectile range `0x140000`, independent `ow_shuiguo_a` Object, transform 0/cache 2/no lighting; Spawn clears only throwCooldown and projectileState. Common IDs 122–125/128/129, throw 126, projectile 127; sounds 0/64–68 plus 69. | intentional portable safety difference | Every real pointer plus projectile creation and repeated spawn state. | Portable value-initializes native uninitialized fields, uses unique_ptr, checks resources; valid native outcomes match. | No valid-input correction. |
| P13-F02 | Update `0x92c0c`–`0x92ce7`; PostUpdate `0x92ce8`–`0x92d2f`; SubmitRenderables `0x92d30`–`0x92d7f` | Same methods | Dead/paused early paths, perception/state-6 throw before common update, active projectile update afterward; post-update stores actual Object animation result; queue 3 only while active. | matches | `FatMaid projectile` movement/ending and real engine frames. | Null guards remain host safety. | No correction. |
| P13-F03 | `FatMaid_UpdateChase` `0x925b0`–`0x92923`; decisive `0x9260c`/`0x9268c` | `FatMaid::UpdateChase` | Only `stopped` stops motion. MoveTarget precedes stayBoxOutside test; attachment alone does not stop. Throw range/trace, strict `remainder>400`, cooldown arithmetic and navigation order match after correction. | corrected | Attached-but-not-stopped chase remains in state 2 and decrements cooldown 1→0; old code incorrectly stopped. | Null player/BSP/manager guards remain. | Removed invented `stayBoxAttached` OR. Replacement plate/EOL/tag saved/read back at P13 token below. |
| P13-F04 | `FatMaid_UpdateThrow` `0x9292c`–`0x92c0b`; `FatMaid_CanThrowProjectile` `0x92d80`–`0x92f4b` | Same methods | Track player through elapsed<=16, increment, release exactly 22; projectile start uses -Z*0x23333 +Y*0x1cccc +X*one; horizontal normalized velocity*0x2cccc. Range is [hitDistance*1.5,0x140000] with clear trace. | matches | Real throw start/release, velocity and eligibility tests. | Null object/player/BSP guards are deliberate host behavior. | No correction. |
| P13-F05 | `FatMaid_UpdateProjectile` `0x92f4c`–`0x9349f`; owner tests `0x93350`/`0x9341c` | `FatMaid::UpdateProjectile` | Move/damp before collision; player power 15 then restore 25; BSP random order U,V,texture and thresholds <=500/<=555; bucket 0 excludes owner, bucket 2 does not; ending waits for animation result 1. | corrected | Same projectile is ignored in bucket 0 but terminates in bucket 2; player damage/15 and ordinary ending also pass. | Native unchecked unit-result writes are capped by portable manager; no valid-list result changed. | Corrected bucket-2 self exclusion. Plate/two EOLs/tag saved/read back. |
| P13-F06 | ReceivePlayerAttack `0x934a4`–`0x934c3`; Damage `0x934c4`–`0x934e3` | Same methods | Receive always returns false; Damage has no effects for every amount. | original no-op | Real attack attempt preserves health and returns false. | None. | Bodies remain empty; no invented damage fallback. |

### BullyDay3

| Entry | Native address / symbol / variant | Portable symbol and file | Scoped native behavior and branches | Disposition | Native-derived test / real-frame scenario | Safety difference or remaining hypothesis | Fix / evidence / Ghidra readback |
|---|---|---|---|---|---|---|---|
| P13-D301 | Ctor duplicate `0x8b53c`, ctor `0x8b7c4`–`0x8ba47`; resource initializers `0x8bca0`/`0x8bff4`; Spawn `0x8c37c`–`0x8c6f3`; dtor `0x8bb10` | `BullyDay3` setup | Type 2/configuration, cache 3/nonpositional audio, second windows 23/25 and alternate 10/14. Spawn loads r_bully_a/dj_bully_b, fake shadow radius 2, player QTE resources and oszv_anjian_a intensity/bounces. Extra animations 99–109 and sounds 119–127 match native field order. | intentional portable safety difference | `stage 10 types and resources` checks every real pointer; Spawn/QTE paths execute through real engine objects. | Portable initializes native-indeterminate fields and owns QTE/shadow objects; native allocation leaks/null accesses are not reproduced. | No valid-spawn correction; true constructor duplicates retained in native inventory. |
| P13-D302 | Update `0x8c700`–`0x8c853`; Submit `0x8ecb0`; PostUpdate `0x8ed24`; QueryUnitCollision `0x8c2bc`; SetNavigationEnabled `0x8ee10` | Same methods | Dead/paused ordering, per-frame knockbackChance 700/1000, state 6/7 pre-pass before common update, QTE object only in state 7/phase 1. Player collision excluded only charge phase 1; state<=14 navigation calls direct Creature. | intentional portable safety difference | Day3 encounter transitions and real frames. | Portable player-null and 64-entry result guards avoid native invalid accesses; valid results match. | No correction. |
| P13-D303 | UpdateIdle `0x8c854`–`0x8cb8f`; UpdateChase `0x8cb94`–`0x8cbff` | Same methods | Mode-1 `SelectAttack>0` precheck precedes RNG and calls BeginAttack; thresholds 6500/4500/1000 or 3000/0/0; chase decrements 16-bit stateTime and stops at <=0. | corrected | Seed 908 gives first draw/selection 3003 with a valid attack; native result is attack state 3, not charge state 6. Charge recovery/delay boundaries also pass. | Null manager fallback is portable-only; no RNG draw added to mode 0. | Added only the mode-1 precheck. Plate/EOL/tag saved/read back. |
| P13-D304 | BeginAttack `0x8cc00`–`0x8cdcf`; TestAttackHit `0x8cdd4`–`0x8d22f` | Same methods | Random%10000<5001 selects ordinary 20 ATK/slot 3 or alternate 25 ATK/extra 99. Ordinary uses 11–14 and 23–25; alternate uses only 10–14; native volume/latch calls match. | matches | Both attack kinds and both ordinary windows in `BullyDay3 encounter`. | Same valid-hit guards as Bully. | No correction. |
| P13-D305 | ReceivePlayerAttack `0x8d230`–`0x8d863`; RNG branch `0x8d6d4`–`0x8d770`; QTE entry `0x8d3a0`/`0x8d4bc` | `BullyDay3::ReceivePlayerAttack/BeginQte` | Damage/blood/hit setup precede QTE tests. Knockback is remainder<=chance; hurt is remainder>chance. Both QTE entries select extra animation 5, not phase-1 slot 6. | corrected | Second-draw remainders 699/700 select knockback and 701 selects hurt at chance 700; both entry paths identify real extra animation 5. | Player/resource null guards remain; health subtraction already wraps from P11. | Corrected branch polarity/boundary and initial QTE slot. Replacement plate/three EOLs/tag saved/read back. |
| P13-D306 | `BullyDay3_UpdateCharge` `0x8d86c`–`0x8e083` | `BullyDay3::UpdateCharge` | Four phases, target tracing/normal adjustment, forward acceleration, expanded next bounds, player Hurt2, impact/recovery sounds and mode-specific speed/timers match native order. | matches | Windup, ground impact, recovery and return to idle through real animation state. | Null BSP/player/camera guards remain host boundaries. | No correction. |
| P13-D307 | `BullyDay3_UpdateQte` `0x8e084`–`0x8ecaf` | `BullyDay3::UpdateQte` | Phases 0–7 preserve timers, proximity expansion, fades, player relocation/actions, camera mode/freeze/warmup and health/mode/death outcomes. Two successes are required; phase 5/6 latch outcome before completion. | matches | Full success, failure and direct terminal paths with real player QTE input; subsequent frames in integration. | Null guards and typed resource casts are host safety; no unresolved phase remains. | Initial-entry slot correction is scoped in D305; the phase machine itself needed no change. |
| P13-D308 | `BullyDay3_Die` `0x8ed8c`–`0x8ee0f`; store `0x8edf8` | `BullyDay3::Die` | No dying/removed guard. Every call increments kill count, stops sound, sets render mode 1/stateTime 0, clears collisionEnabled at `+0x50`, enters state 16. Animation at `+0x68` and spawn link are retained; no gun reward call. | corrected | Direct terminal path retains extra animation 5, disables collision, then a repeated Die intentionally increments kills from 1 to 2. | Null player/object guards remain; native reentry quirk is deliberately not fixed. | Removed invented guard and replaced wrong animation clear with collision disable. Plate/EOL/tag saved/read back; supersedes P12 residual. |

### BullyDay5 and owned saw

| Entry | Native address / symbol / variant | Portable symbol and file | Scoped native behavior and branches | Disposition | Native-derived test / real-frame scenario | Safety difference or remaining hypothesis | Fix / evidence / Ghidra readback |
|---|---|---|---|---|---|---|---|
| P13-D501 | Ctor duplicate `0x22d34`, ctor `0x230e4`–`0x2348f`; dtor `0x23558`; LoadResources `0x236e8`–`0x237a3`; initializers `0x237a8`/`0x239bc`; Spawn `0x23d8c`–`0x23f07` | `BullyDay5`, `BullySaw` | Type 13/configuration/reward 30, cache 3, owned ElectricSaw; common IDs 213/214/214/216/217/218, extras 219/220/222/221 and native sound order; saw IDs 223,224,224,225–232. Spawn resets charge/slam timer but deliberately not sawState/throwPhase. Native stores owner at saw+`0xbc`; all Day5/ElectricSaw bodies contain no read of that field. | intentional portable safety difference | Complete real resource identity, spawn/saw state and native day frames. | Portable owns objects and initializes native-indeterminate state. Native ctor does not initialize slamCooldown; portable 220 before first Spawn is deterministic only. Dead native back-link has no behavioral consumer and no invented portable API. | No valid-spawn correction. Corrected the old doc's constructor-initialization claim. |
| P13-D502 | Update `0x23f0c`–`0x240b3`; PostUpdate `0x246c8`; Submit `0x247e4`; QueryUnitCollision `0x23ccc`; SetNavigationEnabled `0x25e64`; SetAnimation `0x247a8` | Same methods | Update dispatches states 6/7/8/9 through native jump table before common update, then thrown saw/position/direction/saw update. Saw is always submitted/post-updated. Player collision is excluded in charge phase 2. Pointer SetAnimation only forwards to Enemy. | intentional portable safety difference | State transitions and real frames, including repeated Spawn. | Null/index/result-cap guards remain explicit safety behavior. | No correction to these overrides. |
| P13-D503 | `0x24710`–`0x247a7`, vtable slot `0xc4`; native call `0x24740`, saw call `0x2479c` | `BullyDay5::SetAnimationByIndex` | Common indexed update first, then saw's indexed resource at saw+`0x90+index*4` only when sawState==2. This is not the pointer-based body at `0x247a8` and not a true duplicate. | corrected | Direct index 4 changes both enemy/saw; sawState 0 changes enemy only. Receive/attack callers inherit the same fan-out. | Native unchecked index is bounded by portable helpers; no valid index result changes. | Added missing override. Native false duplicate renamed/prototyped/plated/two EOLs/tagged and saved/read back. |
| P13-D504 | UpdateIdle `0x240b4`–`0x244e3`; UpdateChase `0x244e8`–`0x246c3` | Same methods | Receive/saw-missing/SelectAttack/stateTime order; one random draw before throw choice; idle thresholds 8000 ordinary/6500 hurt4, chase 8500; slam cooldown/range/gates and delay `%8+8` match signed branches. | matches | Throw/idle/chase selections and delayed pickup through encounter tests. | Null player/manager fallbacks only. | No correction. |
| P13-D505 | ReceivePlayerAttack `0x24838`–`0x24b07`; TestAttackHit `0x25af0`–`0x25e63` | Same methods | Fatal damage ends throw fast before common Die/reward. Nonfatal blood/cooldown/sound precede early charge/slam rejection; other hits enter hurt with pending knockback and wrapped velocity. Attack volume uses one inclusive ordinary window with no width bonus. | matches | Pickup-interruption and fatal reward paths use real player attacks; TestAttackHit uses the Bully-derived sibling helper. | Null guards remain; health arithmetic wraps from P11. | No correction. |
| P13-D506 | `BullyDay5_UpdateChargeAttack` `0x24b08`–`0x251bf` | Same | Receive first; phase 1 initializes direction/loop/physics; phase 2 acceleration, player impact, saw overlap, squared-distance arrival, ground and unit collisions follow native order. Ground/unit branches are independent. | matches | Charge start, ground collision and state-8 pickup continuation in `BullyDay5 encounter`. | Null guards and host trace wrappers only. | No correction. |
| P13-D507 | UpdateThrow `0x2558c`–`0x257c3`; EndThrow `0x25500`–`0x2558b` | Same methods | Throw start selects enemy/saw resources and captures target; release adds forward 0x20000, selects saw loop 9, timer 10 and normalized velocity*0x38000, then immediately updates once (timer 9). EndThrow selects saw 9; fast also speed 600/zero velocity. | matches | Actual saw animation completion/release and timer/velocity checks. | Null guards do not change valid resources. | No correction. |
| P13-D508 | `BullyDay5_UpdatePickup` `0x251c0`–`0x252df`; entry call `0x251ec` | `BullyDay5::UpdatePickup` | Virtual ReceivePlayerAttack precedes all pickup work and returns on accepted hit. Otherwise sawState 0 selects sound/enemy/saw animations; finished enemy animation installs sawState 2, StopMotion and stateTime 20. | corrected | A real nonfatal attack during state 8 now enters hurt at 240 HP and leaves sawState 0 instead of starting pickup. | Null guards remain. | Added missing entry call. Plate/EOL/tag saved/read back. |
| P13-D509 | UpdateSlam `0x252e0`–`0x2544b`; IsSegmentInside `0x2544c`–`0x254ff` | Same methods | Slam receives attacks, selects resources once, exact animation time `0xf3c` triggers sound/shake/hurt4, finish stops. Segment gate is throwPhase 2, weapon>2, attack phase 2 and saw hit; common segment result is still evaluated. | matches | Exact slam-time and segment-pending paths with real player weapon states. | Null player/object guards remain. | No correction. |
| P13-D510 | `BullyDay5_UpdateThrownSaw` `0x257c4`–`0x25aef`; copy `0x25a1c` | Same method | Timer/impact/player/BSP/manager tests do not mutually return; final saw position add remains. Manager's 0x104-byte result is copied to this+`0x558` before count testing. Phase 3 completion clears throw and conditionally starts charge; fast ending clears velocity. | corrected | A visible overlapping Maid is returned by the manager and retained as the enemy's first unitQueryResult entry; segment impact and final phase behavior also pass. | Portable manager still caps native unchecked result storage at 64; valid copied content matches. | Added missing result assignment. Plate/EOL/tag saved/read back. |
| P13-X01 | `MyGameUnitMgr_InitializeEnemyPools` `0x419b0`; class vtables `Maid 0x13e8a8`, Maid2 `0x13e7d8`, Maid3 `0x13e708`, FatMaid `0x146018`, Bully `0x142288`, Day3 `0x1456e0`, Day5 `0x13c2f8` | `CreateMaidBullyPoolEnemy`, `src/game/MaidBully.cpp` | Pool types 0/1/2/6/7/9/13 select the seven concrete classes and preserve singleton capacities. Every native vtable difference through slot `0xc4` has a corresponding portable override or inherited implementation after D503. | matches | Dynamic casts/capacities and all seven classes through real map frames. | Host factory is the ownership adapter for native pool allocation, not an additional enemy type. | Complete vtable difference list was generated from native data; no missing slot remains. |

### P13 handoff, parity ledger, sweeps, and residual risk

- Nine native-backed behavioral/root corrections were made across eight native functions: FatMaid chase
  attachment and bucket-2 ownership; Day3 mode-1 attack precheck, hurt/knockback polarity/boundary,
  initial QTE resource, and death guard/collision/animation fields; Day5 indexed saw animation, pickup
  interruption and query-result retention. No observed human issue is newly claimed closed. D2-B001
  remains resolved by P12-A01, not by attribution to these changes.
- All seven classes and every native vtable difference through `0xc4` are classified above. This is
  100% of the scoped MaidBully override surface, including helpers called by those overrides and
  destructor/duplicate bodies; it is not a percentage of the whole reconstruction or proof of
  original-runtime audiovisual equivalence. Common Enemy internals remain P12, player/camera internals
  remain P11/P08, and full native persistence bytes remain P18.
- Systemic sweeps: all scoped `Duplicate` bodies were independently read and the Day5 false duplicate
  was corrected; the constructor duplicates match. Lord/DarkKen indexed overrides already have portable
  counterparts. The only attached-StayBox stop idiom was FatMaid's wrong OR. The only bucket-0/2
  projectile loop was corrected. The only manager-query-to-enemy result copy in this scope is now
  retained. Bully/Day3/Day5 volume widths and latch rules were compared together. No remaining sibling
  with these exact idioms was found in `src/game`.
- Ghidra write-back covers all eight corrected native functions with replacement plates, focused EOLs,
  `session13`/`bugfix-verified` tags, and the Day5 rename/prototype. Separate saved notes cover both
  Day5 constructors and the unread saw back-link. Exact readback reports no unsaved changes at token
  `1796716521979:32dedda4:198`. Initial script verification used inconsistent address text
  normalization; the writes were inspected, the verifier corrected, and the final saved comparison
  passed. No failed check is represented as a successful update.
- Residual risk is runtime coverage rather than an unresolved P13 instruction semantic: no original
  Symbian emulator differential was captured for these complete encounters, and host null/type/index/
  ownership/initialization differences remain deliberate. Full save-byte compatibility and native
  resource-failure behavior are not claimed by the real-frame tests. No P13 row is marked unresolved.
- Fresh validation: focused `game_enemy` passes after all corrections and resource-identity additions.
  Six directed encounters cover Bully/`ep1002`, Maid/`ep1007`, BullyDay3/`ep3008`,
  FatMaid+Maid2/`ep1031`, Maid3/`ep1053`, and BullyDay5/`ep3051`. Each loads the shipped map, executes
  its exact command-180 argument record if passive execution did not spawn the class, verifies its type,
  saves/reloads, advances 40 frames, and verifies the type again. These are directed branch/save
  continuations, not natural playthroughs. The final default and ASan/UBSan suites each pass **46/46**,
  including these six scenarios, all shipped episodes and daily save continuations; the final sanitizer
  run completed in 425.85 seconds. Python validation passes **6/6 SOJ** and **8/8 S3DTEX**. Next roadmap
  scope is P14 special enemies.

## P14 Worm, Ghost, Lamper, and Weed (session 14)

Audited source baseline: `8254cef6da52b45f6d8f1f153d895e9d17df8ceb`, plus the corrections below.
All 46 special-enemy functions were re-derived from ARM listings before comparing portable code. The
four vtables were compared against common Enemy through slot `0xc4`; the listed overrides are complete,
including destructors and the true Ghost constructor duplicate. Every row is tagged `session14` in
Ghidra. Corrected prototypes, replacement plates and focused EOLs were saved and read back at token
`1796749385415:32dedda4:325`, with no unsaved changes.

### Worm

| Entry | Native address / symbol / variant | Portable symbol and file | Scoped native behavior and branches | Disposition | Native-derived test / real-frame scenario | Safety difference or remaining hypothesis | Fix / evidence / Ghidra readback |
|---|---|---|---|---|---|---|---|
| P14-W01 | Ctor `0x0fbe4`–`0x0fe13`; animations `0x0fe18`–`0x0ff67`; sounds `0x0ff68`–`0x1007b`; dtors `0x119e8`–`0x11a93` | `Worm` setup, `src/game/SpecialEnemies.cpp/.hpp` | Type 10/unit type 20, one HP, ATK 5, reward 1 and remaining common constructor stores match. Animation IDs 190–195 preserve empty slot 4; sound IDs 83–87 follow reserved slot 0. Destructors add no variant resource behavior. | matches | `constructor defaults`; `stage 11 types and resources` checks all eight real pool objects and resource pointers. | Host RAII/getters replace native allocation and unchecked access only. | No portable correction; constructor fields and 128-byte resource-name strides checked in instructions. |
| P14-W02 | `Worm_Spawn` `0x10080`–`0x102c3`; RNG calls `0x100f0`, `0x10160`, `0x1021c` | `Worm::Spawn` | Common spawn first, clear path byte, then exactly three draws in speed/scale/colour order. Speed base `0x3333`, scale base `0x10000`, X/Z scale only; colour thresholds 11000/19000 are strict signed `bgt` branches. Texture helper `0x10dd0` iterates every object/material 0 without RNG. | matches | `Worm colors and attack`: colour remainders 0/10999/11000/18999/19000/29999, speed remainder 0/13106, scale remainder 0/32767, exact final RNG state after three draws for ten seeds; real map 1053. | Null manager/object guards are portable-only. `Random_Next` is 0–0x7fff, so scale remainder never reaches 80000 despite the modulus. | No code change; replacement native plate records order and reachable range. |
| P14-W03 | `Worm_Update` `0x102d8`–`0x105ef`; `Worm_IsAttackPathClear` `0x10c74`–`0x10c9b` | `Worm::Update`, `IsAttackPathClear` | Common update first; paused returns. Otherwise path starts true and rejects Y difference >`0x50000`, start-solid BSP trace, or signed count >0 from bucket 0 then bucket 2. Expanded bounds use player bounds behind player along forward by enemy/player half-width sum minus one; both queries exclude self. Getter reads byte `+0x83c`. | matches | Vertical boundary, clear/blocked path, attack selection and real map-1053 frames. | Null player/BSP/manager guards avoid native invalid accesses; bucket result cap remains the common host safety boundary. | No code change; short-circuit and early exits match raw branches. |
| P14-W04 | Alert `0x105f0`–`0x10657`; select `0x10658`–`0x1073b`; begin `0x1073c`–`0x1079b`; hit query `0x1079c`–`0x10863` | `UpdateAlert`, `SelectAttack`, `BeginAttack`, `TestAttackHit` | Alert clears cooldown only within hit distance and clear path before common alert. Selection rejects stopped/scripted movement/non-alert/blocked/range, returns -1 only for signed cooldown >0 and does no BSP check. Begin sets KeepDirection and clears StepOffset/UseMoveSlide. Hit query latches only when the last query result is player and does not damage. | matches | Directed attack setup, cooldown/landing paths and real encounter frames. | Null query/player handling is a host boundary only. | No code change; corrected native plate distinguishes UseMoveSlide (`0x4`) from SlideMovement (`0x2`). |
| P14-W05 | `Worm_UpdateAttack` `0x10864`–`0x10c73` | `Worm::UpdateAttack` | Accepted player hit resets motion/physics and returns. Signed 16-bit time increments; exactly 14 performs jump and returns. Before landing clamp `0x12c0`; hit assigns backward X/Z and damages; landing requires time>14, Y velocity<=0 and ground trace, assigns `0x13ec` once and increments count. Finished animation restores idle/cooldown without resetting state time. | matches | Jump time 14, player damage, first landing animation `0x13ec`, count 1 and physics restoration in `Worm colors and attack`. | Portable null guards only; ground trace here is correctly native `+0x128`, distinct from the spawn movement trace. | No code change; replacement plate records assignment rather than additive bounce velocity. |
| P14-W06 | `Worm_UpdateDeath` `0x10c9c`–`0x10d33` | `Worm::UpdateDeath` | Common death first; every finished-animation update subtracts `0x1999` from Y and clears SlideMovement; exact signed-short countdown zero removes through manager. | matches | Twelve finished updates reach removed state and native reward 1 in `Worm colors and attack`. | Null manager guard retained. | No code change. |

### Ghost

| Entry | Native address / symbol / variant | Portable symbol and file | Scoped native behavior and branches | Disposition | Native-derived test / real-frame scenario | Safety difference or remaining hypothesis | Fix / evidence / Ghidra readback |
|---|---|---|---|---|---|---|---|
| P14-G01 | Duplicate ctor `0x8f4dc`–`0x8f70b`; ctor `0x8f70c`–`0x8f93b`; sounds `0x8f93c`–`0x8fa83`; dtors `0x8fee8`–`0x8ff93` | `Ghost` setup | Both constructors have identical type/configuration stores and set only proximityVoice `+0x840` to -1. Neither initializes proximitySound `+0x83c`; sound loading stores separate index-50 resource there after common slots 45–49. | intentional portable safety difference | `stage 11 types and resources`: singleton pool, empty model, distinct nonnull index-50 proximity pointer and real common sounds. | Portable null-initializes the native-indeterminate pointer before resource loading; host RAII replaces manual lifetime. | Corrected stale duplicate prototype from Enemy/FakeShadow parameters to Ghost/resources; true duplicate plate saved/read back. |
| P14-G02 | Submit `0x8f49c`–`0x8f4bb`; Receive `0x8f4bc`–`0x8f4db` | `Ghost::SubmitRenderables/ReceivePlayerAttack` | Submission body is empty; receive always returns false without querying player damage. | original no-op | `Ghost encounter` preserves health/returns false and submits an empty queue. | None. | Bodies remain empty; no fallback damage or rendering invented. |
| P14-G03 | `Ghost_Spawn` `0x8fa84`–`0x8fabb` | `Ghost::Spawn` | Common spawn, then overwrite proximity voice with -1. No independent-voice stop precedes the overwrite; common spawn stops only the base VisUnit voice directly. | matches | Spawn plus proximity lifecycle in `Ghost encounter`; shipped `ep1020` on native map 1020. | Native handle-loss quirk for an already active independent voice is intentionally retained. | Replacement plate/EOL documents the quirk; no code change. |
| P14-G04 | `Ghost_Update` `0x8fabc`–`0x8fd5f` | `Ghost::Update` | State>15 stops only proximity and returns. Otherwise copy player local bounds and force X/Z ±one before common update. Fade/pause preserve old presentation. Distance<=`0xa0000` Twist 2 leaves voice alone; <=`0x140000` Twist 1 starts loop only at voice -1; farther selects default and stops. | matches | Exact `0xa0000`/`0x140000` bands, voice preservation/restart/stop, pause rising edge and native map-1020 frames. | Null player/scene/audio guards are host safety; native unchecked accesses remain documented. | No code change; Scene `+0x928` is Twist, not MotionBlur. |
| P14-G05 | `Ghost_UpdateAttack` `0x8fd60`–`0x8fe13` | `Ghost::UpdateAttack` | Increment 16-bit time, virtual common hit test without ReceivePlayerAttack, and at exactly 20 reset time/start interval/enter idle without selecting idle animation. | matches | Hit at time 8 damages 25; time 20 returns idle with cooldown 48 in `Ghost encounter`. | None beyond common checked host access. | No code change. |
| P14-G06 | Stop `0x8fe14`–`0x8fe67`; navigation `0x8fe68`–`0x8fee7` | `Ghost::StopSound/SetNavigationEnabled` | Stop proximity handle if not -1 then direct common VisUnit stop. Pause rising edge stops proximity before common Enemy navigation; other edges do not. | matches | Voice -1 transitions and repeated pause/unpause in `Ghost encounter`. | Null audio manager guard only. | No code change. |

### Lamper and Weed

| Entry | Native address / symbol / variant | Portable symbol and file | Scoped native behavior and branches | Disposition | Native-derived test / real-frame scenario | Safety difference or remaining hypothesis | Fix / evidence / Ghidra readback |
|---|---|---|---|---|---|---|---|
| P14-L01 | Lamper ctor `0x901b8`–`0x903d3`; animations `0x903d8`–`0x9051b`; sounds `0x9051c`–`0x90633`; dtors `0x90e14`–`0x90ebf` | `Lamper` setup | Type 4/unit type 14, one HP, ATK 15, nonpositional audio and common configuration match. IDs 110–115 and 52–56 match native strides; destructors add nothing. | matches | `constructor defaults`, all eight real objects/resources and disabled shadows in `stage 11 types and resources`. | Host allocation/getters only. | No correction. |
| P14-L02 | `Lamper_Spawn` `0x90634`–`0x908d7`; decisive store `0x908cc` | `Lamper::Spawn` | Custom spawn resets listed core state without common spawn. Final `str [this,#0xf0]` clears **movementTrace.startSolid**, not groundTrace `+0x128`; ground trace remains unchanged. Portable previously cleared the wrong member. | corrected | `Lamper encounter` sets both trace flags, Spawn clears movement and preserves ground; native map 1008 creates two Lampers and advances 12 frames. | Null player/object guards remain; native linked-list waypoint storage is represented by host vector. | Changed one member access to `movementTrace`; replacement plate/EOL saved/read back. |
| P14-L03 | Perception `0x90ce0`–`0x90da3`; idle `0x908d8`–`0x90977`; begin `0x90978`–`0x90a3f` | `UpdatePerception`, `UpdateIdle`, `BeginAttack` | Perception recomputes alive/not-hidden-or-FPS/strict distance<range and clears on every rejection. Idle orders perception, ReceivePlayerAttack, positive SelectAttack then BeginAttack. Begin is common entry without facing, slot 3 nonlooping and sound 3. | matches | Visibility at `0x70000`, rejection exactly at range `0x80000`, attack startup and native map-1008 frames. | Null player guards remain. | No correction. |
| P14-L04 | `Lamper_TestAttackHit` `0x90b5c`–`0x90cdb`; loads `0x90bb0`/`0x90bd8` | `Lamper::TestAttackHit` | State time uses `ldrsh`, but both inclusive window limits use `ldrh` zero extension. Portable sign extension diverged for high-bit limits. Point is position plus half local Y height; latch/damage once. Temporary+`0xc` receives hitDistance at `0x90c68`, but downstream QueryPoint reads only XYZ. | corrected | Ordinary 7/8 window and one hit; synthetic start 0/end `0x8000` at state time 0 must hit. Native map-1008 encounter frames. | Ordinary native 8–10 behavior unchanged. Dead fourth-word stack write need not be reproduced. | Replaced both signed casts with `uint16_t`; plate/three EOLs saved/read back. |
| P14-L05 | Receive `0x90a40`–`0x90b5b`; Damage `0x90da4`–`0x90ddb` | `Lamper::ReceivePlayerAttack/Damage` | Collision enabled only around damage query then always disabled. Any nonzero damage wraps health subtraction and calls Die unconditionally, even with positive remaining health; no common eight-frame cooldown. Damage forwards common then clears blood life `+0x758`. | matches | Nonfatal 50→30 still enters dying, collision off, blood life zero in `Lamper encounter`. | Null player guard remains; health wrap already established at P11. | No new correction. |
| P14-V01 | Weed ctor `0x910e0`–`0x912f7`; animations `0x912fc`–`0x9143f`; sounds `0x91440`–`0x91557`; dtors `0x91948`–`0x919f3` | `Weed` setup | Type 5/unit type 15, 80 HP, ATK 15, chance 500, speeds/delays/range and resource IDs 116–121/58–62 match. Destructors add nothing. | matches | `constructor defaults`, all eight real objects/resources and day preparation. | Host allocation/getters only. | No correction. |
| P14-V02 | `Weed_UpdatePerception` `0x91558`–`0x91613` | `Weed::UpdatePerception` | Existing visible latch returns true before every other test. New acquisition requires alive/not-hidden-or-FPS/strict distance<range; rejection does not explicitly clear an already zero field. | matches | Exactly range `0xa0000` rejects, `0x90000` acquires, `0x100000` remains latched. | Null player guard only. | No correction. |
| P14-V03 | `Weed_ReceivePlayerAttack` `0x91614`–`0x9190b`; RNG `0x916fc` | `Weed::ReceivePlayerAttack` | Rejected and fatal hits draw nothing. Nonfatal hit draws exactly once; remainder>chance hurts, remainder<=chance knockbacks. Common tail after all damage outcomes resets time, faces player, assigns backward velocity and cooldown 8; no blood. | matches | Seeds 754/448 produce exact remainders 500/501 and one-draw states `0x09c4dded`/`0x05dd9983`; fatal hit preserves seed `0x12345678`. Native map 2001 spawns one Weed and advances 12 frames. | Null manager/player guards remain; modulus 1000 versus common 250 is intentional. | No code change; replacement plate/EOL records draw gating and boundary. |
| P14-V04 | `Weed_Damage` `0x91910`–`0x91947` | `Weed::Damage` | Common Damage then clear blood life `+0x758`, not pending knockback `+0x7f4`. | matches | Direct Damage clears blood in `Weed encounter`. | None beyond common host guards. | No correction. |

### Propagated common corrections, vtables, and resource scenarios

| Entry | Native address / symbol / variant | Portable symbol and file | Scoped native behavior and branches | Disposition | Native-derived test / real-frame scenario | Safety difference or remaining hypothesis | Fix / evidence / Ghidra readback |
|---|---|---|---|---|---|---|---|
| P14-C01 | `Enemy_Spawn` `0x72dc4`–`0x7324b`; assignment `0x72f54`; final clear `0x73188` | `Enemy::Spawn`, `src/game/Enemy.cpp` | Spawn placement trace is copied to this+`0xe4` (**movementTrace**); +`0xf0` controls endpoint snapping and is cleared at the end. Separate groundTrace +`0x11c`/`+0x128` is untouched. Portable used groundTrace for placement, snapping and final clear. | corrected | `common AI and persistence` preloads both flags, Spawn clears movement and preserves ground; all concrete encounters, shipped episodes and sanitizer continuation pass. | Null-BSP portable branch resets movementTrace rather than performing native invalid access. Ground placement now uses the native trace member. | Replaced five groundTrace references in Spawn only; replacement plate/two EOLs supersede P12 ambiguity and read back. |
| P14-C02 | `Enemy_TestAttackHit` `0x74dc8`–`0x74f63`; `ldrh` at `0x74e1c`/`0x74e44` | `Enemy::TestAttackHit`, `src/game/Enemy.cpp` | Same signed-stateTime versus zero-extended 16-bit limits as Lamper. Portable direct signed-short promotion diverged for high-bit limits. Native returns Boolean byte, not signed char. | corrected | Common synthetic start 0/end `0x8000` at state time 0 hits; normal 3–6 window and all concrete attacks still pass. | Ordinary configured windows unchanged; volume construction/damage order already matched. | Added uint16 casts; native return/prototype corrected to bool, plate/two EOLs saved/read back. |
| P14-X01 | Vtables Worm `0x13b0b0`, Ghost `0x145a18`, Lamper `0x145c08`, Weed `0x145df8`; pool initializer `0x419b0` and ctor calls `0x41c14`, `0x423a8`, `0x424b4`, `0x428dc` | `CreateSpecialPoolEnemy`, all overrides | Native sizes `0x840`/`0x844`/`0x83c`/`0x83c`, types 10/3/4/5 and every vtable difference through `0xc4` map to a portable override or common inherited method. No hidden SetAnimation/indexed or resource override exists. | matches | Dynamic casts, singleton/eight-slot pools, real resources and all four classes through real engine frames. | Host factory/unique_ptr is the ownership adapter, not an extra native type. | Complete native data-table comparison; no missing portable virtual found. |
| P14-R01 | Actual `Tools/outdir/common/einfo3.sdt`, 428 bytes; map 1008 group `0x04`/records `0x0c`,`0x2c`; map 2001 group `0x9c`/record `0xa4` | Archived `EnemySpawnRecord` loading and `stage 11 real content` | Little-endian counts/records yield two type-4 Lampers on map 1008 and one type-5 Weed on map 2001, both with zero waypoints. These are real shipped spawn scenarios, not inferred from class names or docs. | matches | Load native maps 1008/2001, verify exact active counts before and after 12 real frames. Also execute `ep1053` worms on map 1053 and `ep1020` Ghost on map 1020. | English-layout build excludes these Chinese-archive fixtures as before; no English original behavior is claimed. | Added native-map coverage and moved Ghost from substitute map 2008 to native map 1020. |

### P14 handoff, parity ledger, sweeps, and residual risk

- Four portable functions were corrected under two root causes: common/Lamper spawn selected the wrong
  trace member, and common/Lamper attack-window comparisons sign-extended values native zero-extends.
  Two Ghidra prototypes were corrected (`Ghost_CtorDuplicate`, common `Enemy_TestAttackHit`). No Worm,
  Ghost, or Weed portable behavioral divergence was found.
- Systemic trace sweep enumerated every `groundTrace` write in `src/game`. Only common and custom Lamper
  spawn had this spawn/reset idiom; Worm's jump uses the actual ground trace and was retained. Other
  Maid/Lord/Named jump/charge writes were not changed by analogy and remain with their owning native
  evidence. The hit-window sweep found exactly one common sibling; both direct comparison sites are now
  corrected and no signed-cast instance remains.
- RNG sweep covered all four `NextRandom` sites in `SpecialEnemies.cpp`: Worm's three ordered draws and
  Weed's sole nonfatal draw. Ghost/Lamper have no direct RNG. Expected final states and exact 500/501
  and colour/speed/scale boundaries are persistent tests, not values sampled from current output.
- False-duplicate/vtable sweep independently read the Ghost constructor duplicate and every scoped
  vtable slot through `0xc4`. The Ghost body is a true duplicate; no special-enemy override is missing.
  Original empty Ghost methods remain empty. No falsely suppressed Worm/Lamper/Weed variant was found.
- Resource cross-check used actual `einfo3.sdt` bytes and native-map encounters. Default and ASan/UBSan
  suites each pass **46/46**, including all shipped episodes/maps and real subsequent frames; Python
  validation passes **6/6 SOJ** and **8/8 S3DTEX**. Focused `game_enemy` also passed after each
  correction. Core, STDIO, host-trigonometry, WAR and English-layout variants were not rerun because
  this session changed neither their options nor shared format/renderer code; no success is claimed for
  a fresh run of those variants.
- No human-observed issue was supplied for P14 and none is declared closed. The two code-level trace and
  signedness divergences are fixed; existing D2 issue dispositions are unchanged. There is no original
  Symbian emulator differential for these encounters. The next runtime validation, if available, is a
  native trace of maps 1008/2001/1020/1053 comparing spawn trace state, RNG state and attack timing.
- No P14 instruction semantic remains UNVERIFIED. Residual risk is original-runtime coverage, host
  null/ownership/allocation guards, and full native save-byte compatibility owned by P18. Portable
  initializes Ghost's native-indeterminate proximity pointer before resource loading; this deliberate
  safety difference does not change initialized encounters.
- Coverage is **46/46 native special-enemy functions (100% of the scoped surface), four complete
  vtables through `0xc4`, the special factory, two propagated common Enemy functions, and four native
  encounter maps**. This is not a whole-reconstruction percentage or a claim that all common Enemy,
  Maid/Named/Lord jump paths, persistence, rendering, audio, or original-runtime behavior was
  revalidated. Next roadmap scope is P15 named enemies, Lord, and Boss.

## P15-A Victor, Sam, Prisoner, Kate, and DarkKen (session 15)

Audited source baseline: `d5c9816e626484d8607e924094830258303e9ad0`, plus the corrections below.
All 72 named-enemy function/coherent inlined bodies, five vtables through `0xc4`,
constructor/destructor duplicates, and the factory were checked from ARM listings before comparing
portable code. The 71 surviving named functions are tagged `session15`; the 72nd body is verified
inline in the merged, also-tagged `Prisoner_Update`. Saved Ghidra readback token is
`1796755991420:32dedda4:866`, with no unsaved changes.

| Entry | Native address / symbol / variant | Portable symbol and file | Scoped native behavior and branches | Disposition | Native-derived test / real-frame scenario | Safety difference or remaining hypothesis | Fix / evidence / Ghidra readback |
|---|---|---|---|---|---|---|---|
| P15-V01 | Ctor `0x11d40`–`0x11fe3`; animations `0x11fe8`; sounds `0x121cc`; dtors `0x13d20`/`0x13d78` | `Victor` setup, `src/game/NamedEnemies.cpp` | Type 12/unit 22, HP 150, ATK 30, reward 8, leap bounds and IDs 204–212/110–117 match instruction stores and name-table strides. | matches | `stage 12 types and resources` loads the real singleton and every resource. | Host RAII replaces allocation/deletion. | No source change; native configuration and resource offsets read back. |
| P15-V02 | Spawn/update/collision `0x12464`, `0x124b8`, `0x123a4`; idle/chase `0x13050`, `0x132d0` | `Victor::Spawn/Update/QueryUnitCollision/UpdateIdle/UpdateChase` | Common spawn/update order, paused early return, player append only outside airborne phase 1, random thresholds/delays and leap distance gates match. | matches | `Victor, Sam, and Prisoner` covers 7000/7001 and maximum-plus-one leap rejection. | Null/player/result-cap guards are portable-only. | Raw CMP/BLE/BGT and call order checked; no correction. |
| P15-V03 | `Victor_BeginAttack` `0x12560`; hit `0x134ec`; receive `0x126d8` | `Victor::BeginAttack/TestAttackHit/ReceivePlayerAttack` | Two ordered RNG draws, strict 6000/7000 branches, unsigned window halves, half-width forward volume, health/death/blood and airborne return behavior match. | matches | Ordinary 7–9 window, attack recovery and death reward paths. | Null guards avoid native invalid accesses. | LDRH/LSR and RSB health semantics verified; no new correction. |
| P15-V04 | `Victor_UpdateLeap` `0x12988`–`0x1304f`; reset `0x12bb8`; collision `0x12ef8` | `Victor::UpdateLeap` | Native clears/tests **movementTrace** `this+0xf0`, not groundTrace `this+0x128`, for airborne reset and recovery. Portable used groundTrace in both places. | corrected | `Victor, Sam, and Prisoner`: launch clears movement but preserves ground; ground-only does not recover; movement collision recovers. Real map 1060 frames pass. | Null BSP/player handling remains a host boundary. | Replaced two member accesses; replacement plate/two EOLs saved/read back. |
| P15-S01 | Ctor duplicate `0x13e10`, ctor `0x1403c`; init `0x14268`/`0x1431c`; perception/select `0x13dd0`/`0x13df0`; dtors `0x14680`/`0x146d8` | `Sam` setup and constant methods | Constructor duplicate is equivalent. IDs 234/107/108 and constant perception/attack zero match. | original no-op | `stage 12 types and resources` and `Victor, Sam, and Prisoner`. | Host getters/RAII only. | Perception return prototype corrected to bool and read back. |
| P15-S02 | Spawn `0x143a4`; Damage `0x14478`; Die `0x143f0`; UpdateDeath `0x144b0` | `Sam::Spawn/Damage/Die/UpdateDeath` | Blend 0 after spawn, common damage plus blood clear, kill/fade/16 countdown/10 reward, and blend bands after each decrement match. | matches | Exact countdown 13→12, 9→8, 5→4, 1→0 blend/removal checks. | Null player/manager guards only. | No correction. |
| P15-P01 | Ctor duplicate `0x14770`–`0x1499b`; ctor `0x1499c`–`0x14bc3`; init `0x14bc8`/`0x14dac`; constants `0x14730`/`0x14750` | `Prisoner` setup and constant methods | Both constructors assign reward 1; common/extra IDs 196–203/89–93 and constant perception/attack zero match. | original no-op | All eight real pool objects/resources and all three idle ranges. | Host idleVariant is inspection state, not an extra native field. | Complete ctor recreated at `0x1499c..0x14bc3`; bool perception prototype and session tag read back. |
| P15-P02 | `Prisoner_Update` `0x14ec4`–`0x1501f`; death `0x15024` | `Prisoner::Update/UpdateDeath` | Idle transition or finished idle draws once and selects A/B/C at 11000/19000; common death then sink/clear slide/remove at exact zero. | matches | All three ranges, death countdown and real map-1051 `ep1056` frames. | No valid-path difference. | False `Prisoner_Update_Continuation` deleted; complete body `0x14ec4..0x1501f` recreated/prototyped/tagged and read back. |
| P15-K01 | Ctor duplicate `0x1e1e0`, ctor `0x1e410`; init `0x1e640`/`0x1e6fc`; constants/idle `0x1e1a0`–`0x1e1df`, `0x1ea84` | `Kate` setup and `UpdateIdle` | Reward 0, resources 235–237/109, perception true, attack -1, stopped/scripted/distance conditions match. | matches | `Kate and DarkKen`: exact `0x50000` rejects and `0x50001` chases; day-6 linked pool. | Null guards only. | Perception return prototype corrected to bool and read back. |
| P15-K02 | `Kate_Update` `0x1e784`; latch helper `0x1eb34`; line wrapper `0x1eb60` | `Kate::Update/AlertLinkedBully`, `src/game/NamedEnemies.cpp`; linked pool in `MyGameUnitMgr.cpp` | Face player, common update, healing/alert gates, distance/intensity/dot thresholds and direct/fallback traces match ordinary noncoincident inputs. Latch is a direct store to Bully+`0x7ec`. | matches | Real linked Bully/Kate objects relay visibility through production update and native map-2008 `ep6004` frames. | Portable null/BSP guards and separate helper organization do not alter scoped inputs. | Native `CalculateFixedPointDistance`, `VisUnit_GetForward`, and latch stores independently checked. |
| P15-K03 | `Bsp_TracePerceptionLine` `0x1eb60`; point branch `0x1ebdc` | Kate/DarkKen calls to portable `Bsp::Trace` | Exactly coincident endpoints select native point tracing rather than ordinary line tracing. | unresolved | Ordinary line scenarios pass; no native point-versus-line differential was completed. | UNVERIFIED: craft a zero-length native BSP trace and compare startSolid/endPosition/result fields with portable `Bsp::Trace`. | `UNVERIFIED` plate and bookmark saved/read back at `0x1eb60`. |
| P15-D01 | Ctor duplicate `0x1ee30`, ctor `0x1f190`; init `0x1f834`/`0x1fb58`; spawn `0x1fd80`, receiver `0x1fe00`; dtors `0x1f604`/`0x1f71c` | `DarkKen` setup and `Spawn` | Configuration/equipment IDs match. Native virtual call at `0x1fe00` loads `r_ken_shadow_a` on **this DarkKen**, not the player. | corrected | `Kate and DarkKen` verifies own nonnull shadow/model and unchanged player shadow; real map 2066 frames. | Null player/resource guards remain portable-only. | Moved the call receiver; replacement spawn plate/EOL and full init listings read back. |
| P15-D02 | Inline region builder in `DarkKen_Spawn` `0x20b18`–`0x20d5b`; Qsort `0x9a0dc`; comparator `0x1fcd0` | `DarkKen::InitializeRegions` | Native builds 15 eight-byte records per region and Qsorts record pointers. Comparator polarity yields farthest-first rows with exact tie permutations; portable used ascending `std::sort`. | corrected | Original ARM distance/Qsort execution produced all 240 records; `Kate and DarkKen` now checks every index and nonincreasing distance. | Host 64-bit pointer adapter preserves native pointer-array algorithm. | Uses recovered `QsortPointerArray`; comparator renamed `DarkKen_CompareRegionDistanceFarthestFirst`, 8-byte struct/prototypes/plate saved/read back. |
| P15-D03 | `DarkKen_ChooseNextRegion` `0x21c24`; target `0x21f04` | `DarkKen::ChooseNextRegion/SetRegionTarget` | Both point elevations use half of **region 0** Y extent (`0x8000`), not model local bounds. Current/recent skips and rank-15 fallback match existing loop outcomes. | corrected | Directed region-10 enemy/region-0 player with deliberately different model bounds selects native row-zero region 3 and exact center. | Portable rejects playerRegion 16 instead of native out-of-bounds row access. | Replaced two elevation expressions; replacement plate and superseded PRE comment saved/read back. |
| P15-D04 | `DarkKen_UpdateIdle` `0x20df8`; sound load `0x20f74` | `DarkKen::UpdateIdle` | Taunt plays second extra sound at `this+0x848` (sound 28), then `(Random()%3072)>>8 + 20`; portable used null common slot zero. | corrected | `Kate and DarkKen` stops all voices, triggers one taunt, and observes exactly one active voice. | No positional SoundInstance exists in this class; test observes the device voice. | Replaced one resource operand; EOL saved/read back. |
| P15-D05 | Chase/select/attack/hit `0x20fe4`, `0x210ec`, `0x21220`, `0x21504`; update `0x21780`; post `0x21aa8` | `DarkKen::UpdateChase/SelectAttack/UpdateAttack/TestAttackHit/Update/PostUpdate` | Region navigation, clear-line gate, three animation stages, middle-stage hit and transform/animation updates match. Near distance is `FixedMultiply(0x20000, playerDistance)`, not `/8`. | matches | All three stages, gun indices 6/7, cooldown 40, and native map-2066 frames. | Null guards only; old docs' `/8` statement was DOC-WRONG and is corrected. | Raw FixedMultiply operands and all stage branches checked; no source correction. |
| P15-D06 | `DarkKen_SubmitRenderables` `0x219f4` | `DarkKen::SubmitRenderables` | Copies primary Object intensity +`0x5c` only to primary gun and shadow Object secondary transform to secondary gun; no sort-key copies. Queue order is primary 3, secondary 2. | corrected | Directed distinct intensity/sort-key/transform sentinels verify every destination and unchanged secondary intensity/sort key. | Portable skips secondary-transform copy if shadow is null instead of native invalid access; valid spawn creates it. | Corrected fields/source; replacement plate saved/read back. |
| P15-D07 | `DarkKen_SetAnimation` `0x1edf4`; collision `0x1fd5c`; navigation `0x21af4`; indexed animation `0x21b3c`; uncalled comparator `0x3fc04` | `DarkKen::SetAnimation/QueryUnitCollision/SetNavigationEnabled/SetAnimationByIndex`; `CompareDarkKenRegionDistanceDescending` | Base wrappers, PhysicUnit-only query, dying gate, equipment index/speed behavior and uncalled helper's +1/-1/0 ordering match. | matches | Dynamic type/vtable review, index-2 speed and direct comparator sign fixtures. | Portable index/range guards avoid native invalid accesses. | No missing override or falsely distinct duplicate found. |
| P15-X01 | Vtables Victor `0x13b298`, Sam `0x13b488`, Prisoner `0x13b678`, Kate `0x13bbf8`, DarkKen `0x13bf50`; factory callers | `CreateNamedPoolEnemy`, every override through `0xc4` | Every native vtable difference maps to a portable override or common inherited body; constructor duplicates are true equivalents. | matches | All six pooled concrete types/resources and real engine frames. | Boss/Lord are P15-B and not included in this count. | Five complete native data tables checked; no hidden virtual was invented. |
| P15-R01 | Native maps 1051, 1060, 2066, 2008 and shipped `ep1051`/`ep1056`/`ep1060`/`ep2066`/`ep6004` | `TestStage12RealContent`, `TestStage12EngineFrames` | Actual archive models/animations/sounds, spawn records and scripts construct every P15-A class and continue real frames. | matches | Focused `game_enemy` passes all prior tests plus these encounters after the corrections. | Chinese archive only; no original-emulator full encounter or English-layout claim. | Real resource ownership, shadow lifetime and subsequent frames pass. |

### P15-A handoff, sweeps, and residual risk

- Five native function bodies required correction (`Victor_UpdateLeap`, `DarkKen_Spawn`,
  `DarkKen_ChooseNextRegion`, `DarkKen_UpdateIdle`, and `DarkKen_SubmitRenderables`), plus the
  portable-separated `DarkKen::InitializeRegions` helper inlined into native Spawn. Two old technical
  claims were also wrong: region rows are farthest-first, and DarkKen's near hit distance is twice the
  stored distance. No observed human issue is declared closed.
- Systemic trace sweep found exactly two `groundTrace` accesses in `NamedEnemies.cpp`, both in
  `Victor_UpdateLeap`; both now use movementTrace. Lord's different ground-trace idiom remains with
  P15-B and was not changed by analogy. The sort sweep replaced the only `std::sort` in this file and
  compared all 240 resulting records to original ARM execution. DarkKen sound/resource, shadow-owner,
  field-offset, vtable, and constructor-duplicate sweeps found no additional missing variant.
- Ghidra boundaries were repaired without scripting: `Prisoner_Ctor` now covers `0x1499c..0x14bc3`
  and `Prisoner_Update` covers `0x14ec4..0x1501f`; the false continuation is gone. Inline Java was
  disabled, so supported delete/recreate APIs were used and exact ranges/prototypes/tags read back.
  `DarkKenRegionNeighbor` reads back as 8 bytes with distance at 0 and regionIndex at 4.
- Validation: focused `game_enemy` passes **1/1** after the corrections, including real shipped
  encounters. No full default/variant matrix or original-emulator encounter differential is claimed
  for this sub-batch. The only new unresolved item is P15-K03's coincident-endpoint trace, ranked low
  because ordinary noncoincident Kate/DarkKen lines match; its next action is a zero-length native
  BSP-trace differential with all result fields.
- Coverage is **72/72 named-enemy native functions (100% of P15-A), five complete vtables, the named
  factory, and four encounter maps**. This is not a whole-reconstruction percentage, a Lord/Boss claim,
  a human playthrough, or proof of original-runtime equivalence. Next roadmap scope is P15-B.

## P15-B Lord and Boss (session 15)

Audited source baseline: `d5c9816e626484d8607e924094830258303e9ad0`, plus P15-A and the
corrections below. All 35 Lord/Boss functions, their vtables, constructor/destructor duplicates,
Lord's 47-target encounter jump table, and Boss's uncalled construction surface were checked from
ARM before comparing portable code. Native bodies are tagged `session15`. Saved Ghidra readback
token is `1796757670508:32dedda4:923`, with no unsaved changes.

| Entry | Native address / symbol / variant | Portable symbol and file | Scoped native behavior and branches | Disposition | Native-derived test / real-frame scenario | Safety difference or remaining hypothesis | Fix / evidence / Ghidra readback |
|---|---|---|---|---|---|---|---|
| P15-L01 | Ctor duplicate `0x151a8`, ctor `0x154f0`; animations `0x15b7c`; sounds `0x16548`; dtors `0x1594c`/`0x15a64` | `Lord` setup, `src/game/Lord.cpp/.hpp` | Type 8/unit 18, HP 240, common/alternate windows 14–16/11–13, body/equipment animation IDs 136–183 and sounds 95–106 match. Constructor duplicate and equipment deletion are equivalent. | matches | `Lord encounter` loads every real body/sword/shield resource. | Portable initializes native-indeterminate fields before Spawn; host RAII replaces deletion. | Full 627-instruction animation loader and all resource offsets checked; no correction. |
| P15-L02 | `Lord_Spawn` `0x167b0`–`0x17aff` | `Lord::Spawn` | Loads body/sword/shield and scrolling, common spawn, speeds/impulses, special player animations, four crystals, event-dependent weapon, five triggers, and final equipment transforms match. | matches | Real map 1051 creates five Things and five ActTriggers with native positions/axes/bounds. | Manager/player/resource null guards are portable-only. | All 1,223 instructions checked; no valid-path correction. |
| P15-L03 | `Lord_BeginAttack` `0x1be70`; receive `0x1c8b0`; leap helpers `0x1cc20`, `0x1ccdc`, `0x1ce80` | `Lord::BeginAttack/ReceivePlayerAttack/CanLeap/TryBeginLeap/UpdateLeap` | RNG kind threshold 5000/5001, stage powers/equipment animations, hit/blood/cancel thresholds, haste setup, leap distance/velocity/collision/recovery and random delay match. | matches | Stage-1 phase-12 hit, leap launch/landing/recovery, and real frames. | Null BSP/player/manager guards only. | Raw RSB health, LDRH/ASR limits, flag masks and Random call ordering checked. |
| P15-L04 | `Lord_TestAttackHit` `0x1c18c`; LDRH `0x1c1fc`/`0x1c210` | `Lord::TestAttackHit` | Kind-0 common limits are zero-extended halfwords with full width; kind-1 signed 32-bit limits use half width. Haste uses ASR 1. Portable sign-extended common limits. | corrected | `Lord encounter`: common start 0/end `0x8000` at state time 0 hits; ordinary volume and impulses remain intact. | Null player/object guard is a host boundary. | Added uint16 casts and explicit ARM shift helper; plate/two EOLs saved/read back. |
| P15-L05 | `Lord_UpdateAttack` `0x1c14c`; store `0x1c170` | `Lord::UpdateAttack` | Finished animation clears **haste** at `this+0x93c`, then common attack update runs. Portable cleared alternateAttackStart at `+0x940`. | corrected | `Lord encounter`: haste 1/finished becomes 0 while alternateAttackStart remains 11. | None beyond common host guards. | Replaced one destination; replacement plate/EOL saved/read back. |
| P15-L06 | Stage-2 inline body in `Lord_UpdateEncounter` `0x199b0`–`0x19c1c`; impulse store `0x19b18` | `Lord::SetEquipmentStage` | Stage 2 writes `0x20000` to alternateHitImpulse `this+0x94c`; primaryHitImpulse `+0x948` remains at spawn value. Portable changed the primary field. Stage 3 writes both `0x8000`/`0x10000` and already matched. | corrected | `Lord encounter`: stage 2 primary=fixedOne/alternate=0x20000; stage 3 primary=0x8000/alternate=0x10000. | No safety difference. | Replaced one field; EOL saved/read back. |
| P15-L07 | Update `0x1bb98`; post `0x1d8f4`; submit `0x1d7ec` | `Lord::Update/PostUpdate/SubmitRenderables` | Encounter then navigation/combat/equipment transform order and stage-gated animation advancement match. Submission copies primary Object intensity to sword/shield, not sort key. | corrected | Distinct intensity/sort-key sentinels verify both copies and unchanged equipment sort keys; real map-1051 frames. | Null object guards only. | Corrected the copied field; update/submit plates saved/read back. |
| P15-L08 | Intro/initial crystal phases 1–11 `0x17c34`–`0x18be7`; phase-3 store `0x18044` | `Lord::UpdateEncounter`, phases 1–11 | Weapon/event selection, dialogs, first crystal, transformation and stage-1 restoration match. Native phase-3 timeout decrements back to phase 2 with timer 4; portable advanced to phase 7. | corrected | Real ActTrigger/UI interaction reaches selection 0; phase 3/timer 1 now yields phase 2/timer 4. | Null trigger/UI guards are portable-only. | Replaced transition; dispatcher plate and exact decrement EOL saved/read back. |
| P15-L09 | Second crystal/stage-2 phases 12–22 `0x18be8`–`0x19c6f` | `Lord::UpdateEncounter`, phases 12–22 | Damage entry, animations, trigger/cancel HP 200, crystal replacement, camera, shield break, and stage-2 setup match apart from P15-L06. | matches | Cancellation restores 200 HP; stage-2 resources/HP 160/range/hit fields and real animation completion. | Portable guards only. | Native timer, dialog, object and animation branches checked; no additional correction. |
| P15-L10 | Third crystal/stage-3 phases 24–34 `0x19c70`–`0x1abe0` | `Lord::UpdateEncounter`, phases 24–34 | Stage-2 damage entry, HP 120 cancellation, third crystal, sword break and stage-3 setup match. | matches | Stage-3 HP 80, impulses and equipment resources; subsequent frames. | Portable guards only. | No additional correction. |
| P15-L11 | Fourth crystal/final phases 36–48 `0x1ac30`–`0x1bb97`; stores `0x197b0`, `0x1a7c8`, `0x1b6ec`, `0x1b6f4` | `Lord::UpdateEncounter`, phases 18/30/42 and 36–48 | Post-crystal phases set renderActive after camera setup. Phases 18/30 preserve sound; only phase 42 stops it. Portable stopped sound in all three and set renderActive earlier. Final corpse/quake/music transitions match. | corrected | Device voices remain 1 after phases 18 and 30, then 0 after phase 42. Corpse animation, collision-off, shake 64, stage 4, action gates and final music pass. | Null corpse/audio guards only. | Conditionalized StopSound and moved renderActive stores; four EOLs saved/read back. |
| P15-L12 | Navigation `0x1d9f8`; indexed animation `0x1daa4`; direct death `0x1d974`; wrappers `0x1516c` | `Lord::SetNavigationEnabled/SetAnimationByIndex/Die/SetAnimation` | Dying gate, sound transitions, stage-gated equipment indices, kill-without-reward, secondary streams/collision-off and base wrapper match. | matches | Direct death and animation equipment paths. | Portable negative/index guards avoid native invalid accesses. | No additional correction. |
| P15-B01 | Ctor `0x829a0`, duplicate `0x82a40`; dtors `0x82ae0`, `0x82d70`, `0x83004` | `Boss` construction/destruction, `src/game/Boss.cpp/.hpp` | Duplicate constructor is equivalent. Native leaves sequenceCount/delay/currentAction/randomRanges indeterminate while clearing attack slot 0, current sequence/index and actions/delays arrays. Nested array deletion matches RAII. | intentional portable safety difference | `Boss lifecycle` constructs/configures/destroys sequences repeatedly with real resources. | Portable value-initializes fields and validates equal array lengths instead of native indeterminate/unchecked storage. | Constructor plate records the boundary and is saved/read back. |
| P15-B02 | `Boss_Spawn` `0x83298` | `Boss::Spawn` | Resets all sequence fields, computes player distance before common spawn using current position at player Y, then delegates common spawn. | matches | Existing spawn/re-spawn and real engine frames. | Null player fallback is portable-only. | Raw argument order and CalculateFixedPointDistance call checked. |
| P15-B03 | `Boss_Update` `0x83364`; jump table `0x835d8`; RNG `0x83548` | `Boss::Update`, `ConfigureSequences`, `StartSequence` | Movement gating, action 2 range wait, delay countdown, action loading, attacks 3–6, action 7 reset, RNG draw timing and common update match. `range<<8` and delay addition wrap 32 bits. | corrected | Existing action/delay cases plus seeded `INT32_MAX` delay and range `0x800000` fixtures compute exact wrapped results from native RNG. | Host validates equal lengths/current index rather than native unchecked arrays. | Uses unsigned shift and AddFixed; replacement plate saved/read back. |
| P15-B04 | `Boss_Update` modulus call `0x83558` | Boss random delay with positive range whose shifted value is zero | Native reaches imported unsigned division by zero; runtime result/exception is absent from out.bin. | unresolved | No shipped constructor or valid sequence exercises this edge; no result was guessed. | UNVERIFIED: recover/trace Symbian `__aeabi_uidiv0` for this input. | `UNVERIFIED` EOL and bookmark saved/read back at `0x83558`. |
| P15-B05 | Idle `0x8365c`; attack `0x836f0`; selector `0x8384c`; advance `0x83868` | `Boss::UpdateIdle/BeginAttack/SelectNextSequence/CanAdvanceSequence` | Receive-hit first, no-movement face versus chase, attack slot 0–3 without common sound, original empty selector and advance predicate match. | original no-op | `Boss lifecycle` covers idle/chase, all attack setup fields and original empty base selector. | Host StartSequence is test setup, not a native command. | No invented sequence selection or sound call. |
| P15-X02 | Lord vtable `0x13ba08`; Boss vtable `0x1425e0`, including custom selector | `Lord`/`Boss` overrides and duplicate bodies | Every native vtable difference maps to a portable override or common inherited method; Boss remains outside the pool with no native constructor xref. | matches | Dynamic Lord type and synthetic real-resource Boss through engine frames. | No Boss pool type or script constructor was invented. | Complete tables reviewed, including Boss_SelectNextSequence; no false duplicate was suppressed. |
| P15-R02 | Native map 1051 and Boss real-resource setup | `TestStage12RealContent`, `TestLordEncounter`, `TestBossLifecycle` | Lord creates native encounter objects and progresses real subsequent frames; Boss runs generic sequences with real model/animation resources. | matches | Focused and full default suites pass all shipped episodes/maps and daily continuations. | No original-emulator Lord/Boss encounter differential or human full-playthrough claim. | Real map 1051 remains the encounter fixture; Boss has no shipped construction scenario. |
| P15-W01 | `FixedVec3_Negate` `0x13968`; call sites Victor `0x12908`, common Damage `0x75508`, BullyDay3 `0x8d7c4`, BullyDay5 `0x24a98`, Weed `0x9185c` | `Victor::ReceivePlayerAttack`, `Enemy::Damage`, BullyDay3/Day5 and Weed knockbacks | Native negates each fixed component with RSB, including `INT32_MIN` unchanged. Unary signed minus was host UB at that edge. | corrected host arithmetic across the sibling sweep | Ordinary combat and full default/sanitizer suites; native NegateFixed boundary was already covered in P04. | The separate `BspRender.cpp` negated matrix expression was enumerated but not changed or reclassified in this enemy session. | Replaced all four game-file idioms with `NegateFixed`; no `-FixedMultiply` remains in `src/game`. |

### P15-B handoff, sweeps, and residual risk

- Four Lord native bodies required correction (`Lord_UpdateEncounter` for three independent issues,
  `Lord_TestAttackHit`, `Lord_UpdateAttack`, and `Lord_SubmitRenderables`), plus `Boss_Update`
  wrapping arithmetic. No human-observed boss issue was supplied and none is declared closed.
- Systemic sweeps covered all Lord phase/timer stores, all four crystal paths, object intensity versus
  sort key, ground-versus-movement trace members, attack-window signedness, random-delay shifts/adds,
  equipment animation indices, and all four enemy knockback-negation sites. No remaining
  `sortKey = GetObject(0)->sortKey` or `-FixedMultiply` idiom remains in `src/game`. The renderer's
  distinct matrix negation was not touched without its owning evidence.
- Ghidra plates/EOLs were replaced at the actual stores/branches, not merely appended. All 35 P15-B
  functions are tagged. Readback finds **106** `session15` tags across 107 audited bodies because the
  false Prisoner continuation was deleted and merged. The Boss zero-modulus outcome and P15-K03's
  coincident perception trace are the only scoped unresolved items; both have explicit next native
  differentials and bookmarks.
- Validation: focused `game_enemy` and full default **46/46** pass, including all shipped episodes,
  maps, real encounters and daily continuations. Fresh ASan/UBSan also passes **46/46**. Python
  validation passes **6/6 SOJ** and **8/8** S3DTEX. No original-emulator Lord/Boss differential or
  human completion claim is made. Core, STDIO, host-trigonometry, WAR and English-layout variants
  were not rerun because this session changed neither their options nor shared format/renderer code.
- Coverage is **35/35 Lord/Boss functions (100% of P15-B)** and **107/107 functions for all of
  P15**, seven complete class vtables, the full 47-entry Lord jump table and native map 1051. P15-A
  and P15-B complete two more source-surface rows, making **22 of 39 rows (56.4% by row count)**;
  this is not 56.4% of repository code, native instructions, runtime frames, original-runtime behavior,
  or a human playthrough. Next roadmap scope is P16 generic UI/menus/configuration.

## Targeted object and rendering corrections

These entries record current observed-bug fixes within the still-pending P19/P20 scopes. They do not
classify the remaining object, renderer, raster, or presentation surface.

| Entry | Native address / symbol / variant | Portable symbol and file | Scoped native behavior and branches | Disposition | Native-derived test / real-frame scenario | Safety difference or remaining hypothesis | Fix / evidence / Ghidra readback |
|---|---|---|---|---|---|---|---|
| P19-A-F01 | `Object_SetTransformMode` `0x000220a8`; callback table `0x0013bf38`–`0x0013bf4f`; `Object_RenderWireframe` `0x000ebad4` | `Object::SetTransformMode`, `src/soft3d/Object.cpp` | Mode 0 installs normal, mode 1 secondary streams, and mode 2 black unlit wireframe/depth-write-disabled rendering with the secondary transform. | corrected | Real object checks all three render selections; player/Sword and enemy frames retain the shadow queue without a second textured weapon. | Full Object audit remains P19-A. Hit bounds still come from the primary Sword object. | Added mode-2 Wireframe routing. Native callback plate saved/read back. |
| P19-C-F01 | `Object_RenderNormal` `0x000eaf94`; runtime material writes in `Things_Update` `0x000dbc18` | `Object::RenderNormal`, `Renderer::DrawIndexedSurface`, `src/soft3d/Object.cpp`, `Renderer.*` | Native destruction/death writes runtime blend 3→2→1; drawing must consume that runtime field rather than reopening the serialized SOJ descriptor. | corrected | Real object renders opaque plus distinct modes 3/2/1; replayed Bully door destruction continues through removal. | Portable draw helper retains a sentinel default for callers without a separate runtime field. Full render-state ownership remains P19-C. | Pass runtime blend and depth-write selection through the draw helper. Existing native bodies already establish the behavior. |
| P20-B-F01 | `FixedMat4_ProjectPointNormalized` `0x000b42c0`; `Viewport_SetBounds` `0x000d75e0`; `Bsp_ProjectPolygon` `0x00100f60` | `Bsp::ProjectFace`, `src/soft3d/BspRender.cpp` | Camera viewport centers at `+0x1b4/+0x1b8` are `origin+halfSize-0x8000`; 320×240 projection uses `(159.5,119.5)`. Depth/lightmap ray centers are separate. | corrected | Full menu path covers all 76,800 pixels; exact frame hashes updated from native-center output. Replayed plant frames have no green zero-depth outer-column residue with depth-only clearing retained. | No black-clear fallback or extra span is introduced. Complete BSP span/native parity remains P20-B. | Subtract `0x8000` only for projected vertex X/Y. Native projector plate saved/read back; program token reports no unsaved changes. |

## Replay diagnostics evidence

| Entry | Native address / symbol / variant | Portable symbol and file | Scoped native behavior and branches | Disposition | Native-derived test / real-frame scenario | Safety difference or remaining hypothesis | Fix / evidence / Ghidra readback |
|---|---|---|---|---|---|---|---|
| PA-RNG01 | `MyGameUnitMgr_ResetRandomSeed` `0x00043e38`; callers `Scene_LoadDay` `0x0002c3e0` and `GameEngine_LoadSaveSlot` `0x0007143c`; `Random_Next` `0x0009a29c` | `Scene::LoadDay`, `Scene::LoadSaveSlot`, `Engine::NextRandomSeed`, `src/game/Scene.cpp`, `SaveGame.cpp` | Native reseeds the wrapping 32-bit LCG from the clock on both day load and successful save load, not only at process startup. Portable default still reads the same host clock; an optional movie source records/restores the seed without changing reset position or pause clearing. | matches | `seven_days_movie` compares uninstrumented, recorded/traced, and replayed real frames, including a save-anchored load, over pixels, scene/player/input/position/RNG state. | Replay artifacts remain code/resource-dependent and do not prove original native equivalence. Per-episode dynamic branch accounting remains unresolved at P07-A16. | Existing native names, prototypes, and reset/LCG plates were read back; no Ghidra correction was needed. |
| PA-AUDIO01 | `PlayerStateSet_CQTE_Update` `0x00036158`; native 400-sample/25 ms mixer path in `../engine/symbian3rd_audio.md` | `s3dAudioDevice::Update`, `src/soft3d/AudioDevice.cpp`; `EngineConfig::frameDrivenAudio` | QTE draws only use `Random_Next`; they do not reseed. A supplied v1 movie completed with audio disabled but requested an unexpected restart seed at frame 15845 with SDL audio. Host-timed voice completion changes environment RNG consumption. | intentional application policy difference | Frame-driven tests cover exact cumulative sample targets, completion and pause/resume; real baseline/record/replay and audible SDL movie smoke pass. V1 is rejected rather than treating its missing audio history as a seed record. | S3DM v2 synchronously mixes to `frames * 16000 / 17` during each active update. Normal non-movie worker behavior is unchanged; dummy output preserves logical audio under `--no-audio`. | No native correction: existing `Random_SetSeed` xref and QTE plate already establish the behavior. |

Application movie/tracing files have no native counterpart and are outside the native SDK inventory.
Their default-off behavior, unique artifacts, crash-safe writes, isolated persistence, controls, and
binary format are documented in `../engine/replay_diagnostics.md`. The next reproducible blocker
should supply a movie and trace rather than relying on an unrecorded fixed-frame description.
