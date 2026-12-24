# B03 geometry/math final merge

All 77 unique geometry roots now have correspondences. Semantic validation is complete for 73 roots;
four absence-resolved roots are in the current ABS validation package. XBB-363 ReciprocalQuarter alone
remains UNRESOLVED at the external ARM zero-divisor boundary.

Results through B03 parts 1–4 and divide review: 21+21+13+3 SAME = 58; 1+3+7+1 REWRITE = 12;
2 DELTA; XBB-363 UNRESOLVED. Four ABS geometry candidates await final class (FixedEqual, ExpandRgb565,
Vec2Length, Vec2Dot). All other rows are classified.

Major REWRITE families: FixedMultiply post-fold mask; FixedDivide soft-float conversion/rounding/
saturation/high-quotient behavior; DotVec3 and dependent Matrix/LookAt/Plane/Slide/Project/Unproject
per-product truncation. Variable shifts 32..255 are DELTA. AxesMatrix and both negative-depth variants
are SAME. FixedDivide has no remaining 32-bit input-domain unknown, while other soft-float users remain
outside its row scope.

A0 added an A320 arithmetic-differences section to `engine/soft3d_geometry.md`. Portable retains ARM
semantics; tests added for FixedMultiply boundaries and Tell-failure state are green. No newer direction
is assigned for any difference.
