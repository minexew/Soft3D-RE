#!/usr/bin/env python3
import hashlib
import json
import re
import textwrap
import urllib.parse
import urllib.request
from collections import Counter
from pathlib import Path

ROOT = Path(__file__).resolve().parent
REPO = ROOT.parent.parent.parent
OUT = ROOT.parent.parent / "outbox" / "A1"
EXPECTED = [
    "000d49c8", "000d4cb0", "000d53c0", "000d48f8", "000cff90", "000d0138",
    "000d0314", "000d04f0", "000d06cc", "000d08a8", "000d32c8", "000d3500", "000c80bc",
]
SLOTS = {"000cff90": 0, "000d0138": 1, "000d0314": 2, "000d04f0": 3,
         "000d06cc": 4, "000d08a8": 5, "000d32c8": 24, "000d3500": 25}
TOKEN = "1797243878478:f9cca9e6:231"
DESCRIPTOR_HASH = "b52a223551734f178d9906579f3d788c901548e50b5bfa7de76ab7bdb4324de9"


def read_json(path):
    return json.loads(path.read_text(encoding="utf-8"))


def verify_native(native, root=ROOT):
    address = native["address"]
    c_text = (root / f"{address}.c").read_text(encoding="utf-8")
    asm_text = (root / f"{address}.asm").read_text(encoding="utf-8")
    assert re.search(r"^// Existing name: (.*)$", c_text, re.MULTILINE).group(1) == native["name"]
    assert re.search(r"^// Exact native signature: (.*)$", c_text, re.MULTILINE).group(1) == native["signature"]
    body = re.search(r"^// Body: 0x([0-9a-f]+)\.\.0x([0-9a-f]+)$", c_text, re.MULTILINE)
    assert body and body.group(1) == address == native["body_start"]
    assert body.group(2) == native["body_end"]
    instructions = [line for line in asm_text.splitlines() if line.startswith("0x")]
    assert len(instructions) == native["instruction_count"]
    assert instructions[0].startswith(f"0x{address}:")
    assert f"# Existing name: {native['name']}" in asm_text


def change_token():
    query = urllib.parse.urlencode({"program": "/7days.bin"})
    request = urllib.request.Request(f"http://127.0.0.1:8089/get_change_token?{query}", headers={"Accept": "application/json"})
    opener = urllib.request.build_opener(urllib.request.ProxyHandler({}))
    with opener.open(request, timeout=30) as response:
        result = json.load(response)
    assert isinstance(result, dict) and "error" not in result, result
    return result


def main():
    rows = [json.loads(line) for line in (OUT / "arm_blitter_claims.jsonl").read_text(encoding="utf-8").splitlines()]
    schema = json.loads((OUT / "arm_geometry_supplement.jsonl").read_text(encoding="utf-8").splitlines()[0])
    summary = read_json(ROOT / "support_collection_summary.json")
    assert len(rows) == len(summary) == 13
    assert [row["id"] for row in rows] == [f"A1-B-{index:03d}" for index in range(1, 14)]
    assert [native["address"] for native in summary] == EXPECTED
    assert all(list(row) == list(schema) for row in rows)
    assert all(
        row["mips_addr"] is None and row["class"] == "UNRESOLVED" and row["direction"] == "n/a"
        and row["status"] == "arm-curated" and row["owner"] == "A1" and row["portable_impact"] == "none"
        and row["actions_applied"] == [] and row["match"]["confidence"] == "CONFIRMED"
        and len(row["match"]["anchors"]) >= 2 for row in rows
    )
    evidence_count = 0
    for row, native in zip(rows, summary):
        address = native["address"]
        assert row["arm_addr"] == f"0x{address}" and row["proposed_name"] == native["name"]
        match = re.search(
            r"native_signature=(.*?); body_start=0x([0-9a-f]+); body_end=0x([0-9a-f]+); instructions=(\d+); descriptor_slot=(.*?); callers=(.*?); callees=(.*?)\.",
            row["notes"],
        )
        assert match, row["id"]
        assert match.group(1) == native["signature"]
        assert match.group(2) == address == native["body_start"] and match.group(3) == native["body_end"]
        assert int(match.group(4)) == native["instruction_count"]
        if address in SLOTS:
            assert match.group(5) == str(SLOTS[address])
        else:
            assert match.group(5).startswith("n/a") or match.group(5).startswith("selector:")
        callers = ", ".join(f"{item['name']}(0x{item['address']})" for item in native["callers"]) or "none direct"
        callees = ", ".join(f"{item['name']}(0x{item['address']})" for item in native["callees"]) or "none"
        assert match.group(6) == callers and match.group(7) == callees
        for reference in row["evidence_refs"]:
            assert (REPO / reference).is_file(), (row["id"], reference)
            evidence_count += 1
        verify_native(native)

    arithmetic = read_json(ROOT / "arithmetic_support_summary.json")
    assert [native["address"] for native in arithmetic] == ["000d3ea4", "000d4044", "000c7d38", "000c7f18"]
    for native in arithmetic:
        verify_native(native)
    blend50 = (REPO / ".agent_work/arm/raster/000c7e44.asm").read_text(encoding="utf-8")
    assert "# Function: ScreenBlitter_Blend50Rgb565; instruction count 53" in blend50
    assert len([line for line in blend50.splitlines() if line.startswith("0x")]) == 53

    index = (OUT / "arm_blitter_index.tsv").read_text(encoding="utf-8").splitlines()
    assert len(index) == 14 and index[0] == "address\tname\tsignature\tkind/anchors\tcache_path"
    assert all(len(line.split("\t")) == 5 for line in index)
    for line, row, native in zip(index[1:], rows, summary):
        fields = line.split("\t")
        assert fields[0] == row["arm_addr"] and fields[1] == native["name"] and fields[2] == native["signature"]
        assert fields[3].startswith("descriptor=")
        assert fields[4] == f".agent_work/arm/presentation/{native['address']}.c;.agent_work/arm/presentation/{native['address']}.asm"

    descriptor = read_json(ROOT / "descriptor_table_0x0015b9d8.json")
    raw = (ROOT / "descriptor_table_0x0015b9d8.bin").read_bytes()
    assert len(raw) == 208 and hashlib.sha256(raw).hexdigest() == DESCRIPTOR_HASH
    assert descriptor["raw_hex"] == raw.hex() and descriptor["sha256"] == DESCRIPTOR_HASH
    assert descriptor["descriptor_count"] == descriptor["unique_target_count"] == 26
    assert len(descriptor["descriptors"]) == 26
    for item in descriptor["descriptors"]:
        assert item["auxiliary"] == "0x00000000"
        assert item["table_offset"] == f"0x{item['descriptor'] * 8:02x}"
    for address, slot in SLOTS.items():
        item = descriptor["descriptors"][slot]
        native = summary[EXPECTED.index(address)]
        assert item["target"] == f"0x{address}" and item["target_name"] == native["name"]
        assert item["target_signature"] == native["signature"] and item["target_body_end"] == f"0x{native['body_end']}"

    markdown = (OUT / "arm_blitter_claims.md").read_text(encoding="utf-8")
    requests = (OUT / "blitter_requests.md").read_text(encoding="utf-8")
    for text in (markdown, requests):
        assert DESCRIPTOR_HASH in text
        for chunk in textwrap.wrap(raw.hex(), 104):
            assert chunk in text
        for item in descriptor["descriptors"]:
            expected = f"| {item['descriptor']} | {item['table_offset']} | {item['target']} | 0x00000000 | `{item['target_name']}` — `{item['target_signature']}` |"
            assert expected in text, item["descriptor"]
        for row in rows:
            assert row["id"] in text and row["proposed_name"] in text

    clear = (ROOT / "000d48f8.asm").read_text(encoding="utf-8")
    for instruction in (
        "0x000d4968: sub r3,r3,#0x4", "0x000d4984: sub r3,r3,#0x1",
        "0x000d499c: ldrh r3,[r11,#-0x1c]", "0x000d49a0: str r3,[r2,#0x0]",
        "0x000d49b4: sub r3,r3,#0x4",
    ):
        assert instruction in clear
    assert "For every positive count" in rows[3]["notes"] and "leaving pixel 0 unchanged" in rows[3]["notes"]
    assert "Zero/negative counts" in rows[3]["notes"] and "UNVERIFIED" in rows[3]["notes"]

    select = (ROOT / "000d53c0.asm").read_text(encoding="utf-8")
    unscaled = (ROOT / "000d49c8.asm").read_text(encoding="utf-8")
    scaled = (ROOT / "000d4cb0.asm").read_text(encoding="utf-8")
    assert "add r12,r3,#0x12c" in select and "stmia r12,{r0,r1}" in select
    assert "0x000d4c30: bl 0x000d53c0" in unscaled and "0x000d4ca4: blx r3" in unscaled
    assert "0x000d513c: bl 0x000d53c0" in scaled and "0x000d51b0: blx r3" in scaled
    for text in (unscaled, scaled):
        assert "#0x12c" in text and "#0x130" in text
    assert "(scaled?12:0)+mode+6*transparent" in rows[2]["notes"]

    secondary = (ROOT / "000d3500.asm").read_text(encoding="utf-8")
    fixed_compare = secondary.index("0x000d35bc: ldr r3,[r11,#-0x2c]")
    transparent_compare = secondary.index("0x000d35c0: cmp r2,r3")
    sampled_load = secondary.index("0x000d35dc: ldrb r3,[r3,#0x0]")
    palette_call = secondary.index("0x000d35e8: bl 0x000d3e1c")
    assert fixed_compare < transparent_compare < sampled_load < palette_call
    assert "0x000d35b8: ldrb r2,[r3,#0x19]" in secondary
    assert "0x000d35ac: mov r3,r3, asr #0x10" in secondary
    assert "0x000d36cc: bl 0x000c80bc" in secondary
    assert "It does not compare the sampled palette index" in rows[11]["notes"]

    add = (ROOT / "000d3ea4.asm").read_text(encoding="utf-8")
    subtract = (ROOT / "000d4044.asm").read_text(encoding="utf-8")
    blend75 = (ROOT / "000c7d38.asm").read_text(encoding="utf-8")
    blend25 = (ROOT / "000c7f18.asm").read_text(encoding="utf-8")
    assert all(value in add for value in ("cmp r3,#0x1f", "cmp r3,#0x7e0", "cmp r3,#0xf800"))
    assert all(value in subtract for value in ("bic r3,r3,#0x1f", "bic r3,r3,#0x7e0", "bic r3,r3,#0xfc00"))
    for text in (blend75, blend50):
        assert "bic r3,r3,#0x820" in text and "bic r3,r3,#0x1" in text
    for text in (blend75, blend25):
        assert "bic r3,r3,#0x1840" in text and "bic r3,r3,#0x23" in text
    alpha = (ROOT / "000c80bc.asm").read_text(encoding="utf-8")
    assert "0x000c80e0: cmp r3,#0x1" in alpha and "0x000c80f0: cmp r3,#0x1e" in alpha
    assert "0x000c825c: mul r3,r2,r3" in alpha

    initial = read_json(ROOT / "initial_change_token.json")
    final = change_token()
    (ROOT / "blitter_final_change_token.json").write_text(json.dumps(final, indent=2) + "\n", encoding="utf-8")
    assert initial["token"] == final["token"] == TOKEN
    assert initial["unsaved_changes"] is False and final["unsaved_changes"] is False

    artifact_names = ["arm_blitter_claims.jsonl", "arm_blitter_claims.md", "arm_blitter_index.tsv", "blitter_requests.md"]
    result = {
        "status": "PASSED", "program": "/7days.bin", "rows": len(rows),
        "confidence": dict(Counter(row["match"]["confidence"] for row in rows)),
        "support_targets": len(summary), "targeted_arithmetic_evidence": 5,
        "native_c_asm_pairs_verified": len(summary) + len(arithmetic),
        "existing_blend50_asm_verified": True, "evidence_refs_checked": evidence_count,
        "shared_schema_keys": list(schema),
        "descriptor": {"address": "0x0015b9d8", "slots": 26, "bytes": 208,
                       "sha256": DESCRIPTOR_HASH, "full_slot_map_verified": True, "all_auxiliary_zero": True},
        "special_checks": ["Clear positive-count pixel 0 preservation", "active target +0x12c/auxiliary +0x130 and BLX",
                           "scaled-secondary fixed-X comparison before sampled palette index"],
        "native_edits": 0, "initial_token": initial["token"], "final_token": final["token"],
        "unsaved_changes": final["unsaved_changes"],
        "unresolved_boundaries": ["zero/negative dimensions and counts", "zero scale divisors",
                                  "malformed rectangles/memory", "invalid pointers and external runtime outcomes"],
        "artifact_sha256": {name: hashlib.sha256((OUT / name).read_bytes()).hexdigest() for name in artifact_names},
    }
    (ROOT / "blitter_validation.json").write_text(json.dumps(result, indent=2) + "\n", encoding="utf-8")
    print(json.dumps({
        "status": result["status"], "rows": result["rows"], "confidence": result["confidence"],
        "descriptor_slots": 26, "targeted_arithmetic_evidence": result["targeted_arithmetic_evidence"],
        "native_c_asm_pairs_verified": result["native_c_asm_pairs_verified"],
        "evidence_refs_checked": evidence_count, "native_edits": 0,
        "final_token": final["token"], "unsaved_changes": final["unsaved_changes"],
    }, indent=2))
    print("BLITTER PACKAGE VALIDATION PASSED")


if __name__ == "__main__":
    main()
