# B03 geometry/math correspondence merge

A1 supplied 67 ARM claims (66 CONFIRMED, one PROBABLE) registered as XBB-285..351. A2 supplied 75
proposals: 70 resolved and five UNRESOLVED with next steps, with 38 CONFIRMED, 32 PROBABLE, five
SPECULATIVE. Classes were 60 SAME and ten REWRITE as A2 triage only; all semantic classes remain
UNRESOLVED pending A3.

The packages share 65 ARM roots. Existing unpaired rows were updated with those proposals; ten A2-only
roots became XBB-363..372. Two A1-only negative-depth variants remain awaiting A2 mapping: XBB-344
OrthographicMatrixNegativeDepth 0x00121a08 and XBB-346 PerspectiveTanMatrix 0x00122674.

A2's scoped denominator is 75: 70 resolved / five unresolved = 93.33% resolved, 100% triaged. Combined
ledger geometry scope is 77 unique roots: 70 resolved and seven unresolved/awaiting mapping. Validation
manifests cover 70 pairs in three batches: B03_part1 25, part2 25, part3 20. B03_unresolved_manifest
contains exactly seven rows: FixedEqual, ExpandRgb565, Vec2 Length, Vec2 Dot, the two negative-depth
variants, and AxesMatrix. SDT rows XBB-352..362 are a separate targeted scope.

Exact table identities: sine ARM 0x001a0080/A320 0x80b2b850, tangent ARM 0x001a2084/A320 0x80b2d854,
reciprocal ARM 0x00160080/A320 0x80aeb850. All match byte-for-byte and also match the portable includes.
Table identity supports anchors only, not SAME semantics.

A1 is curating the ten A2-only supplemental bodies and AxesMatrix callers. No geometry writeback is
approved before A3 validation. Fixed64/soft-float/CRT remain RUNTIME exclusions.
