# B05 part 1 ARM/A320 generic-unit validation report (25 rows)

## Scope and evidence

All 25 manifest pairs were checked against cached native ARM/A320 instructions using the established worksheet and all twelve MIPS gates. No new decompile round trips were required (zero per pair, limit three). Duplicate bodies and inline/raw identities were checked independently; no functions were created.

No Ghidra program, active documentation, portable source, or shared-ledger edits were made. Every verdict has `owner=A3`, `status=validated`, and `actions_applied=[]`.

## Counts

| Result | Count |
|---|---:|
| Validated rows | 25 |
| SAME | 23 |
| DELTA | 2 |
| UNRESOLVED | 0 |
| Correspondence CONFIRMED | 25 |
| Direction `n/a` / `unknown` | 23 / 2 |
| Portable impact `none` / `version-delta` | 23 / 2 |
| ARM-document claims CONFIRMED | 25 |

## Validated findings

| ID | Class | Finding |
|---|---|---|
| XBB-424 | SAME | Default virtual slot 2 returns a null MsgReceiver pointer with no other access or side effect. |
| XBB-425 | SAME | Default virtual slot 3 returns without processing a queue or changing state. |
| XBB-426 | SAME | The raw constructor installs MsgReceiver vtable 0x80ae4668 and only clears count at +0xf4; the 20 three-word message slots are not initialized. |
| XBB-427 | SAME | AddMessage writes type/value/data at count*12+4/+8/+0x0c and increments count at +0xf4 with no capacity branch. |
| XBB-428 | SAME | SendMessage invokes virtual slot 2 to obtain a queue and calls AddMessage only for a nonnull queue. |
| XBB-429 | SAME | The inlined GameUnit base initialization sets id -1, zero position/local/collision bounds and next=null, visible=1 and collisionEnabled=1 before the VisUnit vtable and derived fields. |
| XBB-430 | SAME | The independent AddCollisionUnit inline constructor allocates 0x54 and repeats the GameUnit defaults and vtable before caller-supplied id/bounds. |
| XBB-431 | SAME | QueryPoint requires collisionEnabled at +0x50 and inclusive XYZ containment in collisionBounds +0x30, returning this on hit and null otherwise. |
| XBB-432 | SAME | QueryBounds requires collisionEnabled and inclusive six-comparison AABB overlap with collisionBounds, returning this on hit and null otherwise. |
| XBB-433 | SAME | QuerySegment requires collisionEnabled and calls the six-axis segment/bounds helper with start/end and collisionBounds, returning this on hit and null otherwise. |
| XBB-434 | DELTA | SaveState writes type,id,visible,position,localBounds and collisionBounds in that order and omits collisionEnabled. ARM uses big-endian writers; A320 uses little-endian writers. |
| XBB-435 | DELTA | LoadState starts with id after manager-consumed type, then restores visibility, position, localBounds and collisionBounds without touching collisionEnabled. ARM uses big-endian reads; A320 uses little-endian reads. |
| XBB-436 | SAME | The primary manager constructor installs vtable 0x80ae4508 and six contexts at +0x17c..+0x190, clears eight {count,first} pairs at +0x38, then calls ResetBuckets. |
| XBB-437 | SAME | The independent alternate manager constructor repeats the same vtable, six context fields and eight-bucket clear/ResetBuckets sequence with no direct callers. |
| XBB-438 | SAME | The inline bucket-1 insertion reads old head at manager+0x44, stores it at unit+0x48, makes the unit the new head and increments count at +0x40 without setting a manager back-pointer. |
| XBB-439 | SAME | RemoveUnit finds by identity, relinks head/predecessor and decrements count, then optionally dispatches deleting slot 1; removed unit+0x48 is not cleared. |
| XBB-440 | SAME | RemoveUnitById finds the first matching id in one bucket and performs the same unlink/count/deleting behavior, preserving removed unit+0x48. |
| XBB-441 | SAME | ResetBuckets zeros all eight bucket counts and first pointers without walking or deleting units. |
| XBB-442 | SAME | ClearBucket saves next at +0x48 before each deleting dispatch when destroy is set, then zeroes bucket count/head; non-destroy only resets those fields. |
| XBB-443 | SAME | UpdateUnits visits all eight buckets and saves next at +0x48 in the delay slot of each virtual Update at vtable+0x20, allowing self-removal during dispatch. |
| XBB-444 | SAME | PostUpdateUnits visits all eight buckets and dispatches vtable+0x24, then reloads current next at +0x48 without a pre-call snapshot. |
| XBB-445 | SAME | SubmitUnits visits all eight buckets and invokes virtual submission at vtable+0x1c only when visible at +0x4c is nonzero. |
| XBB-446 | SAME | FindUnit scales the bucket index by eight and searches only that head at +0x3c for the first matching id at +0x08, following next at +0x48 and returning null when absent. |
| XBB-447 | SAME | QueryPoint bucket -1 visits buckets 0..2 with visible checks, while a specific bucket omits them; both skip excluded and append hits to result count +0x78/pointers +0x7c without a cap using virtual +0x10. |
| XBB-448 | SAME | QuerySegment bucket -1 visits buckets 0..2 with visible checks, while a specific bucket omits them; both skip excluded and append hits to result count +0x78/pointers +0x7c without a cap using virtual +0x14 and start/end. |

## Scope boundaries and verification

Invalid message/result counts, out-of-range vector/LOD accesses, null objects, allocation failures and malformed stack/memory results remain UNVERIFIED and were not converted into pair deltas. State/Creature support stays outside the 50-row core, including the start/target nearest-node bounds review and State registration order.

The audit checks ordered manifest IDs and addresses, exact ordered 15-field rows, owner/status/empty actions, all evidence paths, class/confidence/direction/impact/document counts, 25 worksheets, 300 passing MIPS gates, zero new decompile rounds, duplicate and inline/raw identities, and dual instruction evidence for every DELTA row. All checks pass.

Outputs:

- `.agent_work/outbox/A3/B05_part1_verdicts.jsonl`
- `.agent_work/outbox/A3/B05_part1_doc_verdicts.jsonl`
- `.agent_work/outbox/A3/B05_part1_worksheets/` (25 JSON files)
- `.agent_work/outbox/A3/B05_part1_report.md`
