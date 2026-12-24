#!/usr/bin/env python3
import json
import sys
from collections import Counter
from pathlib import Path

ROOT = Path(__file__).resolve().parent
OUT = ROOT.parent.parent / "outbox" / "A1"

INFO = {
    "000119c8": ("MsgReceiverInterface::GetMsgReceiver", "messaging", "Default virtual slot 2 returns a null MsgReceiver pointer with no other access or side effect.", "vtable slot 2 target and explicit null return"),
    "000119ac": ("MsgReceiverInterface::ProcessMessages", "messaging", "Default virtual slot 3 returns without processing a queue or changing state.", "vtable slot 3 target and empty body"),
    "000ecb98": ("MsgReceiver::Ctor", "messaging", "Constructs the 0xf8-byte receiver with the MsgReceiver vtable and only clears count at +0xf4. The 20 three-word message slots are not initialized.", "0xf8-byte layout, vtable install, and sole count store"),
    "000ecc8c": ("MsgReceiver::AddMessage", "messaging", "Writes type,value,data at count*12+4/+8/+0x0c and increments count at +0xf4. There is no 20-message capacity check; later writes are native out-of-bounds behavior, not a portable guard.", "three 32-bit stores using 12-byte index arithmetic and unguarded count increment"),
    "000ece68": ("MsgReceiverInterface::SendMessage", "messaging", "Invokes virtual slot 2 to obtain a queue and calls MsgReceiver_AddMessage only when the returned pointer is nonnull. Null receivers and null queues do not append.", "indirect vtable+0x08 call followed by conditional direct AddMessage"),
    "00026ba4": ("GameUnit::Ctor", "gameunit", "Sets type 0,id -1, zero position/local/collision bounds, next=null, visible=1, and collisionEnabled=1. Installs GameUnit vtable 0x0013c680 and retains the independent 0x54-byte layout.", "vtable and field stores +0x04/+0x08/+0x48/+0x4c/+0x50"),
    "00049924": ("GameUnit::CtorDuplicate", "gameunit", "Independent duplicate constructor with the same vtable and all base defaults as 0x00026ba4. Kept separate because it has different callers, including MyGameUnitMgr_AddCollisionUnit and LoadUnitState.", "same vtable and field stores as primary, independent two-caller neighborhood"),
    "00026914": ("GameUnit::QueryPoint", "gameunit", "Requires collisionEnabled at +0x50 and inclusive point containment in collisionBounds at +0x30, returning this on hit and null otherwise.", "collision flag gate and ObjectBounds_ContainsPoint call"),
    "0002682c": ("GameUnit::QueryBounds", "gameunit", "Requires collisionEnabled and inclusive AABB overlap with collisionBounds, returning this on hit and null otherwise.", "collision flag gate and ObjectBounds_Overlap call"),
    "0002689c": ("GameUnit::QuerySegment", "gameunit", "Requires collisionEnabled and Segment_IntersectsBounds over center/half-extent segment data, including three face and three cross-product axes, returning this on hit and null otherwise.", "collision flag gate and six-axis Segment_IntersectsBounds call"),
    "000267a0": ("GameUnit::SaveState", "gameunit", "Serializes type,id,visible,position,localBounds,and collisionBounds as big-endian words. CollisionEnabled at +0x50 is omitted.", "six ordered writer calls and no collisionEnabled writer"),
    "00026334": ("GameUnit::LoadState", "gameunit", "Starts with id because the manager has already consumed type, then restores visibility, position, localBounds, and collisionBounds. CollisionEnabled remains unchanged.", "id-first read sequence matching SaveState with type consumed externally"),
    "000ef53c": ("GameUnitManager::Ctor", "manager", "Initializes embedded base services, six host context pointers at +0x17c..+0x190, and eight empty buckets, then calls ResetBuckets. Uses GameUnitManager vtable 0x0015d498 and the 0x194-byte layout.", "vtable install, six context stores, eight-bucket reset"),
    "000ef6d0": ("GameUnitManager::CtorDuplicate", "manager", "Independent alternate constructor with the same 0x194-byte layout, vtable, six contexts, and eight-bucket reset as the primary. No direct callers are registered for this body.", "independent constructor body and matching context/bucket stores"),
    "00049860": ("GameUnitManager_AddUnit", "manager", "Inserts at bucket head: unit+0x48 receives the old first pointer, bucket.first becomes unit, and count increments. It does not set a manager back-pointer.", "head-link store at unit+0x48 followed by head and count updates"),
    "000ef95c": ("GameUnitManager_RemoveUnit", "manager", "Finds by identity in one bucket, relinks predecessor/head, decrements count, and optionally invokes deleting destructor slot 1. Removed unit+0x48 is not cleared, preserving stale-link reuse behavior.", "unlink/decrement and no +0x48 clear before optional deleting dispatch"),
    "000efa74": ("GameUnitManager_RemoveUnitById", "manager", "Finds the first matching id in one bucket and performs the same unlink/count/deleting behavior as identity removal, including retained removed-next pointer.", "id comparison, unlink/decrement, and no removed-link clear"),
    "000ef8dc": ("GameUnitManager_ResetBuckets", "manager", "Zeros all eight bucket counts and first pointers without deleting any unit or walking existing links.", "eight count/head reset iterations and no destructor call"),
    "000efb90": ("GameUnitManager_ClearBucket", "manager", "When destroy is set, walks the old chain saving next before each deleting destructor, then zeros count/head. With destroy clear it only resets those fields.", "saved-next deletion loop followed by count/head reset"),
    "000f0274": ("GameUnitManager_UpdateUnits", "manager", "Visits all eight buckets and saves next before each virtual Update at vtable+0x20, allowing a unit to remove itself during dispatch.", "saved-next before virtual Update call"),
    "000f0318": ("GameUnitManager_PostUpdateUnits", "manager", "Visits all eight buckets and dispatches PostUpdate at vtable+0x24 while advancing directly through current next links, with no saved-next snapshot.", "direct next-link iteration and virtual PostUpdate call"),
    "000f03b4": ("GameUnitManager_SubmitUnits", "manager", "Visits all eight buckets and calls SubmitRenderables only when visible at +0x4c is nonzero.", "visible gate before virtual submission at vtable+0x1c"),
    "000ef854": ("GameUnitManager_FindUnit", "manager", "Searches only the requested bucket for the first matching id at +0x08 and returns null when absent. It does not use visibility or a global search.", "single-bucket id loop and GameUnitManager_GetBucket call"),
    "000efc60": ("GameUnitManager::QueryPoint", "manager", "Bucket -1 visits buckets 0..2 and requires visible, while a specific bucket omits that visibility test. Both paths skip the excluded pointer and append hits to result count +0x78/pointers +0x7c with no 64-entry bound.", "bucket -1 visible branch versus specific branch; unbounded result writer"),
    "000efe64": ("GameUnitManager::QuerySegment", "manager", "Uses the same bucket/visibility/exclusion behavior as QueryPoint, invoking virtual QuerySegment at +0x14. Native result writes remain unbounded.", "bucket -1 visible branch versus specific branch and virtual QuerySegment"),
    "000f0070": ("GameUnitManager::QueryBounds", "manager", "Bucket -1 again visits only buckets 0..2 and requires visible at 0x000f00fc..0x000f010c, while a specific bucket omits visibility. Excluded pointers are skipped and the result writer is unbounded, matching point/segment rather than a special no-check variant.", "explicit +0x4c load/branch in bucket -1 and no such test in the specific path"),
    "000d9374": ("VisUnit::LoadObjects", "visunit", "Allocates ObjectGroup 0x14 only when absent and sets renderer. ObjectGroup_Load clears old objects without erasing current LOD/depth, then object zero supplies primary pointer and localBounds. Later updates rebuild those LOD fields.", "conditional group allocation and object-zero primary/bounds refresh"),
    "000ee190": ("ObjectGroup::UpdateTransforms", "visunit", "Builds one matrix from object zero X/Y/Z axes, transposes, adds unit position, and writes the same matrix plus recomputed world bounds to every group object. LOD/primary selection is left to a separate update; no selected-LOD substitution occurs here.", "object-zero axis offsets +0x30/+0x3c/+0x24 and full-group matrix/world-bounds loop"),
    "000ee0a8": ("ObjectGroup::UpdateLod", "visunit", "Samples camera depth from object zero. One object forces LOD zero; otherwise start at count-1 and threshold 0x8c0000>>1 (0x460000), decrementing toward object zero and halving while cameraDepth<=threshold.", "0x460000 initial threshold and depth-controlled decrement/shift loop"),
    "000d98c0": ("VisUnit::SetDirection", "visunit", "Uses object zero, not the selected LOD. If abs(X)<0x28f and abs(Z)<0x28f it retains axes and only updates transforms. Otherwise it flattens Y, normalizes forward, builds right/up/forward, scales by prior axis lengths, and updates the enabled shadow too.", "two absolute/threshold tests and prior-length-scaled axis construction"),
    "000d9780": ("VisUnit::SetAnimation", "visunit", "Applies animation and optional playback to every group object and enabled shadow, refreshes local bounds from object zero, clears completion, then calls pause-clear. Plan address 0x000d98ac is the interior pause call, not a standalone helper; there is no group SetAnimationTime(0) call.", "full-group loop, object-zero bounds, and VisUnit_SetAnimationPaused at 0x000d98ac"),
    "000d9fdc": ("VisUnit::SetDepthBias", "visunit", "Calls Object_SetDepthBias for group slots 0 and 1 in that order, with a null check after each fetch. Shorter-group portable guards are not native behavior.", "two slot-indexed object calls at 0x000d9ffc and 0x000da038"),
    "000dc07c": ("VisUnit::SetLightingEnabled", "visunit", "Calls Object_SetLightingEnabled for group slots 0 and 1 exactly, preserving both objects rather than only slot zero.", "two slot-indexed object calls at 0x000dc0a0 and 0x000dc0dc"),
    "000da08c": ("VisUnit::PlaySoundData", "visunit", "Null data returns -1 before StopSound. Otherwise StopSound runs first; direct sound uses AudioManager_PlaySoundData and clears one-shot voice to -1, while positional sound initializes only a new 0x38 instance, then overwrites data/looping, copies position, and adds by list state. Plan address 0x000da178 is the interior positional path.", "stop-first order, new-only Initialize, direct data/looping stores and AddSoundInstance"),
    "000da37c": ("VisUnit::StopSound", "visunit", "Direct mode stops voice at +0x88 when not -1 and then resets it to -1. Positional mode removes the instance by its list index at instance+0x34 when present and nonnegative, not by mixer voice.", "direct-voice branch versus positional list-index removal"),
    "000263b8": ("VisUnit::SaveState", "visunit", "After GameUnit state, writes cache level, object resources and per-object Z/X/Y axes, depth bias, intensity, render mode, four flag bytes +0x68..+0x6b, animation pause/time/direction/loop/speed, and four material-intensity words. Shadow resources, animation, completion, and positional audio follow.", "ordered per-object record and four native flag-byte offsets"),
    "00025eac": ("VisUnit::LoadState", "visunit", "Reloads visual resources and state. After shared animation loading, every group object receives the final saved playback record. The native SetAnimation slot receives text pointers, unlike a safe named-resource resolver; this is not a null-time reset.", "final playback-record loop and text-pointer virtual SetAnimation call"),
    "000e5f10": ("PhysicUnit::Ctor", "physicunit", "Sets type 2, physics flags 0xf, friction 0x8000, zero previous/velocity/yaw, empty secondary bounds and traces, null manager, and zero unit-collision state. VisUnit vtable is replaced by PhysicUnit's slot map.", "flag/friction stores and separate movement/ground trace initialization"),
    "000e64b8": ("PhysicUnit::Update", "physicunit", "Clears axis flags, saves previous position, applies friction and direction/yaw, moves or integrates, restores selected axes, performs step/ground traces, updates visuals/light/shadow, then translates primary and secondary collision bounds. Yaw uses signed-halfword stored axis Z at Object+0x24, and light-0x4ccc writes object intensity at +0x5c.", "vtable+0x50 MoveSlide vs +0x54 MoveSimple and exact post-movement call order"),
    "000e6b78": ("PhysicUnit::MoveSlide", "physicunit", "Checks X, optional Y, and Z candidates with localBounds+candidatePosition and original-speed restoration, zeros blocked components, and returns when all are blocked. Partial hits apply scale-by-100 normalization before up to five traces. Each remaining scale subtracts the hit fraction and projection uses 0x1028f with original-speed restoration and nonpositive reference-dot exit.", "per-axis virtual query, 0x640000 normalization, five-iteration cap, and remaining-fraction/projection order"),
    "000e74b4": ("PhysicUnit::MoveSimple", "physicunit", "Skips near-zero velocity, replaces collisionBounds with localBounds+target before the virtual unit query, returns with zero velocity on unit overlap, otherwise performs one BSP trace, zeroes velocity on startSolid, and adopts the trace endpoint.", "single virtual collision query and one BSP trace with startSolid handling"),
    "000e75f4": ("PhysicUnit::CheckGround", "physicunit", "Traces down exactly 0x8000 from current position with localBounds and assigns groundTrace, distinct from movementTrace and the separate shadow stack trace.", "0x8000 subtraction and groundTrace assignment"),
    "000e6238": ("PhysicUnit::UpdateShadow", "physicunit", "Traces from +0x20000 to -0x140000 in Y using a stack trace, without overwriting movementTrace or groundTrace. FakeShadow uses direction (0,1,0); a shadow object instead uses negated renderer global/fog direction with X/Z halved and full XYZ normalization, then builds I-direction*plane and marks it dirty.", "stack-only trace and distinct direction/matrix construction"),
    "000e78a8": ("PhysicUnit::UpdateShadowTransform", "physicunit", "Selects object secondary transform or FakeShadow transform and marks it dirty. The plan's 'bounds translation' label is incorrect for this address: primary and secondary collision-bounds translation is inline at the end of PhysicUnit_Update, not in this body.", "secondary-transform call and dirty=1; no collision-bounds stores"),
    "000db5e0": ("Things::Ctor", "things", "Sets placedOnGround=true, destroying=false, null alternate object/animation/current leaf, physics flags 0x1e0, and type 4. Uses the Things vtable and 0x684-byte layout.", "vtable and 0x1e0 flags plus alternate-resource defaults"),
    "000db698": ("Things::CtorDuplicate", "things", "Independent alternate constructor with the same vtable, 0x684-byte layout, flags 0x1e0, type 4, placed state, and empty alternate resources. Kept separate from the primary constructor and its callers.", "independent constructor with distinct AddThing/LoadUnitState callers"),
    "000dbc18": ("Things::Update", "things", "Performs initial ground placement, normal physics when not destroying, or a 16-bit timer increment with signed LDRSH threshold/equality checks. Signed duration-6/-4/-2 set blend 3/2/1, equality removes, then object-zero transform is copied to alternate and selected primary world bounds to collisionBounds.", "LDRH increment followed by signed-halfword thresholds and alternate-transform/bounds copies"),
    "000dbf3c": ("Things::StartDestruction", "things", "Sets destroying=1, stores the 16-bit duration at +0x670, and resets timer at +0x672. Duration is reloaded as signed LDRSH during update.", "STRH duration and zero timer at +0x670/+0x672"),
    "000dbf90": ("Things::MoveTowards", "things", "Computes squared distance, snaps and returns true when it is nonnegative and <= distance^2, otherwise normalizes the target delta and applies one fixed-point step before returning false.", "squared-distance guard and normalized fixed-step branch"),
    "0003261c": ("Things::SaveState", "things", "After VisUnit state, writes alternate model and animation presence/name/directory, destroying int32, duration/timer int16, and opaque serialized word +0x67c. Transient BSP leaf pointer +0x680 is not serialized.", "alternate-resource records, signed16 fields, and distinct +0x67c/+0x680 ownership"),
}

EXTRA = {
    "000119c8": [".agent_work/arm/units/rtti_vtable_slots.json", ".agent_work/arm/units/rtti_vtable_memory.json"],
    "000119ac": [".agent_work/arm/units/rtti_vtable_slots.json", ".agent_work/arm/units/rtti_vtable_memory.json"],
    "000ecb98": [".agent_work/arm/units/rtti_vtable_slots.json", ".agent_work/arm/units/native_struct_layouts.json"],
    "00026ba4": [".agent_work/arm/units/rtti_vtable_slots.json", ".agent_work/arm/units/native_struct_layouts.json"],
    "00049924": [".agent_work/arm/units/rtti_vtable_slots.json", ".agent_work/arm/units/native_struct_layouts.json"],
    "000ef53c": [".agent_work/arm/units/rtti_vtable_slots.json", ".agent_work/arm/units/native_struct_layouts.json"],
    "000ef6d0": [".agent_work/arm/units/rtti_vtable_slots.json", ".agent_work/arm/units/native_struct_layouts.json"],
    "000d9374": [".agent_work/arm/units/000d9c54.c", ".agent_work/arm/units/000d9c54.asm", ".agent_work/arm/units/visual_order_support.json"],
    "000ee190": [".agent_work/arm/units/000d9c54.c", ".agent_work/arm/units/000d9c54.asm", ".agent_work/arm/units/visual_order_support.json"],
    "000ee0a8": [".agent_work/arm/units/000d9c54.c", ".agent_work/arm/units/000d9c54.asm", ".agent_work/arm/units/visual_order_support.json"],
    "000d98c0": [".agent_work/arm/units/rtti_vtable_slots.json"],
    "000d9780": [".agent_work/arm/units/00011940.c", ".agent_work/arm/units/00011940.asm", ".agent_work/arm/units/visual_order_support.json"],
    "000da08c": [".agent_work/arm/units/000d9c54.c", ".agent_work/arm/units/000d9c54.asm", ".agent_work/arm/units/visual_order_support.json"],
    "000da37c": [".agent_work/arm/units/visual_order_support.json"],
    "000263b8": [".agent_work/arm/units/rtti_vtable_slots.json"],
    "00025eac": [".agent_work/arm/units/rtti_vtable_slots.json"],
    "000e5f10": [".agent_work/arm/units/rtti_vtable_slots.json", ".agent_work/arm/units/native_struct_layouts.json"],
    "000e64b8": [".agent_work/arm/units/rtti_vtable_slots.json", ".agent_work/arm/units/native_struct_layouts.json"],
    "000e6b78": [".agent_work/arm/units/rtti_vtable_slots.json", ".agent_work/arm/units/000e768c.c", ".agent_work/arm/units/000e768c.asm", ".agent_work/arm/units/000e77b4.c", ".agent_work/arm/units/000e77b4.asm"],
    "000e74b4": [".agent_work/arm/units/rtti_vtable_slots.json", ".agent_work/arm/units/000e77b4.c", ".agent_work/arm/units/000e77b4.asm"],
    "000e75f4": [".agent_work/arm/units/native_struct_layouts.json"],
    "000e6238": [".agent_work/arm/units/native_struct_layouts.json", ".agent_work/arm/units/000e78a8.c", ".agent_work/arm/units/000e78a8.asm"],
    "000e78a8": [".agent_work/arm/units/000e64b8.c", ".agent_work/arm/units/000e64b8.asm", ".agent_work/arm/units/native_struct_layouts.json"],
    "000db5e0": [".agent_work/arm/units/rtti_vtable_slots.json", ".agent_work/arm/units/native_struct_layouts.json"],
    "000db698": [".agent_work/arm/units/rtti_vtable_slots.json", ".agent_work/arm/units/native_struct_layouts.json", ".agent_work/arm/units/00044b74.c"],
    "000dbc18": [".agent_work/arm/units/rtti_vtable_slots.json", ".agent_work/arm/units/native_struct_layouts.json", ".agent_work/arm/units/00032b24.c", ".agent_work/arm/units/00032acc.c", ".agent_work/arm/units/00032a7c.c"],
    "000dbf3c": [".agent_work/arm/units/native_struct_layouts.json"],
    "000dbf90": [".agent_work/arm/units/native_struct_layouts.json"],
    "0003261c": [".agent_work/arm/units/native_struct_layouts.json", ".agent_work/arm/units/0003276c.c", ".agent_work/arm/units/0003276c.asm"],
}

TITLES = {
    "messaging": "Messaging",
    "gameunit": "GameUnit base and queries",
    "manager": "GameUnitManager",
    "visunit": "VisUnit and ObjectGroup",
    "physicunit": "PhysicUnit movement and shadows",
    "things": "Things destruction and movement",
}


def load_natives(count):
    suffix = f".checkpoint-{count:03d}" if count < 50 else ""
    return json.loads((ROOT / f"collection_summary{suffix}.json").read_text())


def make_record(native, number):
    address = native["address"]
    class_method, subsystem, behavior, anchor = INFO[address]
    callers = ", ".join(f"{item['name']}(0x{item['address']})" for item in native["callers"]) or "none direct"
    callees = ", ".join(f"{item['name']}(0x{item['address']})" for item in native["callees"]) or "none"
    refs = [f".agent_work/arm/units/{address}.c", f".agent_work/arm/units/{address}.asm", ".agent_work/arm/units/xrefs_to.json"] + EXTRA.get(address, [])
    return {
        "id": f"A1-U-{number:03d}",
        "arm_addr": f"0x{address}",
        "mips_addr": None,
        "class_method": class_method,
        "proposed_name": native["name"],
        "subsystem": subsystem,
        "match": {"confidence": "CONFIRMED", "anchors": [anchor, f"resolved call neighborhood ({len(native['callers'])} callers/{len(native['callees'])} callees)"]},
        "class": "UNRESOLVED",
        "direction": "n/a",
        "evidence_refs": refs,
        "portable_impact": "none",
        "actions_applied": [],
        "status": "arm-curated",
        "owner": "A1",
        "notes": f"native_signature={native['signature']}; body_end=0x{native['body_end']}; instructions={native['instruction_count']}; callers={callers}; callees={callees}. {behavior} Anchor: {anchor}.",
        "_signature": native["signature"],
        "_behavior": behavior,
    }


def public(record):
    return {key: value for key, value in record.items() if not key.startswith("_")}


def global_notes():
    return [
        "## Native layout and RTTI anchors",
        "",
        "- Confirmed sizes: MsgReceiver `0xf8`, GameUnit `0x54`, VisUnit `0x90`, PhysicUnit `0x668`, Things `0x684`, Creature `0x6f0`, GameUnitManager `0x194`, and PlayerStateSet `0x4f4`. `StateMachine_Player` is `0x14`. Layout evidence is in `native_struct_layouts.json`; Things also has an explicit `operator_new(0x684)` factory allocation in `00044b74.c`.",
        "- Exact method-slot counts: MsgReceiverInterface 4, MsgReceiver 4, GameUnit 12, GameUnitManager 9, VisUnit 19, PhysicUnit 22, Things 23, Creature 28, PlayerStateSet 3, and StateMachine_Player 2. MoveSlide/MoveSimple are slots 20/21 (`vtable+0x50/+0x54`). Evidence: `rtti_vtable_slots.json` and `rtti_vtable_memory.json`.",
        "- PlayerStateSet has GetInitialState, InitializeStates, and RegisterState at slots 0..2, followed by 256 registration pointers at object +0x04 and 20 embedded 12-byte states at +0x404. Those object fields are not counted as vtable slots.",
        "- Plan-address corrections: `0x000d98ac` and `0x000da178` are interior call sites inside VisUnit_SetAnimation (`0x000d9780`) and VisUnit_PlaySoundData (`0x000da08c`). `0x000e78a8` is PhysicUnit_UpdateShadowTransform, while collision-bounds translation is inline at the end of PhysicUnit_Update.",
        "- Visual order: object-zero position and shared group transform/world bounds, camera depth and LOD, primary pointer, enabled shadow, then sound position. Positional replay calls StopSound before direct data/looping stores and AddSoundInstance; only a new instance is initialized.",
        "- Physics order: axis flags/previous position, friction/direction/yaw, movement and axis restoration, step/ground, visuals/light/shadow, then primary and secondary collision-bounds translation. MoveSlide checks X, optional Y, and Z before its five-iteration 0x1028f projection loop.",
        "- Things destruction increments 16-bit timer but reloads timer and duration with signed LDRSH. Thresholds, equality, negative/high-bit behavior, alternate transform copies, and selected primary world bounds are all preserved in the evidence.",
        "- NavigateTo's target-node nearest query uses absolute -0x11999/+0x11999 at 0x76fec..0x77088, while the start-node query at 0x770b0 uses the original Y-shrunk path bounds. The later next-node trace also uses those path bounds. This start/target distinction must not be flattened.",
        "- Creature_IsWithinRadius ignores its third argument and compares against center+0x0c. The embedded-player caller makes localBounds.minimum.x effective; a stack-local caller has an indeterminate adjacent word, so that heavy-attack threshold remains UNVERIFIED.",
        "- StateMachine enters next/child first, exits outer first, and takes the first nonnull child transition before deleting pending state. PlayerStateSet registers 20 states in slots 0..19. Shared register 0x00036f14 and the separate override at 0x00032204 are kept distinct.",
        "- The 50-row core follows the plan order through Things_SaveState. Support-only caches cover Things_LoadState/SetAnimationByName, all five requested Creature bodies, and StateMachine/PlayerStateSet helpers because the independently present duplicates push those targets beyond the 50-row cap. They are not merged into core rows.",
        "- External stack/indeterminate memory results remain UNVERIFIED. Portable tests are scenario evidence only, and no portable safety guard is adopted as native behavior.",
        "",
    ]


def write_package(records, count):
    suffix = f".checkpoint-{count:03d}" if count < 50 else ""
    (OUT / f"arm_unit_claims{suffix}.jsonl").write_text("".join(json.dumps(public(record), separators=(",", ":")) + "\n" for record in records))
    lines = ["address\tname\tsignature\tkind/anchors\tcache_path"]
    for record in records:
        address = record["arm_addr"][2:]
        lines.append("\t".join([record["arm_addr"], record["proposed_name"], record["_signature"], "; ".join(record["match"]["anchors"]), f".agent_work/arm/units/{address}.c;.agent_work/arm/units/{address}.asm"]))
    (OUT / f"arm_unit_index{suffix}.tsv").write_text("\n".join(lines) + "\n")
    counts = Counter(record["match"]["confidence"] for record in records)
    md = [
        "# A1 B05 generic units/physics claim package",
        "",
        f"Scope: {len(records)} ARM bodies from `/7days.bin` (`out.bin`), ARM:LE:32:v5t little-endian, corrected native offsets. Confidence: " + ", ".join(f"{key}={value}" for key, value in sorted(counts.items())) + ".",
        "",
        "All rows retain `mips_addr=null`, `class=UNRESOLVED`, `direction=n/a`, `status=arm-curated`, and `owner=A1`. Exact signatures and complete caller/callee lists are in JSONL notes. No native edit, MIPS classification, or portable safety guard is promoted to native behavior.",
        "",
    ] + global_notes() + ["## Body claims", ""]
    current = None
    for record in records:
        if record["subsystem"] != current:
            current = record["subsystem"]
            md.extend([f"### {TITLES[current]}", ""])
        md.append(f"- **{record['id']} · {record['arm_addr']} · CONFIRMED — {record['class_method']}**  ")
        md.append(f"  Existing `{record['proposed_name']}`; native `{record['_signature']}`.  ")
        md.append(f"  {record['_behavior']}  ")
        md.append(f"  Anchors: {'; '.join(record['match']['anchors'])}. Evidence: `{record['evidence_refs'][0]}`, `{record['evidence_refs'][1]}`.")
        md.append("")
    (OUT / f"arm_unit_claims{suffix}.md").write_text("\n".join(md), encoding="utf-8")
    if count == 50:
        for extension in ("jsonl", "md"):
            (OUT / f"arm_unit_claims.checkpoint-050.{extension}").write_text((OUT / f"arm_unit_claims.{extension}").read_text())
        (OUT / "arm_unit_index.checkpoint-050.tsv").write_text((OUT / "arm_unit_index.tsv").read_text())


def main():
    count = int(sys.argv[1]) if len(sys.argv) > 1 else 25
    if count not in (25, 50):
        raise SystemExit("usage: build_unit_package.py [25|50]")
    natives = load_natives(count)
    records = [make_record(native, index) for index, native in enumerate(natives, 1)]
    write_package(records, count)
    print(f"wrote {len(records)} unit claims; confidence={dict(Counter(record['match']['confidence'] for record in records))}")


if __name__ == "__main__":
    main()
