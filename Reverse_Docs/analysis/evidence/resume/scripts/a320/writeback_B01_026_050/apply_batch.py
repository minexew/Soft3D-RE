#!/usr/bin/env python3
import json
import sys
import urllib.error
import urllib.parse
import urllib.request
from pathlib import Path

ROOT = Path(__file__).resolve().parents[3]
WORK = ROOT / ".agent_work" / "a320" / "writeback_B01_026_050"
OUT = ROOT / ".agent_work" / "outbox" / "A2"
PROGRAM = "/7days_a320.bin"
MANIFEST = OUT / "B01_026_050_writeback_manifest.jsonl"
REPORT_JSON = OUT / "mips_B01_026_050_writeback.json"
REPORT_MD = OUT / "mips_B01_026_050_writeback.md"
CONFLICTS = OUT / "conflicts_B01_026_050.jsonl"


class BatchFailure(Exception):
    pass


def call(endpoint, output, **params):
    params = {"program": PROGRAM, **params}
    url = "http://127.0.0.1:8089/" + endpoint + "?" + urllib.parse.urlencode(params)
    opener = urllib.request.build_opener(urllib.request.ProxyHandler({}))
    try:
        with opener.open(url, timeout=120) as response:
            raw = response.read()
    except urllib.error.HTTPError as error:
        raw = error.read()
        if raw:
            output.parent.mkdir(parents=True, exist_ok=True)
            output.write_bytes(raw)
        raise BatchFailure(f"{endpoint} HTTP {error.code}: {raw.decode(errors='replace')}") from error
    output.parent.mkdir(parents=True, exist_ok=True)
    output.write_bytes(raw + (b"" if raw.endswith(b"\n") else b"\n"))
    try:
        return json.loads(raw)
    except json.JSONDecodeError as error:
        raise BatchFailure(f"{endpoint} returned non-JSON data at {output}") from error


def successful(data):
    if not isinstance(data, dict):
        return True
    if data.get("success") is False or data.get("saved") is False:
        return False
    if data.get("error"):
        return False
    if str(data.get("status", "")).lower() in {"error", "failed", "failure"}:
        return False
    return True


def relative(path):
    return str(path.relative_to(ROOT))


def signature_with_name(signature, old_name, new_name):
    return signature.replace(old_name, new_name, 1) if signature else signature


def main():
    manifest = [json.loads(line) for line in MANIFEST.read_text().splitlines() if line.strip()]
    assert len(manifest) == 25
    assert [row["id"] for row in manifest] == [f"XBB-{i:03d}" for i in range(26, 51)]
    assert all(row["program"] == PROGRAM for row in manifest)
    assert all(row["actions"] == ["rename_function", "set_plate_comment"] for row in manifest)
    assert all(row["comment"].startswith(f"from ARM {row['arm_addr']}, CONFIRMED, <") for row in manifest)

    token_data = json.loads((WORK / "preflight_change_token.json").read_text())
    preflight_token = token_data["token"]
    function_count_data = json.loads((WORK / "preflight_function_count.json").read_text())
    preflight_function_count = function_count_data["function_count"]
    comment_data = json.loads((WORK / "preflight_comments.json").read_text())
    comment_map = {"0x" + row["address"]: row for row in comment_data["results"]}
    function_data = {}
    for name in ["preflight_functions_001_020.json", "preflight_functions_021_025.json"]:
        function_data.update(json.loads((WORK / name).read_text())["functions"])

    report = {
        "batch": "B01_026_050",
        "program": PROGRAM,
        "manifest": relative(MANIFEST),
        "permitted_operations": ["rename_function", "set_comment(type=plate)"],
        "status": "PREFLIGHT",
        "tokens": {"preflight": preflight_token, "preflight_unsaved_changes": token_data["unsaved_changes"]},
        "function_counts": {"preflight": preflight_function_count},
        "applied": 0,
        "skipped": 0,
        "failed": 0,
        "readbacks_passed": 0,
        "not_attempted": 0,
        "save": {"called": False, "success": False, "status": "NOT_CALLED"},
        "final_revision": None,
        "targets": {},
    }

    for row in manifest:
        address = row["mips_addr"]
        pre = function_data[address]
        annotations = comment_map[address]
        eligible = pre["name"].startswith("FUN_") and not annotations["has_comment"]
        reason = None
        if not pre["name"].startswith("FUN_"):
            reason = f"existing user name {pre['name']}"
        elif annotations["has_comment"]:
            reason = "unexpected prior annotation requires A0 review"
        report["targets"][row["id"]] = {
            "mips_addr": address,
            "arm_addr": row["arm_addr"],
            "proposed_name": row["proposed_name"],
            "preflight": {
                "status": "ELIGIBLE" if eligible else "SKIP_REVIEW",
                "reason": reason,
                "name": pre["name"],
                "signature": pre["signature"],
                "body_start": pre["body_start"],
                "body_end": pre["body_end"],
                "annotations": annotations,
                "token": preflight_token,
            },
            "edit": {"status": "NOT_ATTEMPTED"},
            "readback": {"status": "NOT_ATTEMPTED"},
            "save": {"status": "NOT_CALLED"},
        }
        if not eligible:
            report["skipped"] += 1

    def write_json():
        REPORT_JSON.write_text(json.dumps(report, indent=2, ensure_ascii=False) + "\n")

    def write_markdown():
        lines = [
            "# MIPS B01 XBB-026..050 writeback",
            "",
            f"Program: `{PROGRAM}`. Operations were restricted to `rename_function` and plate `set_comment`.",
            "",
            f"- Applied edit pairs: {report['applied']}",
            f"- Skipped for review: {report['skipped']}",
            f"- Failed targets: {report['failed']}",
            f"- Not attempted after failure: {report['not_attempted']}",
            f"- Readbacks passed: {report['readbacks_passed']}",
            f"- Save called: {report['save']['called']}",
            f"- Save status: {report['save']['status']}",
            f"- Final revision: `{report['final_revision']}`",
            f"- Preflight revision: `{preflight_token}`",
            f"- Function counts (preflight/final): {report['function_counts']['preflight']}/{report['function_counts'].get('final')}",
            "",
            "| ID | MIPS | Preflight | Edit | Readback | Save |",
            "|---|---:|---|---|---|---|",
        ]
        for target_id, target in report["targets"].items():
            lines.append(
                f"| {target_id} | `{target['mips_addr']}` | {target['preflight']['status']} | "
                f"{target['edit']['status']} | {target['readback']['status']} | {target['save']['status']} |")
        lines += [
            "",
            "Machine-readable responses, per-target errors, signatures, comments, body bounds, byte comparisons, and tokens are in `mips_B01_026_050_writeback.json`. Fresh native caches are under `.agent_work/a320/writeback_B01_026_050/`.",
            "",
        ]
        REPORT_MD.write_text("\n".join(lines))

    def finish():
        write_json()
        write_markdown()
        if report["skipped"]:
            conflict_rows = []
            for target_id, target in report["targets"].items():
                if target["preflight"]["status"] == "SKIP_REVIEW":
                    conflict_rows.append({
                        "id": target_id,
                        "mips_addr": target["mips_addr"],
                        "reason": target["preflight"]["reason"],
                        "review": "REVIEW: target skipped without overwrite",
                        "status": "proposed",
                        "owner": "A2",
                        "actions_applied": [],
                    })
            CONFLICTS.write_text("".join(json.dumps(row) + "\n" for row in conflict_rows))
        elif CONFLICTS.exists():
            raise BatchFailure(f"unexpected pre-existing conflict file {CONFLICTS}")

    try:
        for row in manifest:
            target = report["targets"][row["id"]]
            if target["preflight"]["status"] != "ELIGIBLE":
                continue
            start = int(target["preflight"]["body_start"], 16)
            end = int(target["preflight"]["body_end"], 16)
            data = call("read_memory", WORK / f"pre_bytes_{row['id']}.json",
                        address=row["mips_addr"], length=end - start + 1)
            target["preflight"]["bytes_cache"] = relative(WORK / f"pre_bytes_{row['id']}.json")
            target["preflight"]["bytes_hex"] = data["hex"]
        report["status"] = "EDITING"
        write_json()

        for row in manifest:
            target = report["targets"][row["id"]]
            if target["preflight"]["status"] != "ELIGIBLE":
                continue
            target["edit"]["status"] = "RENAMING"
            write_json()
            rename_response = call("rename_function", WORK / f"edit_rename_{row['id']}.json",
                                   function=row["mips_addr"], new_name=row["proposed_name"], strict_mode="off")
            if not successful(rename_response):
                target["edit"]["status"] = "RENAME_FAILED"
                target["edit"]["error"] = rename_response
                report["failed"] += 1
                raise BatchFailure(f"rename failed for {row['id']}")
            target["edit"]["rename_cache"] = relative(WORK / f"edit_rename_{row['id']}.json")
            target["edit"]["rename_completed"] = True
            target["edit"]["status"] = "COMMENTING"
            write_json()
            comment_response = call("set_comment", WORK / f"edit_comment_{row['id']}.json",
                                    address=row["mips_addr"], comment=row["comment"], type="plate")
            if not successful(comment_response):
                target["edit"]["status"] = "COMMENT_FAILED_AFTER_RENAME"
                target["edit"]["error"] = comment_response
                report["failed"] += 1
                raise BatchFailure(f"plate comment failed for {row['id']} after rename completed")
            target["edit"]["comment_cache"] = relative(WORK / f"edit_comment_{row['id']}.json")
            target["edit"]["comment_completed"] = True
            target["edit"]["status"] = "EDITED"
            report["applied"] += 1
            write_json()

        report["status"] = "VERIFYING"
        write_json()
        eligible = [row for row in manifest if report["targets"][row["id"]]["edit"]["status"] == "EDITED"]
        for row in eligible:
            target = report["targets"][row["id"]]
            target["readback"]["status"] = "FORCE_DECOMPILING"
            write_json()
            forced = call("force_decompile", WORK / f"force_decompile_{row['id']}.json",
                          function=row["mips_addr"], variant="default")
            if not successful(forced):
                target["readback"]["status"] = "FORCE_DECOMPILE_FAILED"
                target["readback"]["error"] = forced
                report["failed"] += 1
                raise BatchFailure(f"force decompile failed for {row['id']}")
            target["readback"]["force_cache"] = relative(WORK / f"force_decompile_{row['id']}.json")

        addresses = ",".join(row["mips_addr"] for row in eligible)
        for page, chunk in enumerate([eligible[:20], eligible[20:]], start=1):
            if not chunk:
                continue
            chunk_addresses = ",".join(row["mips_addr"] for row in chunk)
            post_functions = call("get_functions", WORK / f"post_functions_{page}.json",
                                  functions=chunk_addresses,
                                  fields="signature,entry_point,body_start,body_end,plate_comment,comments,decompiled_code",
                                  variant="default")
            for row in chunk:
                report["targets"][row["id"]]["readback"]["function"] = post_functions["functions"][row["mips_addr"]]
        post_comments = call("get_comment", WORK / "post_comments.json", addresses=addresses)
        post_comment_map = {"0x" + row["address"]: row for row in post_comments["results"]}

        for row in eligible:
            target = report["targets"][row["id"]]
            current = target["readback"]["function"]
            errors = []
            if current["name"] != row["proposed_name"]:
                errors.append(f"name {current['name']} != {row['proposed_name']}")
            expected_signature = signature_with_name(target["preflight"]["signature"],
                                                      target["preflight"]["name"], row["proposed_name"])
            if current["signature"] != expected_signature:
                errors.append("signature differs beyond the function name")
            if current["body_start"] != target["preflight"]["body_start"] or current["body_end"] != target["preflight"]["body_end"]:
                errors.append("body bounds changed")
            plate = post_comment_map[row["mips_addr"]]["plate"]
            if plate != row["comment"]:
                errors.append("plate comment mismatch")
            if not current.get("decompiled_code"):
                errors.append("fresh decompiled code is empty")
            start = int(target["preflight"]["body_start"], 16)
            end = int(target["preflight"]["body_end"], 16)
            post_bytes = call("read_memory", WORK / f"post_bytes_{row['id']}.json",
                              address=row["mips_addr"], length=end - start + 1)
            target["readback"]["bytes_cache"] = relative(WORK / f"post_bytes_{row['id']}.json")
            target["readback"]["bytes_unchanged"] = post_bytes["hex"] == target["preflight"]["bytes_hex"]
            if not target["readback"]["bytes_unchanged"]:
                errors.append("code bytes changed")
            target["readback"]["fresh_decompilation"] = True
            target["readback"]["plate"] = plate
            if errors:
                target["readback"]["status"] = "FAILED"
                target["readback"]["errors"] = errors
                report["failed"] += 1
                raise BatchFailure(f"readback failed for {row['id']}: {'; '.join(errors)}")
            target["readback"]["status"] = "PASSED"
            report["readbacks_passed"] += 1
            write_json()

        pre_save_count = call("get_function_count", WORK / "pre_save_function_count.json")
        report["function_counts"]["pre_save"] = pre_save_count["function_count"]
        if pre_save_count["function_count"] != preflight_function_count:
            report["failed"] += 1
            raise BatchFailure(
                f"function count changed before save: {preflight_function_count} -> {pre_save_count['function_count']}")
        pre_save_token = call("get_change_token", WORK / "pre_save_change_token.json")
        report["tokens"]["pre_save"] = pre_save_token["token"]
        report["tokens"]["pre_save_unsaved_changes"] = pre_save_token["unsaved_changes"]
        report["status"] = "SAVING"
        report["save"]["called"] = True
        write_json()
        save_response = call("save_program", WORK / "save_program.json")
        report["save"]["response_cache"] = relative(WORK / "save_program.json")
        if not successful(save_response):
            report["save"]["status"] = "SAVE_FAILED"
            report["failed"] += 1
            raise BatchFailure(f"save failed: {save_response}")
        final_token = call("get_change_token", WORK / "final_change_token.json")
        report["tokens"]["final"] = final_token["token"]
        report["tokens"]["final_unsaved_changes"] = final_token["unsaved_changes"]
        report["final_revision"] = final_token["token"]
        report["save"]["token"] = final_token["token"]
        report["save"]["unsaved_changes"] = final_token["unsaved_changes"]
        final_count = call("get_function_count", WORK / "final_function_count.json")
        report["function_counts"]["final"] = final_count["function_count"]
        if final_count["function_count"] != preflight_function_count:
            report["failed"] += 1
            raise BatchFailure(
                f"function count changed after save: {preflight_function_count} -> {final_count['function_count']}")
        if final_token["unsaved_changes"]:
            report["save"]["status"] = "UNSAVED_CHANGES_REMAIN"
            report["failed"] += 1
            raise BatchFailure("unsaved changes remain after save")
        report["save"]["success"] = True
        report["save"]["status"] = "SAVED"
        report["status"] = "SAVED"
        for row in eligible:
            report["targets"][row["id"]]["save"]["status"] = "SAVED"
            report["targets"][row["id"]]["save"]["revision"] = final_token["token"]
        finish()
        print(json.dumps({"applied": report["applied"], "skipped": report["skipped"],
                          "failed": report["failed"], "readbacks_passed": report["readbacks_passed"],
                          "save": report["save"]["status"], "final_revision": report["final_revision"]}, indent=2))
        return 0
    except BatchFailure as error:
        report["status"] = "ABORTED_NOT_SAVED" if not report["save"]["called"] else "FAILED_AFTER_SAVE_CALL"
        report["error"] = str(error)
        report["not_attempted"] = sum(
            1 for row in manifest
            if report["targets"][row["id"]]["edit"]["status"] == "NOT_ATTEMPTED"
            and report["targets"][row["id"]]["preflight"]["status"] == "ELIGIBLE")
        for row in manifest:
            target = report["targets"][row["id"]]
            if target["edit"]["status"] == "NOT_ATTEMPTED" and target["preflight"]["status"] == "ELIGIBLE":
                target["edit"]["status"] = "NOT_ATTEMPTED_AFTER_ABORT"
            target["save"]["status"] = "NOT_SAVED"
        try:
            final_token = call("get_change_token", WORK / "abort_change_token.json")
            report["tokens"]["abort"] = final_token["token"]
            report["tokens"]["abort_unsaved_changes"] = final_token["unsaved_changes"]
            report["final_revision"] = final_token["token"]
        except BatchFailure as token_error:
            report["token_readback_error"] = str(token_error)
        finish()
        print(json.dumps({"applied": report["applied"], "skipped": report["skipped"],
                          "failed": report["failed"], "not_attempted": report["not_attempted"],
                          "save": report["save"]["status"], "error": str(error),
                          "final_revision": report["final_revision"]}, indent=2))
        return 1


if __name__ == "__main__":
    sys.exit(main())
