# B01 initial correspondence merge

- Source: `.agent_work/outbox/A2/mips_resource_matches.jsonl` (A2-R-001..050).
- Merged: 50 rows, allocated XBB-001..XBB-050 in `.agent_work/ledger.jsonl`.
- Correspondence confidence: 37 CONFIRMED, 13 PROBABLE; 39 rows have two anchors and 11 have three.
- Schema/evidence checks: all required fields present, all cited files exist, all actions_applied empty,
  no naming conflicts. A2 reports 72/72 import stubs verified and zero native edits.
- A2 proposed 26 SAME and 24 DELTA. A0 set every pair class to UNRESOLVED pending independent A3
  dual-instruction semantic validation; A2's classifications are retained as source notes.
- A2 proposed direction=MIPS for 24 deltas without sufficient version-direction evidence in the proposal.
  A0 set those directions to unknown. SAME rows retain direction=n/a.
- First validation manifest: `.agent_work/outbox/A3/B01_001_025_manifest.jsonl`, XBB-001..025.
- Coverage: this is a 50-body checkpoint, not a complete resource/stream census and not an 80% claim.
  A2 round 2 covers documented remaining accessors/helpers and explicit unresolved searches.

High-priority hypotheses requiring A3 adjudication include appended-SPK base handling, narrow resource
and cache keys, ReleaseResource's +0xa8 decrement guard, cache insertion stores, SAU nibble order,
little-endian/narrow streams, and OutputFileStream failed-open cleanup. None is a confirmed inventory
DELTA merely from A2's pass.
