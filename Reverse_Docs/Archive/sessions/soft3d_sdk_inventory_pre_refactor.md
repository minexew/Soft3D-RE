# Soft3D SDK native-to-portable inventory

## Scope and evidence rules

This inventory records current API ownership and native evidence for the Symbian 3rd `out.bin`
program (`/7days.bin` in the Ghidra project). Addresses are corrected native offsets; no additional
`0x8000` bias is applied.

ARM bodies establish semantics. Portable declarations under `Reversed_Game/src/soft3d`, native
RTTI/vtables, and Soft2D lineage help establish ownership, but an S2D declaration alone is not
evidence of a Soft3D API. Duplicate native bodies map to one implementation, original empty methods
stay empty, and game/platform/runtime facilities are not promoted into reusable SDK APIs.

Test code **E** means existing focused and real-resource/engine-frame coverage in the owning
subsystem. **X** means an explicit exclusion that needs no new consumer API. Detailed behavioral
contracts live in the referenced subsystem documents; this file is a crosswalk, not a
development-session log.

## RTTI and portable-owner crosswalk

No unnamed RTTI class remains. Value-type math, Color4, quaternion, Plane, PointCloud, ScreenRect,
and AspectRatio have no RTTI records and therefore require body-level review rather than a
class-name search.

| Native classes/facilities | Portable owner and disposition | Evidence / test |
|---|---|---|
| `s3dBase`, `s3dIO`, `s3dLog`, `s3dFilePak`, `Resource`, `ResManager`, `AudioData`, `ObjectRes`, `Animation`, `TextureRes`, `Texture`, `s3dImageLoader` | Corresponding `src/soft3d` classes: **implemented**. Useful uncalled additions are listed separately below. | RTTI/vtables plus recovered layouts and parsers in `../formats/filepak_api.md`, `resmanager_api.md`, `resource_parsing_api.md`, and `symbian3rd_image.md`; **E**. |
| `Engine`, `GameEngine`, `Input`, `s3dTimer`, `s3dVideo`, `VID_impl`, `s3dAudioDevice`, `s3dMemInfo`, `s3dExit` | `Engine*`, `Input`, `EngineClock`, video/audio backends, and memory shells: **implemented**, except explicitly listed uncalled input APIs. Symbian backend bodies are **platform-specific**. | `gameengine_api.md`, `symbian3rd_input.md`, `symbian3rd_audio.md`, `symbian3rd_video.md`, and `symbian3rd_debug.md`; **E**. |
| `Raster`, `Renderer`, `BasicShader` and six shaders, `Renderable`, `Object`, `Bsp`, `Lensflare`, `BillboardGroup`, `FakeShadow`, `GunFire`, `CameraSpot`, `DummySpot` | `Raster*`, `Renderer*`, `PresentationShaders*`, `Object*`, `Bsp*`, `Effects*`, `CameraSpot*`: **implemented**, with additional recovered APIs listed below. | RTTI slots and `symbian3rd_raster.md`, `symbian3rd_shaders.md`, `../formats/soft3d_models_animations.md`, `../formats/sbp_format.md`, and `symbian3rd_effects.md`; **E**. |
| `Stream`, `InputStream`, `InputDataStream`, `InputFileStream`, `OutputStream`, `OutputDataStream`, `OutputFileStream` | `Stream.*`: **implemented**, including uncalled Vec2/Vec4 big-endian helpers and output assignment/append operations. | `symbian3rd_streams.md` and `test_stream.cpp`; **E**. |
| `SimpleScript`, `ScriptInterface` | `SimpleScript.*`: **implemented**. `GameSI` is **game-specific** and lives in `src/game`. | `../formats/sst_format.md` and `../game/gamesi_matrix.md`; **E**. |
| `MsgReceiverInterface`, `MsgReceiver`, `GameUnit`, `GameUnitManager`, `VisUnit`, `PhysicUnit`, `Creature`, `Things`, `State<Player>`, `StateSet<Player>`, `StateMachine<Player>` | Generic bases and `StateMachine.hpp`: **implemented**. Concrete player states and descendants are **game-specific**. | `symbian3rd_units.md`, `../game/symbian3rd_mapunits.md`, and `../game/symbian3rd_player.md`; **E**. |
| `Dialog`, `DialogManager`, `Font`, `StringManager`, `GameUIDlg`, menu dialog classes | Generic `Dialog*`, `UiManager*`, `Font*`, `ScreenBlitter*`, `MenuDialogs*`, and generic `GameUIDlg`: **implemented**. Concrete GameUI behavior and menu content are **game-specific**. Recovered generic dialog/rectangle APIs are listed below. | `../formats/sdt_format.md`, `../formats/sbn_format.md`, `../game/symbian3rd_gameui.md`, and `symbian3rd_input.md`; **E**. |
| `Scene`, `GameSI`, `MyGameUnitMgr`, `Player`, `Sword`, all interaction triggers, all map-unit variants, all enemy variants, `Boss`, and concrete menu/GameUI classes | `Reversed_Game/src/game`: **implemented as game code**, not reusable Soft3D API. Duplicate constructors/destructors are **duplicate compiled body**. | Owning game subsystem documents; **X** for SDK inclusion and **E** for behavior. |
| `ClientSession`, `MyClientSession`, `SessionDevice`, `HttpSession`, `TCPSession`, `CIMEI`, `CPhoneObserver`, `CSmsSessionObserver`, socket/phone/mixer active objects | License behavior is **game-specific**; device/network/SMS/thread implementations are **platform-specific**. Portable interfaces and shared-test/SDL/dummy policies on Linux and Windows are not new native SDK classes. | `../game/symbian3rd_license.md` and `symbian3rd_audio.md`; **X**. |
| `CSymbian3rdApplication`, `CSymbian3rdDocument`, `CSymbian3rdAppUi`, `CSymbian3rdAppView`, Symbian observer interfaces | **Platform-specific**, intentionally not reproduced as Soft3D. | RTTI and Symbian entry-point evidence; **X**. |
| `XLeaveException`, C++ ABI/external types, imported framework classes | **Runtime/vendor**. | Imports and RTTI records; **X**. |

## Implemented native API crosswalk

These entries prevent already recovered behavior from being mistaken for missing work. Addresses
with multiple compiled bodies are represented once in portable source.

| Native address(es) and function family | Portable equivalent | Disposition / test |
|---|---|---|
| `0x00010d60`–`0x0001dfdc`, `0x00061ac4`–`0x00061dcc`, `0x000e7a88`, `0x00124244`–`0x001258e0`: 16.16 copy/set/arithmetic/comparison/shift/sqrt/inverse-sqrt/trigonometry/arc tangent/arc sine/arc cosine | `Fixed.hpp` scalar operations, `FixedSin/Cos/Tan`, `FixedArcTangent`, `FixedArcSine`, and `FixedArcCosine` | **implemented**; **E** plus directed fixtures in `test_math.cpp`. |
| `0x00010f08`–`0x00013c7c`, `0x00127a04`–`0x0012912c`: Vec3 copy/set/zero/add/subtract/scale/dot/cross/length/normalize/rotation/affine transform | `Add`, `Subtract`, `Scale`, `Dot`, `Cross`, `Length`, `Normalize`, `Rotate*`, `Transform` | **implemented**; **E**. Distinct unused variants are listed below. |
| `0x00061a8c`, `0x00061bf8`, `0x00061ca0`, `0x000d74c0`: Vec2 zero/length/dot/copy | `Vec2` value zero/copy plus public `Length`, `Dot`, `SquaredLength`, and `Normalize` | **implemented**; **E**, without changing current game calculations. |
| `0x0011ac98`, `0x0011b110`, `0x0011b874`, `0x0011d62c`, `0x0011e1bc`, `0x0011dc28`, `0x0011ff7c`, `0x0012116c`, `0x001214b8` | `Matrix4::Identity`, `Multiply`, `Transpose`, `TranslateMatrix`, `RotateXMatrix`, `RotateYMatrix`, `LookAt` | **implemented**; **E**. Additional factories/inversion are listed below. |
| `0x00011278`, `0x000139cc`, `0x00013b30`, `0x00013c44`, `0x0002205c`, `0x000223a0`, `0x0006df60`, `0x00126968`–`0x00126b6c`, `0x0012a564` | `Geometry.hpp`: copy/reset/translate/contains/overlaps/expand/center/segment-bounds | **implemented**; **E**. The native segment-bounds function was renamed `Segment_IntersectsBounds`. |
| `0x000838e0`–`0x000883fc` | `BezierCurve3.*`: degree elevation, evaluation/derivatives, collection editing, transforms, timing, SPL load | **implemented**; **E** (`test_spl.cpp`). Ctor/dtor/copy/identity duplicates are not separate APIs. |
| `0x000a0348`, `0x000dc450`, `0x000dc478`, `0x000df2c0`, `0x000eeca0` area, `0x000f1270`, `0x000f5460`, `0x00113780` | FilePak entry count, font counts, file-based SBN load, FakeShadow color, indexed music/sound playback | **implemented**, including `Input_SetAnyKeyDown` at `0x000eeca0`; **E**. |
| `0x000a550c`, `0x000a55ac`, `0x000a560c`, `0x00113310`, `0x001170e0`, `0x00117768`, `0x0011810c`–`0x001194cc` | AudioDevice voice controls/shutdown, SoundInstance volume, Stream validity and Vec2/Vec4 IO | **implemented**; **E**. |
| `0x000e5a0`/`0x000ea5a0` area, `0x000eaf54`, `0x000ec158`, `0x000ec1dc`, `0x000ec290`, `0x000da050` | Object Euler rotation, bone transform, surface/vertex/triangle/depth-bias accessors | **implemented**; **E**. |
| `0x000efc60`, `0x000efe64`, `0x000f8248`, `0x000f8344`, `0x000f8c70`–`0x000fbdcc`, `0x000fd138`, `0x000fd41c` | Manager queries, Dialog blits/accessors, Camera projection/viewport | **implemented**; **E**. Dialog builders and links are listed below. |

## Scalar, Color4, vector, and quaternion APIs

Implementations are in `Fixed.*` and `Color.hpp`; directed public-consumer coverage is in
`test_math.cpp`. Duplicate native bodies map to one portable implementation.

| Native address(es) | Portable API | Disposition and native-derived verification |
|---|---|---|
| `0x00011158` | `FixedMultiply` | **matches**. SMULL forms the signed 64-bit product and the native LSR/OR sequence selects bits 16–47. Directed sign, truncation, overflow, and extreme fixtures match. |
| `0x000111e4`, `0x00011608`, `0x000116c8`, `0x000115d0` | `AddFixed`, `SubtractFixed`, `NegateFixed`, `AbsFixed` | **matches**. All operations wrap to 32 bits; absolute value and negation preserve `INT32_MIN`. |
| `0x000114dc`, `0x0001151c`, `0x00011654`, `0x00013ab4`, `0x0001de6c` | Native fixed comparisons and portable signed operators | **matches**. CMP uses signed `movlt/le/gt/ge` conditions, not unsigned `lo/ls/hi/hs` substitutions. |
| `0x0001deac`, `0x0009c608`, `0x0009b908` | `FixedDivide` | **corrected**. A zero denominator returns zero. The signed 64-bit divider suppresses quotient 1 only when both magnitudes have the same highest-set-bit position. It also folds quotient bits above 31 into the low word with OR before sign wrapping; for example, `0x10000 / 1` returns 1 and `1 / 0xffff` also returns 1, while `1 / 0x10000` returns 0. The former mathematically conventional division was not faithful. |
| `0x000e7a88`, `0x00011230` | `ShiftLeftFixed`, `ShiftRightFixed`, vector shift/normalization call sites | **corrected**. ARM uses the low eight count bits. LSL returns zero for counts 32–255; ASR returns the sign fill. Count 256 wraps to zero count. The portable helpers now avoid C++ out-of-range shifts and reproduce these boundaries. |
| `0x0009a170` | `IntPow` | **matches** except the external zero-divisor boundary. Repeated 32-bit multiplication, exponent zero, negative integer exponents, explicit zero base, and wrapped products match. If a wrapped nonzero base produces a zero denominator for a negative exponent, portable returns zero as an **intentional portable safety difference**; the imported runtime outcome remains **UNVERIFIED** and is bookmarked at `0x0009a250`. |
| `0x000b5750`, `0x000b58ec`, `0x000cf168`, `0x00112054` | `FixedToInt` | **matches**. Arithmetic high-16 floor conversion, including negative fractions and both signed extremes. |
| `0x000d7588`, `0x000d75ac` | `FixedToIntCeil` | **matches**. Wrapped `value + 0xffff` before the arithmetic shift, including `INT32_MAX -> -32768`. |
| `0x000afcb8` | `FixedToUnsignedByte` | **matches**. High-word byte mask and sign cases. |
| `0x000afce8` | `FixedReciprocalQuarter` | **matches** for nonzero `(value >> 2)`, including signed extremes. A zero shifted denominator returns zero as an **intentional portable safety difference** from calling the imported `__aeabi_idivmod` division-by-zero path; the target outcome is **UNVERIFIED** and bookmarked at the native function. |
| `0x00160080` | `ReciprocalTable` | **matches**. All 65,536 native entries equal the portable generator: entry zero is `0x7fffffff`, otherwise unsigned `0x40000000 / index`. |
| `0x001069f8`, `0x001069a8` | `FixedReciprocalUnsigned16`, `FixedReciprocalSigned16` | **matches**. Every range boundary, table-index truncation, zero sentinel, sign wrapping, and `INT32_MIN`; unsigned zero produces `-4`, signed zero produces `4`. |
| `0x00106b90`, `0x00106d64` | `FixedReciprocalUnsigned17`, `FixedReciprocalSigned17` | **matches**. The distinct 17-bit range ladder and signed wrapper; unsigned zero produces `-2`, signed zero produces `2`. |
| `0x00124244`, `0x00061c6c` | `FixedSqrt` | **matches**. Sixteen signed trial stages, conditional final rounding, and left shift by eight. Negative inputs return zero. |
| `0x00124870`, `0x001279d0` | `FixedInverseSqrt` | **matches**. Fourteen `trial <= 0x4000` stages with arithmetic shifts and wrapped additions. Zero and negative inputs return `0x1fffc`; one returns `0x10000`. |
| `0x00061b38`, `0x00124e78`, `0x00061ac4`, `0x00061af4` | `FixedSin`, `FixedCos` | **matches**. All 65,536 16-bit inputs match for each function. Sine mirrors on bit `0x800` and negates on bit `0x1000`; cosine adds `0x800` and masks to `0x1fff`. |
| `0x00124fb0`, `0x001240e8` | `FixedTan` | **matches**. All 65,536 16-bit inputs match. Bit `0x800` mirrors and negates; bit `0x1000` is ignored. |
| `0x001a0080`, `0x001a2084` | `FixedSinTable.inc`, `FixedTanTable.inc` | **matches**. Both tables contain 2,049 little-endian signed 32-bit entries and all 8,196 bytes per table match native data. Ghidra now classifies both ranges as arrays, not code. |
| `0x00125488`, `0x0012558c` | `FixedArcTangent`, internal `FixedArcTangentUnit` | **corrected** return signedness. Native returns signed short. Within `[-1,1]`, the polynomial result is masked to 13 bits, so negative inputs produce positive modulo-`0x2000` angles; the separate value-below-`-1` branch sign-extends a negative short. |
| `0x00125050`, `0x001258e0`, `0x00125454`, `0x00061bcc` | `FixedArcSine`, `FixedToAngle`, `FixedArcCosine` | **corrected** declarations; arithmetic matches. Clamping, coefficients, signed high-word extraction, negative-angle adjustment, and arc-cosine delegation are unchanged. All three native APIs take fixed pointers and return signed short; arc-cosine results remain nonnegative. |
| `0x00125914`, `0x001261f4` | `Color4Clamp`, `Color4ClampRGB` | **matches / corrected**. The first body clamps RGBA in place; the second is a distinct RGB-only body that leaves `w` untouched. Both APIs are implemented and differentially checked against ARM. |
| `0x00125bb8`, `0x001263f4` | `Color4Negate`, `Color4NegateRGB` | **matches / corrected**. Both compute `1-component` without clamping. The RGB-only native body writes only output XYZ and preserves the caller's W; it is not a duplicate. |
| `0x00125cc4`, `0x001264c4` | `Color4AdjustContrast`, `Color4AdjustContrastRGB` | **matches / corrected**. RGB contrast is about `0x8000`. The first body copies alpha and clamps RGBA; the second leaves output alpha untouched and clamps only RGB. |
| `0x00125e70`, `0x00126658` | `Color4AdjustSaturation`, `Color4AdjustSaturationRGB` | **corrected / recovered**. These were falsely labeled contrast duplicates. They compute `luma = 0x3666*x + 0xb724*y + 0x1275*z`, then `luma + saturation*(component-luma)`. The RGBA body copies alpha then clamps RGBA; the RGB body preserves output alpha and clamps RGB only. |
| `0x00126060`, `0x00126830` | `Color4Lerp`, `Color4LerpRGB` | **matches / corrected**. Four-component interpolation/clamp and a distinct recovered RGB-only variant that preserves output W. Randomized, extrapolating, extreme-value, and aliasing differential checks pass. |
| `0x0001dda4`, `0x00061d0c`, `0x000e4990` | `PackRgb565`, `ExpandRgb565` | **matches**. Packing narrows each channel to its low unsigned byte before shifting; expansion performs shifts without bit replication. All 65,536 expansion inputs and directed/random packing cases match native execution. |
| `0x00061a8c`, `0x000d74c0` | `Vec2` default zero/copy | **implemented** by the value type; no unnecessary duplicate algorithm. |
| `0x00061bf8`, `0x00061ca0`, `0x0012968c`, `0x00129200` | `Length(Vec2)`, `Dot(Vec2)`, `SquaredLength(Vec2)`, `Normalize(Vec2)` | **matches**. Separate fixed multiplies/adds, zero normalization, ordinary and overflow-prone values. |
| `0x001292a0`, `0x001293c0`, `0x0012959c` | `Transform(Matrix4,Vec2)`, `TransformPerspective(Matrix4,Vec2)`, `TransformDirection(Matrix4,Vec2)` | **matches**. Native row order, translation behavior, reciprocal-before-output order, and zero/unit/nonunit `w`. |
| `0x00127ffc` | `LerpVec3` | **matches**. Wrapped deltas, one 64-bit product shift per component, negative fractions, and truncation. |
| `0x00128074`, `0x00128114` | `MultiplyComponents`, `AddComponents` | **matches**, including the original repeated-`input.x` behavior for all three outputs. |
| `0x00128d5c`, `0x00128a1c` | `TransformDirection(Matrix4,Vec3)`, `TransformPerspective(Matrix4,Vec3)` | **matches**. Translation independence and exact projective arithmetic for zero/unit/nonunit `w`. |
| `0x001296f4` | `SquaredDistance` | **matches**. Wrapped signed deltas and component squares. |
| `0x0012a1f8` | `Vec3AngleXZ` | **matches**. All four quadrants, axes, strict dominant-component comparisons, and tie handling through arc sine. |
| `0x00126c40`/`0x0012afa8`, `0x00126e54`/`0x0012b0a0`, `0x00126f30`/`0x0012b17c`, `0x00127418`/`0x0012b24c` | `NormalizeVec4`, `Length(Vec4)`, `SquaredLength(Vec4)`, `Dot(Vec4)` | **matches**; duplicate bodies documented. Exact RGBA components, zero, and the native square-root approximation. |
| `0x00126d38` | `DivideVec4ByW` | **matches**. Leaves a preinitialized output completely untouched for `w == 1`; otherwise divides xyz and writes `w=1`, including aliasing and zero `w`. |
| `0x00127000` | `Cross3` | **matches**. Native minor order and output signs, basis result `(0,0,0,-1)`, and orthogonality. |
| `0x001274ec` | `LerpVec4` | **matches**. No quaternion negative-dot sign correction. |
| `0x001300cc` | `NormalizeRobust` | **matches**. Range reduction uses only xyz magnitude but scales all four outputs. Directed fixtures preserve small-input `0x1fffc` inverse-square-root behavior, large shifts, zero, and `w` handling. |
| `0x0012ad38`, `0x0012ade8`, `0x0012ae8c` | `QuaternionIdentity`, `QuaternionConjugate`, `QuaternionInverse` | **matches**. Identity, xyz-only conjugation, normalized-conjugate inverse for unit/nonunit/zero values. |
| `0x0012b320` | `QuaternionFromAxisAngle` | **matches**. Native half-angle units and unnormalized axes. |
| `0x0012b40c` | `QuaternionFromMatrix` | **matches**. Trace and all three diagonal branches, exact off-diagonal signs, and the `0x28f` guard on both sides using wrapped diagonal fixtures. |
| `0x0012bbe0` | `QuaternionFromEuler` | **matches**. Native xyz assignment/sign order and exact half-angle products. Host-math-only expectation differences are separately conditional in the test. |
| `0x0012bf1c` | `QuaternionLerp` | **matches**. Negative-dot second-quaternion negation with no post-normalization. |
| `0x0012c2a4` | `QuaternionToAxisAngle` | **matches**. `0x28f` scale threshold, `(0,1,0)` fallback, clamped arc cosine, and doubled native angle. |

## Matrix, projection, ray, plane, and point-cloud APIs

Detailed contracts and safety differences are in `soft3d_geometry.md`; implementations are in
`Fixed.*` and `Geometry.*`, with coverage in `test_math.cpp` and `test_geometry.cpp`.

| Native address(es) | Portable API and current disposition | Native-derived verification |
|---|---|---|
| `0x0011b804`, `0x0011b708`, `0x0011b370` | `Determinant2x2`, nine-scalar `Determinant3x3`, `Determinant`: **matches** | Exact fixed minors, expansion order, signed results, and general determinant. |
| `0x0011be64`, `0x001291c8` | `Inverse`: **matches** | Exact 16 cofactor entries for a general matrix, identity/affine behavior through transform tests, and all-zero singular result. |
| `0x0011cc90` | `Inverse3x3`: **intentional portable safety difference** | Separate 3x3 inverse and `0x28f` singular copy threshold match. The value return zero-initializes the seven non-3x3 entries that the native non-singular body leaves untouched. |
| `0x0011b874`, `0x0011bbac` | `Transpose`, `Transpose3x3`: **corrected / recovered** | Full 4x4 transpose and a separate 3x3 routine. Separate 3x3 output preserves the last row/column; in-place also swaps entries 7/13. Both native paths and the original alias quirk are implemented and tested. |
| `0x0011d2d4`, `0x0011d3f0`, `0x0011d698` | `ScaleMatrix` mutation/factory and `TranslationMatrix`: **matches** | Every entry, translation-column scaling, identity, and native argument order. |
| `0x0011d8d4`, `0x0011de74`, `0x0011e408`, `0x0011e750` | `RotateX`, `RotateY`, `RotateZ` and `RotateZMatrix`: **matches** | Exact table-driven entries and in-place cached-pair mutation. `0x0011e408`/`0x0011e750` are Z rotation, not Y duplicates. |
| `0x0011e99c`, `0x0011f2a8` | `RotateEuler`, `EulerMatrix`: **matches / corrected** | Three-angle coefficient order and exact `0xffff` table products. These are Euler routines. |
| `0x0011f6e0`, `0x0011ff7c` | `RotateAxis`, `AxisRotationMatrix`: **matches / corrected** | Axis-angle coefficient/sign order and in-place application, separately from Euler rotation. |
| `0x0011ac98` | `Multiply`: **matches** | Native 64-bit accumulation and composition order match; the former additional multiply labels at `0x00120344`/`0x00120c50` were incorrect. |
| `0x00120344`, `0x00120c50` | `RotateQuaternion`, `QuaternionRotationMatrix`: **corrected / recovered** | These are general quaternion rotation routines, not multiplies or duplicates. Squared-norm diagonals, opposite skew signs, entry-15 norm, three-column/four-row mutation, and preserved translation XYZ match 300 random native cases each. |
| `0x0012116c`, `0x001214b8` | `LookAt`, `LookAtNegativeZ`: **corrected / recovered** | Positive-Z target-minus-position with raw signed `<=0x4000` fallback, and a separate negative-Z position-minus-target/no-fallback body. Random differential cases and directed negative-right fixture pass. |
| `0x00121738`, `0x00121a08` | `OrthographicMatrix`, `OrthographicMatrixNegativeDepth`: **matches / corrected** | Exact matrices and zero spans. The bodies have distinct depth/translation signs and are not duplicates. |
| `0x00121cc8`, `0x00122040` | `OrthographicBoundsMatrix`, `OrthographicBoundsMatrixNegativeDepth`: **matches / corrected** | Asymmetric bounds, all entries, and distinct negative-depth behavior. These are bounded orthographic factories, not perspective frusta. |
| `0x001223ac`, `0x00122674` | `PerspectiveTanMatrixPositiveDepth`, `PerspectiveTanMatrix`: **corrected / recovered** | Positive Camera depth/W and negative depth/W are distinct tangent/aspect factories. Both exact matrices match; positive factory also backs portable `Camera::ApplyProjection`. |
| `0x00122930`, `0x00122bf0` | `PerspectiveMatrix`, `PerspectiveMatrixNegativeDepth`: **matches / corrected** | Exact width/height matrices and distinct depth/w signs. |
| `0x00122ea4`, `0x00123208` | `FrustumMatrix`, `FrustumMatrixNegativeDepth`: **matches / corrected** | Asymmetric perspective bounds and both sign conventions. These are frustum factories, not viewport matrices or duplicates. |
| `0x00123564` | `ViewportMatrix`: **matches / corrected** | Actual viewport mapping, odd integer half-extents, raw far-minus-near depth, offsets, and reversed-range arithmetic. |
| `0x00123bf4` | `ReflectionMatrix`: **matches** | Axis and oblique-plane formula coverage. |
| `0x000ec4a4`, `0x00123820`, `0x00123f80` | `AxesMatrix`, `PlaneProjectionMatrix`, `MatrixFromValues`: **matches / corrected** | Native component order and raw values. `0x00123820` is the `I-coefficients*normal` plane projection, not rotation axes. |
| `0x00127678`, `0x0012c47c` | `TransformVec4`, `QuaternionToMatrix`: **matches** | All homogeneous components and unit-oriented basis quaternion matrices. |
| `0x00130414` | `TransformInverse`: **corrected** | Native inversion matches, but output uses contiguous inverse entries 0–3/4–7/8–11/12–15 rather than strided `TransformVec4` rows. Random differential cases and native translation W=-13 fixture pass. |
| `0x00128f50`, `0x0012907c` | `Project`, `Unproject`: **corrected / matches** | `Vec4_FromVec3` supplies initial W=0, not 1. Identity/translation Project returns zero and affine round-trip expectations were removed; directed perspective Z is `0x14000`. Native unprojection performs no final homogeneous divide. |
| `0x0006df60`, `0x00126968`, `0x00126a20`, `0x00126b6c`, `0x000139cc`, `0x000223a0`, `0x0012a564` | Bounds construction/reset/expand/center/containment/overlap/segment: **corrected / matches** | Bounds stores supplied min/max without sorting. Invalid sentinel is exactly +/-0x270f0000; shared Enemy/Lord initializers were propagated to `ResetBounds`. Inclusive comparisons and 150 random geometry cases match. |
| `0x0008132c`, `0x000cfee8`, `0x00081298`, `0x0012ac38` | Public `Plane`, `PlaneDistance`, `PlaneFromPointNormal`: **matches** | Zero/value layout, signed distance, and point/normal construction. |
| `0x00124118`, `0x00124164`, `0x001241bc` | Public `Ray`, `NormalizeRay`, `TransformRay`, `DotDirection`: **matches / corrected** | These are 24-byte origin/direction ray operations, not plane normalization. Direction receives affine translation in `TransformRay`. |
| `0x00129a0c`, `0x0012acb4`, `0x00129ba4`, `0x00129f3c`, `0x00129ce8` | `DistanceToRay`, `DistanceToLine`, `PlaneDistanceAndProject`, `PlaneIntersectRay`, `SegmentIntersectionDistance`: **matches** | Perpendicular/closest point, nested-root result, signed `0x28f` projection branch, parallel/behind rays, and native segment arithmetic. |
| `0x0012ab14`, `0x000cf8ec` | `Slide`, `OutsideFrustum`: **matches** | Exact `0x1028f` projection and each of five planes, including `-w` equality boundaries. |
| `0x0012c9d8`, `0x0012cdd0` | `PointCloud::FromPlane`: **matches** | Each dominant axis, winding, `0x20000000` extent, and original `normal*d` center sign. |
| `0x0012d1c8`, `0x0012d304`, `0x0012fefc`, `0x0012ffc8` | PointCloud deep copy/assignment, `Reversed`, `Allocate`: **matches with ownership-safe value storage** | Independent copies, reversed order, zero allocation, empty input, and repeated operations without native leaks. |
| `0x0012d3bc`, `0x0012d470`, `0x0012d5cc`, `0x0012d648` | `GetPlane`, `Area`, `Bounds`, `Center`: **matches** for valid nonempty input | Exact approximate normalization, fan area, +/-0x270f0000 invalid bounds sentinel, and fixed average. Empty plane/center guards are **intentional portable safety differences**. |
| `0x0012d75c`, `0x0012da7c` | `Optimize`, `Classify`: **matches** for valid input | `0xffbe` collinear threshold, corners, repeated calls, all four classifications, and epsilon boundaries. Empty optimize is a safety no-op; vector ownership fixes the unchanged-case native leak. |
| `0x0012dbd4`, `0x0012e56c` | `ClipPositiveInPlace`, `ClippedPositive`: **intentional portable safety difference** | Native in-place clipping produced zero count in all 100 valid random differential clouds; allocating native output is lost/leaked. Portable intended clipping arithmetic and safe usable output are not represented as native return parity. |
| `0x0012ef20` | **intentionally omitted / corrected** | This is a broken two-sided allocating variant, not a duplicate usable clip. It loses both outputs and leaks them; no invented portable output semantics were assigned. |
| `0x0012fb18` | `Validate` and `PointCloudValidation`: **matches** | One directed fixture for every result 0..6, 100 random native comparisons, and native thresholds/check order. |
| `0x00084380`, `0x000849f8`, `0x00084b10`, `0x000854e4`, `0x00085738`, `0x00085994`, `0x00085c00` | Bezier rebuild/coefficients/Reset/evaluation/refine: **corrected / matches** | Full native object contents match across 60 curves. Curve evaluators do not clamp time. Reset nulls storage but retains point/segment counts; portable empty-storage evaluation guards are safety differences. |
| `0x00084c30`, `0x00085ecc`, `0x00086220`–`0x000883fc` | SPL parsing and CameraPathCollection storage/timing/editing/evaluation: **matches** | Real `1000.spl` is 11×180-byte cubic records plus count, 1,984 bytes. Native parse/append of all bytes matches complete portable contents; 40 collection differential cases cover timing, editing, transforms, removal/reset and bounds. |
| `0x000fc238`, `0x000fc8c0`, `0x000fcf48`, `0x000fd138`, `0x000fd41c`; path `0x0007cc44`/`0x0007ec08`; spot `0x00022570`/`0x000226c8` | Camera, CameraPathController, CameraSpot/DummySpot: **corrected / matches** | Constructor/setter aspect inconsistency, ignored near/far, roll quadrants/narrowing, viewport state, path update order and spot storage agree. Both tangent half angles use signed ASR 1 before narrowing; high-bit native screen/projection fixtures pass. Constructor duplicate streams match; 484 real menu frames retain exact hashes. |

## Resource, texture, renderer, and BSP APIs

Detailed layouts and algorithms are in `resource_parsing_api.md`, `symbian3rd_raster.md`, and
`../formats/sbp_format.md`. Public-consumer coverage is in `test_sdk_resource.cpp`.

| Native address(es) | Portable API and disposition | Native-derived verification |
|---|---|---|
| `0x000d85d4`, `0x000e1a00`, `0x000e1aa0`, `0x000e1b40` | `Texture::LoadStxFile`, `TextureTarget` constructor/load/accessors: **matches**, with **intentional portable safety differences** | Exact stride/height/offset state, native stride-versus-width condition, persistent source-X and greater-than-width wrapping, matching/tiled ownership, repeated load, failed load preserving the old tiled buffer, real `aj_zhiwu_a.stx`, and teardown. Vector ownership, closed error paths, source-exhaustion checks, and clearing the stale reset pixel pointer/size are portable guards. The two constructor bodies map to one implementation. |
| `0x000b446c`, `0x000cec48` | `Renderer::RenderSprite`, `Raster::DrawScaled`: **matches** for projection/setup/scaled consumption, with guarded invalid inputs | Full/custom source rectangles, separate fixed-multiply transform order, near/far equality rejection, exact destination coverage, left clipping, palette intensities 0/15, nearest-neighbor colors, and `0x55550000` depth at Z=3. Null/empty/source-bound guards are portable safety additions. |
| `0x000ce6b8`, `0x000ce804` | `Raster::FillColor16`, `FillColor32`: **matches** for valid spans; **intentional portable safety difference** for clipping and nonpositive counts | Low-half RGB565 writes preserve high/depth data, full 32-bit replacement, horizontal clipping, zero count, and invalid rows. Native do/while and unchecked addressing are documented but not reproduced for invalid calls. |
| `0x000fe03c`, `0x000fe248`, `0x000fe2cc` | `BspDynamicLight`, `AddDynamicLight`, `ClearDynamicLights`, list accessors, and dynamic contribution in `GetLightIntensity`: **matches / corrected** | Zero plane initialization, no ID field, newest-first previous/next topology, 0/1/32/33 allocations, repeated clear/free/reuse, no-lightmap early return, and `0x20000 -> 0x200` through a loaded BSP. Stable `unique_ptr` ownership replaces manual deletion without changing list semantics. |
| `0x000ce8a4`, `0x00102e50`, `0x00102fdc` | Internal clipped setup and scanline-specific BSP routines: **intentionally omitted** | Existing blitter/raster/BSP rendering tests remain the coverage; no duplicate public entrypoints were invented. |

## Input, sound, dialog, and screen-geometry APIs

Public-consumer coverage is in `test_sdk_utility.cpp`. Original no-ops remain empty.

| Native address(es) | Portable API and current disposition | Native-derived verification |
|---|---|---|
| `0x000eeca0` | `Input::SetAnyKeyDown`: **matches** | Raw-byte comparison stores the new value and clears both arrays only on change, including distinct nonzero values; unchanged values preserve transient state. |
| `0x000ef0f0`, `0x000ef1c8`, `0x000ef234`, `0x000ef30c` | `IsAnyKeyFirstDown`, `IsAnyKeyPress`, `IsAnyKeyUp`, `IsAnyKeyDownOrClick`: **matches** | Every slot 1–23, empty/mixed/all-down states, and DOWN_OR_CLICK. UP is true on fresh input and false only when every slot is down. Existing DOWN/CLICK scans retain their behavior. |
| `0x00117108` | `SoundInstance::Reset`: **matches / corrected** | Clears volume, voice, loop, data, distance, and list index; preserves owner, both position vectors, and the ownership flag at `+0x30`. The candidate's claimed position/ownership clears were disproved by disassembly. Tests cover public fields, preserved position-derived distance, stop/reuse, and owning cleanup. Reset deliberately does not stop an assigned voice. |
| `0x000f8430` | `Dialog::SetLinkedDialog` plus link accessors: **matches** | Null/self, another dialog, and repeated relinking. Only this next and target previous are written; old links are not repaired. Links are non-owning. |
| `0x000f8508` | `Dialog::AddElement`, `DialogElementTemplate`, `GetElementTemplate`: **matches** | Exact six-word order, first negative-ID selection, 0/19/20 entries, and full-table no-op. Portable construction deterministically initializes the native constructor's untouched first word to zero as an **intentional portable safety difference**; the other native defaults are retained. No consumer-backed names are invented for the unknown words. |
| `0x000f8690` | `Dialog::SetBlendMode`/`GetBlendMode`: **matches** | Independent native `+0x10` word and all modes 0–5. It is not conflated with per-key blit mode. |
| `0x000f8834`, `0x000f8af0`, `0x000f8bb0`, `0x000fa910`, `0x000fb7d4` | `SetStateKeyFromElement`, `GetElementX/Y`, `SetKeyAndRender`, `SetKeyBlitMode`: **matches / corrected** | Source/target argument order, hidden `-9999`, interpolated `(7,13)`, mode zero, target mutation, and exact output pixel. `SetKeyAndRender` uses the target key index as render time. The native name was corrected from `Dialog_AddStateKey`. |
| `0x000f88b4` | `Dialog::ApplyInterpolatedState`: **matches** for valid runtime tables | Renders each source time, returns completion only after the last key, resets to zero, repeats, and truncates stored time to signed 16 bits. Invalid portable indices return completion as an **intentional portable safety difference** from unchecked native accesses. |
| `0x000fbd7c` | `Dialog::SetCurrentVisual`/`GetCurrentVisual`: **matches with portable ownership** | Lazy first allocation, allocation reuse, every visual field, and source independence. `unique_ptr` replaces manual native deletion. |
| `0x000fb554` | **original empty** | The empty hook remains empty; no new behavior or caller was added. |
| `0x000da7e0`–`0x000da89c` | `S3dPoint` zero value and `Set`: **matches** | Two-int layout, zero defaults, negative coordinates, and duplicate bodies represented once. |
| `0x000da8e0`–`0x000dabdc` | `ScreenRect` zero/explicit-edge/point-plus-size/copy construction and `Zero`: **matches / corrected** | Exact field order, point-plus-size arithmetic, copy/assignment, and zero. `FromPoints` was renamed `FromPointAndSize`; Ghidra uses the four scalar ABI words because by-value structure typing obscured the stack word. |
| `0x000dac38`, `0x000dac74` | `AssignSdtPosition`, `AssignPosition`: **matches / corrected** | Only left/top change. The SDT helper reads source `+8/+12`, hence `SdtAnimationKey::y`/`width`, not `x/y`; no native caller establishes another source type. Names were corrected from `FromSdtRect`/`AssignPoint`. |
| `0x000dacb0`–`0x000daec4` | `Offset`, `OffsetMirrored`, `OffsetMirroredBoth`, `OffsetReverse`, `OffsetReverseBoth`: **matches** | Exact sign tables, independent axes, negative offsets, and wrapping 32-bit addition/subtraction. |
| `0x000daf4c`–`0x000daffc` | `SetLeft`, `SetTop`, `SetPosition`: **matches** | Negative moves preserve native width/height, including the corrected `-5 -> right=-1` fixture. |
| `0x000db090`–`0x000db584` | Equality/inequality, `IsEmpty`, `IsZero`, `Contains`, `Set`, `GetWidth`/`GetHeight`, `Include`, `Clamp`, and ordinary assignment: **matches** | All four fields, inclusive right/bottom containment (including a zero rectangle), empty/inverted/disjoint rectangles, union/intersection, repeated calls, and wrapped dimensions. Blit right/bottom exclusivity remains separate. |

## Base math, sorting, and conversion APIs

| Native address(es) | Portable API | Current disposition and native-derived verification |
|---|---|---|
| `0x0012a0e4` `GetPow2`, `0x0012a17c` `ConvPow2` | Public `GetPow2`/`ConvPow2` in `s3dBaseMath.*` | **matches** on every terminating native input: all 32 exact powers, zero, ordinary non-powers, and `0x80000000`. Existing private BSP equivalents remain unchanged. Native probes wrap and loop forever above `0x80000000`; public `GetPow2` returns `-1` and `ConvPow2` returns `0` there as **intentional portable safety differences**. |
| `0x0009a270`, `0x0009a29c` | `RandomGenerator::SetSeed`/`Next` | **matches / corrected ownership**. The four-byte state holder corresponds to S2D's public `RandomGenerator`, and native BSP light styles as well as game code consume it. It is therefore reusable SDK, not game-only policy. Tests cover wrapping state, reset/reuse, exact seed-0 sequence `38, 7719, 21238, 2437, 8855, 11797`, and all-bits-set input. |
| `0x0009a0dc`, `0x0009a310`, `0x0009a734`, `0x0009ab70`, `0x0009afac`, `0x0009b050`, `0x0009b0a8`, `0x0009b14c`, `0x0009b1a4`, `0x0009b248` | Public `Qsort` and `CompareFunction` in `s3dBaseMath.*` | **matches / corrected classification**. This is S2D's public platform-independent sort, not vendor C-runtime code. The dispatcher supports widths 1/2/4 only. The small-partition helpers are selection sorts, not insertion sorts, and have been renamed in Ghidra. Persistent tests cover empty/singleton/unsupported no-ops, exact duplicate serial order, partitioned/all-equal inputs, and byte/word sorting; 252 additional native differential arrays compared exact final bytes. Index-based traversal is an **intentional portable safety difference** that avoids native before-array pointer formation while preserving valid comparisons and swaps. Existing `std::sort` call sites were not rerouted. |
| `0x00097614` | `ConvertUtf16ToAscii` in `s3dIO.*` | **matches**. Bytewise low-byte truncation, terminator copy, empty strings, high-byte fixtures, unsigned-byte widening in the reverse helper, and returned output pointer are covered. This complements the already public `ConvertAsciiToWide`; FilePak's existing private conversion behavior was not rerouted. |
| `0x000a76dc` `FillMemory` | None; remains runtime-like memory support | **corrected / intentionally omitted**. ARM register flow proves `memset(destination, value, bytes)`, so the former Ghidra names for `bytes` and `value` were reversed. The corrected native prototype is `void *FillMemory(void *destination, int value, uint bytes)`. No new standard-memory wrapper is exposed as SDK. |

`test_sdk_consumer.cpp` links only `soft3d`, not `seven_days_game`, and exercises representative
recovered public APIs without SDL, Ghidra, or an external resource archive.

## Duplicate, empty, runtime, game, and platform exclusions

This section closes the remaining zero-direct-reference candidates. Each row's addresses identify
the exact native bodies reviewed; none should be converted into a new reusable API solely because it
is uncalled.

| Native bodies | Disposition and evidence | Test |
|---|---|---|
| Game constructor/destructor duplicates at `0x0000d5f8`, `0x00013e10`, `0x00014770`, `0x000151a8`, `0x0001e1e0`, `0x0001ee30`, `0x0002259c`, `0x00022800`, `0x00022d34`, `0x000269c0`, `0x00027228`, `0x00029abc`, `0x00032298`, `0x000371c0`, `0x00038234`, `0x0003f824`, `0x00049bdc`, `0x0004acac`, `0x0004b514`, `0x0004d3a8`, `0x0004e7e4`, `0x0005116c`, `0x00052b40`, `0x00053294`, `0x000536bc`, `0x000540ec`, `0x000541ac`, `0x000546ec`, `0x0005488c`, `0x00055004`, `0x00061df0`, `0x0006e148`, `0x00071cd0`, `0x00075c58`, `0x00075df8`, `0x00077da8`, `0x000780a4`, `0x00079384`, `0x00081884`, `0x00082a40`, `0x0008aa5c`, `0x0008ac24`, `0x0008b53c`, `0x0008ee58`, `0x0008eff4`, `0x0008f4dc`, `0x000934e4`, `0x00093848`, `0x00095730`–`0x000959c0` | **duplicate compiled body** and **game-specific**. Native bodies are covered by the game reconstruction. | **X / E**. |
| Other uncalled game methods at `0x0000ea8c`, `0x0001edd4`, `0x00027138`, `0x0003b920`, `0x0003b97c`, `0x0003cecc`, `0x0003f7fc`, `0x0003fc04`, `0x0003fce4`, `0x00049e5c`, `0x0004ac80`, `0x0004b4a4`, `0x0004d2a8`, `0x0004dfa4`, `0x0004e6b8`–`0x0004e7c8`, `0x00050700`, `0x000530d4`–`0x00053ed4`, `0x0006505c`, `0x0006e120`, `0x00075d88`, `0x00077ab8`, `0x00078064`, `0x00078c60`–`0x00080f68`, `0x000829a0`, `0x00082ae0`, `0x0008ab8c`, `0x00093758`, `0x00095a50`, `0x00096030` | **game-specific** (license, player, camera, ControlMap, menu, enemies, triggers, debug console), or **original empty** where the body is empty. They are excluded from reusable Soft3D. Their separate crosswalk is in `../game/game_object_inventory.md`. | **X / E** for SDK; see the game inventory for game-specific verification. |
| `0x0009773c`–`0x00099d6c`: narrow/wide `str*`, `mem*`, integer/float conversion routines | **runtime/vendor** C/C++ library support. Their presence is not evidence of a public Soft3D text API. | **X**. |
| `0x0009b44c`–`0x0009eb64`: complete `Fixed64_*` family | **runtime/vendor** eight-byte integer/64-bit arithmetic support, not 16.16 Soft3D fixed point. Multiplication, division, bit operations, float/double conversion, and compiler-generated identities stay out of `Fixed.hpp`. | **X**. |
| `0x00099f1c`–`0x0009a170` `AspectRatio_Ctor`, `SetDimensions`, `Assign` | **platform-specific** GameView screen-descriptor helper owned by the Symbian application view, not a separate engine SDK class. Camera aspect behavior is already implemented. `IntPow` is separately recovered as useful. | **X**. |
| `0x000a03bc`–`0x000a521c`, `0x000a6378`, `0x000a75ac`–`0x000ad50c`, `0x000adb00`–`0x000ae7a8` | **platform-specific/runtime** socket, IMEI, mixer, Symbian descriptor/session, aligned allocation, memory, file, date, phone/SMS functions. `MemTotal`/`MemRemain` already have portable diagnostics; this does not make the Symbian calls reusable SDK. | **X / E**. |
| `0x000a70d4` `S3dVideo_SetTextColor`, `0x000ed160`, `0x000ed440`, `0x00116da0`, `0x00131328`, `0x001325e8` | **original empty** or identity/destructor shells. | **X**. |
| `0x000838e0`–`0x00087ed0`, `0x000aeee4`, `0x000b3560`, `0x000c9558`, `0x000d41d8`, `0x000d7aa8`, `0x000da7e0`–`0x000db550`, `0x000dc744`, `0x000ddde0`–`0x000de340`, `0x000e1a00`, `0x000e2680`, `0x000e3270`, `0x000e3830`, `0x000e8d0c`, `0x000ed090`–`0x000edd18`, `0x000ee580`, `0x000ef6d0`, `0x000fbdcc`, `0x000fc238`, `0x0010a108`, `0x0011490c`, `0x001183ac`, `0x00119654`, `0x00133810` | **duplicate compiled body** or ordinary C++ value/constructor/destructor lifecycle already represented by portable classes. Useful nonduplicate methods from these families are separately listed above. | **X / E**. |
| `0x001120d0`, `0x00113188`, `0x00116c68`, `0x001311d8`, `0x00132480`, `0x001361b0`, `0x00136258` | Constructor/destructor and RTTI-less C++ lifecycle bodies: **implemented** through normal portable object ownership, not additional SDK functions. `SoundInstance_Reset` is separately recovered above. | **E**. |
| `0x001378d4`–`0x00138b0c`, `0x0013a1d4`, `0x0013a1e4` | Symbian AppView/AppUi/Document and runtime heap/exception thunks: **platform-specific/runtime/vendor**. | **X**. |
| High-address apparent functions `0x00166866`–`0x001ba69a` | **data/false function**, established by native code/data-boundary analysis; false records were removed and are not SDK candidates. | **X**. |
