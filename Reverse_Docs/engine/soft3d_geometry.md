# Soft3D matrix, projection, ray, plane, and point-cloud APIs

**Covers:** Soft3D matrix, projection, ray, plane, and point-cloud APIs.
**Read when:** working on this format, subsystem, analysis, or its native evidence.
**Read instead:** `../README.md` for navigation; `../conventions.md` for shared evidence and status rules.


## Scope and native types

This document records the useful matrix/geometry surface cross-referenced by
`soft3d_sdk_inventory.md`. Existing `BezierCurve3`, `CameraPathCollection`, `CameraPathController`,
`CameraSpot`, and SPL storage/editing/bounds/timing implementations were rechecked against the
inventory and required no additional API.

All arithmetic uses signed 16.16 fixed point with native wrapping and truncation. `Matrix4::values`
retains the native storage order: a Vec3 transform computes rows `(0,4,8,12)`, `(1,5,9,13)`, and
`(2,6,10,14)`. The public portable types are:

```cpp
struct Plane {
    Vec3 normal;
    Fixed distance;
};

struct Ray {
    Vec3 origin;
    Vec3 direction;
};

class PointCloud {
    std::vector<Vec3> points;
};
```

The corresponding native layouts are 16 bytes for `Plane`, 24 bytes for `Ray`, and an 8-byte
count/pointer pair for `PointCloud`. Ghidra contains these structures and corrected prototypes.
`Bounds(minimum, maximum)` and native `ObjectBounds_Set` (`0x0006df60`) store the supplied vectors
directly without sorting their components. `ResetBounds`/`ObjectBounds_Invalid` (`0x00126968`) uses
`+0x270f0000` for every minimum component and `-0x270f0000` for every maximum component, not the
host `INT32_MAX`/`INT32_MIN` sentinels. Plane distance is `dot(normal, point) + distance`
(`0x00081298`). `PlaneFromPointNormal` (`0x0012ac38`) stores the supplied normal and
`-dot(point, normal)`.

## Matrix operations

`Fixed.cpp` exposes native-order determinant and cofactor operations:

- `Determinant2x2` (`0x0011b804`) and the nine-scalar `Determinant3x3` (`0x0011b708`) are the minor
  primitives.
- `Determinant` (`0x0011b370`) expands the full 4x4 matrix in the native operation order.
- `Inverse` (`0x0011be64`, zero-initializing wrapper `0x001291c8`) writes all 16
  cofactor/inverse-determinant products. A zero determinant produces an all-zero result through the
  recovered `FixedDivide(1,0)` behavior.
- `Inverse3x3` (`0x0011cc90`) is a separate operation, not a duplicate full inverse. It copies the
  input when `abs(determinant) < 0x28f`; otherwise it computes only the upper-left nine outputs. The
  portable value return deterministically zero-initializes the other seven entries instead of
  exposing uninitialized native output storage.
- `Transpose` maps the full 4x4 body at `0x0011b874`. `Transpose3x3` is the distinct body at
  `0x0011bbac`: separate output transposes only the upper-left nine entries and preserves the other
  seven. Its in-place branch transposes those nine entries but additionally swaps entries 7 and 13;
  the extra swap is intentional bug-for-bug behavior.

Factory and mutation pairs preserve native argument order and per-element rounding:

| Portable API | Native body/bodies | Contract |
|---|---|---|
| `TranslationMatrix` | `0x0011d698` | Identity with explicit XYZ translation. |
| `ScaleMatrix(x,y,z)` | `0x0011d3f0` | Diagonal scale factory. |
| `ScaleMatrix(matrix,x,y,z)` | `0x0011d2d4` | Scales entries 0/4/8/12 by X, 1/5/9/13 by Y, and 2/6/10/14 by Z, including the translation column. |
| `RotateX`, `RotateY`, `RotateZ` | `0x0011d8d4`, `0x0011de74`, `0x0011e408` | In-place single-axis multiplication with cached input pairs. |
| `RotateXMatrix`, `RotateYMatrix`, `RotateZMatrix` | reachable factories plus `0x0011e750` | Native table-driven entries; sine peak is `0xffff` in the faithful table configuration. |
| `EulerMatrix`, `RotateEuler` | `0x0011f2a8`, `0x0011e99c` | Three-angle XYZ coefficient set and in-place application. These are not axis-angle routines. |
| `AxisRotationMatrix`, `RotateAxis` | `0x0011ff7c`, `0x0011f6e0` | Axis-angle coefficients, including their native entry signs and rounding, followed by in-place application. |
| `AxesMatrix` | `0x000ec4a4` | Interleaves axis components in native storage order without normalization. |
| `PlaneProjectionMatrix` | `0x00123820` | `I - coefficients * normal` outer-product form, including translation from coefficient `w`; not a rotation-axis factory. |
| `ReflectionMatrix` | `0x00123bf4` | `I - 2*n*n^T`, translation `-2*d*n`. |
| `MatrixFromValues` | `0x00123f80` | Assigns 16 scalar arguments in increasing native index order. |
| `QuaternionToMatrix` | `0x0012c47c` | Unit-oriented doubled-product conversion with homogeneous final row/column. |
| `QuaternionRotationMatrix`, `RotateQuaternion` | `0x00120c50`, `0x00120344` | General squared-norm quaternion matrix, opposite skew signs, `m[15]=x²+y²+z²+w²`; mutation updates the first three columns across four rows, preserves translation XYZ, and scales entry 15. |

`Multiply` retains its existing 64-bit product accumulation per output. The recovered in-place
rotation functions instead perform individual fixed multiplies and adds, so they must not be
replaced by `Multiply` when exact truncation matters.

`LookAt` maps `0x0012116c`: forward is `normalize(target-position)`. Its fallback tests each raw
signed right-vector component against `<= 0x4000` without taking an absolute value, then shifts all
three left eight bits before normalization. `LookAtNegativeZ` maps the separate `0x001214b8` body:
forward is `normalize(position-target)` and there is no fallback. The two conventions are not
interchangeable.

## Projection, viewport, and homogeneous transforms

The sign variants are observably different and remain separate portable APIs:

| Native address | Portable API | Exact convention |
|---|---|---|
| `0x00121738` | `OrthographicMatrix` | `2/width`, `2/height`, `1/(far-near)`, translation `-near*depth`. |
| `0x00121a08` | `OrthographicMatrixNegativeDepth` | `1/(near-far)`, translation `near*depth`. |
| `0x00121cc8` | `OrthographicBoundsMatrix` | Off-center orthographic XY terms with `-2` numerators and positive far-minus-near depth. |
| `0x00122040` | `OrthographicBoundsMatrixNegativeDepth` | Same bounded XY construction, distinct negative-depth terms. |
| `0x001223ac` | `PerspectiveTanMatrixPositiveDepth` | Camera convention: reciprocal tangent half-angle, aspect division, `m[11]=1`, `far/(far-near)`, translation `-near*depth`. |
| `0x00122674` | `PerspectiveTanMatrix` | Reciprocal tangent half-angle, aspect division, `m[11]=-1`, `far/(near-far)`, translation `near*depth`. |
| `0x00122930` | `PerspectiveMatrix` | `2*near/width`, `2*near/height`, `far/(far-near)`, `m[11]=1`, translation `-near*depth`. |
| `0x00122bf0` | `PerspectiveMatrixNegativeDepth` | Distinct negative depth/w convention; not a compiled duplicate. |
| `0x00122ea4` | `FrustumMatrix` | Perspective left/right/bottom/top/near/far construction. |
| `0x00123208` | `FrustumMatrixNegativeDepth` | Distinct denominator and depth/w signs. |
| `0x00123564` | `ViewportMatrix` | Actual viewport mapping. Integer half-width/height truncate before fixed conversion; `m[10]=far-near` is not rescaled. |

Zero spans retain `FixedDivide`'s zero result. `TransformVec4` (`0x00127678`) computes all four
homogeneous outputs with strided native rows. `TransformInverse` (`0x00130414`) first applies the
full native inverse, but then uses **contiguous** inverse entries 0–3 for output X, 4–7 for Y, 8–11
for Z, and 12–15 for W. It must not delegate to `TransformVec4`.

`Project` (`0x00128f50`) converts the input through `Vec4_FromVec3` (`0x000e7980`) to `(x,y,z,0)`,
not `(x,y,z,1)`. It applies world/view/projection, divides XYZ by computed `w`, and then applies the
affine viewport transform. Identity matrices therefore return zero through `FixedDivide(1,0)`, and
ordinary affine Project/Unproject round trips are not expected. `Unproject` (`0x0012907c`) applies
affine inverse viewport/projection/view/world transforms in that order and performs no final
homogeneous divide.

## Ray, plane, frustum, and slide operations

The functions at `0x00124118`–`0x001241bc` operate on `Ray`, not `Plane`:

- `NormalizeRay` normalizes direction and copies origin.
- `TransformRay` applies the same affine Vec3 transform to origin and direction. Direction therefore
  receives translation; this is not inverse-transpose or direction-only transformation.
- `DotDirection` dots the direction with a supplied vector.

`DistanceToRay` (`0x00129a0c`) assumes the native direction scaling, computes the perpendicular
length, and optionally returns the projected point. If length is at most `0x28f`, the optional
closest point is the original input point. `DistanceToLine` (`0x0012acb4`) intentionally applies
another `FixedSqrt` to that already returned length.

`PlaneDistanceAndProject` (`0x00129ba4`) returns signed plane distance. Its optional projection
copies the input when `distance <= 0x28f` without taking an absolute value; negative distances
therefore take that copy path. `PlaneIntersectRay` (`0x00129f3c`) treats `abs(dot(normal,direction))
< 0x28f` as parallel and returns the origin's plane distance. Otherwise it writes `origin -
direction * (planeDistance/denominator)` and returns zero; behind-origin intersections are not
rejected. `SegmentIntersectionDistance` (`0x00129ce8`) preserves the native parallel test, plane
construction, nested-root wrapper, and closest-point arithmetic.

`Slide` (`0x0012ab14`) returns `value - normal * dot(value,normal) * 0x1028f`. The `0x1028f` factor
is preserved exactly. `OutsideFrustum` (`0x000cf8ec`) checks five planes in order and rejects when
distance is strictly less than `-point.w`; equality is inside. Its point input is Vec4 storage, with
XYZ used for distance.

## PointCloud ownership and algorithms

Portable `PointCloud` uses value ownership and deep copies. The native count/pointer algorithms map
as follows:

- `FromPlane` (`0x0012c9d8`, duplicate `0x0012cdd0`) chooses a seed axis from the dominant absolute
  normal component, builds a tangent and cross-product bitangent, and emits four corners with extent
  `0x20000000`. The center is `normal * distance`, including the original positive-distance sign.
- `Allocate`, ordinary copy/assignment, and `Reversed` (`0x0012fefc`, `0x0012ffc8`, `0x0012d1c8`,
  `0x0012d304`) are represented by vector allocation, deep value copies, and reverse iteration.
- `GetPlane` (`0x0012d3bc`) uses the normalized cross product of the first two edges and
  `-dot(first,normal)`. `Area` (`0x0012d470`) sums half-length fan-triangle cross products.
- `Bounds` and `Center` (`0x0012d5cc`, `0x0012d648`) retain the invalid-bounds sentinel and fixed
  average. Empty portable centers return zero instead of performing native division by zero.
- `Optimize` (`0x0012d75c`) removes a vertex when the normalized incoming/outgoing dot is at least
  `0xffbe`. Portable ownership also fixes the native temporary-buffer leak when no vertex is
  removed.
- `Classify` (`0x0012da7c`) returns positive=1, negative=2, spanning=3, or on-plane=4 using strict
  epsilon comparisons.
- `ClipPositiveInPlace` (`0x0012dbd4`) and `ClippedPositive` (intended arithmetic of `0x0012e56c`)
  retain positive/on-plane vertices and insert edge intersections in native traversal order.
  Axis-normal components exactly equal to +/-1 use `-distance`/`distance` for the intersection
  coordinate; other components use the native fraction and interpolation.
- `Validate` (`0x0012fb18`) returns 0=valid, 1=too few points, 2=small area, 3=large coordinate,
  4=short edge, 5=nonplanar, or 6=concave. Thresholds are area `1.0`, planarity `0x1999`,
  short-edge/convexity `0x28f`, and coordinate magnitude `0x20000000`, in the native check order.

The native in-place/allocating clipping bodies contain invalid count/allocation/copy lifetime
behavior. The allocating body stores its allocated result only in a dead parameter slot and leaks
it. Portable clipping implements the intended arithmetic with safe vector ownership and returns a
value; these are intentional portable safety differences, not claims that the original routines
returned usable clouds. The two-sided allocating variant `0x0012ef20` loses both outputs and leaks
them, so it is intentionally omitted rather than assigned invented observable output semantics.

Empty `GetPlane`, `Optimize`, and clipping return a zero plane/no-op/empty cloud respectively
instead of reproducing native out-of-bounds access or modulo-by-zero behavior. These guards affect
only newly exposed unused APIs; reachable gameplay call sites were not rerouted.

## A320 arithmetic differences

Cross-binary instruction review found a coherent alternate arithmetic implementation on A320. These are
version differences with unknown direction, not reasons to change the ARM-faithful portable baseline.

- `FixedMultiply` uses absolute-limb products and a different post-fold mask. `FixedDivide` uses
  soft-float conversion/multiply/divide/result conversion at `0x80a43634` instead of ARM's restoring
  Fixed64 divider. Consequences include float32 rounding, signed-saturation on nonzero/zero, different
  high-quotient folding, and different overflow results. For example ARM folds
  `0x40000000 / 0x4000` to 1 while A320 returns `0x10000`; `0x12345678 / 1` returns
  `0x56781234` on ARM versus `0x12345680` on A320. Zero divided by zero returns zero on both.
- A320's `DotVec3` completes and masks each product before addition instead of extracting once from a
  signed 64-bit sum. Matrix multiplication, affine transforms, LookAt translations, Plane distance,
  Slide, and Project/Unproject inherit that per-product truncation. Three products `0x94 * 0x94`
  therefore produce 1 on ARM and 0 on A320.
- Variable shifts use the MIPS five-bit register-count mask. ARM's low-eight-bit behavior returns zero
  for left shifts and sign-fills for right shifts at counts 32–255, while A320 masks those counts to
  five bits. Counts 0–31 and 256 agree.

Portable retains ARM's direct product-bit extraction, restoring divider, single-accumulation dot rows,
and low-eight-bit shift counts, with existing host-UB guards and native-derived regressions.

## Verification

Verification: [`test_math.cpp`](../../Reversed_Game/tests/test_math.cpp), [`test_geometry.cpp`](../../Reversed_Game/tests/test_geometry.cpp); native evidence and dispositions: [P04](../status/parity/P04.md); current matrix: [recorded baseline](../status/human_validation.md#recorded-reproduction-baseline).

## Parity native behavior

These scoped native-behavior records belong to the parity rows in `../status/parity/P04.md`. Dispositions and tests are not repeated here.

| ID | Scoped native behavior and branches |
|---|---|
| <a id="p04-s01"></a>**P04-S01** | SMULL followed by LSR/OR selects product bits 16–47 with wrapping. |
| <a id="p04-s02"></a>**P04-S02** | Zero denominator returns zero. Equal highest-set-bit positions suppress quotient 1; quotient bits use `index & 31` and fold into the low word with OR before sign wrapping. |
| <a id="p04-s03"></a>**P04-S03** | 32-bit `add`, wrapping both signs. |
| <a id="p04-s04"></a>**P04-S04** | `rsb right,left` computes left-right with wrapping. |
| <a id="p04-s05"></a>**P04-S05** | `rsb value,#0`; `INT32_MIN` is unchanged. |
| <a id="p04-s06"></a>**P04-S06** | `asr #31`, conditional XOR/subtract sign-mask idiom; `INT32_MIN` is unchanged. |
| <a id="p04-s07"></a>**P04-S07** | CMP followed by signed `lt/le/gt/ge`, never unsigned `lo/ls/hi/hs`. |
| <a id="p04-s08"></a>**P04-S08** | Exponent zero returns 1; positive exponents repeatedly wrap MUL; negative exponents return `1 / wrappedPower`, except explicit zero base returns 0. |
| <a id="p04-s09"></a>**P04-S09** | Native calls imported `__aeabi_idivmod` for `1 / 0`; portable returns 0. |
| <a id="p04-s10"></a>**P04-S10** | ASR 16 floors negative fractions and preserves both signed extremes. |
| <a id="p04-s11"></a>**P04-S11** | Wrapped `value + 0xffff`, then ASR 16. |
| <a id="p04-s12"></a>**P04-S12** | ASR 16 then `& 0xff`. |
| <a id="p04-s13"></a>**P04-S13** | Pointer input; ASR 16 then LSL/ASR 16 sign-extends a signed short. |
| <a id="p04-s14"></a>**P04-S14** | Signed `0x40000000 / (value >> 2)`, truncating toward zero. |
| <a id="p04-s15"></a>**P04-S15** | Native calls imported signed division with denominator zero; portable returns 0. |
| <a id="p04-s16"></a>**P04-S16** | Entry 0 is `0x7fffffff`; entry i>0 is unsigned `0x40000000 / i`. |
| <a id="p04-s17"></a>**P04-S17** | Seven unsigned range branches; 16-bit index truncation and arithmetic result shifts; zero produces `0xfffffffc`. |
| <a id="p04-s18"></a>**P04-S18** | `value <= 0` negates input and result with wrapping; zero produces 4. |
| <a id="p04-s19"></a>**P04-S19** | Five unsigned range branches with distinct 1/3/5/7/9-bit index shifts; zero produces `0xfffffffe`. |
| <a id="p04-s20"></a>**P04-S20** | `value <= 0` negates input and result with wrapping; zero produces 2. |
| <a id="p04-s21"></a>**P04-S21** | `mov r3,r2,lsl r3`: low eight count bits; 32–255 return zero, 256 wraps to zero count. |
| <a id="p04-s22"></a>**P04-S22** | `mov r3,r2,asr r3`: low eight count bits; 32–255 sign-fill, 256 wraps to zero count. |
| <a id="p04-s23"></a>**P04-S23** | Sixteen signed trial stages from `0x40000000` to 1, final `root < remainder` rounding, LSL 8; negatives return 0. |
| <a id="p04-s24"></a>**P04-S24** | Fourteen `trial <= 0x4000` stages with arithmetic shifts and wrapped sums; zero/negative inputs return `0x1fffc`. |
| <a id="p04-s25"></a>**P04-S25** | Low 11-bit index, mirror on `0x800`, negate on `0x1000`; other high bits ignored. |
| <a id="p04-s26"></a>**P04-S26** | Sine of `(angle + 0x800) & 0x1fff`. |
| <a id="p04-s27"></a>**P04-S27** | Low 11-bit index and mirror/negate on `0x800`; `0x1000` ignored; `0x800 -> 0x80000001`. |
| <a id="p04-s28"></a>**P04-S28** | Each table has 2,049 little-endian signed 32-bit entries; sine peaks at 65535 and tangent entry 2048 is `0x7fffffff`. |
| <a id="p04-s29"></a>**P04-S29** | Pointer inputs. Outside [-1,1] uses reciprocal. Unit result is masked to 13 bits; value < -1 sign-extends a negative short. |
| <a id="p04-s30"></a>**P04-S30** | Clamp, odd polynomial coefficients through `0x027f`, final `0x0517cc18`; negative original input returns signed short `(angle & 0x1fff)-0x2000`. |
| <a id="p04-s31"></a>**P04-S31** | Signed short `0x800 - FixedArcSine(input)`; outputs remain nonnegative. |
| <a id="p04-c01"></a>**P04-C01** | Repeated signed `FixedGreater`/`FixedLess` calls clamp X/Y/Z in offset order. Only the first body continues to W at `0x00125b04`; the second returns at `0x001263e4`. |
| <a id="p04-c02"></a>**P04-C02** | `FixedSubtract(0x10000, component)` writes XYZ in both bodies; only the first writes W at `0x00125c78`–`0x00125cb0`. No clamp. |
| <a id="p04-c03"></a>**P04-C03** | Each RGB term is wrapped `0x8000 + contrast*(input-0x8000)`. First body copies W and calls RGBA clamp; second has no W copy and calls RGB-only clamp at `0x00126644`. |
| <a id="p04-c04"></a>**P04-C04** | Literal constructions at `0x00125e8c`, `0x00125eb8`, `0x00125efc` yield `0x3666`, `0xb724`, `0x1275`; instructions form luma, then `luma + saturation*(component-luma)`. RGBA body copies W at `0x00126030`; RGB body does not. |
| <a id="p04-c05"></a>**P04-C05** | Wrapped delta, fixed multiply, wrapped add in component order. First body processes W and calls RGBA clamp; second stops after Z and calls RGB-only clamp at `0x00126954`. |
| <a id="p04-c06"></a>**P04-C06** | STRB narrows R/G/B before LSR 3/2/3 and shifts 11/5/0. Expansion masks `f800/07e0/001f` then shifts 8/5/3; no replicated low bits. |
| <a id="p04-c07"></a>**P04-C07** | Native typed streams use LDRB and shifts 24/16/8/0 for BE reads, ASR then STRB for BE writes. LE helper matches native ARM word consumers in license/save paths; no host-endian cast is used. |
| <a id="p04-c08"></a>**P04-C08** | Unsigned `cmp/bcs` probes double from 2. Exact powers return exponent/value, zero and nonpowers follow native sentinel paths. Above `0x80000000`, the native probe wraps to zero and does not terminate. |
| <a id="p04-c09"></a>**P04-C09** | Shift/add network at `0x0009a2c0`–`0x0009a2e4` forms multiplier `0x343fd`; additions form `0x269ec3`; ASR/LSL/LSR yields `(state>>16)&0x7fff`. |
| <a id="p04-c10"></a>**P04-C10** | Signed `count<=1` and widths other than 1/2/4 return. Partitions <=8 select a strict-comparator maximum, swap to last, and decrement; larger partitions use signed comparator results and unsigned pointer guards exactly as listed. |
| <a id="p04-v01"></a>**P04-V01** | Separate FixedMultiply results and wrapped adds feed sqrt/inverse-sqrt; normalization scales X then Y. |
| <a id="p04-v02"></a>**P04-V02** | Native output/input/matrix order; affine rows include +12/+13, direction omits them, projective computes reciprocal W before affine outputs. |
| <a id="p04-v03"></a>**P04-V03** | Offset order is X/Y/Z. Copies and default initialization are ordinary value semantics; compound operations and equality short-circuit in component order. Arithmetic wraps per component. |
| <a id="p04-v04"></a>**P04-V04** | Dot uses `smull` + two `smlal` at `0x00127ea4`–`0x00127eac` and one final extraction. Squared length/distance use separately rounded FixedMultiply and wrapped adds. |
| <a id="p04-v05"></a>**P04-V05** | Wrapped abs-sum, signed `>0xb50000` range loop, shift+=2. Normalize's `<0x4000` branch uses <<12/inverse-root/>>shift and input<<6; ordinary branch multiplies original input. |
| <a id="p04-v06"></a>**P04-V06** | Native cross minors/signs and per-component lerp product extraction match. Both component helpers deliberately repeat `input.x` for every output. |
| <a id="p04-v07"></a>**P04-V07** | Euler Z is the fifth stack argument; coefficient/sign grouping is native. Affine transform uses 64-bit dot rows, projective/direction use separate fixed products; direction has no translation. |
| <a id="p04-v08"></a>**P04-V08** | Four sign quadrants use strict dominance; branches select asin/acos and offsets 0/0x1000/0x2000. Final `ldrsh` at `0x0012a554` sign-extends one signed-short result. |
| <a id="p04-v09"></a>**P04-V09** | Each alleged duplicate pair was independently executed. All use four separate fixed products, wrapped adds, and the same sqrt/inverse-sqrt behavior. |
| <a id="p04-v10"></a>**P04-V10** | W==1 leaves all output untouched; otherwise reciprocal/xyz/W=1. Robust range uses XYZ but scales W too. Lerp has no quaternion sign correction; matrix transform covers all four rows. |
| <a id="p04-v11"></a>**P04-V11** | Identity (0,0,0,1), XYZ-only conjugation, normalized-conjugate inverse (not squared-norm inverse), and unnormalized-axis half-angle construction. |
| <a id="p04-v12"></a>**P04-V12** | Signed trace/diagonal branches and three >=0x28f root guards; native Euler products; negative-dot second-quaternion negation without normalize; axis fallback and doubled angle; doubled-product matrix entries. |
| <a id="p04-m01"></a>**P04-M01** | Multiply accumulates signed 64-bit products once per output. Native determinant bodies are 2x2/nine-scalar-3x3/full-4x4 respectively. |
| <a id="p04-m02"></a>**P04-M02** | Full transpose covers all 16. 3x3 separate output preserves entries 3/7/11/12/13/14/15; in-place swaps (1,4),(2,8),(6,9) and additionally (7,13). |
| <a id="p04-m03"></a>**P04-M03** | Not multiplies. Squared-norm diagonals, opposite skew signs, m15=norm². Mutation updates columns 0–2 across four rows, leaves m12–14 unchanged, and scales m15. |
| <a id="p04-m04"></a>**P04-M04** | Full cofactor/inverse determinant order and separate 3x3 threshold/copy behavior match. |
| <a id="p04-m05"></a>**P04-M05** | Inversion itself matched. Subsequent output X/Y/Z/W uses contiguous inverse entries 0–3/4–7/8–11/12–15, not strided `TransformVec4` rows. |
| <a id="p04-m06"></a>**P04-M06** | Cached column pairs, individual fixed products/adds, native matrix signs/order and 16-scalar stack layout match. `0x0011d698` is translation factory; `0x0011e1bc` is Y factory. |
| <a id="p04-m07"></a>**P04-M07** | Positive-Z body uses target-position and raw signed right<=0x4000 fallback without abs; negative-Z body uses position-target and has no fallback. |
| <a id="p04-m08"></a>**P04-M08** | Every depth/W sign variant differs. Camera tangent body is positive far/(far-near), m11=+1; `0x00122674` is negative far/(near-far), m11=-1. Viewport truncates integer halves and uses raw far-near. |
| <a id="p04-m09"></a>**P04-M09** | Vec4_FromVec3 explicitly stores W=0. Project applies world/view/projection, reciprocal W, viewport. Unproject applies inverse viewport/projection/view/world without final divide. |
| <a id="p04-g01"></a>**P04-G01** | ObjectBounds_Set stores six scalars directly, no sorting. Invalid literals are +0x270f0000 minima and -0x270f0000 maxima. |
| <a id="p04-g02"></a>**P04-G02** | Inclusive comparisons, native point/bounds argument order, wrapped center sum/ASR1, strict segment rejection branches. |
| <a id="p04-g03"></a>**P04-G03** | Native direction-translation quirk, signed projection thresholds, nested root, parallel/behind behavior, 0x1028f slide factor and five-plane -W comparisons match. |
| <a id="p04-g04"></a>**P04-G04** | Both FromPlane bodies are true equivalents. Exact point order/count, sentinel bounds, fixed average, cyclic optimize and native result/check order match for valid nonempty input. |
| <a id="p04-g05"></a>**P04-G05** | Native in-place body returned count zero in every random valid case; allocating variants lose outputs/leak. Portable implements intended usable clipping. |
| <a id="p04-c11"></a>**P04-C11** | Constructor angle*aspect vs setter angle/aspect, ignored near/far, positive projection, roll branches and 16-bit narrowing match. Both tangent half angles use signed ASR 1 before narrowing. Native SetLookAt and UpdateRoll are separate; portable combines their resulting state. |
