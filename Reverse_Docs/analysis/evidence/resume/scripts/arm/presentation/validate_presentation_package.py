#!/usr/bin/env python3
import hashlib
import json
import re
import urllib.parse
import urllib.request
from collections import Counter
from pathlib import Path

ROOT = Path(__file__).resolve().parent
REPO = ROOT.parent.parent.parent
OUT = ROOT.parent.parent / "outbox" / "A1"
PROGRAM = "/7days.bin"
BASE = "http://127.0.0.1:8089"
EXPECTED_TOKEN = "1797243878478:f9cca9e6:231"
DESCRIPTOR_SHA256 = "b52a223551734f178d9906579f3d788c901548e50b5bfa7de76ab7bdb4324de9"
CORE = [
    "000f2ec4", "000f30e8", "000f3138", "000f3794", "000ca118",
    "00031dc4", "0003193c", "00071c14", "000f2ce0", "000f2dac",
    "000f2e20", "000f2c8c", "000f31bc", "000aeb30", "000aec50",
    "000aec98", "000aeff4", "000af658", "000af940", "000af3e4",
    "000e2710", "000e2680", "000e2928", "000e2950", "00030fdc",
    "000e3064", "000e32f0", "000e3270", "0003173c", "000e3370",
    "000e3414", "000e3448", "000e347c", "000e34d0", "000e3908",
    "000e3830", "000e39ac", "000e39e0", "000e3a80", "000e3ae4",
    "000e3e58", "000e3e8c", "000e3ec0", "000e4824", "00030f98",
    "000e3f00", "00030f30", "000e43f0", "000e4990", "000d4568",
]
FIXED_HASHES = {
    "Engine": "6b0308dd1dfa2733b84cc947eb411011ba736249c3aba9b58e513dceb1152ad3",
    "GameEngine": "9c0a7f74cfbe6a72e0b3528c600717cff7c3577cfc014f07af54feea71157669",
    "Renderer": "42d759e15d45866fca799f11b176c65341fa0af3c412e7f0141533f1f1d4cafe",
    "Raster": "a929a68b85e3a3e19316569e97ae60ef1c96488dbe77c714e3bfb1f826daf0e4",
    "Texture": "fe4b2d5e67a2e655282cd1b179e2481220c52b4fdef5a400d5b219686f5a1315",
}
SHADERS = {
    "BasicShader": ("0015b438", "000aec98"),
    "FogShader": ("0015b420", "000af3e4"),
    "MotionBlurShader": ("0015c540", "000e2950"),
    "GrayShader": ("0015c528", "000e3064"),
    "FadeShader": ("0015c510", "000e34d0"),
    "InkShader": ("0015c4e0", "000e3ae4"),
    "BlindShader": ("0015c4c8", "000e3f00"),
    "TwistShader": ("0015c4b0", "000e43f0"),
}


def read_json(path):
    return json.loads(path.read_text(encoding="utf-8"))


def read_rows(path):
    return [json.loads(line) for line in path.read_text(encoding="utf-8").splitlines()]


def sha256(data):
    return hashlib.sha256(data).hexdigest()


def change_token():
    params = urllib.parse.urlencode({"program": PROGRAM})
    request = urllib.request.Request(f"{BASE}/get_change_token?{params}", headers={"Accept": "application/json"})
    opener = urllib.request.build_opener(urllib.request.ProxyHandler({}))
    with opener.open(request, timeout=30) as response:
        result = json.load(response)
    if not isinstance(result, dict) or "error" in result:
        raise RuntimeError(f"get_change_token failed: {result}")
    return result


def verify_native(native):
    address = native["address"]
    c_text = (ROOT / f"{address}.c").read_text(encoding="utf-8")
    asm_text = (ROOT / f"{address}.asm").read_text(encoding="utf-8")
    assert re.search(r"^// Existing name: (.*)$", c_text, re.MULTILINE).group(1) == native["name"]
    assert re.search(r"^// Exact native signature: (.*)$", c_text, re.MULTILINE).group(1) == native["signature"]
    body = re.search(r"^// Body: 0x([0-9a-f]+)\.\.0x([0-9a-f]+)$", c_text, re.MULTILINE)
    assert body and body.group(1) == native["body_start"] == address
    assert body.group(2) == native["body_end"]
    assert f"# Existing name: {native['name']}" in asm_text
    instructions = [line for line in asm_text.splitlines() if line.startswith("0x")]
    assert len(instructions) == native["instruction_count"]
    assert instructions[0].startswith(f"0x{address}:")
    assert f"# Instruction count: {native['instruction_count']}" in asm_text


def main():
    final_path = OUT / "arm_presentation_claims.jsonl"
    cp25_path = OUT / "arm_presentation_claims.checkpoint-025.jsonl"
    cp50_path = OUT / "arm_presentation_claims.checkpoint-050.jsonl"
    rows = read_rows(final_path)
    rows25 = read_rows(cp25_path)
    rows50 = read_rows(cp50_path)
    schema = read_rows(OUT / "arm_geometry_supplement.jsonl")[0]
    assert len(rows) == 50 and len(rows25) == 25 and len(rows50) == 50
    assert rows50 == rows and rows[:25] == rows25
    assert final_path.read_bytes().startswith(cp25_path.read_bytes())
    assert cp50_path.read_bytes() == final_path.read_bytes()
    assert [row["id"] for row in rows] == [f"A1-V-{index:03d}" for index in range(1, 51)]
    assert all(list(row) == list(schema) for row in rows)
    assert all(
        row["mips_addr"] is None and row["class"] == "UNRESOLVED" and row["direction"] == "n/a"
        and row["status"] == "arm-curated" and row["owner"] == "A1"
        and row["portable_impact"] == "none" and row["actions_applied"] == []
        and row["match"]["confidence"] == "CONFIRMED" and len(row["match"]["anchors"]) >= 2
        for row in rows
    )
    assert rows[24]["arm_addr"] == "0x00030fdc" and rows[24]["proposed_name"] == "GrayShader_Ctor"
    assert rows[25]["arm_addr"] == "0x000e3064" and rows[25]["proposed_name"] == "GrayShader_Render"
    assert rows[49]["arm_addr"] == "0x000d4568" and rows[49]["proposed_name"] == "ScreenBlitter_Ctor"

    summary = read_json(ROOT / "collection_summary.json")
    summary25 = read_json(ROOT / "collection_summary.checkpoint-025.json")
    summary50 = read_json(ROOT / "collection_summary.checkpoint-050.json")
    assert len(summary) == 50 and summary50 == summary
    native_metadata = lambda records: [{key: value for key, value in native.items() if key != "refreshed"} for native in records]
    assert native_metadata(summary[:25]) == native_metadata(summary25)
    assert [native["address"] for native in summary] == CORE
    evidence_count = 0
    for row, native in zip(rows, summary):
        assert row["arm_addr"] == f"0x{native['address']}" and row["proposed_name"] == native["name"]
        match = re.search(
            r"native_signature=(.*?); body_start=0x([0-9a-f]+); body_end=0x([0-9a-f]+); instructions=(\d+);",
            row["notes"],
        )
        assert match, row["id"]
        assert match.group(1) == native["signature"]
        assert match.group(2) == native["body_start"] == native["address"]
        assert match.group(3) == native["body_end"]
        assert int(match.group(4)) == native["instruction_count"]
        for reference in row["evidence_refs"]:
            assert (REPO / reference).is_file(), (row["id"], reference)
            evidence_count += 1
        verify_native(native)

    support = read_json(ROOT / "support_collection_summary.json")
    assert len(support) == 13
    assert len({native["address"] for native in support}) == 13
    for native in support:
        verify_native(native)

    index_path = OUT / "arm_presentation_index.tsv"
    index = index_path.read_text(encoding="utf-8").splitlines()
    assert len(index) == 51 and index[0] == "address\tname\tsignature\tkind/anchors\tcache_path"
    assert all(len(line.split("\t")) == 5 for line in index)
    for line, row, native in zip(index[1:], rows, summary):
        fields = line.split("\t")
        assert fields[0] == row["arm_addr"] and fields[1] == native["name"] and fields[2] == native["signature"]
        assert fields[4] == f".agent_work/arm/presentation/{native['address']}.c;.agent_work/arm/presentation/{native['address']}.asm"
    assert (OUT / "arm_presentation_index.checkpoint-050.tsv").read_bytes() == index_path.read_bytes()
    assert index_path.read_bytes().startswith((OUT / "arm_presentation_index.checkpoint-025.tsv").read_bytes())
    assert len((OUT / "arm_presentation_index.checkpoint-025.tsv").read_text(encoding="utf-8").splitlines()) == 26
    for extension in ("jsonl", "md"):
        assert (OUT / f"arm_presentation_claims.checkpoint-050.{extension}").read_bytes() == (OUT / f"arm_presentation_claims.{extension}").read_bytes()

    descriptor = read_json(ROOT / "descriptor_table_0x0015b9d8.json")
    descriptor_bytes = (ROOT / "descriptor_table_0x0015b9d8.bin").read_bytes()
    assert len(descriptor_bytes) == 208 and sha256(descriptor_bytes) == DESCRIPTOR_SHA256
    assert descriptor["sha256"] == DESCRIPTOR_SHA256 and descriptor["raw_hex"] == descriptor_bytes.hex()
    assert descriptor["descriptor_count"] == 26 and descriptor["unique_target_count"] == 26
    assert len(descriptor["descriptors"]) == 26
    assert all(item["auxiliary"] == "0x00000000" for item in descriptor["descriptors"])
    assert descriptor["descriptors"][24]["table_offset"] == "0xc0"
    assert descriptor["descriptors"][24]["target"] == "0x000d32c8"
    expected_support_targets = [
        "ScreenBlitter_UnscaledCopy", "ScreenBlitter_UnscaledAdd", "ScreenBlitter_UnscaledSubtract",
        "ScreenBlitter_UnscaledBlend75Dst25Src", "ScreenBlitter_UnscaledBlend50",
        "ScreenBlitter_UnscaledBlend25Dst75Src",
    ]
    assert [item["target_name"] for item in descriptor["descriptors"][:6]] == expected_support_targets
    for index_value in list(range(6)) + [24, 25]:
        item = descriptor["descriptors"][index_value]
        native = next(native for native in support if native.get("descriptor") == index_value)
        assert native["address"] == item["target"][2:] and native["name"] == item["target_name"]
    dispatch = read_json(ROOT / "blitter_dispatch.json")
    assert dispatch["select_mode_call"] == "0x000d4c30" and dispatch["indirect_blx"] == "0x000d4ca4"
    assert dispatch["target_offset"] == "0x12c" and dispatch["auxiliary_offset"] == "0x130"
    assert any("0x000d4c30: bl 0x000d53c0" in line for line in dispatch["call_window"])
    assert any("0x000d4ca4: blx r3" in line for line in dispatch["call_window"])

    fixed = read_json(ROOT / "rtti_vtable_memory.json")
    fixed_actual_hashes = {}
    for name, expected_hash in FIXED_HASHES.items():
        table = fixed[name]
        raw = (ROOT / f"vtable_{name}.bin").read_bytes()
        digest = sha256(raw)
        assert digest == expected_hash == table["sha256"]
        assert table["raw_hex"] == raw.hex() and table["byte_length"] == len(raw)
        fixed_actual_hashes[name] = digest
    engine_words = [int(word, 16) for word in fixed["Engine"]["words"]]
    game_words = [int(word, 16) for word in fixed["GameEngine"]["words"]]
    assert engine_words[0x3c // 4] == 0x000f2c30 and game_words[0x3c // 4] == 0x00070ab0
    assert engine_words[0x1c // 4] == game_words[0x1c // 4] == 0x000f2dac
    assert engine_words[0x20 // 4] == game_words[0x20 // 4] == 0x000f2e20
    assert 0x000f30e8 not in engine_words + game_words and 0x000f3138 not in engine_words + game_words
    assert [int(word, 16) for word in fixed["Renderer"]["words"][2:5]] == [0x000b0cac, 0x000b0e8c, 0x000b59e8]
    assert [int(word, 16) for word in fixed["Raster"]["words"][2:5]] == [0x000c9dd0, 0x000c9f74, 0x000cf1bc]
    assert [int(word, 16) for word in fixed["Texture"]["words"][2:5]] == [0x000d7dc8, 0x000d7ee0, 0x0000f574]

    shaders = read_json(ROOT / "shader_vtable_slots.json")
    assert set(shaders) == set(SHADERS)
    shader_hashes = {}
    for name, (pointer, render) in SHADERS.items():
        table = shaders[name]
        assert table["vtable_pointer"] == f"0x{pointer}" and table["render_target"] == f"0x{render}"
        assert table["render_slot_offset"] == "0x08" and table["slots"][2]["target"] == f"0x{render}"
        raw = (ROOT / f"vtable_{name}.bin").read_bytes()
        assert len(raw) == 12 and raw.hex() == table["raw_hex"]
        digest = sha256(raw)
        assert digest == table["sha256"]
        shader_hashes[name] = digest

    requests = (OUT / "presentation_requests.md").read_text(encoding="utf-8")
    markdown = (OUT / "arm_presentation_claims.md").read_text(encoding="utf-8")
    assert "DOC-WRONG-001" in requests and "DOC-WRONG-001" in markdown
    assert "0x0015d7b0+0x3c" in requests and "0x00141888+0x3c" in requests
    assert "0x000f2c30" in requests and "0x00070ab0" in requests
    assert "## Unresolved boundaries requiring external evidence" in requests
    for row in rows:
        assert row["id"] in requests and row["id"] in markdown
        assert row["proposed_name"] in requests and row["proposed_name"] in markdown
    for native in support:
        assert f"0x{native['address']}" in requests and native["name"] in requests

    initial = read_json(ROOT / "initial_change_token.json")
    assert initial["token"] == EXPECTED_TOKEN and initial["unsaved_changes"] is False
    final = change_token()
    (ROOT / "final_change_token.json").write_text(json.dumps(final, indent=2) + "\n", encoding="utf-8")
    assert final["token"] == EXPECTED_TOKEN == initial["token"]
    assert final["unsaved_changes"] is False

    artifact_paths = [
        "arm_presentation_claims.jsonl", "arm_presentation_claims.md", "arm_presentation_index.tsv",
        "arm_presentation_claims.checkpoint-025.jsonl", "arm_presentation_claims.checkpoint-025.md",
        "arm_presentation_index.checkpoint-025.tsv", "arm_presentation_claims.checkpoint-050.jsonl",
        "arm_presentation_claims.checkpoint-050.md", "arm_presentation_index.checkpoint-050.tsv",
        "presentation_requests.md",
    ]
    result = {
        "status": "PASSED",
        "program": PROGRAM,
        "language": "ARM:LE:32:v5t LE",
        "corrected_native_offsets": True,
        "rows": len(rows),
        "confidence": dict(Counter(row["match"]["confidence"] for row in rows)),
        "support_bodies": len(support),
        "shared_schema_keys": list(schema),
        "checkpoints": {
            "025": "exact first 25 JSONL/TSV rows; ends A1-V-025 GrayShader_Ctor 0x00030fdc",
            "050": "exact final JSONL/Markdown/TSV copies",
        },
        "native_bodies_verified": len(summary) + len(support),
        "evidence_refs_checked": evidence_count,
        "descriptor": {
            "address": "0x0015b9d8", "count": 26, "bytes": 208, "sha256": DESCRIPTOR_SHA256,
            "all_auxiliary_zero": True, "secondary_at_0xc0": "0x000d32c8",
        },
        "fixed_vtable_sha256": fixed_actual_hashes,
        "shader_vtable_sha256": shader_hashes,
        "shader_render_slots_verified": len(shader_hashes),
        "drawfps_slot": {
            "candidate": "DOC-WRONG-001", "native_offset": "0x3c", "documented_offset": "0x44",
            "engine_target": "0x000f2c30", "gameengine_target": "0x00070ab0",
        },
        "native_edits": 0,
        "initial_token": initial["token"],
        "final_token": final["token"],
        "unsaved_changes": final["unsaved_changes"],
        "unresolved_boundaries": [
            "external division by zero", "allocation/runtime failure", "indeterminate constructor first use",
            "malformed dimensions/rectangles/pointers", "external stack/unwind outcomes",
        ],
        "artifact_sha256": {name: sha256((OUT / name).read_bytes()) for name in artifact_paths},
    }
    (ROOT / "validation.json").write_text(json.dumps(result, indent=2) + "\n", encoding="utf-8")
    print(json.dumps({
        "status": result["status"], "rows": result["rows"], "confidence": result["confidence"],
        "support_bodies": result["support_bodies"], "native_bodies_verified": result["native_bodies_verified"],
        "evidence_refs_checked": evidence_count, "descriptor_sha256": DESCRIPTOR_SHA256,
        "fixed_vtables": len(fixed_actual_hashes), "shader_vtables": len(shader_hashes),
        "native_edits": 0, "final_token": final["token"], "unsaved_changes": final["unsaved_changes"],
    }, indent=2))
    print("PRESENTATION CHECKPOINT 050 AND FINAL VALIDATION PASSED")


if __name__ == "__main__":
    main()
