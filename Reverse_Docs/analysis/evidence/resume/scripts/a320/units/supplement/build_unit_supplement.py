#!/usr/bin/env python3
import json
import shutil
import urllib.parse
import urllib.request
from collections import Counter
from pathlib import Path

ROOT = Path(__file__).resolve().parents[4]
CACHE = ROOT / ".agent_work/a320/units/supplement"
OUT = ROOT / ".agent_work/outbox/A2"
PROGRAM = "/7days_a320.bin"


def R(arm, mips, method, proposed, subsystem, anchors, notes, cls="SAME", direction="n/a", impact="none", function_addr=None, raw_len=0, raw_source=None, extra_refs=None, confidence="CONFIRMED"):
    return {
        "arm_addr": arm, "mips_addr": mips, "class_method": method, "proposed_name": proposed,
        "subsystem": subsystem, "class": cls, "direction": direction, "portable_impact": impact,
        "anchors": anchors, "notes": notes, "function_addr": function_addr or mips,
        "raw_len": raw_len, "raw_source": raw_source, "extra_refs": extra_refs or [], "confidence": confidence,
    }


ROWS = [
R("0x0003276c", "0x80ae5c2c", "Things::LoadState", "Things_LoadState", "things", ["VisUnit_LoadState is followed by alternate model/animation presence and names", "destroying/duration/timer/serialized word use Read*LE including signed16 at +0x670/+0x672", "narrow strings replace ARM wide strings"], "DELTA: little-endian fields and narrow strings replace ARM big-endian/wide input; alternate/destruction record order corresponds. Direction unknown.", cls="DELTA", direction="unknown", impact="version-delta"),
R("0x000dbac0", "0x80a761f4", "Things::SetAnimationByName", "Things_SetAnimationByName", "things", ["ResManager_GetResource result is applied through virtual animation/playback calls", "null/missing resources still reach animation application and return zero"], "Matches ARM's null-tolerant animation helper and zero return, with narrow resource names normalized at the interface."),
R("0x00076698", "0x80a96260", "Creature::Ctor", "Creature_Ctor", "creature", ["PhysicUnit_Ctor precedes Creature vtable 0x80ae7128 and type=6", "navigation speed +0x6b4=0x8000 and path/hearing state are cleared", "independent duplicate at 0x80a9632c has no callers"], "Matches primary Creature construction and independent uncalled duplicate layout."),
R("0x00076c94", "0x80a9665c", "Creature::NavigateTo", "Creature_NavigateTo", "creature", ["start query at 0x80a96bcc passes original Y-shrunk bounds at sp+0x30", "target query at 0x80a96be4 passes the copy at sp+0x98 with absolute -0x11999/+0x11999 X/Z bounds", "later next-node trace at 0x80a96e70 again uses sp+0x30"], "Matches A1's start/target distinction and the remaining navigation structure: direct/retry movement, visible nearest nodes, path-pair selection and branch-specific normalization. The earlier both-absolute inference is rejected.", extra_refs=[".agent_work/a320/units/supplement/navigation_start_query.json", ".agent_work/a320/units/supplement/navigation_target_query.json", ".agent_work/a320/units/supplement/navigation_next_trace.json"]),
R("0x00076aec", "0x80a964e8", "Creature::HearSound", "Creature_HearSound", "creature", ["distance/range branch clears matching stale sound id or position", "negative id uses position dedupe while nonnegative id uses sound-id dedupe", "heard position +0x6e0 and sound id +0x6ec are updated only for a new event"], "Matches position-based and id-based hearing/dedup behavior, including out-of-range stale-state clearing."),
R("0x00077a18", "0x80a97360", "Creature::IsWithinRadius", "Creature_IsWithinRadius", "creature", ["distance is computed from center-position", "comparison uses param_2[3] at center+0x0c and ignores the third argument"], "Matches ARM's unusual adjacent-word threshold. Embedded-player versus stack-local caller outcomes remain UNVERIFIED; no fixed radius is inferred."),
R("0x00077818", "0x80a97168", "Creature::SnapToGround", "Creature_SnapToGround", "creature", ["end Y is position Y minus 0xa0000", "movementTrace at +0xe4 controls end position and previousPosition at +0x94 is refreshed"], "Matches ground snap, movement-trace storage, and previous-position update."),
R("0x0003e884", "0x80ac7a14", "StateMachine<Player>::Reset", "StateMachine_Player_Reset_Inlined", "state-machine", ["current state at machine+0x04 is checked before ExitChain", "GetInitialState is obtained through the set vtable and assigned at +0x04", "EnterChain at 0x80ae86e4 enters the new chain"], "Inline Reset at 0x80ac7a14 within Player_LoadState: exit old chain, obtain initial state, enter new chain. Comment-only candidate with no standalone absence claim.", function_addr="0x80ac781c"),
R("0x0003e93c", "0x80ae86e4", "StateMachine<Player>::EnterChain", "StateMachine_Player_EnterChain", "state-machine", ["next pointer at state+0x08 recurses before the current state's virtual Enter", "machine current at +0x04 is assigned after child entry"], "Matches child/next-first enter order and current-state assignment."),
R("0x0003e900", "0x80ac7a18", "StateMachine<Player>::Exit", "StateMachine_Player_Exit_Inlined", "state-machine", ["current state at machine+0x04 is checked for null", "nonnull current invokes virtual Exit at +0x04 then ExitChain at 0x80ae8738"], "Inline public Exit at 0x80ac7a18: no initial-state acquisition follows, distinguishing it from the adjacent Reset sequence. Comment-only candidate with no standalone absence claim.", function_addr="0x80ac781c"),
R("0x0003e9ac", "0x80ae878c", "StateMachine<Player>::Update", "StateMachine_Player_Update", "state-machine", ["FindTransition runs before ExitChain/EnterChain", "pending state at +0x0c is deleted and cleared after the transition"], "Matches transition polling, old-chain exit, new-chain enter, and pending deletion order."),
R("0x0003eac4", "0x80ae8868", "StateMachine<Player>::FindTransition", "StateMachine_Player_FindTransition", "state-machine", ["child at state+0x08 is searched recursively first", "current state's virtual Update at +0x08 runs only when the child returns null"], "Matches first-nonnull child-first transition polling."),
R("0x0003ea30", "0x80ae8738", "StateMachine<Player>::ExitChain", "StateMachine_Player_ExitChain", "state-machine", ["virtual Exit at +0x04 runs before following next at +0x08", "recursive exit continues down the remaining chain"], "Matches outer-first exit order."),
R("0x0003e730", None, "StateMachine<Player>::Ctor", "StateMachine_Player_Ctor", "state-machine", ["ARM installs the vtable, clears current/previous/pending, and stores StateSet at +0x10", "MIPS StateMachine vtable 0x80ae89a8 and destructors are identified, but no constructor body or complete inline initialization has been verified"], "UNRESOLVED: exact constructor identity remains unproven. Next step: inspect Player_Ctor's +0x6f0 vtable/current/pending/StateSet stores and correlate them with the StateSet argument. Existing candidates are destructors/getters and do not prove construction. No absence claim.", cls="UNRESOLVED", direction="n/a", impact="none", confidence="SPECULATIVE", extra_refs=[".agent_work/a320/units/supplement/disasm_80a99dd0.json", ".agent_work/a320/units/supplement/state_rtti_neighborhood.json", ".agent_work/a320/units/supplement/vtable_StateMachine.json"]),
R("0x00032194", "0x80ae8d28", "PlayerStateSet::RegisterState", "PlayerStateSet_RegisterState", "player-state-set", ["raw `sll a1,a1,2; addu a1,a1,a0; sw a2,0x4(a1)`", "registration pointer is stored at this+index*4+4 without ownership transfer"], "Matches raw registration at 0x80ae8d28; State_Player_Enable is performed separately by InitializeStates. Instruction-comment candidate only.", raw_len=16),
R("0x00031058", "0x80ae99a4", "PlayerStateSet::Ctor", "PlayerStateSet_Ctor", "player-state-set", ["top-level vtable is followed by 20 embedded 12-byte state initializations at +0x404 through +0x4f0", "each state has enabled=0 at +4 and next=0 at +8"], "Matches construction of 256 registration pointers followed by 20 embedded states and the 0x4f4-byte layout."),
R("0x00032c24", "0x80ac8400", "PlayerStateSet::GetInitialState", "PlayerStateSet_GetInitialState", "player-state-set", ["raw `jr ra` with `lw v0,0x4(a0)` in the delay slot", "returns registration slot zero"], "Matches initial-state access at object+0x04. Raw body; instruction-comment candidate only.", raw_len=8),
R("0x00032c50", "0x80ac8408", "PlayerStateSet::InitializeStates", "PlayerStateSet_InitializeStates", "player-state-set", ["clears exactly 0x400 bytes for 256 registration pointers", "20 virtual registrations use indices 0..19 and states at +0x404 with 12-byte stride", "each state is enabled at +4 after registration"], "Matches registration count/order/layout, independently of concrete state behavior.", extra_refs=[".agent_work/arm/units/state_initialize_support.json", ".agent_work/arm/units/state_register_duplicate_support.json"]),
R("0x00011378", "0x80a528dc", "Bsp::Trace", "Bsp_Trace", "bsp", ["swept path projects local bounds, applies 0x50000 non-axis margin, and clips brushes once per trace", "parallel case uses near=0x10000/far=0 and recurses with corrected near/far fractions", "equal-endpoint path at 0x80a526e0 classifies start+bounds.minimum and sets all three solid flags for a solid leaf"], "Matches public trace semantics through point and swept bodies at 0x80a526e0 and 0x80a528dc, including hit-anything startSolid, allSolid fraction zero, plane-normal 0x51e endpoint bias, and 48-byte result layout.", extra_refs=[".agent_work/a320/units/supplement/disasm_80a526e0.json", ".agent_work/a320/units/supplement/disasm_80a53d1c.json", ".agent_work/a320/units/supplement/disasm_80a534dc.json", ".agent_work/a320/units/supplement/functions_trace_leaves.json"]),
R("0x00106dd8", "0x80a51600", "Bsp::FindNearestPathNode", "Bsp_FindNearestPathNode", "bsp", ["nearest nonnegative squared distance below the current best wins", "startSolid==0 is required and 0xffff is the null node result"], "Matches nearest visible path-node selection and 0xffff sentinel; caller-supplied bounds are preserved."),
R("0x001070c8", "0x80a518f8", "Bsp::FindLeaf", "Bsp_FindLeaf", "bsp", ["plane distance>0 selects child slot 7 and other values select slot 8", "negative child decoding stops directly at the referenced leaf"], "Matches child0-when-positive/child1-otherwise traversal and direct -n leaf decoding."),
]

assert len(ROWS) == 21


def native_call(endpoint, params):
    opener = urllib.request.build_opener(urllib.request.ProxyHandler({}))
    url = "http://127.0.0.1:8089/" + endpoint + "?" + urllib.parse.urlencode({"program": PROGRAM, **params})
    with opener.open(url, timeout=120) as response:
        return json.loads(response.read())


def write_json(path, data):
    path.parent.mkdir(parents=True, exist_ok=True)
    path.write_text(json.dumps(data, indent=2, ensure_ascii=False) + "\n")


def cache_disassembly(index, row):
    if row["mips_addr"] is None:
        return CACHE / "disasm_80a99dd0.json"
    path = CACHE / f"A2-US-{index:03d}_disasm.json"
    if path.exists():
        return path
    if row["raw_source"]:
        shutil.copyfile(ROOT / ".agent_work/a320/units" / row["raw_source"], path)
        return path
    if row["raw_len"]:
        data = native_call("disassemble_bytes", {"start_address": row["mips_addr"], "length": row["raw_len"], "include_instructions": "true", "dry_run": "true"})
        if not data.get("success") or not data.get("dry_run") or data.get("truncated"):
            raise RuntimeError(f"raw disassembly failed for A2-US-{index:03d}: {data}")
    else:
        prior = CACHE / f"disasm_{row['function_addr']}.json"
        if prior.exists():
            shutil.copyfile(prior, path)
            return path
        data = native_call("disassemble_function", {"address": row["mips_addr"]})
        if not data.get("instructions") or not data.get("resolved_function"):
            raise RuntimeError(f"disassembly failed for A2-US-{index:03d}: {data}")
    write_json(path, data)
    return path


def function_cache_index():
    found = {}
    priorities = ["functions_state_helpers.json", "functions_state_actuals.json", "functions_remaining.json", "functions_second.json", "functions_initial.json", "functions_bsp_candidates.json", "functions_player_state_callers.json", "functions_state_candidates.json", "functions_trace_leaves.json", "../functions_targets_final_001_020.json", "../functions_state_support.json", "../functions_core_091_098.json", "../functions_core_021_040.json", "../functions_core_001_020.json"]
    for name in priorities:
        path = CACHE / name
        if not path.exists():
            continue
        data = json.loads(path.read_text())
        for address, function in data.get("functions", {}).items():
            if "error" not in function:
                found.setdefault(address.lower(), (function, path))
    return found


def build_rows():
    functions = function_cache_index()
    output = []
    cache_index = []
    for index, row in enumerate(ROWS, 1):
        disasm = cache_disassembly(index, row)
        if row["subsystem"] == "bsp":
            arm_evidence = [f".agent_work/a320/units/supplement/arm/{row['arm_addr']}.asm.json", ".agent_work/a320/units/supplement/arm/functions_bsp.json"]
        else:
            arm_evidence = [f".agent_work/arm/units/{row['arm_addr'][2:]}.c", f".agent_work/arm/units/{row['arm_addr'][2:]}.asm"]
        evidence = arm_evidence + [str(disasm.relative_to(ROOT))]
        function_path = None
        if not row["raw_len"] and row["mips_addr"]:
            key = row["function_addr"].lower()
            if key not in functions:
                raise RuntimeError(f"missing function bundle for A2-US-{index:03d} at {key}")
            function, source = functions[key]
            function_path = CACHE / f"A2-US-{index:03d}_function.json"
            write_json(function_path, {"source_cache": str(source.relative_to(ROOT)), "requested_address": row["mips_addr"], "function": function})
            evidence.append(str(function_path.relative_to(ROOT)))
        evidence.extend(row["extra_refs"])
        evidence = list(dict.fromkeys(evidence))
        item = {
            "id": f"A2-US-{index:03d}", "arm_addr": row["arm_addr"], "mips_addr": row["mips_addr"],
            "class_method": row["class_method"], "proposed_name": row["proposed_name"],
            "subsystem": row["subsystem"], "match": {"confidence": row["confidence"], "anchors": row["anchors"]},
            "class": row["class"], "direction": row["direction"], "evidence_refs": evidence,
            "portable_impact": row["portable_impact"], "actions_applied": [], "status": "proposed",
            "owner": "A2", "notes": row["notes"],
        }
        output.append(item)
        cache_index.append({"id": item["id"], "arm_addr": item["arm_addr"], "mips_addr": item["mips_addr"], "disassembly": evidence[len(arm_evidence)], "function": str(function_path.relative_to(ROOT)) if function_path else None, "raw_instruction_site": bool(row["raw_len"]), "inline_site": "Inlined" in row["proposed_name"]})
    return output, cache_index


def main():
    rows, cache_index = build_rows()
    (OUT / "mips_unit_supplement.jsonl").write_text("".join(json.dumps(row, separators=(",", ":"), ensure_ascii=False) + "\n" for row in rows))
    classes = Counter(row["class"] for row in rows)
    confidence = Counter(row["match"]["confidence"] for row in rows)
    lines = [
        "# A2 generic-unit supplemental mapping", "",
        "Program: `/7days_a320.bin` (MIPS:LE:32:default, little-endian). Read-only analysis; `actions_applied=[]`, `status=proposed`, and `owner=A2` on every row. Core B05 and B06 targets are not repeated.", "",
        f"- Denominator: {len(rows)} supplemental targets.",
        f"- Confidence: CONFIRMED={confidence.get('CONFIRMED', 0)}, SPECULATIVE={confidence.get('SPECULATIVE', 0)}, UNRESOLVED rows={classes.get('UNRESOLVED', 0)}.",
        f"- Classes: SAME={classes.get('SAME', 0)}, DELTA={classes.get('DELTA', 0)}, UNRESOLVED={classes.get('UNRESOLVED', 0)}.",
        "- Inline comment-only sites: 2 (Reset and public Exit); raw instruction-comment sites: 2 (PlayerStateSet GetInitialState and RegisterState).",
        "- Coverage: Things=2, Creature=5, StateMachine=7, PlayerStateSet=4, BSP=3.", "",
        "## Navigation adjudication", "",
        "A1's start/target distinction is correct. `0x80a96bcc` passes `sp+0x30`, the original Y-shrunk path bounds, to `Bsp_FindNearestPathNode`. `0x80a96be4` passes `sp+0x98`, whose X/Z fields were overwritten with absolute `-0x11999` and `+0x11999`. The later next-node trace at `0x80a96e70` again uses `sp+0x30`. Absolute bounds therefore apply only to the target-node query, not to the start-node query or later traces. The earlier both-absolute inference is rejected.", "",
        "Evidence: `navigation_start_query.json`, `navigation_target_query.json`, and `navigation_next_trace.json` under `.agent_work/a320/units/supplement/`, backed by full `disasm_80a9665c.json`.", "",
        "## State and layout verification", "",
        "- EnterChain is child/next-first; ExitChain is outer-first. FindTransition returns the first nonnull child result before evaluating the current state. Update exits the old chain, enters the new chain, then deletes pending state.",
        "- Reset at `0x80ac7a14` exits the old chain, obtains the initial state, and enters it. Public Exit at `0x80ac7a18` only checks current and invokes ExitChain, distinguishing it from the adjacent reset sequence.",
        "- PlayerStateSet clears 256 registration pointers, then registers exactly 20 embedded states in slots 0..19. States start at +0x404 with 12-byte stride, enabled at +4 and next at +8. RegisterState itself only stores the pointer; InitializeStates enables each state separately.",
        "- StateMachine_Player_Ctor remains UNRESOLVED. Next step: inspect Player_Ctor's +0x6f0 vtable/current/pending/StateSet stores and correlate them with the StateSet argument. Existing destructor/getter candidates do not establish construction, and no absence claim is made.", "",
        "## BSP verification", "",
        "- Bsp_Trace is mapped as a point/swept body pair. Equal endpoints classify start+bounds.minimum and set all three solid flags for a solid leaf. Swept traces retain corrected near/far fractions, 0x50000 non-axis margin, brush-once clipping, hit-anything startSolid, and plane-normal 0x51e endpoint bias.",
        "- Bsp_FindNearestPathNode preserves caller bounds and startSolid==0 filtering with 0xffff as the null node. Bsp_FindLeaf uses child0 for positive plane distance and child1 otherwise, with direct -n leaf decoding.", "",
        "## Targets", "",
        "| ID | ARM | MIPS | Method | Confidence | Class |",
        "|---|---:|---:|---|---|---|",
    ]
    for row in rows:
        lines.append(f"| {row['id']} | `{row['arm_addr']}` | `{row['mips_addr']}` | {row['class_method']} | {row['match']['confidence']} | {row['class']} |")
    lines.extend(["", "Per-target native disassembly and function bundles are under `.agent_work/a320/units/supplement/`. No conflicts file was needed.", ""])
    (OUT / "mips_unit_supplement.md").write_text("\n".join(lines))
    write_json(CACHE / "target_cache_index.json", cache_index)
    print(json.dumps({"targets": len(rows), "classes": classes, "confidence": confidence}, default=dict, indent=2))


if __name__ == "__main__":
    main()
