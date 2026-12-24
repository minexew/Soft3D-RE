#!/usr/bin/env python3
import json
import urllib.parse
import urllib.request
from pathlib import Path

ROOT = Path(__file__).resolve().parents[2]
OUT = ROOT / ".agent_work/outbox/A2"
WORK = ROOT / ".agent_work/a320/transfer_final"
PROGRAM = "/7days_a320.bin"
BATCHES = {
    1: ("T01_B03_parts1_2.jsonl", 48, 46, 25, 25, 21, 1, 0, 2),
    2: ("T02_B03_part3_divide_part4.jsonl", 24, 24, 17, 17, 7, 2, 0, 0),
    3: ("T03_ABS_B04_part1.jsonl", 37, 37, 27, 27, 10, 1, 0, 0),
    4: ("T04_B04_part2_B05_part1.jsonl", 50, 50, 33, 33, 17, 11, 0, 0),
    5: ("T05_B05_part2_B06_part1.jsonl", 50, 50, 39, 39, 11, 4, 0, 0),
    6: ("T06_B06_part2_SDT.jsonl", 34, 34, 26, 26, 8, 2, 0, 0),
}
KINDS = ("plate", "pre", "eol", "post", "repeatable")


def norm(value):
    return value.lower().removeprefix("0x")


def call(endpoint, output, **params):
    params = {"program": PROGRAM, **params}
    url = "http://127.0.0.1:8089/" + endpoint + "?" + urllib.parse.urlencode(params)
    opener = urllib.request.build_opener(urllib.request.ProxyHandler({}))
    with opener.open(url, timeout=120) as response:
        raw = response.read()
    output.parent.mkdir(parents=True, exist_ok=True)
    output.write_bytes(raw + (b"" if raw.endswith(b"\n") else b"\n"))
    return json.loads(raw)


def main():
    global_approved_names = {}
    for batch, (manifest_name, *_rest) in BATCHES.items():
        report = json.loads((OUT / f"mips_T{batch:02d}_writeback.json").read_text())
        manifest = [json.loads(line) for line in (OUT / manifest_name).read_text().splitlines() if line.strip()]
        for row in manifest:
            pre = report["targets"][row["id"]]["preflight"]
            if pre["comment_kind"] == "plate" and pre["status"] != "SKIP_REVIEW":
                entry = norm(pre["entry_point"])
                previous = global_approved_names.setdefault(entry, row["proposed_name"])
                assert previous == row["proposed_name"], (entry, previous, row["proposed_name"])

    summaries = {}
    total_entries = total_applied = total_renames = total_plates = total_inline = total_raw = total_already = total_skipped = 0
    for batch, (manifest_name, entries, applied, renames, plates, inline, raw, already, skipped) in BATCHES.items():
        report_path = OUT / f"mips_T{batch:02d}_writeback.json"
        report = json.loads(report_path.read_text())
        assert report["status"] == "SAVED"
        assert report["entries"] == entries
        assert report["applied_targets"] == applied
        assert report["standalone_renames"] == renames
        assert report["standalone_plate_comments"] == plates
        assert report["inline_raw_comments"] == inline
        assert report["raw_no_function_fallback_comments"] == raw
        assert report["already_matching"] == already
        assert report["skipped"] == skipped
        assert report["function_creations"] == 0
        assert report["readbacks_passed"] == entries
        assert report["save"]["called"] is True and report["save"]["success"] is True
        assert report["save"]["status"] == "SAVED" and report["save"]["calls"] == 1
        assert report["save"]["unsaved_changes"] is False
        assert report["function_counts"]["preflight"] == report["function_counts"]["final"] == 2741
        assert (OUT / f"mips_T{batch:02d}_writeback.md").is_file()
        conflicts = OUT / f"mips_T{batch:02d}_conflicts.jsonl"
        if skipped:
            conflict_rows = [json.loads(line) for line in conflicts.read_text().splitlines() if line.strip()]
            assert len(conflict_rows) == skipped
            assert all(row["review"].startswith("REVIEW:") and row["actions_applied"] == [] for row in conflict_rows)
            if batch == 1:
                assert {row["id"] for row in conflict_rows} == {"XBB-302", "XBB-311"}
        else:
            assert not conflicts.exists(), conflicts

        manifest = [json.loads(line) for line in (OUT / manifest_name).read_text().splitlines() if line.strip()]
        assert len(manifest) == entries
        expected_comments = {}
        approved_names = {}
        for row in manifest:
            target = report["targets"][row["id"]]
            pre = target["preflight"]
            if pre["canonical_duplicate_id"] or pre["status"] == "SKIP_REVIEW":
                continue
            expected_comments.setdefault(row["mips_addr"], {}).setdefault(pre["comment_kind"], row["comment"])
            if pre["comment_kind"] == "plate":
                approved_names[norm(pre["entry_point"])] = row["proposed_name"]

        functions = {}
        for page, start in enumerate(range(0, entries, 20), 1):
            chunk = manifest[start:start + 20]
            data = call("get_functions", WORK / f"functions_T{batch:02d}_{page:02d}.json",
                        functions=",".join(row["mips_addr"] for row in chunk),
                        fields="entry_point,body_start,body_end", include_call_context="false", variant="default")
            functions.update(data["functions"])
        comment_data = call("get_comment", WORK / f"comments_T{batch:02d}.json",
                            addresses=",".join(row["mips_addr"] for row in manifest))
        assert comment_data["requested"] == comment_data["returned"] == entries
        comments = {"0x" + row["address"]: row for row in comment_data["results"]}

        for row in manifest:
            ident, address = row["id"], row["mips_addr"]
            target = report["targets"][ident]
            pre = target["preflight"]
            current = functions[address]
            if pre["function_error"]:
                assert "Function not found" in current.get("error", ""), (ident, current)
            else:
                assert "error" not in current, (ident, current)
                assert current["entry_point"] == pre["entry_point"], ident
                assert current["body_start"] == pre["body_start"], ident
                assert current["body_end"] == pre["body_end"], ident
                expected_name = global_approved_names.get(norm(pre["entry_point"]), pre["name"])
                assert current["name"] == expected_name, (ident, current["name"], expected_name)
            annotation = comments[address]
            for kind in KINDS:
                expected = expected_comments.get(address, {}).get(kind)
                assert annotation.get(kind) == expected, (ident, kind, annotation.get(kind), expected)
            assert target["readback"]["status"] == "PASSED"
            assert target["readback"]["bytes_unchanged"] is True
            assert target["save"]["status"] == "SAVED"

        summaries[f"T{batch:02d}"] = {
            "entries": entries, "applied_targets": applied, "standalone_renames": renames,
            "standalone_plate_comments": plates, "inline_raw_comments": inline,
            "raw_no_function_fallback_comments": raw, "already_matching": already,
            "skipped": skipped, "function_creations": 0, "readbacks_passed": entries,
            "save": "SAVED", "final_revision": report["final_revision"],
            "conflicts": sorted(row["id"] for row in report["conflicts"]),
        }
        total_entries += entries
        total_applied += applied
        total_renames += renames
        total_plates += plates
        total_inline += inline
        total_raw += raw
        total_already += already
        total_skipped += skipped

    token = call("get_change_token", WORK / "final_change_token.json")
    count = call("get_function_count", WORK / "final_function_count.json")
    assert token["unsaved_changes"] is False
    assert count["function_count"] == 2741
    assert total_entries == 243
    assert total_applied == 241 and total_skipped == 2
    assert total_renames == total_plates == 167
    assert total_inline == 74 and total_raw == 21 and total_already == 0
    result = {
        "status": "PASSED", "program": PROGRAM, "targets_verified_live": total_entries,
        "applied_targets": total_applied, "standalone_renames": total_renames,
        "standalone_plate_comments": total_plates, "inline_raw_comments": total_inline,
        "raw_no_function_fallback_comments": total_raw, "already_matching": total_already,
        "skipped": total_skipped, "function_creations": 0, "function_count": count["function_count"],
        "final_change_token": token["token"], "unsaved_changes": token["unsaved_changes"],
        "batches": summaries, "T07_started": False,
        "note": "T01 required recovery for approved same-batch containing renames and canonical duplicate comments. Its effective final counts are reported; the final pass saved exactly once.",
    }
    (WORK / "final_validation.json").write_text(json.dumps(result, indent=2) + "\n")
    print(json.dumps(result, indent=2))


if __name__ == "__main__":
    main()
