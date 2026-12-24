#!/usr/bin/env python3
import json
import shutil
import urllib.parse
import urllib.request
from collections import Counter
from pathlib import Path

ROOT = Path(__file__).resolve().parents[3]
CACHE = ROOT / ".agent_work/a320/units"
OUT = ROOT / ".agent_work/outbox/A2"
PROGRAM = "/7days_a320.bin"


def R(arm, mips, method, proposed, subsystem, anchors, notes, cls="SAME", direction="n/a", impact="none", function_addr=None, raw_len=0, extra_refs=None):
    return {
        "arm_addr": arm,
        "mips_addr": mips,
        "class_method": method,
        "proposed_name": proposed,
        "subsystem": subsystem,
        "class": cls,
        "direction": direction,
        "portable_impact": impact,
        "anchors": anchors,
        "notes": notes,
        "function_addr": function_addr or mips,
        "raw_len": raw_len,
        "extra_refs": extra_refs or [],
    }


ROWS = [
R("0x000119c8", "0x80ae15b0", "MsgReceiverInterface::GetMsgReceiver", "MsgReceiverInterface_GetMsgReceiver", "messaging", ["MsgReceiverInterface vtable slot 2 targets 0x80ae15b0", "raw `jr ra` with `clear v0` in the delay slot returns null"], "Raw default virtual body; instruction-comment candidate only, with no function creation or absence claim.", raw_len=8),
R("0x000119ac", "0x80ae15b8", "MsgReceiverInterface::ProcessMessages", "MsgReceiverInterface_ProcessMessages", "messaging", ["MsgReceiverInterface vtable slot 3 targets 0x80ae15b8", "raw `jr ra` and NOP delay slot has no access or side effect"], "Raw empty default virtual body; instruction-comment candidate only, with no function creation or absence claim.", raw_len=8),
R("0x000ecb98", "0x80a6a400", "MsgReceiver::Ctor", "MsgReceiver_Ctor", "messaging", ["raw constructor installs MsgReceiver vtable 0x80ae4668", "only state store after the vtable is `sw zero,0xf4(a0)` in the return delay slot"], "Raw constructor at 0x80a6a400; 0x80a6a414 is a distinct duplicate. The following 0x80a6a428 body belongs to the separate receiver-pointer array and is excluded. Instruction-comment candidate only.", raw_len=20),
R("0x000ecc8c", "0x80a6a450", "MsgReceiver::AddMessage", "MsgReceiver_AddMessage", "messaging", ["count at +0xf4 is scaled by 12 with shifts/adds", "type/value/data stores land at +4/+8/+0x0c and count increments without a capacity branch"], "Matches the native unguarded 20-slot message append; portable capacity handling is not promoted to native semantics."),
R("0x000ece68", "0x80a6a340", "MsgReceiverInterface::SendMessage", "MsgReceiverInterface_SendMessage", "messaging", ["indirect call through vtable+0x08 obtains the queue", "direct call to 0x80a6a450 is conditional on a nonnull queue"], "Matches virtual queue lookup followed by conditional AddMessage."),
R("0x00026ba4", "0x80a76f50", "GameUnit::Ctor", "GameUnit_Ctor_Inlined", "gameunit", ["VisUnit_Ctor entry stores id -1, zero position/local/collision bounds, and next=0", "visible/collision stores at +0x4c/+0x50 precede the VisUnit vtable and derived fields"], "Inline GameUnit construction at the VisUnit_Ctor entry, followed by type=1 in the final delay slot. Comment-only candidate; no standalone absence claim.", function_addr="0x80a76f50"),
R("0x00049924", "0x80ac1084", "GameUnit::CtorDuplicate", "GameUnit_CtorDuplicate_Inlined", "gameunit", ["MyGameUnitMgr_AddCollisionUnit allocates 0x54 then installs GameUnit vtable 0x80ae1160", "the inline stores zero type/position/bounds/next and set visible/collision before caller-supplied id/bounds"], "Inline duplicate in MyGameUnitMgr_AddCollisionUnit at 0x80ac1084. An independent LoadUnitState duplicate starts at 0x80ac34a8. Both remain distinct from the VisUnit constructor site; comment-only candidate.", function_addr="0x80ac1054"),
R("0x00026914", "0x80ae1614", "GameUnit::QueryPoint", "GameUnit_QueryPoint", "gameunit", ["GameUnit vtable slot 4 targets 0x80ae1614", "+0x50 gates inclusive point tests against collisionBounds +0x30 and returns this/null"], "Collision-enabled inclusive point query; Things_QueryPoint calls the same base body."),
R("0x0002682c", "0x80ae16f8", "GameUnit::QueryBounds", "GameUnit_QueryBounds", "gameunit", ["GameUnit vtable slot 6 targets 0x80ae16f8", "+0x50 gates inclusive six-comparison AABB overlap over collisionBounds +0x30"], "Collision-enabled inclusive bounds query; Things_QueryBounds calls the same base body."),
R("0x0002689c", "0x80ae16b0", "GameUnit::QuerySegment", "GameUnit_QuerySegment", "gameunit", ["GameUnit vtable slot 5 targets 0x80ae16b0", "+0x50 gates a direct call to the six-axis segment/bounds helper at 0x80a428bc"], "Collision-enabled segment query with center/half-extent separating-axis implementation."),
R("0x000267a0", "0x80ae17a0", "GameUnit::SaveState", "GameUnit_SaveState", "gameunit", ["GameUnit vtable slot 10 targets 0x80ae17a0", "ordered writes cover type/id/visible/position/two bounds and omit +0x50", "MIPS callees are WriteInt32LE/WriteVec3LE/WriteBoundsLE"], "DELTA: MIPS serializes little-endian records while ARM uses big-endian; field order and collision-enabled omission match. Direction unknown.", cls="DELTA", direction="unknown", impact="version-delta"),
R("0x00026334", "0x80ae1818", "GameUnit::LoadState", "GameUnit_LoadState", "gameunit", ["GameUnit vtable slot 11 targets 0x80ae1818", "id-first reads restore visibility/position/two bounds without touching +0x50", "MIPS callees are ReadInt32LE/ReadVec3LE/ReadBoundsLE"], "DELTA: little-endian input replaces ARM big-endian input; type remains externally consumed and collision-enabled remains unchanged. Direction unknown.", cls="DELTA", direction="unknown", impact="version-delta"),
R("0x000ef53c", "0x80a67350", "GameUnitManager::Ctor", "GameUnitManager_Ctor", "manager", ["installs manager vtable 0x80ae4508 and six contexts at +0x17c..+0x190", "eight {count,first} pairs at +0x38 are cleared before ResetBuckets", "two direct MyGameUnitMgr constructor callers"], "Primary manager constructor with the 0x194-byte layout."),
R("0x000ef6d0", "0x80a673fc", "GameUnitManager::CtorDuplicate", "GameUnitManager_CtorDuplicate", "manager", ["independent body installs the same vtable and six context fields", "same eight-bucket clear loop and ResetBuckets call with no direct callers"], "Independent uncalled duplicate constructor; kept separate from the primary."),
R("0x00049860", "0x80ac110c", "GameUnitManager::AddUnit", "GameUnitManager_AddUnit_Inlined", "manager", ["inline bucket-1 sequence reads old head at manager+0x44 and stores it at unit+0x48", "unit becomes the new head and bucket count at +0x40 increments", "no manager back-pointer store"], "Inline AddUnit at 0x80ac110c in AddCollisionUnit; independent repetition at 0x80ac3528 in LoadUnitState. Comment-only candidate, with no standalone absence claim.", function_addr="0x80ac1054"),
R("0x000ef95c", "0x80a67508", "GameUnitManager::RemoveUnit", "GameUnitManager_RemoveUnit", "manager", ["identity walk relinks head/predecessor and decrements bucket count", "optional deleting dispatch uses vtable+4 and removed unit+0x48 is not cleared", "Things_Update calls it on destruction"], "Identity removal retains the stale next link exactly."),
R("0x000efa74", "0x80a6759c", "GameUnitManager::RemoveUnitById", "GameUnitManager_RemoveUnitById", "manager", ["single-bucket loop compares id at unit+0x08", "head/predecessor unlink and count decrement preserve removed +0x48 before optional deleting dispatch"], "ID removal mirrors identity removal and retains the stale next link."),
R("0x000ef8dc", "0x80a674dc", "GameUnitManager::ResetBuckets", "GameUnitManager_ResetBuckets", "manager", ["manager vtable slot 4 targets 0x80a674dc", "eight iterations zero +0x38/+0x3c without walking or deleting units"], "Reset only clears counts/heads and is called by both manager constructors."),
R("0x000efb90", "0x80a67634", "GameUnitManager::ClearBucket", "GameUnitManager_ClearBucket", "manager", ["destroy path saves next at +0x48 before each deleting dispatch", "both paths finish by zeroing bucket count/head"], "ClearBucket preserves the saved-next deletion loop and reset distinction."),
R("0x000f0274", "0x80a67a44", "GameUnitManager::UpdateUnits", "GameUnitManager_UpdateUnits", "manager", ["manager vtable slot 6 targets 0x80a67a44", "all eight buckets dispatch virtual slot +0x20 with next saved at +0x48 in the call delay slot"], "Saved-next update supports self-removal during virtual dispatch."),
R("0x000f0318", "0x80a67ab0", "GameUnitManager::PostUpdateUnits", "GameUnitManager_PostUpdateUnits", "manager", ["manager vtable slot 7 targets 0x80a67ab0", "all eight buckets dispatch +0x24 then reload current next at +0x48 without a pre-call snapshot"], "Direct-next post-update iteration remains distinct from UpdateUnits."),
R("0x000f03b4", "0x80a67b20", "GameUnitManager::SubmitUnits", "GameUnitManager_SubmitUnits", "manager", ["manager vtable slot 8 targets 0x80a67b20", "visible at +0x4c gates virtual submission at +0x1c across eight buckets"], "Submission preserves the visibility gate and direct-next iteration."),
R("0x000ef854", "0x80a674a8", "GameUnitManager::FindUnit", "GameUnitManager_FindUnit", "manager", ["bucket index is scaled by eight and only that head at +0x3c is searched", "id comparison uses +0x08 and links at +0x48, returning first match or null"], "Single-bucket ID lookup with no visibility test or global search."),
R("0x000efc60", "0x80a676a0", "GameUnitManager::QueryPoint", "GameUnitManager_QueryPoint", "manager", ["bucket -1 visits 0..2 and checks visible at +0x4c while specific bucket omits it", "virtual slot +0x10 is used and result +0x78/+0x7c writes have no 64-entry bound"], "Point-query visibility/exclusion and unbounded result writes match."),
R("0x000efe64", "0x80a677d0", "GameUnitManager::QuerySegment", "GameUnitManager_QuerySegment", "manager", ["bucket -1 visits 0..2 with visible checks; specific bucket omits them", "virtual slot +0x14 receives start/end and hits append at +0x78/+0x7c without a cap"], "Segment-query visibility/exclusion and unbounded result writes match."),
R("0x000f0070", "0x80a67914", "GameUnitManager::QueryBounds", "GameUnitManager_QueryBounds", "manager", ["bucket -1 visits 0..2 with visible checks; specific bucket omits them", "virtual slot +0x18 is used and result +0x78/+0x7c writes have no cap", "PhysicUnit_QueryUnitCollision calls this body"], "Bounds-query visibility/exclusion and unbounded result writes match."),
R("0x000d9374", "0x80a772dc", "VisUnit::LoadObjects", "VisUnit_LoadObjects", "visunit", ["ObjectGroup allocation 0x1c occurs only when +0x54 is null", "successful group load selects object zero at group+0xc and copies primary bounds to +0x18..+0x2c and primary pointer to +0x58"], "Matches allocate-if-absent/group-load/object-zero behavior with narrow resource paths normalized at the resource interface."),
R("0x000ee190", "0x80a68794", "ObjectGroup::UpdateTransforms", "ObjectGroup_UpdateTransforms", "visunit", ["object-zero X/Y/Z axes build and transpose one matrix before adding unit position", "every object receives the 0x40 matrix at +0x144 and transformed world bounds at +0x100", "VisUnit_Update calls this before LOD selection"], "Matches shared axes/translation/matrix/world-bounds update order; independent geometry-gap evidence also identifies this body.", extra_refs=[".agent_work/a320/geometry/gaps/object_transform_candidates.json"]),
R("0x000ee0a8", "0x80a6870c", "ObjectGroup::UpdateLod", "ObjectGroup_UpdateLod", "visunit", ["camera depth is sampled into group+0x08 before selection", "threshold starts at 0x460000 and halves while current LOD moves toward object zero"], "Matches LOD threshold and object-zero selection behavior."),
R("0x000d98c0", "0x80a77720", "VisUnit::SetDirection", "VisUnit_SetDirection", "visunit", ["VisUnit vtable slot 15 targets 0x80a77720", "signed absolute X/Z threshold 0x28f preserves axes for small direction", "object zero supplies existing axis lengths before normalize/cross/rebuild and transform update"], "Matches object-zero direction reconstruction and small-vector behavior."),
R("0x000d9780", "0x80a7756c", "VisUnit::SetAnimation", "VisUnit_SetAnimation", "visunit", ["VisUnit vtable slot 14 targets 0x80a7756c", "all group objects and optional shadow receive animation/playback, then pause clears without a forced time-zero write", "primary bounds refresh from object zero"], "Matches group animation application, playback/start selection, bounds refresh, and final pause clear."),
R("0x000d9fdc", "0x80a78594", "VisUnit::SetDepthBias", "VisUnit_SetDepthBias", "visunit", ["MIPS loop bound is three and writes Object+0x60 for each nonnull group object", "ARM loop exits after slots 0 and 1 at 0x000da004"], "DELTA: MIPS additionally processes object slot 2; null guards and depth-bias field match. Direction unknown.", cls="DELTA", direction="unknown", impact="version-delta"),
R("0x000dc07c", "0x80a76984", "VisUnit::SetLightingEnabled", "VisUnit_SetLightingEnabled", "visunit", ["MIPS loop bound is three and writes Object+0x69 for each nonnull group object", "ARM loop exits after slots 0 and 1 at 0x000dc0a8"], "DELTA: MIPS additionally processes object slot 2; null guards and lighting byte match. Direction unknown.", cls="DELTA", direction="unknown", impact="version-delta"),
R("0x000da08c", "0x80a785e4", "VisUnit::PlaySoundData", "VisUnit_PlaySoundData", "visunit", ["direct one-shot path uses voice +0x88 and resets it to -1 when not looping", "positional reuse stores data at SoundInstance+0x2c and looping at +0x28", "Initialize is called only after new 0x38 allocation"], "Matches sound replay/reuse, positional list registration, and new-allocation-only initialization."),
R("0x000da37c", "0x80a787c4", "VisUnit::StopSound", "VisUnit_StopSound", "visunit", ["direct path stops voice +0x88 and stores -1", "positional path reads list index at SoundInstance+0x34 and removes only when nonnegative"], "Matches direct-voice versus positional-list-index removal distinction."),
R("0x000263b8", "0x80ae4928", "VisUnit::SaveState", "VisUnit_SaveState", "visunit", ["VisUnit vtable slot 10 targets 0x80ae4928", "visual/model/animation records use Write*LE and WriteNarrowStringLE", "shadow and positional flags follow the object records"], "DELTA: little-endian fields and narrow strings replace ARM big-endian/wide serialization; visual record content and order otherwise correspond. Direction unknown.", cls="DELTA", direction="unknown", impact="version-delta"),
R("0x00025eac", "0x80ae4be4", "VisUnit::LoadState", "VisUnit_LoadState", "visunit", ["VisUnit vtable slot 11 targets 0x80ae4be4", "Read*LE and ReadNarrowStringLE restore visual/model/animation state", "GameUnit base load is inlined before the derived records"], "DELTA: little-endian fields and narrow strings replace ARM big-endian/wide input; derived restore order corresponds. Direction unknown.", cls="DELTA", direction="unknown", impact="version-delta"),
R("0x000e5f10", "0x80a6eb90", "PhysicUnit::Ctor", "PhysicUnit_Ctor", "physics", ["VisUnit_Ctor call is followed by PhysicUnit vtable 0x80ae4790 and type=2", "flags +0x90=0xf, friction +0xb0=0x8000, zero velocity/yaw and cleared trace state", "independent duplicate at 0x80a6ecb0 has identical stores and no callers"], "Primary physics constructor used by Things and Creature; duplicate compiled body remains separate."),
R("0x000e64b8", "0x80a6f04c", "PhysicUnit::Update", "PhysicUnit_Update", "physics", ["flags at +0x90 control friction, movement, axis restore, step and direction paths; signed halfword yaw is at +0xac", "vtable+0x50 selects MoveSlide and +0x54 MoveSimple", "Object+0x5c receives light minus 0x4ccc and both collision bound pairs translate by position"], "Matches update order, physics flags, signed yaw, visual-light/shadow, and primary/secondary bounds translation."),
R("0x000e6b78", "0x80a6f578", "PhysicUnit::MoveSlide", "PhysicUnit_MoveSlide", "physics", ["per-axis candidates use localBounds+target and restore original velocity before blocked-axis handling", "remaining fraction is decremented by each hit fraction and loop stops after at most five traces", "slide helper 0x80a42f2c resolves multiplier 0x1028f with `lui 0x1; ori 0x28f`"], "Matches per-axis collision, normalization, five-iteration slide, and remaining-scale behavior.", extra_refs=[".agent_work/a320/units/disasm_80a42f2c.json"]),
R("0x000e74b4", "0x80a70274", "PhysicUnit::MoveSimple", "PhysicUnit_MoveSimple", "physics", ["near-zero helper 0x80a705ec uses 0x28f and optional Y flag 0x200", "unit overlap rejects movement; otherwise one BSP trace fills movementTrace at +0xe4 and position from its end"], "Matches single-trace MoveSimple and unit-overlap rejection."),
R("0x000e75f4", "0x80a704bc", "PhysicUnit::CheckGround", "PhysicUnit_CheckGround", "physics", ["end Y is position Y minus 0x8000", "trace result is copied to groundTrace at +0x11c, distinct from movementTrace at +0xe4"], "Matches downward ground trace and distinct ground/moving result storage."),
R("0x000e6238", "0x80a6edd0", "PhysicUnit::UpdateShadow", "PhysicUnit_UpdateShadow", "physics", ["MIPS trace start is current position at +0x0c with no +0x20000 addition", "end Y is current Y minus 0x140000", "shadow-object direction is negated renderer direction with X/Z halved and full XYZ normalized"], "DELTA: ARM starts at position+0x20000, MIPS starts at the current position; end offset and shadow projection correspond. Direction unknown.", cls="DELTA", direction="unknown", impact="version-delta"),
R("0x000e78a8", "0x80a6ef94", "PhysicUnit::UpdateShadowTransform", "PhysicUnit_UpdateShadowTransform_Inlined", "physics", ["after ShadowMatrix construction, 0x80a6ef94 selects shadow object versus FakeShadow", "object path stores 16 words at Object+0x184; fake path calls 0x80a670e8", "both paths set dirty byte +0x5d=1"], "Inline transform dispatch at 0x80a6ef94 within UpdateShadow; comment-only candidate, with no standalone absence claim.", function_addr="0x80a6edd0"),
R("0x000db5e0", "0x80a75f40", "Things::Ctor", "Things_Ctor", "things", ["PhysicUnit_Ctor call is followed by Things vtable 0x80ae58b8 and type=4", "physics flags +0x90=0x1e0 and destruction/alternate state is cleared"], "Primary Things constructor called by concrete derived thing classes."),
R("0x000db698", "0x80a75fa8", "Things::CtorDuplicate", "Things_CtorDuplicate", "things", ["independent body repeats the same vtable/type/flags/destruction stores", "callers are MyGameUnitMgr_AddThing and LoadUnitState"], "Independent duplicate used by generic thing creation and state loading; kept separate from the primary."),
R("0x000dbc18", "0x80a762f8", "Things::Update", "Things_Update", "things", ["initial placement traces from +0x80000 to -0xc0000", "timer increments as 16 bits and signed `lh` reloads drive duration-6/-4/-2 and removal", "destruction copies object-zero position/axes/model matrix then primary world bounds at +0x100 to collision bounds"], "Matches ground placement, signed-16 destruction timing, alternate transform copy, and collision bounds update."),
R("0x000dbf3c", "0x80a766c4", "Things::StartDestruction", "Things_StartDestruction", "things", ["Things vtable slot 22 targets raw 0x80a766c4", "raw stores destroying=1 at +0x66c, duration halfword at +0x670, and zero timer at +0x672"], "Raw five-instruction body ending at the next defined function 0x80a766d8; instruction-comment candidate only, with no function creation.", raw_len=20),
R("0x000dbf90", "0x80a766d8", "Things::MoveTowards", "Things_MoveTowards", "things", ["squared-distance comparison includes the signed-overflow guard", "arrival snaps to target; otherwise normalized fixed-point step is added to position"], "Matches snap-versus-single-step movement and signed comparison behavior."),
R("0x0003261c", "0x80ae5b34", "Things::SaveState", "Things_SaveState", "things", ["VisUnit_SaveState is followed by alternate model/animation presence and names", "destroying/duration/timer/serialized word use Write*LE including signed16 duration/timer at +0x670/+0x672", "narrow strings replace ARM wide strings"], "DELTA: little-endian fields and narrow strings replace ARM big-endian/wide serialization; alternate/destruction record order corresponds. Direction unknown.", cls="DELTA", direction="unknown", impact="version-delta"),
]

assert len(ROWS) == 50


def native_call(endpoint, params):
    opener = urllib.request.build_opener(urllib.request.ProxyHandler({}))
    url = "http://127.0.0.1:8089/" + endpoint + "?" + urllib.parse.urlencode({"program": PROGRAM, **params})
    with opener.open(url, timeout=120) as response:
        return json.loads(response.read())


def write_json(path, data):
    path.parent.mkdir(parents=True, exist_ok=True)
    path.write_text(json.dumps(data, indent=2, ensure_ascii=False) + "\n")


def cache_disassembly(index, row):
    path = CACHE / f"A2-U-{index:03d}_disasm.json"
    if path.exists():
        return path
    if row["raw_len"]:
        data = native_call("disassemble_bytes", {"start_address": row["mips_addr"], "length": row["raw_len"], "include_instructions": "true", "dry_run": "true"})
        if not data.get("success") or not data.get("dry_run") or data.get("truncated"):
            raise RuntimeError(f"raw disassembly failed for A2-U-{index:03d}: {data}")
    else:
        prior = CACHE / f"disasm_{row['function_addr']}.json"
        if prior.exists():
            shutil.copyfile(prior, path)
            return path
        data = native_call("disassemble_function", {"address": row["mips_addr"]})
        if not data.get("instructions") or not data.get("resolved_function"):
            raise RuntimeError(f"disassembly failed for A2-U-{index:03d}: {data}")
    write_json(path, data)
    return path


def function_cache_index():
    found = {}
    priorities = ["functions_targets_final_001_020.json", "functions_core_091_098.json", "functions_core_081_090.json", "functions_core_061_080.json", "functions_core_041_060.json", "functions_core_021_040.json", "functions_core_001_020.json", "functions_sound_candidates.json"]
    for name in priorities:
        path = CACHE / name
        if not path.exists():
            continue
        data = json.loads(path.read_text())
        for address, function in data.get("functions", {}).items():
            if "error" not in function:
                found.setdefault(address.lower(), (function, path))
    return found


def build_rows(start, stop):
    functions = function_cache_index()
    output = []
    cache_index = []
    for index in range(start, stop + 1):
        row = ROWS[index - 1]
        disasm = cache_disassembly(index, row)
        evidence = [f".agent_work/arm/units/{row['arm_addr'][2:]}.c", f".agent_work/arm/units/{row['arm_addr'][2:]}.asm", str(disasm.relative_to(ROOT))]
        function_path = None
        if not row["raw_len"]:
            key = row["function_addr"].lower()
            if key not in functions:
                raise RuntimeError(f"missing function bundle for A2-U-{index:03d} at {key}")
            function, source = functions[key]
            function_path = CACHE / f"A2-U-{index:03d}_function.json"
            write_json(function_path, {"source_cache": str(source.relative_to(ROOT)), "requested_address": row["mips_addr"], "function": function})
            evidence.append(str(function_path.relative_to(ROOT)))
        evidence.extend(row["extra_refs"])
        evidence.append(".agent_work/a320/units/rtti_vtables_decoded.json")
        item = {
            "id": f"A2-U-{index:03d}",
            "arm_addr": row["arm_addr"],
            "mips_addr": row["mips_addr"],
            "class_method": row["class_method"],
            "proposed_name": row["proposed_name"],
            "subsystem": row["subsystem"],
            "match": {"confidence": "CONFIRMED", "anchors": row["anchors"]},
            "class": row["class"],
            "direction": row["direction"],
            "evidence_refs": evidence,
            "portable_impact": row["portable_impact"],
            "actions_applied": [],
            "status": "proposed",
            "owner": "A2",
            "notes": row["notes"],
        }
        output.append(item)
        cache_index.append({"id": item["id"], "arm_addr": item["arm_addr"], "mips_addr": item["mips_addr"], "disassembly": evidence[2], "function": str(function_path.relative_to(ROOT)) if function_path else None, "raw_instruction_site": bool(row["raw_len"]), "inline_site": "Inlined" in row["proposed_name"]})
    return output, cache_index


def write_jsonl(path, rows):
    path.write_text("".join(json.dumps(row, separators=(",", ":"), ensure_ascii=False) + "\n" for row in rows))


def report(rows, checkpoint):
    classes = Counter(row["class"] for row in rows)
    confidence = Counter(row["match"]["confidence"] for row in rows)
    subsystems = Counter(row["subsystem"] for row in rows)
    inline = sum("Inlined" in row["proposed_name"] for row in rows)
    raw = sum(1 for row in rows if row["mips_addr"] in {"0x80ae15b0", "0x80ae15b8", "0x80a6a400", "0x80a766c4"})
    lines = [
        f"# A2 B05 generic units/physics mapping — checkpoint {checkpoint:03d}",
        "",
        "Program: `/7days_a320.bin` (MIPS:LE:32:default, little-endian). Read-only analysis; `actions_applied=[]`, `status=proposed`, and `owner=A2` on every row. ARM references use corrected native offsets.",
        "",
        f"- Denominator: {len(rows)}/{checkpoint} mapped targets in this checkpoint; full-pass denominator is 50.",
        f"- Confidence: CONFIRMED={confidence.get('CONFIRMED', 0)}, PROBABLE=0, SPECULATIVE=0, UNRESOLVED=0.",
        f"- Classes: SAME={classes.get('SAME', 0)}, DELTA={classes.get('DELTA', 0)}, UNRESOLVED=0.",
        f"- Inline comment-only sites: {inline}; raw instruction-comment sites: {raw}; function creations/native edits: 0.",
        f"- Subsystem coverage: messaging={subsystems.get('messaging', 0)}, gameunit={subsystems.get('gameunit', 0)}, manager={subsystems.get('manager', 0)}, visunit={subsystems.get('visunit', 0)}, physics={subsystems.get('physics', 0)}, things={subsystems.get('things', 0)}.",
        "- Duplicate constructor bodies remain separate: MsgReceiver raw duplicate 0x80a6a414, VisUnit duplicate 0x80a76ff8, PhysicUnit duplicate 0x80a6ecb0, and both manager/Things variants.",
        "",
        "## Confirmed native deltas",
        "",
        "- GameUnit, VisUnit, and Things persistence uses little-endian fields; VisUnit/Things names use narrow strings. ARM uses big-endian/wide records. Direction is unknown.",
        "- VisUnit_SetDepthBias (A2-U-032) and VisUnit_SetLightingEnabled (A2-U-033) iterate three MIPS object slots; ARM processes slots 0 and 1. MIPS stores Object+0x60 and +0x69 respectively.",
        "- PhysicUnit_UpdateShadow (A2-U-043) starts its MIPS trace at the current position, without ARM's +0x20000 start-Y addition; both use end Y minus 0x140000.",
        "",
        "## Coverage and follow-up",
        "",
        "- The 50-row denominator follows A1's `collection_summary.checkpoint-050.json`: messaging through Things_SaveState. Creature, Things_LoadState/SetAnimationByName, and state-template helpers are support evidence, not additional rows.",
        "- Creature support at 0x80a9665c confirms absolute node bounds -0x11999 (`lui 0xfffe; ori 0xe667`) and +0x11999 (`lui 1; ori 0x1999`) before both nearest-node calls. Follow-up: map the five Creature bodies separately.",
        "- State support at 0x80ae99a4 confirms 20 embedded 12-byte states beginning at +0x404, with vtable/enabled/next fields. Follow-up: trace PlayerStateSet_InitializeStates callers and the complete registration order before proposing StateMachine/StateSet rows.",
        "- BSP collision/path queries are follow-up after these 50 generic bodies; full BSP render traversal and concrete Player/Enemy/trigger/Scene policy are excluded.",
        "- No row is ARM-ONLY, MIPS-ONLY, or UNRESOLVED. No absence claim was made for inlined or raw bodies; those sites are instruction-comment candidates only.",
        "- Portable bounds/capacity/null safety behavior is not used as native semantic evidence.",
        "",
        "## Targets",
        "",
        "| ID | ARM | MIPS | Method | Confidence | Class |",
        "|---|---:|---:|---|---|---|",
    ]
    for row in rows:
        lines.append(f"| {row['id']} | `{row['arm_addr']}` | `{row['mips_addr']}` | {row['class_method']} | {row['match']['confidence']} | {row['class']} |")
    lines.extend(["", "Per-target native disassembly and function bundles are under `.agent_work/a320/units/`. `target_cache_index.json` maps every row to its evidence. No `unit_conflicts.jsonl` was needed.", ""])
    return "\n".join(lines)


def main():
    first, first_cache = build_rows(1, 25)
    write_jsonl(OUT / "mips_unit_matches.checkpoint-025.jsonl", first)
    (OUT / "mips_unit_matches.checkpoint-025.md").write_text(report(first, 25))
    write_json(CACHE / "target_cache_index.checkpoint-025.json", first_cache)
    all_rows, all_cache = build_rows(1, 50)
    write_jsonl(OUT / "mips_unit_matches.jsonl", all_rows)
    (OUT / "mips_unit_matches.md").write_text(report(all_rows, 50))
    write_jsonl(OUT / "mips_unit_matches.checkpoint-050.jsonl", all_rows)
    (OUT / "mips_unit_matches.checkpoint-050.md").write_text(report(all_rows, 50))
    write_json(CACHE / "target_cache_index.json", all_cache)
    print(json.dumps({"targets": len(all_rows), "classes": Counter(row["class"] for row in all_rows), "confidence": Counter(row["match"]["confidence"] for row in all_rows), "inline": sum("Inlined" in row["proposed_name"] for row in all_rows), "raw_sites": 4}, default=dict, indent=2))


if __name__ == "__main__":
    main()
