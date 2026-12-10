# SPL camera paths

## Identification and container

SPL contains a counted sequence of general degree-N Bezier camera-path records.
`LoadSplCameraResource` (`0x00085ecc`) reads a FilePak entry, constructs a temporary curve, parses
each record with `BezierCurve3_Parse` (`0x00084c30`), and appends a deep copy to a
`CameraPathCollection`. Its open-error log identifies `BezierCurve3::LoadFromPak`. Native Parse
returns a boolean and the native loader returns `void`; portable checked parsing/loading APIs return
`result` error codes instead, without changing valid payload contents.

```text
s32 recordCount
CameraPathRecord records[recordCount]
```

`Tools/outdir/common/1000.spl` is 1984 bytes: a four-byte count of 11 followed by eleven 180-byte
cubic records. Scene setup allocates the collection with capacity 64 and loads this file immediately
after `default.s3dsty`. `Scene_LoadMenuBackdrop` (`0x0002c268`) then loads `menu.sbp` and starts
path playback.

## Serialized record layout

For `segmentCount = N`, the file stores `pointCount = N + 1`. The record size is `8 + 4 * (N*N +
11*N + 1)` bytes:

```c
struct SplCameraPathRecord {
    int32_t segmentCount;
    int32_t pointCount;
    float controlPoints[segmentCount + 1][3];
    float coefficientMatrix[segmentCount + 1][segmentCount + 1];
    float firstDifferences[segmentCount][3];
    float secondDifferences[segmentCount - 1][3];
};
```

The original parser converts every float to signed 16.16 fixed point by multiplying by 65536 and
truncating. Its temporary runtime `BezierCurve3` is 24 bytes:

| Offset | Field |
|---:|---|
| `+0x00` | Control-point array pointer. |
| `+0x04` | `pointCount`. |
| `+0x08` | `segmentCount`, the degree. |
| `+0x0c` | Row-pointer array for a `pointCount × pointCount` fixed-point coefficient matrix. |
| `+0x10` | First-difference array, `segmentCount` vectors. |
| `+0x14` | Second-difference array, `segmentCount - 1` vectors. |

`CameraPathCollection_Append` (`0x00086220`) does not retain the serialized matrix or difference
arrays. Its copy routine (`0x000883fc`) copies the `segmentCount + 1` knots and calls
`BezierCurve3_Rebuild` (`0x00084380`). This matters for malformed or tool-generated files: the
shipped cubic records contain NaNs in the unused upper triangle of the matrix, but those values are
discarded before use. The portable loader likewise reads the knots and regenerates the rest rather
than converting the NaNs.

The rebuilt matrix contains integer binomial coefficients in 16.16 form. For a cubic its rows are:

```text
1  0  0  0
1  1  0  0
1  2  1  0
1  3  3  1
```

The former `unknown78` and `unknown9c` fields are therefore confirmed as first and second
differences:

```text
first[i]  = point[i + 1] - point[i]
second[i] = first[i + 1] - first[i]
```

`BezierCurve3_BinomialCoefficient` (`0x000849f8`) computes `degree! / ((degree-index)! * index!)`
and shifts the integer quotient left 16.

## Curve evaluation

`BezierCurve3_Evaluate` (`0x000854e4`), `BezierCurve3_EvaluateDerivative` (`0x00085738`), and
`BezierCurve3_EvaluateSecondDerivative` (`0x00085994`) use the same fixed-point recurrence. These
three curve evaluators do **not** clamp time; negative and greater-than-one inputs extrapolate.
Collection-level path selection clamps global and local time separately. For control points `P`,
degree `N`, and binomial matrix `C`:

```text
oneMinusTime = 1 - time
power = time
result = P[0] * oneMinusTime
for index = 1 .. N-1:
    coefficient = C[N][index] * power
    result = result + P[index] * coefficient
    result = result * oneMinusTime
    power = power * time
result = result + P[N] * power
result = result * scale
```

The scales are 1 for position, `N` for the first derivative, and `N * (N - 1)` for the second
derivative. The derivative evaluators substitute the first- or second-difference arrays and use the
corresponding matrix row. Every multiplication retains the low 32 bits after an arithmetic 16-bit
right shift, including for negative values.

For the shipped first cubic at local time 0.5, the exact portable/reference results are:

```text
position          = (-4995310, -1787878, -2372946)
first derivative  = ( -987438,   353874,  1607376)
second derivative = ( 2184996,  -303948,  1818228)
```

## Collection ownership and timing

`CameraPathCollection_Ctor` (`0x00087d10`) allocates the requested number of 24-byte curve objects
and initializes count and timing pointers to zero. The scene requests capacity 64. The runtime
collection is 20 bytes:

| Offset | Field |
|---:|---|
| `+0x00` | Curve capacity. |
| `+0x04` | Curve count. |
| `+0x08` | Curve array. |
| `+0x0c` | Fixed-point control-polygon length per curve. |
| `+0x10` | Fixed-point cumulative normalized end time per curve. |

Every append, removal, or control-point edit rebuilds both timing arrays in
`CameraPathCollection_RebuildTiming` (`0x00086288`). A path length is the sum of distances between
adjacent **control points**, not integrated curve arc length. Vector length uses the original
fixed-point square root with range reduction. If the sum of path lengths is `total`:

```text
pathEnd[i] = clamp(pathLength[i] / total + pathEnd[i - 1], 0, 1)
pathEnd[last] = 1
```

`CameraPathCollection_EvaluatePosition` (`0x0008689c`) and `EvaluateDerivative` (`0x00086ba0`) clamp
global time, select the first path whose end time is at least the requested value, and convert to
local time:

```text
local = time / pathEnd[0]                              for path 0
local = (time - pathEnd[i - 1]) / (pathEnd[i] - pathEnd[i - 1]) otherwise
```

Thus long control polygons receive proportionally more playback time. The real resource's
control-polygon lengths sum to 14,714,880 fixed-point units. The eleven cumulative end times are:

```text
11070, 16326, 22537, 28230, 34085, 38814,
44816, 50521, 55546, 60586, 65536
```

The original editing helpers are now represented in the portable API even though menu playback does
not call them. `BezierCurve3_Refine` (`0x00085c00`) performs degree elevation: a degree-N curve
becomes degree N+1, endpoints are retained, and each interior point is `old[i-1] * i/(N+1) + old[i]
* (N+1-i)/(N+1)` using fixed-point arithmetic. `BezierCurve3_Reset` (`0x00084b10`) releases and
nulls all storage pointers but deliberately retains `pointCount` and `segmentCount`; portable
storage is empty while those counts remain observable. Its evaluation guards return zero instead of
performing the native null-pointer access after reset. A segment-count constructor, collection
copy, and `CameraPathCollection_Reset` (`0x00086f24`) complete the storage lifecycle; collection
reset leaves capacity zero until the caller supplies a new collection.

- `CameraPathCollection_RemoveLast` (`0x00086eac`) removes a nonempty final curve and rebuilds
  timing;
- `CameraPathCollection_SetPoint` (`0x00086fd8`) adds a delta to one control point, propagates it
  across shared endpoints and their adjacent handles, adjusts neighboring tangent handles while
  preserving their lengths, and rebuilds timing;
- `CameraPathCollection_Translate` (`0x00087728`) adds a vector to every control point;
- `CameraPathCollection_Transform` (`0x00087aec`) matrix-transforms every point in place;
- `CameraPathCollection_GetBounds` (`0x000877ec`) computes control-point bounds, starting from
  `+/-0x270f0000`; an empty collection leaves both outputs untouched.

The original translate/transform routines do not themselves rebuild timing. Portable callers can
invoke `RebuildTiming` explicitly when a transform changes control-polygon lengths. Bounds describe
control points, not extrema of the evaluated Bezier curve. Directed synthetic tests cover
shared-point propagation, invalid-point rejection, empty bounds, transforms, and repeated removal.

## Camera and `CameraSpot`

`Engine + 0x90` owns the 0x168-byte camera/projection helper constructed by `Camera_Ctor`
(`0x000fc8c0`; duplicate `0x000fc238`). It owns the current position/target/up vectors, look-at
matrix, perspective matrix, viewport, and forward/inverse projection scales.

`Camera_SetLookAt` (`0x0006dc60`) copies position, target, and up into the helper and builds the
world-to-camera matrix. The basis is:

```text
forward = normalize(target - position)
right   = normalize(up × forward)
cameraUp = forward × right
translation = (-dot(right, position), -dot(cameraUp, position), -dot(forward, position))
```

If all three **raw signed** right-vector components are `<= 0x4000`, they are shifted left eight
bits before normalization. There is no absolute-value test: any negative component satisfies the
comparison, and the subsequent wrapping shift is intentional. The matrix stores right, up, and
forward as successive rows, with final row `(0, 0, 0, 1)`. Native `Camera_SetLookAt` does not
compute roll or update the renderer; `Camera_UpdateRoll` (`0x000fcf48`) performs those steps. The
portable `Camera::SetLookAt` combines the operations for its callers, while `UpdateRoll` retains the
same resulting state.

The original defaults are angle `0x400`, near 1.0, and far 140.0. The screen descriptor stores
`aspect = width / height`. The constructor and setter have a confirmed arithmetic inconsistency:
`Camera_Ctor` computes the vertical angle as `trunc(angle * aspect)`, whereas `Camera_SetProjection`
(`0x000fd138`) recomputes it as `trunc(angle / aspect)`. Both truncate to a 16-bit angle. With the
original 320×240 descriptor, constructor/menu values are:

```text
aspect              = 87381
verticalAngle       = 1365
screenScaleX        = 18183604
screenScaleY        = 18986777
inverseScreenScaleX = 236
inverseScreenScaleY = 226
```

Calling `SetProjection` with those same defaults instead produces vertical angle 768, `screenScaleX
= 34567141`, and `inverseScreenScaleX = 124`; the Y values are unchanged. The portable `Camera`
deliberately preserves this constructor/setter difference.

The screen descriptor's aspect ratio and the projection aspect ratio are separate fields. The
constructor initializes both from width/height, but `Camera_SetProjection` changes only the latter.
It also ignores its near/far arguments and restores the original defaults `near = 1.0` and `far =
140.0`; earlier portable code incorrectly honored those arguments. `Camera_SetViewport`
(`0x000fd41c`) updates the camera's copied bounds and embedded viewport, then forwards the viewport
to the renderer. Tests cover the separate aspect field, ignored near/far arguments, negative
viewport origins, and renderer propagation.

Forward scales are `width / (2 * tan(verticalAngle / 2))` and `height / (2 * tan(angle / 2))`;
inverse scales are the corresponding reciprocals in fixed point. Both half angles are formed by a
signed arithmetic right shift before narrowing to the 16-bit tangent index; high-bit angles therefore
differ from an unsigned-cast-then-shift implementation. The tangent table begins at `0x001a2084`, has
2049 entries, and uses the angle bit `0x800` for sign symmetry. Ordinary entries
are truncated fixed-point tangents; the 45-degree entry is exactly `0x10000`, and the final entry is
`0x7fffffff`.

The perspective matrix uses the positive-depth tangent/aspect factory at `0x001223ac`, recovered as
`PerspectiveTanMatrixPositiveDepth`. It is distinct from the negative-depth body at `0x00122674`:

```text
scaleY = 1 / tan(angle / 2)
scaleX = scaleY / aspect
scaleZ = far / (far - near)
row 0 = (scaleX, 0, 0, 0)
row 1 = (0, scaleY, 0, 0)
row 2 = (0, 0, scaleZ, 1)
row 3 = (0, 0, -near * scaleZ, 0)
```

The default matrix entries are `scaleX = 118667`, `scaleY = 158223`, `scaleZ = 66007`, and
translation Z `-66007`. `FixedTanTable.inc` now contains all 2049 original signed 32-bit entries,
independently checked against the ARM image at `0x001a2084` and the SDK `TanLUT`; their packed
SHA-256 is `57b70bc252ea593be08d5538a7d3314c53bd2e723bded9cc127b41cf2f00d3c3`. The default build
uses this table for every entry. `-DSOFT3D_TRIG_USE_MATH=ON` is a non-default option that
substitutes host sine/tangent calculations, including explicit 45-degree and singular-point
handling.

The sign branch has an observable singularity quirk: `FixedTan(0x800)` mirrors to entry 2048 and
then negates `0x7fffffff`, returning `0x80000001`, not positive `INT32_MAX`. Tests preserve this
behavior in both modes.

`Camera_UpdateRoll` calls `Renderer_UpdateViewProjection` (`0x00050e4c`) after each camera update.
The renderer retains the view and projection matrices separately and computes `view * projection` in
the original multiplication order. Generic SOJ model-view state and animation palettes use this
combined matrix, while object queue-depth sorting uses the unprojected view matrix. Palette vertices
obtain camera depth from the combined matrix's fourth row. The portable `Renderer` exposes these as
`GetViewMatrix`, `GetProjectionMatrix`, and `GetViewProjectionMatrix` and keeps them synchronized.

RTTI identifies the generic `CameraSpot` interface and its `DummySpot` descendant. The interface has
two destructor slots followed by position/right/up/forward getters and right/up/forward setters.
`DummySpot` additionally exposes a position setter (`0x000226c8`). Its layout is:

| Offset | Field |
|---:|---|
| `+0x00` | Vtable pointer. |
| `+0x04` | Camera-controller back pointer. |
| `+0x08` | Position. |
| `+0x14` | Right vector. |
| `+0x20` | Up vector. |
| `+0x2c` | Forward vector. |

The portable `CameraSpot` and `DummySpot` classes implement this interface without pulling in
`Player` or episode objects.

## Menu path playback and rendering

The larger game camera controller is not an engine `CameraSpot`; it consumes a spot and the SPL
collection. Menu setup dispatches mode 5 through `CameraController_SetMode` (`0x0007b930`) to
`CameraController_StartPath` (`0x0007cc44`) with speed 30.0 and no initial snap.
`CameraController_UpdatePath` (`0x0007ec08`) is the active update callback. Although the ARM
constructor's generic loop byte starts at zero, the observed reference menu flyover repeats
indefinitely; the portable `MenuBackdrop` therefore explicitly starts this closed menu path with
`loop=true`.

For nonzero speed, each update performs:

```text
desiredPosition = paths.EvaluatePosition(time)
time += 1 / (16 * speed)
if time > 1:
    finished = true
    time = loop ? 0 : 1
desiredTarget = position + paths.EvaluateDerivative(time) * 10
position += (desiredPosition - position) * 0x1999
target = desiredTarget
camera.SetLookAt(position, target, (0, 1, 0))
```

`0x1999` is the original 0.1 approximation. At speed 30 the time increment is exactly 136, so the
482nd update crosses the endpoint. Position uses the pre-increment time while target uses the
advanced time. The game-specific eight-mode controller, zero-speed projection, all four path-target
modes, collision recovery, shake, and camera-trigger stack are now recovered in
`../game/symbian3rd_camera.md` and implemented under `src/game`; they remain separate from this
menu-only helper.

`CameraController_StartPath` initializes the current position and target from the path when `snap ==
0` (or its separate byte flag is set). The menu passes zero, so it starts at the SPL position before
the first update rather than smoothing from `(0,0,0)`. The portable controller now follows that
condition; its earlier inverted test put the camera outside the corridor for the initial frames.

The reusable portable `MenuBackdrop` host owns `Bsp`, `CameraPathCollection`,
`CameraPathController`, and `DummySpot`. `GameEngine::LoadMenuBackdrop` loads style/SPL/map
resources and activates the host. On a menu frame, pre-update advances the camera; prepare-render
builds a `BspRenderState` from the camera, prepares and rasterizes visible faces, and submits
visible map models to the normal queues. No concrete enemy, trigger, episode, or `Scene`
state-machine implementation is required.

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

## Parity native behavior

These scoped native-behavior records belong to the parity rows in `../status/parity/P04.md`. Dispositions and tests are not repeated here.

| ID | Scoped native behavior and branches |
|---|---|
| <a id="p04-s32"></a>**P04-S32** | Triangular binomial matrix and difference arrays, allocation layout and degree-elevation weights match. |
| <a id="p04-s33"></a>**P04-S33** | No native clamp in any evaluator; each computes 1-time directly. Native recurrence and derivative scales match. |
| <a id="p04-s34"></a>**P04-S34** | Stores zero to offsets 0/0c/10/14 only; pointCount(+4) and segmentCount(+8) remain unchanged. |
| <a id="p04-s35"></a>**P04-S35** | File is count 11 + eleven 180-byte cubic records = 1,984 bytes. Native cursor advances exactly 180 each time and returns boolean 1; Append rebuilds/discards serialized NaN matrix padding. Complete knots/matrix/differences/timing match. |
| <a id="p04-s37"></a>**P04-S37** | Portable rejects nonfinite/out-of-range knot floats. Native conversion result for NaN/Inf/overflow cannot be derived from the import thunk. |
| <a id="p04-s36"></a>**P04-S36** | Control-polygon lengths, cumulative times, global/local clamps, endpoint propagation and no timing rebuild after translate/transform match. |
| <a id="p04-c12"></a>**P04-C12** | Start snap polarity, pre-increment desired position, post-increment target derivative, 136-unit step at speed 30, 0x1999 smoothing, loop/completion and spot offset stores match. |
