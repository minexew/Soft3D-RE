# XBB-403 instruction adjudication

A1's correction text and A0's initial approval were wrong. Raw ARM `/7days.bin` at 0x000ce400..0x000ce568
proves the pre-task Edge::Advance branch was correct:

- 0x000ce400 compares the updated error; 0x000ce404 `blt 0x000ce56c` selects negative.
- Nonnegative path at 0x000ce408 uses the `0x1dd4` field (step+1 at 0x000ce420) and subtracts height at
  0x000ce55c..0x000ce564.
- Negative path at 0x000ce56c uses the `0x1dd0` field (base step at 0x000ce584).
- Raster_ComputeEdgeStep supplies 0x1dd0 as the integer step; Raster_RasterizeTriangle explicitly forms
  0x1dd4 as step+1.

Therefore restore `if (error >= 0) { stepX = step + 1; error -= height; } else { stepX = step; }`.
The exact four-advance sequence is `(x=7,error=-3), (9,-2), (11,-1), (14,-3)`. The A1-approved
`(6,-3),(9,-2),(12,-1),(14,-3)` is inconsistent with these instructions.

A0 has restored the active doc wording accordingly. A5 is reverting only sign-related code/test changes
and then validating the remaining independent clamp/depth/clipping fixes. A3 must independently review
this conflict during B04 part 2 and record the resolution; do not repeat A1's text as the verdict.
