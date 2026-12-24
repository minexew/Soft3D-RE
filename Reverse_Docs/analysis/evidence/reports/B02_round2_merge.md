# B02 resource/stream round-2 merge

A2 round 2 supplied 84 proposals (A2-R-051..134), merged as XBB-201..284. Ledger total is 284 rows.
Confidence: 65 CONFIRMED, one PROBABLE, 18 SPECULATIVE. Proposed classes: 52 SAME, 14 DELTA, 18
UNRESOLVED. As in round 1, resolved semantic classes are held as UNRESOLVED pending A3; proposed DELTA
directions are not adopted. All evidence paths exist and actions_applied is empty.

Against the explicit 99-body A1 resource/FilePak/cache/stream denominator, round 1 resolved 50 and round
2 resolves 40: 90/99 = 90.91%. All nine remaining A1-scope bodies have UNRESOLVED rows and concrete next
steps, so triage is 99/99. This satisfies the P1 correspondence-or-unresolved target for the curated
initial scope, not semantic validation or whole-core coverage.

Round 2 contains 35 supplemental rows for duplicate/destructor/texture/pointer-vector/Tell candidates.
There are 66 resolved validation targets in `.agent_work/outbox/A3/B02_round2_resolved_manifest.jsonl`
and 18 unresolved/absence-review targets in `B02_round2_unresolved_manifest.jsonl`.

Notable proposals requiring A3 include raw stored-size Stream_GetSize at 0x80a5dc04, inlined constructors
and getters, uncalled Vec2/Vec4 bodies, and little-endian stream helpers. No ONLY claim was made.

The first 25 already validated MIPS name/comment changes are separately gated from
B01_001_025_writeback_manifest.jsonl. Round-2 writeback candidates are not approved by this merge.
