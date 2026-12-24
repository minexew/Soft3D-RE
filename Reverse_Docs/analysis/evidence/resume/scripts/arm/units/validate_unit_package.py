#!/usr/bin/env python3
import json
import re
from collections import Counter
from pathlib import Path

ROOT = Path(__file__).resolve().parent
REPO = ROOT.parent.parent.parent
OUT = ROOT.parent.parent / "outbox" / "A1"

rows = [json.loads(line) for line in (OUT / "arm_unit_claims.jsonl").read_text().splitlines()]
rows25 = [json.loads(line) for line in (OUT / "arm_unit_claims.checkpoint-025.jsonl").read_text().splitlines()]
rows50 = [json.loads(line) for line in (OUT / "arm_unit_claims.checkpoint-050.jsonl").read_text().splitlines()]
schema = [json.loads(line) for line in (OUT / "arm_geometry_supplement.jsonl").read_text().splitlines()][0]
assert len(rows) == 50 and len(rows25) == 25 and rows50 == rows and rows[:25] == rows25
assert [row["id"] for row in rows] == [f"A1-U-{index:03d}" for index in range(1, 51)]
assert all(list(row) == list(schema) for row in rows)
assert all(
    row["mips_addr"] is None and row["class"] == "UNRESOLVED" and row["direction"] == "n/a"
    and row["status"] == "arm-curated" and row["owner"] == "A1" and row["actions_applied"] == []
    for row in rows
)
summary = json.loads((ROOT / "collection_summary.json").read_text())
assert len(summary) == 50
for row, native in zip(rows, summary):
    assert row["arm_addr"] == f"0x{native['address']}" and row["proposed_name"] == native["name"]
    signature = re.search(r"native_signature=(.*?); body_end=", row["notes"]).group(1)
    assert signature == native["signature"]
    assert f"body_end=0x{native['body_end']}" in row["notes"]
    assert f"instructions={native['instruction_count']}" in row["notes"]
    for reference in row["evidence_refs"]:
        assert (REPO / reference).is_file(), (row["id"], reference)
index = (OUT / "arm_unit_index.tsv").read_text().splitlines()
assert len(index) == 51 and all(len(line.split("\t")) == 5 for line in index)
assert len((OUT / "arm_unit_index.checkpoint-025.tsv").read_text().splitlines()) == 26
assert (OUT / "arm_unit_index.checkpoint-050.tsv").read_text() == (OUT / "arm_unit_index.tsv").read_text()
layouts = json.loads((ROOT / "native_struct_layouts.json").read_text())
expected_sizes = {
    "MsgReceiver": 0xf8, "GameUnit": 0x54, "VisUnit": 0x90, "PhysicUnit": 0x668,
    "Things": 0x684, "Creature": 0x6f0, "GameUnitManager": 0x194,
    "PlayerStateSet": 0x4f4, "StateMachine_Player": 0x14,
}
for name, size in expected_sizes.items():
    assert layouts[name]["size"] == size, (name, layouts[name]["size"], size)
vtables = json.loads((ROOT / "rtti_vtable_slots.json").read_text())["classes"]
expected_slots = {
    "MsgReceiverInterface": 4, "MsgReceiver": 4, "GameUnit": 12, "GameUnitManager": 9,
    "VisUnit": 19, "PhysicUnit": 22, "Things": 23, "Creature": 28,
    "PlayerStateSet": 3, "StateMachine_Player": 2,
}
for name, count in expected_slots.items():
    assert len(vtables[name]["slots"]) == count, (name, len(vtables[name]["slots"]), count)
assert vtables["PhysicUnit"]["slots"][20]["target"] == "0x000e6b78"
assert vtables["PhysicUnit"]["slots"][21]["target"] == "0x000e74b4"
assert vtables["PlayerStateSet"]["slots"][0]["target"] == "0x00032c24"
assert vtables["PlayerStateSet"]["slots"][1]["target"] == "0x00032c50"
assert vtables["PlayerStateSet"]["slots"][2]["target"] == "0x00032194"
support = json.loads((ROOT / "support_collection_summary.json").read_text())
assert len(support) == 17
assert support[2]["name"] == "Creature_Ctor" and support[3]["name"] == "Creature_NavigateTo"
assert support[7]["name"] == "StateMachine_Player_Reset"
print(json.dumps({
    "rows": len(rows),
    "confidence": dict(Counter(row["match"]["confidence"] for row in rows)),
    "checkpoints": "25 exact prefix; 50 exact final copy",
    "evidence_refs_checked": sum(len(row["evidence_refs"]) for row in rows),
    "native_layouts_verified": len(expected_sizes),
    "vtable_classes_verified": len(expected_slots),
    "support_bodies": len(support),
}, indent=2))
print("UNIT CHECKPOINT 050 AND FINAL VALIDATION PASSED")
