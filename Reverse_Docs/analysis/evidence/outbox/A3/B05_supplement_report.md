# B05 supplement ARM/A320 generic-unit validation report (21 rows)

## Scope and evidence

All 20 resolved-manifest pairs and the independently re-reviewed XBB-549 candidate were checked against cached native ARM/A320 instructions using the established worksheet and all twelve MIPS gates. No forced decompile round trips were required (zero per pair, limit three). Inline/raw identities remain comment-only; no functions were created.

No Ghidra program, active documentation, portable source, or shared-ledger edits were made. Every verdict has `owner=A3`, `status=validated`, and `actions_applied=[]`.

## Counts

| Result | Count |
|---|---:|
| Validated rows | 21 |
| SAME | 20 |
| DELTA | 1 |
| UNRESOLVED | 0 |
| Correspondence CONFIRMED | 21 |
| Direction `n/a` / `unknown` | 20 / 1 |
| Portable impact `none` / `version-delta` | 20 / 1 |
| ARM-document claims CONFIRMED | 21 |

## Validated findings

| ID | Class | Finding |
|---|---|---|
| XBB-536 | DELTA | Things_LoadState calls VisUnit_LoadState, then reads alternate model and animation presence/name/directory records, destroying int32, signed16 duration/timer and the opaque word +0x67c, leaving transient leaf +0x680 outside the record. A320 uses little-endian fields and narrow strings instead of ARM big-endian/wide input. |
| XBB-537 | SAME | Things_SetAnimationByName accepts a null name or missing animation resource, applies the resulting animation through virtual slot +0x38 with direction=1 and loop=1, and always returns zero. Narrow resource names are an interface normalization. |
| XBB-538 | SAME | Creature construction follows PhysicUnit_Ctor, installs Creature vtable/type=6, initializes history/navigation/path/hearing state, sets navigationSpeed=0x8000 and clears the heard position. Independent duplicate 0x80a9632c repeats the primary body and has no callers. |
| XBB-539 | SAME | NavigateTo preserves horizontal-radius arrival, direct and normal-adjusted retry movement, nearest start/target path-node selection, previous/current tracking, path-pair following and branch-specific velocity normalization. The start query and later next-node trace use the original Y-shrunk path bounds; only the target query receives a copy whose X/Z limits are absolute -0x11999/+0x11999. |
| XBB-540 | SAME | HearSound computes distance from the current position and accepts a new in-range event only below the supplied range. Nonnegative ids dedupe by sound id; negative ids dedupe by position. Out-of-range input clears a matching stale sound id to -1 and a matching heard position to zero, returning false; new events update the corresponding state and return true. |
| XBB-541 | SAME | IsWithinRadius computes Length(center-position), then compares it with the word at center+0x0c. The third register argument is ignored and no fixed radius can be inferred. |
| XBB-542 | SAME | SnapToGround traces from the current position to position.y-0xa0000 with local bounds, copies the full 48-byte result into movementTrace +0xe4, adopts its end position only when public startSolid==1, and always refreshes previousPosition +0x94 from the resulting current position. |
| XBB-543 | SAME | StateMachine Reset is inlined at 0x80ac7a14 within Player_LoadState: if current is nonnull it exits the old chain, obtains the initial state through StateSet vtable slot zero with the owning Player, stores it at machine+0x04, and enters the new chain. |
| XBB-544 | SAME | EnterChain follows state.next +0x08 recursively before invoking the current state's virtual Enter slot zero with the owning Player, then assigns machine.current +0x04. Entry is therefore child/next-first and current becomes the outer state on return. |
| XBB-545 | SAME | The public StateMachine Exit operation is inlined at 0x80ac7a18 within Player_LoadState. It checks current at machine+0x04 and, when nonnull, invokes virtual Exit +0x04 followed by ExitChain on current.next; no initial-state acquisition belongs to this subsequence. |
| XBB-546 | SAME | Update polls FindTransition on current, and for a nonnull transition exits the old chain then enters the new chain. Afterwards a nonnull pending state is processed by SetPendingState: the owned previous state is deleted, pending becomes previous, and pending +0x0c clears. |
| XBB-547 | SAME | FindTransition initializes a null result, recursively searches state.next +0x08 first, and invokes current virtual Update +0x08 only when the child result is null. The first nonnull child result is returned without evaluating the current state. |
| XBB-548 | SAME | ExitChain invokes the current state's virtual Exit +0x04 with the owning Player before following next +0x08 recursively, producing outer-first exit order. |
| XBB-549 | SAME | StateMachine<Player> construction is inlined at 0x80ac49a8 within Player_Ctor. It clears current +0x6f4, previous +0x6f8 and pending +0x6fc, stores the seventh Player argument at StateSet +0x700, and installs Player secondary vtable 0x80ae84a0 at +0x6f0. Scene_CreatePlayer passes scene+0x258 as that seventh argument and initializes the same PlayerStateSet after construction; duplicate 0x80ac4be8 repeats the inline sequence. |
| XBB-550 | SAME | RegisterState stores the supplied state pointer at this+index*4+4 and performs no ownership transfer or enabling. InitializeStates separately enables each state after registration. |
| XBB-551 | SAME | PlayerStateSet construction establishes the top-level vtable and 20 embedded 12-byte states at +0x404 through +0x4f3, each with enabled=0 at +4 and next=0 at +8. The 0x4f4-byte object also reserves 256 registration pointers, whose 0x400-byte clear occurs later in InitializeStates rather than in this constructor. |
| XBB-552 | SAME | GetInitialState returns registration slot zero at object+0x04, ignoring the owner argument used for the Player API. |
| XBB-553 | SAME | InitializeStates clears exactly 0x400 bytes for 256 registration pointers at +0x04, then registers 20 embedded states in indices 0..19 from +0x404 with 12-byte stride, enabling each state at +4 immediately after its registration. |
| XBB-554 | SAME | Bsp_Trace dispatches equal endpoints to point-solid traversal and other endpoints to swept-bounds tracing. Equal paths translate local bounds by start, classify them through point nodes and set startSolid/brushStartSolid/allSolid for a solid leaf. Swept paths project bounds, add 0x50000 for non-axis planes, clip each brush once per trace, use near=0x10000/far=0 for parallel splits, recurse with corrected fractions, mark hit-anything startSolid for fraction<1, force fraction zero only for allSolid, and add plane-normal*0x51e to the endpoint. Results retain the 48-byte layout. |
| XBB-555 | SAME | FindNearestPathNode preserves caller bounds, skips the excluded pointer, and accepts only nonnegative squared distance strictly below the current best, initially 0x7fff0000. It traces point or swept depending on endpoint equality, requires startSolid==0, and returns the nearest node or a null pointer when none qualifies; 0xffff is resolved to null by Bsp_GetPathNode at the index boundary. |
| XBB-556 | SAME | FindLeaf starts at the resolved root, computes plane distance, selects child slot +0x1c (serialized child 0) when distance>0 and +0x20 (child 1) otherwise, and stops at the first node whose contents differ from -1. Loader-resolved negative children map -n directly to leaf n on both targets. |

## Navigation bounds adjudication

XBB-539 is SAME. At `0x80a96bc8`, the start nearest-node query receives `sp+0x30`, the original path bounds whose Y limits were shrunk. The separate copy at `sp+0x98` receives absolute X/Z `-0x11999/+0x11999` stores at `0x80a96ba8..0x80a96bbc` and is passed only to the target query at `0x80a96be4`. The next-node trace at `0x80a96e70` receives `sp+0x30` again. ARM `0x00076fe8..0x00077088`, `0x000770b0`, and `0x000775c8` establish the same distinction. The earlier both-absolute inference is rejected.

## XBB-549 constructor resolution

The former UNRESOLVED row is now SAME/CONFIRMED with `mips_addr=0x80ac49a8`, `status=validated`, and no next step. The inline sequence clears current/previous/pending at Player `+0x6f4/+0x6f8/+0x6fc`, loads the seventh argument and stores it at StateSet `+0x700`, then installs Player secondary vtable `0x80ae84a0` at `+0x6f0`.

ARM Player_Ctor passes `this+0x6f0` and its seventh `states` argument to the standalone constructor at `0x0003e730`. On A320, Scene_CreatePlayer stores `scene+0x258` in the seventh stack argument slot at `0x80accfa4..0x80accfa8`, calls duplicate Player_Ctor at `0x80accfb8`, then initializes that same set at `0x80accfc4`. The duplicate inline sequence begins at `0x80ac4be8`. Construction is proven; inline identity remains comment-only and no absence claim is made.

## State, registration, and BSP order

EnterChain is child/next-first; ExitChain is outer-first. FindTransition returns the first nonnull child result before evaluating the current state. Update exits the old chain, enters the new chain, then applies pending-state ownership replacement and clears pending. PlayerStateSet construction establishes 20 embedded states; InitializeStates clears all 256 registration pointers, registers indices 0..19 in order, and enables each state after registration.

Trace point/swept behavior is SAME, including translated equal-endpoint bounds, all three solid flags for a solid leaf, projected swept bounds with `0x50000` non-axis margin, one brush-clipping pass per trace, parallel near=1/far=0, corrected recursive fractions, hit-anything startSolid, allSolid-only fraction zeroing, and plane-normal `0x51e` endpoint bias. FindNearestPathNode returns a null pointer when no eligible node is found; `0xffff` is resolved to null at the path-node index boundary. FindLeaf uses child 0 only for positive plane distance and direct resolved-leaf pointers.

## Scope boundaries and verification

Malformed native records/BSP data, invalid pointers and indices, allocation failures and unspecified helper edge cases remain UNVERIFIED and were not converted into semantic deltas. The embedded-player versus stack-local radius outcomes remain UNVERIFIED and no fixed radius is inferred.

The audit checks ordered IDs and addresses, exact ordered 15-field rows, owner/status/empty actions, all evidence paths, class/confidence/direction/impact/document counts, 21 worksheets, all twelve MIPS gates per row, zero forced decompile rounds, inline/raw identities, dual instruction evidence for DELTA, navigation call-site bounds, and XBB-549 vtable/state/argument evidence. All checks pass.

Outputs:

- `.agent_work/outbox/A3/B05_supplement_verdicts.jsonl`
- `.agent_work/outbox/A3/B05_supplement_doc_verdicts.jsonl`
- `.agent_work/outbox/A3/B05_supplement_worksheets/` (21 JSON files)
- `.agent_work/outbox/A3/B05_supplement_report.md`
