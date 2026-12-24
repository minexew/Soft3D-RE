#!/usr/bin/env python3
import hashlib
import json
import re
from collections import Counter
from pathlib import Path

ROOT = Path(__file__).resolve().parent
REPO = ROOT.parent.parent.parent
OUT = ROOT.parent.parent / "outbox" / "A1"

rows = [json.loads(line) for line in (OUT / "arm_raster_claims.jsonl").read_text().splitlines()]
rows25 = [json.loads(line) for line in (OUT / "arm_raster_claims.checkpoint-025.jsonl").read_text().splitlines()]
rows50 = [json.loads(line) for line in (OUT / "arm_raster_claims.checkpoint-050.jsonl").read_text().splitlines()]
schema = [json.loads(line) for line in (OUT / "arm_geometry_supplement.jsonl").read_text().splitlines()][0]
assert len(rows) == 50 and len(rows25) == 25 and rows50 == rows and rows[:25] == rows25
assert [row["id"] for row in rows] == [f"A1-RAS-{index:03d}" for index in range(1, 51)]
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
index = (OUT / "arm_raster_index.tsv").read_text().splitlines()
assert len(index) == 51 and all(len(line.split("\t")) == 5 for line in index)
assert len((OUT / "arm_raster_index.checkpoint-025.tsv").read_text().splitlines()) == 26
assert (OUT / "arm_raster_index.checkpoint-050.tsv").read_text() == (OUT / "arm_raster_index.tsv").read_text()
table = json.loads((ROOT / "descriptor_table_0x0015b650.json").read_text())
raw = (ROOT / "descriptor_table_0x0015b650.bin").read_bytes()
assert len(raw) == 800
assert hashlib.sha256(raw).hexdigest() == "004d54fc35112703e470b8f0b39059219ff358469195f4e84a78de97881021c8"
assert table["raw_hex"] == raw.hex() and table["raw_data"] == list(raw)
assert len(table["descriptors"]) == 100 and table["unique_target_count"] == 96
assert all(descriptor["auxiliary"] == "0x00000000" for descriptor in table["descriptors"])
expected = {
    2: "0x000b5d98", 4: "0x000b5d98", 27: "0x000ba10c", 29: "0x000ba10c",
    52: "0x000beb58", 54: "0x000beb58", 77: "0x000c36f4", 79: "0x000c36f4",
    5: "0x000b60c8", 80: "0x000c3b24", 85: "0x000c4a18",
    10: "0x000b6f2c", 14: "0x000b7b34",
}
for slot, target in expected.items():
    assert table["descriptors"][slot]["target"] == target
rtti = json.loads((ROOT / "rtti_vtable_slots.json").read_text())
for name, target in (("Lensflare", "0x000ee7f8"), ("FakeShadow", "0x000f1328"), ("BillboardGroup", "0x001127c8")):
    item = next(class_item for class_item in rtti["classes"] if class_item["class"] == name)
    assert item["resolved_slots"][2]["target"] == target and item["resolved_slots"][2]["slot"] == 2
print(json.dumps({
    "rows": len(rows),
    "confidence": dict(Counter(row["match"]["confidence"] for row in rows)),
    "checkpoints": "25 exact prefix; 50 exact final copy",
    "evidence_refs_checked": sum(len(row["evidence_refs"]) for row in rows),
    "descriptor_slots": 100,
    "unique_descriptor_targets": 96,
    "representative_selector_bodies": 9,
    "remaining_selector_slots": 91,
    "rtti_classes": len(rtti["classes"]),
}, indent=2))
print("CHECKPOINT 050 AND FINAL VALIDATION PASSED")
