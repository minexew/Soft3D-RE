# ABS and B04 part-1 semantic merge

ABS: all 12 candidates validated, ten SAME and two DELTA. PointerVector semantics match. XBB-224 is a
deterministic A320 buffer/cursor initialization delta; XBB-312 is RGB565-preserving A320 behavior versus
ARM expansion. No ONLY claim was made. Texture_PrepareClippedDraw is confirmed inline.

B04 part 1: all 25 validated, 20 SAME, three DELTA, two REWRITE. XBB-373 changes clip-record capacity
(2048 ARM vs 8192 A320). XBB-381 changes reciprocal/projection arithmetic and viewport centers. XBB-387
adds a palette-count guard, per-product truncation, and far threshold 0x8c0000 versus ARM 0xa00000.
XBB-383 (lighting) and XBB-389 (near-edge divide) are arithmetic rewrites. The corrected clip order and
both intensity-clamp paths are SAME. The remaining raster part and B02 saved-set review are in progress.

All 77 geometry roots now have correspondences; ABS closed the last four mapping gaps. XBB-363 alone
remains unresolved at external ARM zero division. A1's 50 generic unit claims are registered as
XBB-424..473; start/target navigation bounds wording is corrected in the units doc/P09.
