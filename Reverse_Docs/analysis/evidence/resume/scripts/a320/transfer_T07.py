#!/usr/bin/env python3
import argparse
import hashlib
import json
import sys
import urllib.error
import urllib.parse
import urllib.request
from pathlib import Path

ROOT = Path(__file__).resolve().parents[2]
OUT = ROOT / ".agent_work/outbox/A2"
WORK = ROOT / ".agent_work/a320/transfer_T07"
REPORT_JSON = OUT / "mips_T07_writeback.json"
REPORT_MD = OUT / "mips_T07_writeback.md"
CONFLICTS = OUT / "mips_T07_conflicts.jsonl"
PROGRAM = "/7days_a320.bin"
IMAGE_BASE = 0x80A00000
EXPECTED_COUNT = 2741
MAIN_MANIFEST = OUT / "T07_supplement_blitter.jsonl"
REVIEW_MANIFEST = OUT / "T07_duplicate_reviews.jsonl"
T01_MANIFEST = OUT / "T01_B03_parts1_2.jsonl"
KINDS = ("plate", "pre", "eol", "post", "repeatable")
REVIEW_BASE = {"XBB-302": "XBB-301", "XBB-311": "XBB-310"}


class BatchFailure(Exception):
    pass


def relative(path):
    return str(path.relative_to(ROOT))


def norm(value):
    return value.lower().removeprefix("0x")


def successful(data):
    if not isinstance(data, dict):
        return True
    if data.get("success") is False or data.get("saved") is False or data.get("error"):
        return False
    return str(data.get("status", "")).lower() not in {"error", "failed", "failure"}


def annotations(data):
    return {kind: data.get(kind) for kind in KINDS}


def normalized_signature(signature, name):
    return signature.replace(name, "<name>", 1) if signature else signature


def read_jsonl(path):
    return [json.loads(line) for line in path.read_text().splitlines() if line.strip()]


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
    except (urllib.error.URLError, TimeoutError) as error:
        raise BatchFailure(f"{endpoint} transport failure: {error}") from error
    output.parent.mkdir(parents=True, exist_ok=True)
    output.write_bytes(raw + (b"" if raw.endswith(b"\n") else b"\n"))
    try:
        data = json.loads(raw)
    except json.JSONDecodeError as error:
        raise BatchFailure(f"{endpoint} returned non-JSON at {relative(output)}") from error
    if not successful(data):
        raise BatchFailure(f"{endpoint} failed for {output.name}: {data}")
    return data


def main():
    parser = argparse.ArgumentParser()
    parser.add_argument("--preflight-only", action="store_true")
    args = parser.parse_args()
    WORK.mkdir(parents=True, exist_ok=True)
    manifest = read_jsonl(MAIN_MANIFEST)
    reviews = read_jsonl(REVIEW_MANIFEST)
    t01 = read_jsonl(T01_MANIFEST)
    assert len(manifest) == 34 and len(reviews) == 2
    assert len({row["id"] for row in manifest}) == 34
    assert len({row["proposed_name"] for row in manifest}) == 34
    assert {row["id"] for row in reviews} == set(REVIEW_BASE)
    for row in manifest:
        assert row["program"] == PROGRAM and row["function_creation"] is False
        assert row["match_confidence"] == "CONFIRMED" and row["class"] != "UNRESOLVED"
        assert row["actions"] in (["preflight_then_rename_and_plate"], ["instruction_comment_only"])
        assert row["comment"].startswith(f"from ARM {row['arm_addr']}, CONFIRMED, <")
        assert row["comment"].endswith(f"[{row['id']}]")
    for row in reviews:
        assert row["class"] == "SAME" and row["match_confidence"] == "CONFIRMED"
        assert row["review_comment"].startswith("REVIEW: shared inline body.")
        assert REVIEW_BASE[row["id"]] in {item["id"] for item in t01}
    base_comments = {row["id"]: row["comment"] for row in t01}
    review_final = {
        row["id"]: base_comments[REVIEW_BASE[row["id"]]] + "\n" + row["review_comment"]
        for row in reviews
    }
    review_by_address = {row["mips_addr"]: row for row in reviews}
    main_by_address = {row["mips_addr"]: row for row in manifest}
    assert len(main_by_address) == 34
    all_addresses = list(dict.fromkeys([row["mips_addr"] for row in manifest] + [row["mips_addr"] for row in reviews]))
    canonical_image = (ROOT / "Raw_Binaries/7days_a320.bin").read_bytes()
    report = {
        "batch": "T07", "program": PROGRAM, "status": "PREFLIGHT",
        "manifest": relative(MAIN_MANIFEST), "review_manifest": relative(REVIEW_MANIFEST),
        "main_entries": 34, "review_entries": 2,
        "main_applied": 0, "standalone_renames": 0, "standalone_plate_comments": 0,
        "inline_raw_comments": 0, "raw_no_function_fallback_comments": 0,
        "main_already_matching": 0, "main_skipped": 0,
        "reviews_applied": 0, "reviews_already_matching": 0, "reviews_skipped": 0,
        "skipped": 0, "failed": 0, "not_attempted": 0,
        "main_readbacks_passed": 0, "review_readbacks_passed": 0,
        "fresh_decompilations": 0, "function_creations": 0,
        "function_counts": {}, "tokens": {}, "save": {"called": False, "calls": 0, "success": False, "status": "NOT_CALLED"},
        "final_revision": None, "canonical_image_sha256": hashlib.sha256(canonical_image).hexdigest(),
        "targets": {}, "reviews": {}, "conflicts": [],
    }

    def write_report():
        report["skipped"] = report["main_skipped"] + report["reviews_skipped"]
        REPORT_JSON.write_text(json.dumps(report, indent=2, ensure_ascii=False) + "\n")
        lines = [
            "# MIPS T07 annotation writeback", "",
            f"Program: `{PROGRAM}`. Main manifest: `T07_supplement_blitter.jsonl`; companion reviews: `T07_duplicate_reviews.jsonl`. Zero function creations.", "",
            f"- Status: {report['status']}",
            f"- Main targets: {report['main_entries']}",
            f"- Main applied: {report['main_applied']}",
            f"- Standalone renames: {report['standalone_renames']}",
            f"- Standalone plate comments: {report['standalone_plate_comments']}",
            f"- Inline/raw comments: {report['inline_raw_comments']}",
            f"- Raw no-function fallbacks: {report['raw_no_function_fallback_comments']}",
            f"- Main already matching: {report['main_already_matching']}",
            f"- Main skipped: {report['main_skipped']}",
            f"- Review appends applied: {report['reviews_applied']}",
            f"- Reviews already matching: {report['reviews_already_matching']}",
            f"- Reviews skipped: {report['reviews_skipped']}",
            f"- Total skipped: {report['skipped']}",
            f"- Failed: {report['failed']}",
            f"- Not attempted: {report['not_attempted']}",
            f"- Main/review readbacks passed: {report['main_readbacks_passed']}/{report['review_readbacks_passed']}",
            f"- Function creations: {report['function_creations']}",
            f"- Save: {report['save']['status']} (calls={report['save']['calls']})",
            f"- Final revision: `{report['final_revision']}`",
            f"- Function counts: {report['function_counts']}",
            f"- Conflicts: {relative(CONFLICTS) if report['conflicts'] else 'none'}", "",
            "| ID | MIPS | Preflight | Edit | Readback | Save |",
            "|---|---:|---|---|---|---|",
        ]
        for row in manifest:
            target = report["targets"].get(row["id"], {})
            lines.append(f"| {row['id']} | `{row['mips_addr']}` | {target.get('preflight', {}).get('status', 'NOT_CHECKED')} | {target.get('edit', {}).get('status', 'NOT_ATTEMPTED')} | {target.get('readback', {}).get('status', 'NOT_ATTEMPTED')} | {target.get('save', {}).get('status', 'NOT_CALLED')} |")
        for row in reviews:
            target = report["reviews"].get(row["id"], {})
            lines.append(f"| {row['id']} review | `{row['mips_addr']}` | {target.get('preflight', {}).get('status', 'NOT_CHECKED')} | {target.get('edit', {}).get('status', 'NOT_ATTEMPTED')} | {target.get('readback', {}).get('status', 'NOT_ATTEMPTED')} | {target.get('save', {}).get('status', 'NOT_CALLED')} |")
        lines += ["", f"Machine-readable states and native responses are in `{relative(REPORT_JSON)}` and `{relative(WORK)}`. Review appends preserve the exact prior EOL prefix and add one newline plus the supplied REVIEW text.", ""]
        REPORT_MD.write_text("\n".join(lines))
        if report["conflicts"]:
            CONFLICTS.write_text("".join(json.dumps(row, ensure_ascii=False) + "\n" for row in report["conflicts"]))
        elif CONFLICTS.exists():
            CONFLICTS.unlink()

    def read_bytes(ident, target, phase, prefix="main"):
        pre = target["preflight"]
        path = WORK / f"{phase}_bytes_{prefix}_{ident}.json"
        data = call("read_memory", path, address=pre["byte_start"], length=pre["byte_length"])
        live = bytes.fromhex(data["hex"])
        if len(live) != pre["byte_length"] or data.get("length") != pre["byte_length"] or bytes(data["data"]) != live:
            raise BatchFailure(f"{ident}: {phase} memory encoding/length mismatch")
        offset = int(pre["byte_start"], 16) - IMAGE_BASE
        canonical = canonical_image[offset:offset + len(live)]
        if offset < 0 or len(canonical) != len(live) or live != canonical:
            raise BatchFailure(f"{ident}: {phase} bytes differ from canonical image")
        digest = hashlib.sha256(live).hexdigest()
        if phase == "pre":
            pre["bytes_cache"] = relative(path)
            pre["bytes_sha256"] = digest
        else:
            if digest != pre["bytes_sha256"]:
                raise BatchFailure(f"{ident}: body bytes changed")
            target["readback"]["bytes_cache"] = relative(path)
            target["readback"]["bytes_sha256"] = digest
            target["readback"]["bytes_unchanged"] = True

    def make_identity(row, function, annotation):
        address = row["mips_addr"]
        error = function.get("error")
        if error and "Function not found" not in error:
            raise BatchFailure(f"{row['id']}: identity error: {error}")
        exact = not error and norm(function.get("entry_point", "")) == norm(address)
        containing = not error and not exact
        standalone = row["actions"] == ["preflight_then_rename_and_plate"]
        kind = "plate" if standalone and exact else "eol"
        if error:
            byte_start, byte_length = address, 4
            body_start = body_end = None
        else:
            body_start, body_end = function["body_start"], function["body_end"]
            byte_start = body_start
            byte_length = int(body_end, 16) - int(body_start, 16) + 1
            if byte_length <= 0:
                raise BatchFailure(f"{row['id']}: invalid body bounds")
        return {
            "name": function.get("name"), "signature": function.get("signature"),
            "entry_point": function.get("entry_point"), "body_start": body_start, "body_end": body_end,
            "function_error": error, "exact_function": exact, "containing_function": containing,
            "comment_kind": kind, "annotations": annotations(annotation), "generic_comment": annotation.get("comment"),
            "byte_start": byte_start, "byte_length": byte_length,
        }

    try:
        token = call("get_change_token", WORK / "preflight_change_token.json")
        report["tokens"]["preflight"] = token
        if token.get("unsaved_changes") is not False:
            raise BatchFailure(f"preflight has unsaved changes: {token}")
        count = call("get_function_count", WORK / "preflight_function_count.json")
        report["function_counts"]["preflight"] = count["function_count"]
        if count["function_count"] != EXPECTED_COUNT:
            raise BatchFailure(f"function count {count['function_count']} != {EXPECTED_COUNT}")
        functions = {}
        for page, start in enumerate(range(0, len(all_addresses), 20), 1):
            chunk = all_addresses[start:start + 20]
            data = call("get_functions", WORK / f"preflight_functions_{page:02d}.json",
                        functions=",".join(chunk), fields="signature,entry_point,body_start,body_end,plate_comment,comments",
                        include_call_context="false", variant="default")
            functions.update(data["functions"])
        comment_data = call("get_comment", WORK / "preflight_comments.json", addresses=",".join(all_addresses))
        if comment_data.get("requested") != len(all_addresses) or comment_data.get("returned") != len(all_addresses):
            raise BatchFailure("preflight comments do not cover every main/review address")
        comments = {"0x" + row["address"]: row for row in comment_data["results"]}
        standalone_rows = [row for row in manifest if row["actions"] == ["preflight_then_rename_and_plate"]]
        proposed_names = {}
        for page, start in enumerate(range(0, len(standalone_rows), 20), 1):
            chunk = standalone_rows[start:start + 20]
            data = call("get_functions", WORK / f"preflight_proposed_names_{page:02d}.json",
                        functions=",".join(row["proposed_name"] for row in chunk), fields="entry_point",
                        include_call_context="false", variant="default")
            proposed_names.update(data["functions"])

        for row in manifest:
            ident, address = row["id"], row["mips_addr"]
            function, annotation = functions[address], comments[address]
            pre = make_identity(row, function, annotation)
            status = reason = None
            rename_required = False
            collision = proposed_names.get(row["proposed_name"])
            if pre["comment_kind"] == "plate":
                if collision is None:
                    raise BatchFailure(f"{ident}: missing proposed-name response")
                if "error" not in collision and norm(collision.get("entry_point", "")) != norm(address):
                    status, reason = "SKIP_REVIEW", f"proposed name is used at {collision.get('entry_point')}"
            current_name = pre["name"]
            default_name = current_name == f"FUN_{norm(address)}"
            desired_name = current_name == row["proposed_name"]
            own_comment = annotation.get(pre["comment_kind"])
            other_unexpected = []
            for kind in KINDS:
                if kind == pre["comment_kind"]:
                    continue
                value = annotation.get(kind)
                if value is None:
                    continue
                if address in review_by_address and kind == "eol":
                    review_id = review_by_address[address]["id"]
                    allowed = {base_comments[REVIEW_BASE[review_id]], review_final[review_id]}
                    if value in allowed:
                        continue
                other_unexpected.append((kind, value))
            if status is None and other_unexpected:
                status, reason = "SKIP_REVIEW", f"unrelated annotations require review: {other_unexpected}"
            if status is None and pre["comment_kind"] == "plate":
                if not default_name and not desired_name:
                    status, reason = "SKIP_REVIEW", f"existing user name {current_name}"
                elif own_comment is not None and own_comment != row["comment"]:
                    status, reason = "SKIP_REVIEW", "different existing plate comment"
                elif desired_name and own_comment == row["comment"]:
                    status, reason = "ALREADY_MATCHING", "standalone name and plate already match"
                else:
                    rename_required = not desired_name
                    status = "ELIGIBLE_RENAME_PLATE" if rename_required else "ELIGIBLE_PLATE_ONLY"
                    reason = "standalone identity is eligible; existing EOL/review content is preserved"
            elif status is None:
                if own_comment is not None and own_comment != row["comment"]:
                    status, reason = "SKIP_REVIEW", "different existing EOL comment"
                elif own_comment == row["comment"]:
                    status, reason = "ALREADY_MATCHING", "instruction comment already matches"
                elif pre["function_error"]:
                    status, reason = "ELIGIBLE_RAW_FALLBACK", "no function at or containing target"
                elif pre["containing_function"]:
                    status, reason = "ELIGIBLE_EOL_CONTAINING", "instruction site within containing function"
                else:
                    status, reason = "ELIGIBLE_EOL", "instruction-only target"
            pre.update({"status": status, "reason": reason, "rename_required": rename_required})
            target = {"mips_addr": address, "arm_addr": row["arm_addr"], "proposed_name": row["proposed_name"],
                      "preflight": pre, "edit": {"status": "NOT_ATTEMPTED"}, "readback": {"status": "NOT_ATTEMPTED"}, "save": {"status": "NOT_CALLED"}}
            report["targets"][ident] = target
            if status == "ALREADY_MATCHING":
                target["edit"]["status"] = "ALREADY_MATCHING"
                report["main_already_matching"] += 1
            elif status == "SKIP_REVIEW":
                target["edit"]["status"] = "SKIPPED_REVIEW"
                report["main_skipped"] += 1
                report["conflicts"].append({"id": ident, "review": "REVIEW: main target skipped without overwrite", "reason": reason,
                                            "existing_name": current_name, "existing_annotations": pre["annotations"],
                                            "proposed_name": row["proposed_name"], "proposed_comment": row["comment"],
                                            "status": "proposed", "owner": "A2", "actions_applied": []})
            read_bytes(ident, target, "pre")

        for row in reviews:
            ident, address = row["id"], row["mips_addr"]
            function, annotation = functions[address], comments[address]
            base = base_comments[REVIEW_BASE[ident]]
            final = review_final[ident]
            pre = make_identity({"mips_addr": address, "actions": ["instruction_comment_only"]}, function, annotation)
            current = annotation.get("eol")
            if current == final:
                status, reason = "ALREADY_MATCHING", "combined base and REVIEW comment already present"
            elif current == base:
                status, reason = "ELIGIBLE_APPEND", "exact companion base comment is present"
            else:
                status, reason = "SKIP_REVIEW", "existing EOL is not the expected companion base or combined comment"
            pre.update({"status": status, "reason": reason, "base_comment": base, "final_comment": final,
                        "shared_main_target": address in main_by_address})
            target = {"mips_addr": address, "preflight": pre, "edit": {"status": "NOT_ATTEMPTED"},
                      "readback": {"status": "NOT_ATTEMPTED"}, "save": {"status": "NOT_CALLED"}}
            report["reviews"][ident] = target
            if status == "ALREADY_MATCHING":
                target["edit"]["status"] = "ALREADY_MATCHING"
                report["reviews_already_matching"] += 1
            elif status == "SKIP_REVIEW":
                target["edit"]["status"] = "SKIPPED_REVIEW"
                report["reviews_skipped"] += 1
                report["conflicts"].append({"id": ident, "review": "REVIEW: companion append skipped without overwrite", "reason": reason,
                                            "existing_annotations": pre["annotations"], "required_base_comment": base,
                                            "supplied_review_comment": row["review_comment"], "status": "proposed", "owner": "A2", "actions_applied": []})
            if address not in main_by_address:
                read_bytes(ident, target, "pre", "review")

        report["status"] = "PREFLIGHT_PASSED"
        write_report()
        if args.preflight_only:
            print(json.dumps({"batch": "T07", "status": report["status"], "main_entries": 34,
                              "review_entries": 2, "main_already_matching": report["main_already_matching"],
                              "main_skipped": report["main_skipped"], "reviews_already_matching": report["reviews_already_matching"],
                              "reviews_skipped": report["reviews_skipped"], "function_creations": 0}, indent=2))
            return 0

        report["status"] = "EDITING"
        write_report()
        for row in manifest:
            target = report["targets"][row["id"]]
            pre = target["preflight"]
            if pre["status"] in ("ALREADY_MATCHING", "SKIP_REVIEW"):
                continue
            ident = row["id"]
            try:
                if pre["rename_required"]:
                    target["edit"]["status"] = "RENAMING"
                    write_report()
                    call("rename_function", WORK / f"edit_rename_{ident}.json", function=row["mips_addr"],
                         new_name=row["proposed_name"], strict_mode="off")
                    target["edit"]["rename_completed"] = True
                    report["standalone_renames"] += 1
                target["edit"]["status"] = "COMMENTING"
                write_report()
                call("set_comment", WORK / f"edit_comment_{ident}.json", address=row["mips_addr"],
                     comment=row["comment"], type=pre["comment_kind"])
                target["edit"]["comment_completed"] = True
                if pre["comment_kind"] == "plate":
                    report["standalone_plate_comments"] += 1
                else:
                    report["inline_raw_comments"] += 1
                    if pre["function_error"]:
                        report["raw_no_function_fallback_comments"] += 1
                target["edit"]["status"] = "EDITED"
                report["main_applied"] += 1
                write_report()
            except BatchFailure as error:
                target["edit"]["status"] = "COMMENT_FAILED_AFTER_RENAME" if target["edit"].get("rename_completed") and not target["edit"].get("comment_completed") else "EDIT_FAILED"
                target["edit"]["error"] = str(error)
                raise

        for row in reviews:
            target = report["reviews"][row["id"]]
            pre = target["preflight"]
            if pre["status"] in ("ALREADY_MATCHING", "SKIP_REVIEW"):
                continue
            current = comments[row["mips_addr"]].get("eol")
            if current != pre["base_comment"]:
                raise BatchFailure(f"{row['id']}: base comment changed before REVIEW append")
            updated = current + "\n" + row["review_comment"]
            if updated != pre["final_comment"] or not updated.startswith(current):
                raise BatchFailure(f"{row['id']}: append construction mismatch")
            call("set_comment", WORK / f"edit_review_{row['id']}.json", address=row["mips_addr"], comment=updated, type="eol")
            target["edit"]["status"] = "REVIEW_APPENDED"
            target["edit"]["comment_completed"] = True
            target["edit"]["final_comment"] = updated
            report["reviews_applied"] += 1
            write_report()

        report["status"] = "VERIFYING"
        write_report()
        existing = {}
        for address in all_addresses:
            function = functions[address]
            if "error" not in function:
                existing[function["entry_point"]] = address
        for number, (entry, address) in enumerate(existing.items(), 1):
            call("force_decompile", WORK / f"force_decompile_{number:03d}_{entry}.json", function=address, variant="default")
            report["fresh_decompilations"] += 1

        post_functions = {}
        for page, start in enumerate(range(0, len(all_addresses), 20), 1):
            chunk = all_addresses[start:start + 20]
            data = call("get_functions", WORK / f"post_functions_{page:02d}.json",
                        functions=",".join(chunk), fields="signature,entry_point,body_start,body_end,decompiled_code",
                        include_call_context="false", variant="default")
            post_functions.update(data["functions"])
        post_comment_data = call("get_comment", WORK / "post_comments.json", addresses=",".join(all_addresses))
        if post_comment_data.get("requested") != len(all_addresses) or post_comment_data.get("returned") != len(all_addresses):
            raise BatchFailure("post comments do not cover every main/review address")
        post_comments = {"0x" + row["address"]: row for row in post_comment_data["results"]}
        approved_names = {
            norm(target["preflight"]["entry_point"]): target["proposed_name"]
            for target in report["targets"].values()
            if target["preflight"]["comment_kind"] == "plate" and target["edit"]["status"] in ("EDITED", "ALREADY_MATCHING")
        }

        def check_function(row, pre, current):
            errors = []
            if pre["function_error"]:
                if "Function not found" not in current.get("error", ""):
                    errors.append("raw target acquired a function")
                return errors
            if "error" in current:
                return [f"function missing: {current['error']}"]
            for field in ("entry_point", "body_start", "body_end"):
                if current.get(field) != pre[field]:
                    errors.append(f"{field} changed")
            old_signature = normalized_signature(pre.get("signature") or functions[row["mips_addr"]].get("signature", ""), pre["name"] or functions[row["mips_addr"]].get("name", ""))
            new_signature = normalized_signature(current.get("signature", ""), current.get("name", ""))
            if old_signature != new_signature:
                errors.append("signature changed beyond approved name")
            expected_name = approved_names.get(norm(pre["entry_point"]), pre["name"])
            if current.get("name") != expected_name:
                errors.append(f"name {current.get('name')} != {expected_name}")
            if not current.get("decompiled_code"):
                errors.append("fresh decompiled code is empty")
            return errors

        for row in manifest:
            ident, address = row["id"], row["mips_addr"]
            target = report["targets"][ident]
            pre = target["preflight"]
            current, annotation = post_functions[address], post_comments[address]
            errors = check_function(row, pre, current)
            if pre["status"] == "SKIP_REVIEW":
                if annotations(annotation) != pre["annotations"] or annotation.get("comment") != pre["generic_comment"]:
                    errors.append("conflicting annotations changed")
            elif annotation.get(pre["comment_kind"]) != row["comment"]:
                errors.append(f"{pre['comment_kind']} comment mismatch")
            if address in review_by_address:
                review_id = review_by_address[address]["id"]
                review_target = report["reviews"][review_id]
                if review_target["preflight"]["status"] != "SKIP_REVIEW" and annotation.get("eol") != review_final[review_id]:
                    errors.append("combined main/review EOL mismatch")
            target["readback"]["annotations"] = annotations(annotation)
            target["readback"]["fresh_decompilation"] = "error" not in current
            target["readback"]["function_identity"] = {key: current.get(key) for key in ("name", "entry_point", "body_start", "body_end", "error")}
            read_bytes(ident, target, "post")
            if errors:
                target["readback"]["status"] = "FAILED"
                target["readback"]["errors"] = errors
                raise BatchFailure(f"{ident}: readback failed: {'; '.join(errors)}")
            target["readback"]["status"] = "PASSED"
            report["main_readbacks_passed"] += 1
            write_report()

        for row in reviews:
            ident, address = row["id"], row["mips_addr"]
            target = report["reviews"][ident]
            pre = target["preflight"]
            current, annotation = post_functions[address], post_comments[address]
            errors = check_function(row, pre, current)
            if pre["status"] == "SKIP_REVIEW":
                if annotations(annotation) != pre["annotations"] or annotation.get("comment") != pre["generic_comment"]:
                    errors.append("review-conflict annotations changed")
            else:
                combined = annotation.get("eol")
                if combined != pre["final_comment"]:
                    errors.append("combined REVIEW comment mismatch")
                if not combined or not combined.startswith(pre["base_comment"] + "\n" + row["review_comment"]):
                    errors.append("base prefix or REVIEW suffix missing")
            target["readback"]["annotations"] = annotations(annotation)
            target["readback"]["fresh_decompilation"] = "error" not in current
            target["readback"]["function_identity"] = {key: current.get(key) for key in ("name", "entry_point", "body_start", "body_end", "error")}
            if address not in main_by_address:
                read_bytes(ident, target, "post", "review")
            else:
                main_target = report["targets"][main_by_address[address]["id"]]
                target["readback"]["bytes_unchanged"] = main_target["readback"]["bytes_unchanged"]
                target["readback"]["bytes_cache"] = main_target["readback"]["bytes_cache"]
            if errors:
                target["readback"]["status"] = "FAILED"
                target["readback"]["errors"] = errors
                raise BatchFailure(f"{ident} review: readback failed: {'; '.join(errors)}")
            target["readback"]["status"] = "PASSED"
            report["review_readbacks_passed"] += 1
            write_report()

        count = call("get_function_count", WORK / "pre_save_function_count.json")
        report["function_counts"]["pre_save"] = count["function_count"]
        if count["function_count"] != EXPECTED_COUNT:
            raise BatchFailure(f"pre-save function count {count['function_count']} != {EXPECTED_COUNT}")
        report["tokens"]["pre_save"] = call("get_change_token", WORK / "pre_save_change_token.json")
        report["status"] = "SAVING"
        report["save"].update({"called": True, "calls": 1})
        write_report()
        save = call("save_program", WORK / "save_program.json")
        report["save"]["response"] = save
        final_token = call("get_change_token", WORK / "final_change_token.json")
        report["tokens"]["final"] = final_token
        report["final_revision"] = final_token["token"]
        final_count = call("get_function_count", WORK / "final_function_count.json")
        report["function_counts"]["final"] = final_count["function_count"]
        if final_count["function_count"] != EXPECTED_COUNT:
            raise BatchFailure(f"final function count {final_count['function_count']} != {EXPECTED_COUNT}")
        if final_token.get("unsaved_changes") is not False:
            raise BatchFailure(f"unsaved changes remain after save: {final_token}")
        report["save"].update({"success": True, "status": "SAVED", "token": final_token["token"], "unsaved_changes": False})
        report["status"] = "SAVED"
        for target in list(report["targets"].values()) + list(report["reviews"].values()):
            target["save"]["status"] = "SAVED"
            target["save"]["revision"] = final_token["token"]
        write_report()
        print(json.dumps({
            "batch": "T07", "status": "SAVED", "main_applied": report["main_applied"],
            "standalone_renames": report["standalone_renames"], "standalone_plate_comments": report["standalone_plate_comments"],
            "inline_raw_comments": report["inline_raw_comments"], "raw_fallbacks": report["raw_no_function_fallback_comments"],
            "main_already_matching": report["main_already_matching"], "main_skipped": report["main_skipped"],
            "reviews_applied": report["reviews_applied"], "reviews_already_matching": report["reviews_already_matching"],
            "reviews_skipped": report["reviews_skipped"], "skipped": report["skipped"],
            "function_creations": 0, "readbacks": [report["main_readbacks_passed"], report["review_readbacks_passed"]],
            "save": "SAVED", "final_revision": report["final_revision"],
        }, indent=2))
        return 0
    except Exception as error:
        report["status"] = "ABORTED_NOT_SAVED" if not report["save"]["called"] else "FAILED_AFTER_SAVE_CALL"
        report["error"] = str(error)
        report["failed"] += 1
        report["not_attempted"] = sum(
            1 for row in manifest if report["targets"].get(row["id"], {}).get("edit", {}).get("status") == "NOT_ATTEMPTED"
            and report["targets"].get(row["id"], {}).get("preflight", {}).get("status") not in ("ALREADY_MATCHING", "SKIP_REVIEW"))
        for target in list(report["targets"].values()) + list(report["reviews"].values()):
            if target["edit"]["status"] == "NOT_ATTEMPTED" and target["preflight"]["status"] not in ("ALREADY_MATCHING", "SKIP_REVIEW"):
                target["edit"]["status"] = "NOT_ATTEMPTED_AFTER_ABORT"
            target["save"]["status"] = "NOT_SAVED"
        try:
            abort = call("get_change_token", WORK / "abort_change_token.json")
            report["tokens"]["abort"] = abort
            report["final_revision"] = abort["token"]
        except Exception as token_error:
            report["token_readback_error"] = str(token_error)
        write_report()
        print(json.dumps({"batch": "T07", "status": report["status"], "error": str(error),
                          "main_applied": report["main_applied"], "reviews_applied": report["reviews_applied"],
                          "standalone_renames": report["standalone_renames"], "inline_raw_comments": report["inline_raw_comments"],
                          "skipped": report["main_skipped"] + report["reviews_skipped"], "not_attempted": report["not_attempted"],
                          "save": report["save"], "final_revision": report["final_revision"]}, indent=2))
        return 1


if __name__ == "__main__":
    sys.exit(main())
