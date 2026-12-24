# B05 part 2 ARM/A320 generic-unit validation report (25 rows)

## Scope and evidence

All 25 manifest pairs were checked against cached native ARM/A320 instructions using the established worksheet and all twelve MIPS gates. No new decompile round trips were required (zero per pair, limit three). Duplicate bodies and inline/raw identities were checked independently; no functions were created.

No Ghidra program, active documentation, portable source, or shared-ledger edits were made. Every verdict has `owner=A3`, `status=validated`, and `actions_applied=[]`.

## Counts

| Result | Count |
|---|---:|
| Validated rows | 25 |
| SAME | 18 |
| DELTA | 6 |
| ABI-COSMETIC | 1 |
| UNRESOLVED | 0 |
| Correspondence CONFIRMED | 25 |
| Direction `n/a` / `unknown` | 19 / 6 |
| Portable impact `none` / `version-delta` | 19 / 6 |
| ARM-document claims CONFIRMED | 25 |

## Validated findings

| ID | Class | Finding |
|---|---|---|
| XBB-449 | SAME | QueryBounds bucket -1 visits buckets 0..2 with visible checks; a specific bucket omits them. Both skip excluded and append hits through virtual +0x18 to result +0x78/+0x7c without a cap. |
| XBB-450 | ABI-COSMETIC | LoadObjects allocates only when group is null and refreshes object-zero primary bounds/pointer after successful load. ARM allocates 0x14 and uses group+0x10 for cache level; A320 allocates 0x1c and uses group+0x18 for the same role, a per-program layout distinction with matching API behavior. |
| XBB-451 | SAME | Object zero X/Y/Z axes build and transpose one matrix before adding unit position; every object receives the matrix at +0x144 and transformed world bounds at +0x100, with LOD selection left to a separate update. |
| XBB-452 | SAME | UpdateLod samples camera depth from object zero before selection; one object forces LOD zero, otherwise selection starts at count-1 and threshold 0x460000, decrementing toward object zero and halving while depth<=threshold. |
| XBB-453 | SAME | SetDirection retains axes for small direction when abs(X)<0x28f and abs(Z)<0x28f; otherwise it flattens Y, normalizes forward, builds right/up/forward with prior axis lengths, and updates transforms including enabled shadow using object zero. |
| XBB-454 | SAME | SetAnimation applies animation/playback to every group object and enabled shadow, refreshes primary bounds from object zero, clears completion, then calls pause-clear without a forced group time-zero write. ARM 0x000d98ac is the interior pause setup, not a standalone helper. |
| XBB-455 | DELTA | SetDepthBias iterates three A320 object slots and writes Object+0x60 for each nonnull group object. ARM exits after slots 0 and 1. |
| XBB-456 | DELTA | SetLightingEnabled iterates three A320 object slots and writes Object+0x69 for each nonnull group object. ARM exits after slots 0 and 1. |
| XBB-457 | SAME | PlaySoundData returns -1 for null data before StopSound; otherwise stops first. Direct sound uses voice +0x88 and clears it for non-looping. Positional sound initializes only a new 0x38 instance, then stores data +0x2c, looping +0x28, position and list state. ARM 0x000da178 is this interior positional path. |
| XBB-458 | SAME | StopSound direct mode stops voice +0x88 when not -1 and resets it to -1; positional mode removes the instance by list index +0x34 only when present and nonnegative, not by mixer voice. |
| XBB-459 | DELTA | VisUnit SaveState writes GameUnit then cache level, object resources/axes/depth/intensity/render mode/flags, animation playback and four material-intensity words, followed by shadow resources, animation completion and positional audio. A320 uses little-endian numbers and narrow strings rather than ARM big-endian/wide records. |
| XBB-460 | DELTA | VisUnit LoadState inlines the GameUnit base load then reloads visual resources/state with little-endian fields and narrow strings. After shared animation loading, every group object receives the final saved playback record; native SetAnimation receives text pointers rather than a null-time reset. |
| XBB-461 | SAME | PhysicUnit construction follows VisUnit_Ctor with PhysicUnit vtable 0x80ae4790 and type=2, flags +0x90=0xf, friction +0xb0=0x8000, zero previous/velocity/yaw and cleared secondary bounds/traces/manager/collision state. Independent duplicate 0x80a6ecb0 is instruction-identical with no callers. |
| XBB-462 | SAME | PhysicUnit_Update clears axis flags, saves previous position, applies friction and signed-halfword yaw, moves/integrates, restores selected axes, performs step/ground, updates visuals/light/shadow, then translates both collision-bound pairs. MoveSlide is vtable+0x50 and MoveSimple +0x54; light-0x4ccc writes Object+0x5c. |
| XBB-463 | SAME | MoveSlide checks X, optional Y and Z using localBounds+candidatePosition with original velocity restored before blocked-axis handling. Partial hits normalize by 100, remaining scale subtracts each hit fraction, at most five traces run, and slide projection uses 0x1028f with nonpositive reference-dot exit. |
| XBB-464 | SAME | MoveSimple skips near-zero velocity, uses localBounds+target for the virtual unit query, returns zero velocity on unit overlap, otherwise performs one BSP trace, zeroes velocity on startSolid and adopts the trace endpoint at movementTrace +0xe4. |
| XBB-465 | SAME | CheckGround traces down exactly 0x8000 from current position with localBounds and assigns groundTrace at +0x11c, distinct from movementTrace +0xe4 and the shadow stack trace. |
| XBB-466 | DELTA | A320 UpdateShadow starts its stack trace at current position with no +0x20000 start-Y addition and ends at current Y-0x140000. ARM starts at +0x20000. Shadow-object direction is negated renderer direction with X/Z halved and full XYZ normalized; FakeShadow uses (0,1,0), then projection and dirty marking follow. |
| XBB-467 | SAME | UpdateShadowTransform selects object secondary transform versus FakeShadow. Object path stores 16 matrix words at Object+0x184, fake path calls FakeShadow secondary transform, and both set dirty=1. It is not collision-bounds translation, which occurs inline at the end of PhysicUnit_Update. |
| XBB-468 | SAME | Things primary constructor follows PhysicUnit_Ctor with Things vtable 0x80ae58b8 and type=4, placedOnGround=true, destroying=false, null alternate object/animation/current leaf, and physics flags 0x1e0. |
| XBB-469 | SAME | The independent Things duplicate repeats the same vtable/type/flags/destruction stores, with MyGameUnitMgr_AddThing and LoadUnitState callers. |
| XBB-470 | SAME | Things_Update performs initial placement traces from +0x80000 to -0xc0000, normal physics when not destroying, or a 16-bit timer increment with signed-halfword duration-6/-4/-2 thresholds/equality. Destruction sets blend 3/2/1, removes at equality, copies object-zero transform to alternate and selected primary world bounds to collisionBounds. |
| XBB-471 | SAME | Things StartDestruction raw slot-22 body sets destroying=1 at +0x66c, stores duration halfword at +0x670 and resets timer at +0x672. Duration is reloaded as signed LDRSH during update. |
| XBB-472 | SAME | MoveTowards computes squared distance with a signed-overflow guard, snaps and returns true for nonnegative distance<=distance^2, otherwise normalizes target delta and applies one fixed-point step before returning false. |
| XBB-473 | DELTA | Things SaveState follows VisUnit state with alternate model/animation presence and names, destroying int32, signed16 duration/timer and opaque serialized word +0x67c. Transient BSP leaf pointer +0x680 is not serialized. A320 uses little-endian fields and narrow strings rather than ARM big-endian/wide records. |

## Scope boundaries and verification

Invalid message/result counts, out-of-range vector/LOD accesses, null objects, allocation failures and malformed stack/memory results remain UNVERIFIED and were not converted into pair deltas. State/Creature support stays outside the 50-row core, including the start/target nearest-node bounds review and State registration order.

The audit checks ordered manifest IDs and addresses, exact ordered 15-field rows, owner/status/empty actions, all evidence paths, class/confidence/direction/impact/document counts, 25 worksheets, 300 passing MIPS gates, zero new decompile rounds, duplicate and inline/raw identities, and dual instruction evidence for every DELTA row. All checks pass.

Outputs:

- `.agent_work/outbox/A3/B05_part2_verdicts.jsonl`
- `.agent_work/outbox/A3/B05_part2_doc_verdicts.jsonl`
- `.agent_work/outbox/A3/B05_part2_worksheets/` (25 JSON files)
- `.agent_work/outbox/A3/B05_part2_report.md`
