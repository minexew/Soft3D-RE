# B03 part-1 semantic validation merge

A3 validated 24 of 25 pairs: 21 SAME, one REWRITE, two DELTA; XBB-295 FixedDivide remains UNRESOLVED
with a helper-level next step. Correspondence is 24 CONFIRMED and one PROBABLE.

XBB-285 FixedMultiply is CONFIRMED REWRITE. ARM directly extracts product bits 16..47, while A320's
absolute-limb implementation applies a different post-fold mask. Discriminating results: INT32_MAX² is
0xffff0000 ARM versus 0x7fff0000 A320; INT32_MIN*0x10000 is 0x80000000 ARM versus zero A320. Both
return 0x00008000 for 46341². Direction is unknown and portable impact is version-delta, not a request
to change the ARM-faithful implementation.

XBB-296/297 are CONFIRMED DELTA for variable shifts. ARM uses low eight register-count bits (LSL zero
for 32..255, ASR sign-fill), while MIPS uses a five-bit mask. Counts 0..31 and 256 agree. Direction is
unknown and impact is version-delta.

XBB-295 remains UNRESOLVED with PROBABLE correspondence. A3 must compare MIPS helpers 0x80adbdc0,
0x80adb9d0, 0x80adbbc0, 0x80adbe80 against ARM Fixed64 0x0009c608/0x0009b908 for quotient folding and
zero-denominator behavior. No external result is invented.

The 24 validated writeback candidates are in B03_part1_writeback_manifest.jsonl. Inline identities are
comment-only. A5 is checking that portable tests assert ARM boundary values; no MIPS behavior is adopted.
