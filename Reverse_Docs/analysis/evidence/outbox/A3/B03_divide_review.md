# XBB-295 FixedDivide resolution review

## Result

**REWRITE**, correspondence **CONFIRMED**, `direction=unknown`, `portable_impact=version-delta`,
`status=validated`, `owner=A3`, `actions_applied=[]`.

The earlier unresolved XBB-295 row is replaced by `.agent_work/outbox/A3/B03_divide_verdict.jsonl`.
Its complete 12-gate worksheet is `.agent_work/outbox/A3/B03_divide_worksheet.json`. Three bounded
decompile rounds were used: the four MIPS helpers, the ARM divider, and the two MIPS type helpers. No
native, documentation, source, or shared-ledger edits were made.

## ARM restoring division

`FixedDivide` at `0x0001deac` calls Fixed64_SetInt32, Fixed64_ShiftLeft by 16, and
Fixed64_DivideSignedWithRemainder at `0x0009c608`, which reaches divider `0x0009b908`.

The divider establishes all relevant behavior directly in the binary:

- `0x0009ba80`: subtracts the numerator/denominator bit positions and takes the BLE exit when the
  difference is nonpositive. Equal highest-set-bit positions therefore skip quotient generation.
- `0x0009bac8`: masks the quotient bit index with `0x1f`.
- `0x0009bad0..0x0009bad8`: selects the output word using the original denominator bit position and
  ORs each `1 << (index & 31)` into that word. For the 32-bit FixedDivide result, high quotient bits
  fold into the low word with OR.
- `0x0009baf0..0x0009bb10`: applies sign wrapping with two's-complement carry handling.
- `0x0009b97c..0x0009b988`: returns zero immediately for a zero denominator without running quotient
  generation.

These are the documented ARM semantics; no external ARM behavior is needed or inferred.

## MIPS soft-float helpers

The inline sequence at `0x80a43634..0x80a43684` calls four helpers:

| Helper | Established role |
|---|---|
| `0x80adbdc0` | Converts signed int32 to the soft-float sign/exponent/mantissa representation, including the explicit `0x80000000` constant at `0x80b34ea0`. |
| `0x80adb9d0` | Multiplies two soft-float values. This call chain uses `0x37800000`, which is float `2^-16`, for fixed-point scaling. |
| `0x80adbbc0` | Divides soft-float values and handles zero and special types. Nonzero divided by zero yields signed infinity; zero divided by zero uses the static zero constant at `0x80b34eb0`. |
| `0x80adbe80` | Converts the float result to signed integer with truncation and signed saturation: positive special result `0x7fffffff`, negative special result `0x80000000`. |

The two type helpers at `0x80ae0710` and `0x80ae0880` pack and unpack those float fields, confirming
that the algorithm is soft-float conversion/multiplication/division/conversion rather than ARM's
restoring fixed-point loop. This establishes a real arithmetic REWRITE; the runtime helpers are not
being dismissed as ABI cosmetics.

## Exact arithmetic results

The decoded semantic model in `.agent_work/a320/A3_XBB-295_arithmetic.json` applies the reviewed ARM
restoring algorithm and the reviewed float32 conversion/scaling/division/result-conversion rules. It is
a model derived from instructions, not claimed native execution.

| Numerator | Denominator | ARM | A320 | Meaning |
|---:|---:|---:|---:|---|
| `0x12345678` | 1 | `0x56781234` | `0x12345680` | Float32 conversion changes the input and quotient; ARM high-bit folding also differs. |
| `0x40000000` | `0x4000` | `0x00000001` | `0x00010000` | ARM folds the high quotient to 1; A320 returns the conventional fixed-point result. |
| 1 | 0 | `0x00000000` | `0x7fffffff` | Nonzero/zero returns positive saturation on A320. |
| -1 | 0 | `0x00000000` | `0x80000000` | Nonzero/zero returns negative saturation on A320. |
| 0 | 0 | `0x00000000` | `0x00000000` | Both return zero through their zero-type paths. |
| `0x4000` | `0x40000000` | `0x00000000` | `0x00000000` | Small quotient truncates to zero on both. |
| `0x80000000` | 1 | `0xffff8000` | `0x80000000` | A320 returns the explicit negative special value rather than ARM's folded result. |
| `0x80000000` | -1 | `0x00008000` | `0x7fffffff` | Positive overflow/special results differ. |
| `0x7fffffff` | 1 | `0xffff7fff` | `0x7fffffff` | Float32 rounds the input to `2^31` and saturates positively. |

The denominator-zero sign follows the numerator sign because the zero denominator has zero sign.
Zero divided by zero is the only zero-denominator case that returns zero on both implementations.

## Remaining external boundary

There is no unresolved 32-bit FixedDivide input boundary: equal-highest-bit handling, index&31 folding,
sign wrapping, float precision, saturation, and zero behavior are all established from binary evidence.
Other users of the soft-float helpers are outside this row's scope, and no behavior is assigned to them.

## Output and verification

- `.agent_work/outbox/A3/B03_divide_verdict.jsonl`
- `.agent_work/outbox/A3/B03_divide_worksheet.json`
- `.agent_work/outbox/A3/B03_divide_review.md`

The verdict uses the exact shared schema. The worksheet contains all twelve passing MIPS gates and the
cached dual-side instruction evidence. All cited files exist, and the arithmetic-model assertions pass.
