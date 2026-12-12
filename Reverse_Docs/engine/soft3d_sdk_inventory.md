# Soft3D SDK native-to-portable crosswalk

**Covers:** native addresses, portable owners, ownership dispositions, and doc/test routing.
**Read when:** locating API ownership or checking whether a native facility is intentionally excluded.
**Read instead:** `../conventions.md` for rules; subsystem docs for behavior; `../status/parity/INDEX.md` for audit rows.


## Scope and evidence rules

Addresses and ownership evidence follow `../conventions.md`; **E**/**X** legends are defined there.
Detailed behavioral contracts live in the linked subsystem documents. This file is a crosswalk,
not a development-session log. Historical verification prose is archived in
`../Archive/sessions/soft3d_sdk_inventory_pre_refactor.md`.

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

Multiple compiled native bodies can map to one portable implementation.

| Native address(es) and function family | Portable owner | Disposition | Doc/test link |
|---|---|---|---|
| `0x00010d60`–`0x0001dfdc`, `0x00061ac4`–`0x00061dcc`, `0x000e7a88`, `0x00124244`–`0x001258e0`: 16.16 copy/set/arithmetic/comparison/shift/sqrt/inverse-sqrt/trigonometry/arc tangent/arc sine/arc cosine | `Fixed.hpp` scalar operations, `FixedSin/Cos/Tan`, `FixedArcTangent`, `FixedArcSine`, and `FixedArcCosine` | **implemented**; **E** plus directed fixtures in `test_math.cpp`. | [Coverage] |
| `0x00010f08`–`0x00013c7c`, `0x00127a04`–`0x0012912c`: Vec3 copy/set/zero/add/subtract/scale/dot/cross/length/normalize/rotation/affine transform | `Add`, `Subtract`, `Scale`, `Dot`, `Cross`, `Length`, `Normalize`, `Rotate*`, `Transform` | **implemented**; **E**. | [Coverage] |
| `0x00061a8c`, `0x00061bf8`, `0x00061ca0`, `0x000d74c0`: Vec2 zero/length/dot/copy | `Vec2` value zero/copy plus public `Length`, `Dot`, `SquaredLength`, and `Normalize` | **implemented**; **E**, without changing current game calculations. | [Coverage] |
| `0x0011ac98`, `0x0011b110`, `0x0011b874`, `0x0011d62c`, `0x0011e1bc`, `0x0011dc28`, `0x0011ff7c`, `0x0012116c`, `0x001214b8` | `Matrix4::Identity`, `Multiply`, `Transpose`, `TranslateMatrix`, `RotateXMatrix`, `RotateYMatrix`, `LookAt` | **implemented**; **E**. | [Coverage] |
| `0x00011278`, `0x000139cc`, `0x00013b30`, `0x00013c44`, `0x0002205c`, `0x000223a0`, `0x0006df60`, `0x00126968`–`0x00126b6c`, `0x0012a564` | `Geometry.hpp`: copy/reset/translate/contains/overlaps/expand/center/segment-bounds | **implemented**; **E**. | [Coverage] |
| `0x000838e0`–`0x000883fc` | `BezierCurve3.*`: degree elevation, evaluation/derivatives, collection editing, transforms, timing, SPL load | **implemented**; **E** (`test_spl.cpp`). | [Coverage] |
| `0x000a0348`, `0x000dc450`, `0x000dc478`, `0x000df2c0`, `0x000eeca0` area, `0x000f1270`, `0x000f5460`, `0x00113780` | FilePak entry count, font counts, file-based SBN load, FakeShadow color, indexed music/sound playback | **implemented**, including `Input_SetAnyKeyDown` at `0x000eeca0`; **E**. | [Coverage] |
| `0x000a550c`, `0x000a55ac`, `0x000a560c`, `0x00113310`, `0x001170e0`, `0x00117768`, `0x0011810c`–`0x001194cc` | AudioDevice voice controls/shutdown, SoundInstance volume, Stream validity and Vec2/Vec4 IO | **implemented**; **E**. | [Coverage] |
| `0x000e5a0`/`0x000ea5a0` area, `0x000eaf54`, `0x000ec158`, `0x000ec1dc`, `0x000ec290`, `0x000da050` | Object Euler rotation, bone transform, surface/vertex/triangle/depth-bias accessors | **implemented**; **E**. | [Coverage] |
| `0x000efc60`, `0x000efe64`, `0x000f8248`, `0x000f8344`, `0x000f8c70`–`0x000fbdcc`, `0x000fd138`, `0x000fd41c` | Manager queries, Dialog blits/accessors, Camera projection/viewport | **implemented**; **E**. | [Coverage] |

## Scalar, Color4, vector, and quaternion APIs

Implementations are in `Fixed.*` and `Color.hpp`; duplicate bodies map to one portable implementation.

| Native address(es) and function family | Portable owner | Disposition | Doc/test link |
|---|---|---|---|
| `0x00011158` | `FixedMultiply` | **matches**. | [P04] · [math] |
| `0x000111e4`, `0x00011608`, `0x000116c8`, `0x000115d0` | `AddFixed`, `SubtractFixed`, `NegateFixed`, `AbsFixed` | **matches**. | [P04] · [math] |
| `0x000114dc`, `0x0001151c`, `0x00011654`, `0x00013ab4`, `0x0001de6c` | Native fixed comparisons and portable signed operators | **matches**. | [P04] · [math] |
| `0x0001deac`, `0x0009c608`, `0x0009b908` | `FixedDivide` | **corrected**. | [P04] · [math] |
| `0x000e7a88`, `0x00011230` | `ShiftLeftFixed`, `ShiftRightFixed`, vector shift/normalization call sites | **corrected**. | [P04] · [math] |
| `0x0009a170` | `IntPow` | **matches** except the external zero-divisor boundary. | [P04] · [math] |
| `0x000b5750`, `0x000b58ec`, `0x000cf168`, `0x00112054` | `FixedToInt` | **matches**. | [P04] · [math] |
| `0x000d7588`, `0x000d75ac` | `FixedToIntCeil` | **matches**. | [P04] · [math] |
| `0x000afcb8` | `FixedToUnsignedByte` | **matches**. | [P04] · [math] |
| `0x000afce8` | `FixedReciprocalQuarter` | **matches** for nonzero `(value >> 2)`, including signed extremes. | [P04] · [math] |
| `0x00160080` | `ReciprocalTable` | **matches**. | [P04] · [math] |
| `0x001069f8`, `0x001069a8` | `FixedReciprocalUnsigned16`, `FixedReciprocalSigned16` | **matches**. | [P04] · [math] |
| `0x00106b90`, `0x00106d64` | `FixedReciprocalUnsigned17`, `FixedReciprocalSigned17` | **matches**. | [P04] · [math] |
| `0x00124244`, `0x00061c6c` | `FixedSqrt` | **matches**. | [P04] · [math] |
| `0x00124870`, `0x001279d0` | `FixedInverseSqrt` | **matches**. | [P04] · [math] |
| `0x00061b38`, `0x00124e78`, `0x00061ac4`, `0x00061af4` | `FixedSin`, `FixedCos` | **matches**. | [P04] · [math] |
| `0x00124fb0`, `0x001240e8` | `FixedTan` | **matches**. | [P04] · [math] |
| `0x001a0080`, `0x001a2084` | `FixedSinTable.inc`, `FixedTanTable.inc` | **matches**. | [P04] · [math] |
| `0x00125488`, `0x0012558c` | `FixedArcTangent`, internal `FixedArcTangentUnit` | **corrected** return signedness. | [P04] · [math] |
| `0x00125050`, `0x001258e0`, `0x00125454`, `0x00061bcc` | `FixedArcSine`, `FixedToAngle`, `FixedArcCosine` | **corrected** declarations; arithmetic matches. | [P04] · [math] |
| `0x00125914`, `0x001261f4` | `Color4Clamp`, `Color4ClampRGB` | **matches / corrected**. | [P04] · [math] |
| `0x00125bb8`, `0x001263f4` | `Color4Negate`, `Color4NegateRGB` | **matches / corrected**. | [P04] · [math] |
| `0x00125cc4`, `0x001264c4` | `Color4AdjustContrast`, `Color4AdjustContrastRGB` | **matches / corrected**. | [P04] · [math] |
| `0x00125e70`, `0x00126658` | `Color4AdjustSaturation`, `Color4AdjustSaturationRGB` | **corrected / recovered**. | [P04] · [math] |
| `0x00126060`, `0x00126830` | `Color4Lerp`, `Color4LerpRGB` | **matches / corrected**. | [P04] · [math] |
| `0x0001dda4`, `0x00061d0c`, `0x000e4990` | `PackRgb565`, `ExpandRgb565` | **matches**. | [P04] · [math] |
| `0x00061a8c`, `0x000d74c0` | `Vec2` default zero/copy | **implemented** by the value type; no unnecessary duplicate algorithm. | [P04] · [math] |
| `0x00061bf8`, `0x00061ca0`, `0x0012968c`, `0x00129200` | `Length(Vec2)`, `Dot(Vec2)`, `SquaredLength(Vec2)`, `Normalize(Vec2)` | **matches**. | [P04] · [math] |
| `0x001292a0`, `0x001293c0`, `0x0012959c` | `Transform(Matrix4,Vec2)`, `TransformPerspective(Matrix4,Vec2)`, `TransformDirection(Matrix4,Vec2)` | **matches**. | [P04] · [math] |
| `0x00127ffc` | `LerpVec3` | **matches**. | [P04] · [math] |
| `0x00128074`, `0x00128114` | `MultiplyComponents`, `AddComponents` | **matches**, including the original repeated-`input.x` behavior for all three outputs. | [P04] · [math] |
| `0x00128d5c`, `0x00128a1c` | `TransformDirection(Matrix4,Vec3)`, `TransformPerspective(Matrix4,Vec3)` | **matches**. | [P04] · [math] |
| `0x001296f4` | `SquaredDistance` | **matches**. | [P04] · [math] |
| `0x0012a1f8` | `Vec3AngleXZ` | **matches**. | [P04] · [math] |
| `0x00126c40`/`0x0012afa8`, `0x00126e54`/`0x0012b0a0`, `0x00126f30`/`0x0012b17c`, `0x00127418`/`0x0012b24c` | `NormalizeVec4`, `Length(Vec4)`, `SquaredLength(Vec4)`, `Dot(Vec4)` | **matches**; duplicate bodies documented. | [P04] · [math] |
| `0x00126d38` | `DivideVec4ByW` | **matches**. | [P04] · [math] |
| `0x00127000` | `Cross3` | **matches**. | [P04] · [math] |
| `0x001274ec` | `LerpVec4` | **matches**. | [P04] · [math] |
| `0x001300cc` | `NormalizeRobust` | **matches**. | [P04] · [math] |
| `0x0012ad38`, `0x0012ade8`, `0x0012ae8c` | `QuaternionIdentity`, `QuaternionConjugate`, `QuaternionInverse` | **matches**. | [P04] · [math] |
| `0x0012b320` | `QuaternionFromAxisAngle` | **matches**. | [P04] · [math] |
| `0x0012b40c` | `QuaternionFromMatrix` | **matches**. | [P04] · [math] |
| `0x0012bbe0` | `QuaternionFromEuler` | **matches**. | [P04] · [math] |
| `0x0012bf1c` | `QuaternionLerp` | **matches**. | [P04] · [math] |
| `0x0012c2a4` | `QuaternionToAxisAngle` | **matches**. | [P04] · [math] |

## Matrix, projection, ray, plane, and point-cloud APIs

Detailed contracts and safety differences are in `soft3d_geometry.md`.

| Native address(es) | Portable owner | Disposition | Doc/test link |
|---|---|---|---|
| `0x0011b804`, `0x0011b708`, `0x0011b370` | `Determinant2x2`, nine-scalar `Determinant3x3`, `Determinant` | **matches** | [P04] · [math] · [geometry] · [SPL] |
| `0x0011be64`, `0x001291c8` | `Inverse` | **matches** | [P04] · [math] · [geometry] · [SPL] |
| `0x0011cc90` | `Inverse3x3` | **intentional portable safety difference** | [P04] · [math] · [geometry] · [SPL] |
| `0x0011b874`, `0x0011bbac` | `Transpose`, `Transpose3x3` | **corrected / recovered** | [P04] · [math] · [geometry] · [SPL] |
| `0x0011d2d4`, `0x0011d3f0`, `0x0011d698` | `ScaleMatrix` mutation/factory and `TranslationMatrix` | **matches** | [P04] · [math] · [geometry] · [SPL] |
| `0x0011d8d4`, `0x0011de74`, `0x0011e408`, `0x0011e750` | `RotateX`, `RotateY`, `RotateZ` and `RotateZMatrix` | **matches** | [P04] · [math] · [geometry] · [SPL] |
| `0x0011e99c`, `0x0011f2a8` | `RotateEuler`, `EulerMatrix` | **matches / corrected** | [P04] · [math] · [geometry] · [SPL] |
| `0x0011f6e0`, `0x0011ff7c` | `RotateAxis`, `AxisRotationMatrix` | **matches / corrected** | [P04] · [math] · [geometry] · [SPL] |
| `0x0011ac98` | `Multiply` | **matches** | [P04] · [math] · [geometry] · [SPL] |
| `0x00120344`, `0x00120c50` | `RotateQuaternion`, `QuaternionRotationMatrix` | **corrected / recovered** | [P04] · [math] · [geometry] · [SPL] |
| `0x0012116c`, `0x001214b8` | `LookAt`, `LookAtNegativeZ` | **corrected / recovered** | [P04] · [math] · [geometry] · [SPL] |
| `0x00121738`, `0x00121a08` | `OrthographicMatrix`, `OrthographicMatrixNegativeDepth` | **matches / corrected** | [P04] · [math] · [geometry] · [SPL] |
| `0x00121cc8`, `0x00122040` | `OrthographicBoundsMatrix`, `OrthographicBoundsMatrixNegativeDepth` | **matches / corrected** | [P04] · [math] · [geometry] · [SPL] |
| `0x001223ac`, `0x00122674` | `PerspectiveTanMatrixPositiveDepth`, `PerspectiveTanMatrix` | **corrected / recovered** | [P04] · [math] · [geometry] · [SPL] |
| `0x00122930`, `0x00122bf0` | `PerspectiveMatrix`, `PerspectiveMatrixNegativeDepth` | **matches / corrected** | [P04] · [math] · [geometry] · [SPL] |
| `0x00122ea4`, `0x00123208` | `FrustumMatrix`, `FrustumMatrixNegativeDepth` | **matches / corrected** | [P04] · [math] · [geometry] · [SPL] |
| `0x00123564` | `ViewportMatrix` | **matches / corrected** | [P04] · [math] · [geometry] · [SPL] |
| `0x00123bf4` | `ReflectionMatrix` | **matches** | [P04] · [math] · [geometry] · [SPL] |
| `0x000ec4a4`, `0x00123820`, `0x00123f80` | `AxesMatrix`, `PlaneProjectionMatrix`, `MatrixFromValues` | **matches / corrected** | [P04] · [math] · [geometry] · [SPL] |
| `0x00127678`, `0x0012c47c` | `TransformVec4`, `QuaternionToMatrix` | **matches** | [P04] · [math] · [geometry] · [SPL] |
| `0x00130414` | `TransformInverse` | **corrected** | [P04] · [math] · [geometry] · [SPL] |
| `0x00128f50`, `0x0012907c` | `Project`, `Unproject` | **corrected / matches** | [P04] · [math] · [geometry] · [SPL] |
| `0x0006df60`, `0x00126968`, `0x00126a20`, `0x00126b6c`, `0x000139cc`, `0x000223a0`, `0x0012a564` | Bounds construction/reset/expand/center/containment/overlap/segment | **corrected / matches** | [P04] · [math] · [geometry] · [SPL] |
| `0x0008132c`, `0x000cfee8`, `0x00081298`, `0x0012ac38` | Public `Plane`, `PlaneDistance`, `PlaneFromPointNormal` | **matches** | [P04] · [math] · [geometry] · [SPL] |
| `0x00124118`, `0x00124164`, `0x001241bc` | Public `Ray`, `NormalizeRay`, `TransformRay`, `DotDirection` | **matches / corrected** | [P04] · [math] · [geometry] · [SPL] |
| `0x00129a0c`, `0x0012acb4`, `0x00129ba4`, `0x00129f3c`, `0x00129ce8` | `DistanceToRay`, `DistanceToLine`, `PlaneDistanceAndProject`, `PlaneIntersectRay`, `SegmentIntersectionDistance` | **matches** | [P04] · [math] · [geometry] · [SPL] |
| `0x0012ab14`, `0x000cf8ec` | `Slide`, `OutsideFrustum` | **matches** | [P04] · [math] · [geometry] · [SPL] |
| `0x0012c9d8`, `0x0012cdd0` | `PointCloud::FromPlane` | **matches** | [P04] · [math] · [geometry] · [SPL] |
| `0x0012d1c8`, `0x0012d304`, `0x0012fefc`, `0x0012ffc8` | PointCloud deep copy/assignment, `Reversed`, `Allocate` | **matches with ownership-safe value storage** | [P04] · [math] · [geometry] · [SPL] |
| `0x0012d3bc`, `0x0012d470`, `0x0012d5cc`, `0x0012d648` | `GetPlane`, `Area`, `Bounds`, `Center` | **matches** for valid nonempty input | [P04] · [math] · [geometry] · [SPL] |
| `0x0012d75c`, `0x0012da7c` | `Optimize`, `Classify` | **matches** for valid input | [P04] · [math] · [geometry] · [SPL] |
| `0x0012dbd4`, `0x0012e56c` | `ClipPositiveInPlace`, `ClippedPositive` | **intentional portable safety difference** | [P04] · [math] · [geometry] · [SPL] |
| `0x0012ef20` | None | **intentionally omitted / corrected** | [P04] · [math] · [geometry] · [SPL] |
| `0x0012fb18` | `Validate` and `PointCloudValidation` | **matches** | [P04] · [math] · [geometry] · [SPL] |
| `0x00084380`, `0x000849f8`, `0x00084b10`, `0x000854e4`, `0x00085738`, `0x00085994`, `0x00085c00` | Bezier rebuild/coefficients/Reset/evaluation/refine | **corrected / matches** | [P04] · [math] · [geometry] · [SPL] |
| `0x00084c30`, `0x00085ecc`, `0x00086220`–`0x000883fc` | SPL parsing and CameraPathCollection storage/timing/editing/evaluation | **matches** | [P04] · [math] · [geometry] · [SPL] |
| `0x000fc238`, `0x000fc8c0`, `0x000fcf48`, `0x000fd138`, `0x000fd41c`; path `0x0007cc44`/`0x0007ec08`; spot `0x00022570`/`0x000226c8` | Camera, CameraPathController, CameraSpot/DummySpot | **corrected / matches** | [P04] · [math] · [geometry] · [SPL] |

## Resource, texture, renderer, and BSP APIs

Detailed layouts and algorithms are in `resource_parsing_api.md`, `symbian3rd_raster.md`, and
`../formats/sbp_format.md`.

| Native address(es) | Portable owner | Disposition | Doc/test link |
|---|---|---|---|
| `0x000d85d4`, `0x000e1a00`, `0x000e1aa0`, `0x000e1b40` | `Texture::LoadStxFile`, `TextureTarget` constructor/load/accessors | **matches**, with **intentional portable safety differences** | [Coverage] · [sdk-resource] |
| `0x000b446c`, `0x000cec48` | `Renderer::RenderSprite`, `Raster::DrawScaled` | **corrected in P19** for view-projection-only homogeneous-W projection and model independence, with guarded invalid inputs | [Coverage] · [sdk-resource] |
| `0x000ce6b8`, `0x000ce804` | `Raster::FillColor16`, `FillColor32` | **matches** for valid spans; **intentional portable safety difference** for clipping and nonpositive counts | [Coverage] · [sdk-resource] |
| `0x000fe03c`, `0x000fe248`, `0x000fe2cc` | `BspDynamicLight`, `AddDynamicLight`, `ClearDynamicLights`, list accessors, and dynamic contribution in `GetLightIntensity` | **matches / corrected** | [Coverage] · [sdk-resource] |
| `0x000ce8a4`, `0x00102e50`, `0x00102fdc` | Internal clipped setup and scanline-specific BSP routines | **intentionally omitted** | [Coverage] · [sdk-resource] |

## Input, sound, dialog, and screen-geometry APIs

Original no-ops remain empty.

| Native address(es) | Portable owner | Disposition | Doc/test link |
|---|---|---|---|
| `0x000eeca0` | `Input::SetAnyKeyDown` | **matches** | [Coverage] · [sdk-utility] |
| `0x000ef0f0`, `0x000ef1c8`, `0x000ef234`, `0x000ef30c` | `IsAnyKeyFirstDown`, `IsAnyKeyPress`, `IsAnyKeyUp`, `IsAnyKeyDownOrClick` | **matches** | [Coverage] · [sdk-utility] |
| `0x00117108` | `SoundInstance::Reset` | **matches / corrected** | [Coverage] · [sdk-utility] |
| `0x000f8430` | `Dialog::SetLinkedDialog` plus link accessors | **matches** | [Coverage] · [sdk-utility] |
| `0x000f8508` | `Dialog::AddElement`, `DialogElementTemplate`, `GetElementTemplate` | **matches** | [Coverage] · [sdk-utility] |
| `0x000f8690` | `Dialog::SetBlendMode`/`GetBlendMode` | **matches** | [Coverage] · [sdk-utility] |
| `0x000f8834`, `0x000f8af0`, `0x000f8bb0`, `0x000fa910`, `0x000fb7d4` | `SetStateKeyFromElement`, `GetElementX/Y`, `SetKeyAndRender`, `SetKeyBlitMode` | **matches / corrected** | [Coverage] · [sdk-utility] |
| `0x000f88b4` | `Dialog::ApplyInterpolatedState` | **matches** for valid runtime tables | [Coverage] · [sdk-utility] |
| `0x000fbd7c` | `Dialog::SetCurrentVisual`/`GetCurrentVisual` | **matches with portable ownership** | [Coverage] · [sdk-utility] |
| `0x000fb554` | None | **original empty** | [Coverage] · [sdk-utility] |
| `0x000da7e0`–`0x000da89c` | `S3dPoint` zero value and `Set` | **matches** | [Coverage] · [sdk-utility] |
| `0x000da8e0`–`0x000dabdc` | `ScreenRect` zero/explicit-edge/point-plus-size/copy construction and `Zero` | **matches / corrected** | [Coverage] · [sdk-utility] |
| `0x000dac38`, `0x000dac74` | `AssignSdtPosition`, `AssignPosition` | **matches / corrected** | [Coverage] · [sdk-utility] |
| `0x000dacb0`–`0x000daec4` | `Offset`, `OffsetMirrored`, `OffsetMirroredBoth`, `OffsetReverse`, `OffsetReverseBoth` | **matches** | [Coverage] · [sdk-utility] |
| `0x000daf4c`–`0x000daffc` | `SetLeft`, `SetTop`, `SetPosition` | **matches** | [Coverage] · [sdk-utility] |
| `0x000db090`–`0x000db584` | Equality/inequality, `IsEmpty`, `IsZero`, `Contains`, `Set`, `GetWidth`/`GetHeight`, `Include`, `Clamp`, and ordinary assignment | **matches** | [Coverage] · [sdk-utility] |

## Base math, sorting, and conversion APIs

| Native address(es) and function family | Portable owner | Disposition | Doc/test link |
|---|---|---|---|
| `0x0012a0e4` `GetPow2`, `0x0012a17c` `ConvPow2` | Public `GetPow2`/`ConvPow2` in `s3dBaseMath.*` | **matches** on every terminating native input: all 32 exact powers, zero, ordinary non-powers, and `0x80000000`. | [P04] · [math] · [sdk-consumer] |
| `0x0009a270`, `0x0009a29c` | `RandomGenerator::SetSeed`/`Next` | **matches / corrected ownership**. | [P04] · [math] · [sdk-consumer] |
| `0x0009a0dc`, `0x0009a310`, `0x0009a734`, `0x0009ab70`, `0x0009afac`, `0x0009b050`, `0x0009b0a8`, `0x0009b14c`, `0x0009b1a4`, `0x0009b248` | Public `Qsort` and `CompareFunction` in `s3dBaseMath.*` | **matches / corrected classification**. | [P04] · [math] · [sdk-consumer] |
| `0x00097614` | `ConvertUtf16ToAscii` in `s3dIO.*` | **matches**. | [P04] · [math] · [sdk-consumer] |
| `0x000a76dc` `FillMemory` | None; remains runtime-like memory support | **corrected / intentionally omitted**. | [P04] · [math] · [sdk-consumer] |


`test_sdk_consumer.cpp` links only `soft3d`, not `seven_days_game`, and needs no SDL, Ghidra, or
external resource archive.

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

[Coverage]: ../status/parity/INDEX.md#coverage-matrix
[P04]: ../status/parity/P04.md
[math]: ../../Reversed_Game/tests/test_math.cpp
[geometry]: ../../Reversed_Game/tests/test_geometry.cpp
[SPL]: ../../Reversed_Game/tests/test_spl.cpp
[sdk-resource]: ../../Reversed_Game/tests/test_sdk_resource.cpp
[sdk-utility]: ../../Reversed_Game/tests/test_sdk_utility.cpp
[sdk-consumer]: ../../Reversed_Game/tests/test_sdk_consumer.cpp
