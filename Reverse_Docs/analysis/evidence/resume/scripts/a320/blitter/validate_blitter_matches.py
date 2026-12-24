#!/usr/bin/env python3
import hashlib
import json
import struct
from collections import Counter
from pathlib import Path

ROOT = Path(__file__).resolve().parents[3]
CACHE = ROOT / ".agent_work/a320/blitter"
OUT = ROOT / ".agent_work/outbox/A2"
SCHEMA = ["id", "arm_addr", "mips_addr", "class_method", "proposed_name", "subsystem", "match", "class", "direction", "evidence_refs", "portable_impact", "actions_applied", "status", "owner", "notes"]
EXPECTED_MIPS = [
    "0x80a0cff8", "0x80a0d1d0", "0x80ae1efc", "0x80a0cf98", "0x80a0d870",
    "0x80a0d914", "0x80a0da10", "0x80a0db0c", "0x80a0dbe4", "0x80a0dcb0",
    "0x80a0f0bc", "0x80a0f230", "0x80a0f2d4",
]
EXPECTED_NAMES = [
    "ScreenBlitter_BlitUnscaled", "ScreenBlitter_BlitScaled", "ScreenBlitter_SelectMode",
    "ScreenBlitter_Clear", "ScreenBlitter_UnscaledCopy", "ScreenBlitter_UnscaledAdd",
    "ScreenBlitter_UnscaledSubtract", "ScreenBlitter_UnscaledBlend75Dst25Src",
    "ScreenBlitter_UnscaledBlend50", "ScreenBlitter_UnscaledBlend25Dst75Src",
    "ScreenBlitter_UnscaledSecondary", "ScreenBlitter_ScaledSecondary",
    "ScreenBlitter_BlendSecondaryAlpha_Inlined",
]
RAW_LENGTHS = {"A2-B-005": 164, "A2-B-008": 216, "A2-B-009": 204, "A2-B-010": 216}


def load(path):
    return json.loads(path.read_text())


def normalized(instruction):
    if "instruction" in instruction:
        text = instruction["instruction"]
    else:
        text = instruction["mnemonic"] + " " + instruction.get("operands", "")
    return text.replace(" ", "").lstrip("_")


def instruction_map(data):
    return {i["address"]: normalized(i) for i in data["instructions"]}


def main():
    rows = [json.loads(line) for line in (OUT / "mips_blitter_matches.jsonl").read_text().splitlines() if line.strip()]
    assert len(rows) == 13
    assert [r["id"] for r in rows] == [f"A2-B-{i:03d}" for i in range(1, 14)]
    assert [r["mips_addr"] for r in rows] == EXPECTED_MIPS
    assert [r["proposed_name"] for r in rows] == EXPECTED_NAMES
    assert all(list(r) == SCHEMA and len(r) == 15 for r in rows)
    assert all(r["owner"] == "A2" and r["status"] == "proposed" and r["actions_applied"] == [] for r in rows)
    assert Counter(r["match"]["confidence"] for r in rows) == Counter({"CONFIRMED": 13})
    assert Counter(r["class"] for r in rows) == Counter({"SAME": 12, "REWRITE": 1})
    assert rows[1]["class"] == "REWRITE" and rows[1]["direction"] == "unknown" and rows[1]["portable_impact"] == "version-delta"
    assert all(r["direction"] == "n/a" and r["portable_impact"] == "none" for i, r in enumerate(rows) if i != 1)
    assert all("ARM-ONLY" not in json.dumps(r) and "MIPS-ONLY" not in json.dumps(r) for r in rows)
    for i, row in enumerate(rows):
        assert f"source=XBB-{523 + i:03d}/A1-B-{i + 1:03d}" in row["notes"]
    evidence_count = 0
    for row in rows:
        refs = row["evidence_refs"]
        assert refs and len(refs) == len(set(refs)), row["id"]
        for ref in refs:
            assert (ROOT / ref).is_file(), (row["id"], ref)
            evidence_count += 1

    index = load(CACHE / "target_cache_index.json")
    assert len(index) == 13 and [e["id"] for e in index] == [r["id"] for r in rows]
    assert [e["source_xbb"] for e in index] == [f"XBB-{i}" for i in range(523, 536)]
    raw = [e for e in index if e["raw_instruction_site"]]
    inline = [e for e in index if e["inline_site"]]
    functions = [e for e in index if e["function"]]
    assert {e["id"] for e in raw} == set(RAW_LENGTHS)
    assert len(inline) == 1 and inline[0]["id"] == "A2-B-013"
    assert len(functions) == 9
    by_id = {r["id"]: r for r in rows}
    resolved = []
    for entry in functions:
        row = by_id[entry["id"]]
        disasm = load(ROOT / entry["disassembly"])
        bundle = load(ROOT / entry["function"])
        function = bundle["function"]
        assert disasm["program"] == "7days_a320.bin" and disasm["instructions"]
        assert disasm["count"] == len(disasm["instructions"]) == function["size"] // 4
        assert len(function["disassembly"]) == len(disasm["instructions"])
        assert "truncation" not in function
        assert bundle["requested_address"] == row["mips_addr"]
        assert bundle["inline_site"] == entry["inline_site"]
        assert function["language_id"] == "MIPS:LE:32:default"
        assert function["address"].lower() == disasm["resolved_function"]["address"].lower()
        target = int(row["mips_addr"], 16)
        start, end = int(function["body_start"], 16), int(function["body_end"], 16)
        assert start <= target <= end, entry["id"]
        if entry["inline_site"]:
            assert function["address"] == "80a0f230" and disasm["inline_site"]["comment_only"] is True
            assert "Comment-only" in row["notes"]
        else:
            assert target == int(function["address"], 16)
        resolved.append(function["address"])
    assert len(resolved) == 9 and len(set(resolved)) == 8
    for entry in raw:
        row = by_id[entry["id"]]
        disasm = load(ROOT / entry["disassembly"])
        length = RAW_LENGTHS[entry["id"]]
        assert disasm["success"] is True and disasm["dry_run"] is True and disasm["truncated"] is False
        assert disasm["program"] == "7days_a320.bin"
        assert disasm["start_address"] == row["mips_addr"][2:]
        assert disasm["bytes_disassembled"] == length
        assert disasm["instructions_total"] == len(disasm["instructions"]) == length // 4
        assert all(i["length"] == 4 for i in disasm["instructions"])
        assert "instruction-comment candidate" in row["notes"]

    descriptor = load(CACHE / "descriptor_table_decoded.json")
    raw_descriptor = load(CACHE / "descriptor_table_80aeb230.json")
    descriptor_bytes = bytes(raw_descriptor["data"])
    assert len(descriptor_bytes) == descriptor["byte_length"] == 208
    assert descriptor["descriptor_count"] == len(descriptor["descriptors"]) == 26
    assert descriptor["all_auxiliary_words_zero"] is True
    assert hashlib.sha256(descriptor_bytes).hexdigest() == descriptor["sha256"] == "b0bec97ffffe0ac48f1b56527186e5b86b0e94fbbb7b0f1ad60647e29d741285"
    expected_targets = [0x80a0d870, 0x80a0d914, 0x80a0da10, 0x80a0db0c, 0x80a0dbe4, 0x80a0dcb0, 0x80a0dd88, 0x80a0de40, 0x80a0df54, 0x80a0e068, 0x80a0e158, 0x80a0e23c, 0x80a0e32c, 0x80a0e414, 0x80a0e554, 0x80a0e694, 0x80a0e7b0, 0x80a0e8c0, 0x80a0e9dc, 0x80a0eacc, 0x80a0ec14, 0x80a0ed5c, 0x80a0ee80, 0x80a0ef98, 0x80a0f0bc, 0x80a0f230]
    for slot, entry in enumerate(descriptor["descriptors"]):
        target, auxiliary = struct.unpack_from("<II", descriptor_bytes, slot * 8)
        assert target == expected_targets[slot] == int(entry["target"], 16)
        assert auxiliary == 0 and entry["auxiliary"] == "0x00000000"
        assert entry["table_offset"] == f"0x{slot * 8:02x}"
    selector_choices = []
    for scaled in (0, 1):
        for transparent in (0, 1):
            for mode in range(6):
                slot = (12 if scaled else 0) + mode + 6 * transparent
                selector_choices.append(slot)
                assert 0x5c + 8 * slot == (0xbc if scaled else 0x5c) + 8 * (mode + 6 * transparent)
        secondary_slot = 25 if scaled else 24
        assert secondary_slot in (24, 25)
        selector_choices.append(secondary_slot)
    assert sorted(selector_choices) == list(range(26))

    disasm = {e["id"]: load(ROOT / e["disassembly"]) for e in index}
    maps = {ident: instruction_map(data) for ident, data in disasm.items()}
    clear = maps["A2-B-004"]
    assert clear["80a0cfc0"] == "mulv1,v1,v0"
    assert clear["80a0cfc4"] == "slla1,v1,0x2"
    assert clear["80a0cfd0"] == "addiuv1,v1,-0x1"
    assert clear["80a0cfd4"] == "beqv1,zero,0x80a0cff0"
    assert clear["80a0cfd8"] == "addiua1,a1,-0x4"
    assert clear["80a0cfdc"] == "andiv0,a2,0xffff"
    assert clear["80a0cfe0"] == "swv0,0x0(a1)"
    assert clear["80a0cfe8"] == "bnev1,zero,0x80a0cfe0"
    assert clear["80a0cfec"] == "addiua1,a1,-0x4"
    for count in range(1, 33):
        counter = count - 1
        pointer = count - 1
        writes = []
        if counter != 0:
            while True:
                writes.append(pointer)
                counter -= 1
                pointer -= 1
                if counter == 0:
                    break
        assert writes == list(range(count - 1, 0, -1))
        assert 0 not in writes

    select = maps["A2-B-003"]
    assert select["80ae1efc"] == "lbuv0,0x18(a0)"
    assert select["80ae1f00"] == "sltuv1,zero,v0"
    assert select["80ae1f18"] == "lwv0,0x124(a0)" and select["80ae1f1c"] == "swv0,0x12c(a0)"
    assert select["80ae1f28"] == "lwv0,0x11c(a0)" and select["80ae1f2c"] == "swv0,0x12c(a0)"
    assert select["80ae1f88"] == "lwv1,0x4(v0)" and select["80ae1f8c"] == "swv1,0x12c(a0)"
    assert select["80ae1f34"] == "jrra" and select["80ae1f38"] == "swv0,0x130(a0)"
    assert select["80ae1f64"] == "addiuv0,v0,0xb8" and select["80ae1f84"] == "addiuv0,v0,0x58"

    key = maps["A2-B-012"]
    assert key["80a0f274"] == "sraa2,t2,0x10"
    assert key["80a0f278"] == "lbuv0,0x19(a3)"
    assert key["80a0f27c"] == "beqa2,v0,0x80a0f36c"
    assert key["80a0f290"] == "lbuv0,0x0(v0)"
    assert key["80a0f2a0"] == "lhuv0,0x0(v0)"
    assert 0x80a0f274 < 0x80a0f278 < 0x80a0f27c < 0x80a0f290 < 0x80a0f2a0
    assert key["80a0f2b8"] == "orv0,v0,v1" and key["80a0f2bc"] == "swv0,0x0(a0)"
    assert key["80a0f2d0"] == "lbut0,0x0(v0)" and key["80a0f2d4"] == "sltiuv0,t0,0x2"
    unscaled = maps["A2-B-011"]
    assert unscaled["80a0f0fc"] == "lbuv0,0x0(t0)"
    assert unscaled["80a0f10c"] == "lhuv0,0x0(v0)"
    assert unscaled["80a0f11c"] == "lbua2,0x0(v0)"
    assert unscaled["80a0f120"] == "sltiuv0,a2,0x2"
    assert unscaled["80a0f140"] == "orv0,v0,v1" and unscaled["80a0f144"] == "swv0,0x0(a0)"

    helper = maps["A2-B-013"]
    assert helper["80a0f2d4"] == "sltiuv0,t0,0x2"
    assert helper["80a0f2d8"] == "bnev0,zero,0x80a0f36c"
    assert helper["80a0f2dc"] == "sltiuv0,t0,0x1f"
    assert helper["80a0f2e0"] == "bnev0,zero,0x80a0f2f0"
    assert helper["80a0f2e4"] == "lhuv0,0x0(sp)"
    assert helper["80a0f2ec"] == "shv0,0x0(a1)"
    assert helper["80a0f338"] == "sllv0,a2,0x5"
    assert helper["80a0f33c"] == "subua0,a0,a2"
    assert helper["80a0f340"] == "mulv1,a0,t0"
    assert helper["80a0f344"] == "addua2,v1,v0"
    assert helper["80a0f368"] == "shv1,0x0(a1)"
    assert unscaled["80a0f150"] == "sltiuv0,a2,0x1f"
    assert unscaled["80a0f164"] == "shv0,0x0(a1)" and unscaled["80a0f1e0"] == "shv1,0x0(a1)"

    def arm_pack(value):
        value &= 0xffffffff
        return (((value & 0x7c000000) >> 15) | ((value & 0x1f8000) >> 10) | ((value & 0x3e0) >> 5)) & 0xffff

    def mips_pack(value):
        value &= 0xffffffff
        return (((value >> 15) & 0xf800) | ((value >> 10) & 0x7e0) | ((value & 0x3e0) >> 5)) & 0xffff

    for value in (0, 1, 0x12345678, 0x7fffffff, 0x80000000, 0xffffffff, 0x7c1f83e0):
        assert arm_pack(value) == mips_pack(value)

    copy = maps["A2-B-005"]
    assert copy["80a0d8d8"] == "bnea2,t1,0x80a0d8a4" and copy["80a0d8dc"] == "swv0,0x0(a0)"
    blend75 = maps["A2-B-008"]
    assert blend75["80a0db80"] == "andiv1,v0,0xf7de" and blend75["80a0db88"] == "andiv0,v0,0xe79c"
    assert blend75["80a0db98"] == "andiv0,v0,0xe79c" and blend75["80a0dbac"] == "shv1,0x0(a1)"
    blend50 = maps["A2-B-009"]
    assert blend50["80a0dc58"] == "andiv1,v1,0xf7de" and blend50["80a0dc64"] == "andiv0,v0,0xf7de"
    assert blend50["80a0dc78"] == "shv1,0x0(a1)"
    blend25 = maps["A2-B-010"]
    assert blend25["80a0dd24"] == "andiv1,v1,0xe79c" and blend25["80a0dd30"] == "andiv0,a0,0xf7de"
    assert blend25["80a0dd3c"] == "andia0,a0,0xe79c" and blend25["80a0dd50"] == "shv1,0x0(a1)"
    arithmetic = load(CACHE / "functions_arithmetic.json")["functions"]
    add = instruction_map({"instructions": arithmetic["0x80ae1f98"]["disassembly"]})
    subtract = instruction_map({"instructions": arithmetic["0x80ae2010"]["disassembly"]})
    assert add["80ae200c"] == "sha2,0x0(a0)"
    assert subtract["80ae208c"] == "shv1,0x0(a0)"
    assert add["80ae1fb0"] == "lia2,0x1f" and add["80ae1fd4"] == "liv0,0x7e0" and add["80ae1ff4"] == "oriv0,zero,0xf800"

    unscaled_setup = maps["A2-B-001"]
    assert unscaled_setup["80a0d074"] == "subuv0,v0,a1" and unscaled_setup["80a0d0c4"] == "subuv0,v0,a2"
    assert unscaled_setup["80a0d110"] == "swv0,0x20(s0)"
    assert unscaled_setup["80a0d154"] == "swv0,0x28(s0)" and unscaled_setup["80a0d16c"] == "swv0,0x24(s0)"
    assert unscaled_setup["80a0d170"] == "jal0x80ae1efc" and unscaled_setup["80a0d174"] == "cleara1"
    assert unscaled_setup["80a0d1b8"] == "jalrv0" and unscaled_setup["80a0d1bc"] == "addua0,s0,a0"
    scaled_setup = maps["A2-B-002"]
    for address, target in (("80a0d294", "jal0x80adbbc0"), ("80a0d30c", "jal0x80adbbc0")):
        assert scaled_setup[address] == target
    assert scaled_setup["80a0d2b4"] == "swv0,0x4c(s2)" and scaled_setup["80a0d32c"] == "swv0,0x50(s2)"
    assert scaled_setup["80a0d330"] == "lwa0,0x8(s3)"
    assert scaled_setup["80a0d3d8"] == "lwa0,0x0(s3)"
    assert scaled_setup["80a0d47c"] == "lwa0,0xc(s3)"
    assert scaled_setup["80a0d524"] == "lwa0,0x4(s3)"
    assert scaled_setup["80a0d3cc"] == "swv0,0x18(sp)" and scaled_setup["80a0d474"] == "swv0,0x10(sp)"
    assert scaled_setup["80a0d518"] == "swv0,0x1c(sp)" and scaled_setup["80a0d5c0"] == "swv0,0x14(sp)"
    assert scaled_setup["80a0d688"] == "jal0x80ae1efc" and scaled_setup["80a0d68c"] == "lia1,0x1"
    assert scaled_setup["80a0d6d0"] == "jalrv0"
    opcodes = [(i["mnemonic"].lstrip("_") if "mnemonic" in i else i["instruction"].lstrip("_").split(" ", 1)[0]) for data in disasm.values() for i in data["instructions"]]
    joined = "\n".join(normalized(i) for data in disasm.values() for i in data["instructions"])
    assert "mult" in joined and "madd" in joined and "mflo" in joined
    assert not {"lwl", "lwr", "swl", "swr", "bal"}.intersection(opcodes)
    constants = bytes(load(CACHE / "scale_float_constants.json")["data"])
    assert struct.unpack("<ff", constants) == (2.0 ** -16, 2.0 ** 16)

    md = (OUT / "mips_blitter_matches.md").read_text()
    assert all(md.count(f"| A2-B-{i:03d} |") == 1 for i in range(1, 14))
    assert all(f"| {slot} | `0x{slot * 8:02x}` |" in md for slot in range(26))
    assert "CONFIRMED=13" in md and "SAME=12, REWRITE=1" in md and "UNRESOLVED=0" in md
    assert "0x80a0f274..0x80a0f27c" in md and "Pixel 0 is unchanged" in md
    metadata = load(CACHE / "metadata.json")
    assert metadata["language"] == "MIPS:LE:32:default" and metadata["endian"] == "little"
    result = {
        "status": "PASSED", "rows": len(rows), "schema_fields": 15,
        "classes": dict(Counter(r["class"] for r in rows)),
        "confidence": dict(Counter(r["match"]["confidence"] for r in rows)),
        "evidence_refs_checked": evidence_count, "descriptor_count": 26,
        "selector_choices_checked": len(selector_choices), "clear_positive_counts_checked": 32,
        "resolved_function_bundles": len(functions), "unique_resolved_functions": len(set(resolved)),
        "raw_dry_run_bodies": len(raw), "inline_comment_only_sites": len(inline),
        "required_semantic_checks": {
            "clear_pixel_zero_preserved_for_positive_counts": True,
            "select_mode_target_and_auxiliary_stores": True,
            "scaled_secondary_fixed_x_comparison_precedes_palette_sample": True,
            "exact_store_widths": True,
            "scaled_ratio_rewrite_and_clipping_order": True,
            "secondary_alpha_thresholds_and_interpolation": True,
        },
        "unresolved_rows": 0, "conflicts_file_needed": False,
    }
    (CACHE / "local_validation.json").write_text(json.dumps(result, indent=2) + "\n")
    print(json.dumps(result, indent=2))


if __name__ == "__main__":
    main()
