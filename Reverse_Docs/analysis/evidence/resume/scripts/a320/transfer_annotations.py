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
PROGRAM = "/7days_a320.bin"
IMAGE_BASE = 0x80A00000
EXPECTED_FUNCTION_COUNT = 2741
BATCHES = {
    1: ("T01_B03_parts1_2.jsonl", 48),
    2: ("T02_B03_part3_divide_part4.jsonl", 24),
    3: ("T03_ABS_B04_part1.jsonl", 37),
    4: ("T04_B04_part2_B05_part1.jsonl", 50),
    5: ("T05_B05_part2_B06_part1.jsonl", 50),
    6: ("T06_B06_part2_SDT.jsonl", 34),
}
COMMENT_KINDS = ("plate", "pre", "eol", "post", "repeatable")


class BatchFailure(Exception):
    pass


def relative(path):
    return str(path.relative_to(ROOT))


def successful(data):
    if not isinstance(data, dict):
        return True
    if data.get("success") is False or data.get("saved") is False or data.get("error"):
        return False
    return str(data.get("status", "")).lower() not in {"error", "failed", "failure"}


def normalized_address(value):
    return value.lower().removeprefix("0x")


def annotations(annotation):
    return {kind: annotation.get(kind) for kind in COMMENT_KINDS}


def has_annotations(annotation):
    return any(annotation.get(kind) is not None for kind in COMMENT_KINDS) or annotation.get("comment") is not None


def normalized_signature(signature, name):
    return signature.replace(name, "<name>", 1) if signature else signature


def evaluate_annotation(annotation, expected_kind, expected_comment, allowed_same_comments, other_expected):
    for kind in COMMENT_KINDS:
        if kind == expected_kind:
            continue
        value = annotation.get(kind)
        if value is not None and value != other_expected.get(kind):
            return "CONFLICT", f"unexpected {kind} annotation requires review"
    if annotation.get("comment") is not None and not any(annotation.get(kind) is not None for kind in COMMENT_KINDS):
        return "CONFLICT", "untyped prior annotation requires review"
    current = annotation.get(expected_kind)
    if current is None:
        return "EMPTY", "desired annotation is missing"
    if current == expected_comment:
        return "MATCHING", "desired annotation already matches"
    if current in allowed_same_comments:
        return "REPLACE", "shared-address annotation belongs to another manifest row"
    return "CONFLICT", f"pre-existing {expected_kind} annotation requires review"


def main():
    parser = argparse.ArgumentParser()
    parser.add_argument("batch", type=int, choices=sorted(BATCHES))
    parser.add_argument("--preflight-only", action="store_true")
    parser.add_argument("--resume", action="store_true")
    args = parser.parse_args()
    batch = args.batch
    manifest_name, expected_count = BATCHES[batch]
    manifest_path = OUT / manifest_name
    work = ROOT / f".agent_work/a320/transfer_T{batch:02d}"
    report_json = OUT / f"mips_T{batch:02d}_writeback.json"
    report_md = OUT / f"mips_T{batch:02d}_writeback.md"
    conflicts_path = OUT / f"mips_T{batch:02d}_conflicts.jsonl"
    work.mkdir(parents=True, exist_ok=True)
    manifest = [json.loads(line) for line in manifest_path.read_text().splitlines() if line.strip()]
    if len(manifest) != expected_count:
        raise BatchFailure(f"{manifest_name}: expected {expected_count} rows, got {len(manifest)}")
    if len({row["id"] for row in manifest}) != expected_count:
        raise BatchFailure(f"{manifest_name}: duplicate IDs")
    if any(row["program"] != PROGRAM or row["function_creation"] is not False for row in manifest):
        raise BatchFailure(f"{manifest_name}: invalid program or function-creation flag")
    if any(row["class"] == "UNRESOLVED" for row in manifest):
        raise BatchFailure(f"{manifest_name}: unresolved row is not transferable")
    if any(row["actions"] not in (["preflight_then_rename_and_plate"], ["instruction_comment_only"]) for row in manifest):
        raise BatchFailure(f"{manifest_name}: unsupported action")
    if any(row["comment"].startswith(f"from ARM {row['arm_addr']}, CONFIRMED, <") is False or not row["comment"].endswith(f"[{row['id']}]") for row in manifest):
        raise BatchFailure(f"{manifest_name}: comment provenance mismatch")
    if {"XBB-357", "XBB-363", "XBB-549"}.intersection(row["id"] for row in manifest):
        raise BatchFailure(f"{manifest_name}: excluded row present")

    report = {
        "batch": f"T{batch:02d}", "program": PROGRAM, "manifest": relative(manifest_path),
        "status": "PREFLIGHT", "entries": expected_count,
        "permitted_operations": ["rename_function", "set_comment(type=plate)", "set_comment(type=eol)", "save_program"],
        "function_creations": 0, "standalone_renames": 0, "standalone_plate_comments": 0,
        "inline_raw_comments": 0, "raw_no_function_fallback_comments": 0,
        "applied_targets": 0, "already_matching": 0, "skipped": 0, "failed": 0,
        "not_attempted": 0, "readbacks_passed": 0, "fresh_decompilations": 0,
        "function_counts": {}, "tokens": {}, "save": {"called": False, "success": False, "status": "NOT_CALLED", "calls": 0},
        "final_revision": None, "targets": {}, "conflicts": [],
    }
    if args.resume:
        prior_attempts = sorted(work.glob("aborted_attempt_*.json"))
        if not prior_attempts:
            raise BatchFailure("--resume requires an archived aborted attempt")
        report["recovery"] = {"resume_from": relative(prior_attempts[-1])}
    canonical_image = (ROOT / "Raw_Binaries/7days_a320.bin").read_bytes()
    report["canonical_image_sha256"] = hashlib.sha256(canonical_image).hexdigest()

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
            raise BatchFailure(f"{endpoint} returned non-JSON data at {relative(output)}") from error
        if not successful(data):
            raise BatchFailure(f"{endpoint} failed for {output.name}: {data}")
        return data

    def write_conflicts():
        if report["conflicts"]:
            conflicts_path.write_text("".join(json.dumps(row, ensure_ascii=False) + "\n" for row in report["conflicts"]))
        elif conflicts_path.exists():
            conflicts_path.unlink()

    def write_report():
        report_json.write_text(json.dumps(report, indent=2, ensure_ascii=False) + "\n")
        lines = [
            f"# MIPS T{batch:02d} annotation writeback", "",
            f"Program: `{PROGRAM}`. Manifest: `{manifest_name}`. Annotation transfer only; zero function creations.", "",
            f"- Status: {report['status']}",
            f"- Entries: {report['entries']}",
            f"- Applied targets: {report['applied_targets']}",
            f"- Standalone renames: {report['standalone_renames']}",
            f"- Standalone plate comments: {report['standalone_plate_comments']}",
            f"- Inline/raw instruction comments: {report['inline_raw_comments']}",
            f"- Raw no-function fallback comments: {report['raw_no_function_fallback_comments']}",
            f"- Already matching: {report['already_matching']}",
            f"- Skipped for A0 review: {report['skipped']}",
            f"- Failed: {report['failed']}",
            f"- Not attempted: {report['not_attempted']}",
            f"- Readbacks passed: {report['readbacks_passed']}",
            f"- Fresh decompilations: {report['fresh_decompilations']}",
            f"- Function creations: {report['function_creations']}",
            f"- Save status: {report['save']['status']} (calls={report['save']['calls']})",
            f"- Final revision: `{report['final_revision']}`",
            f"- Function counts: {report['function_counts']}",
            f"- Conflicts: {relative(conflicts_path) if report['conflicts'] else 'none'}", "",
            "| ID | MIPS | Preflight | Edit | Readback | Save |",
            "|---|---:|---|---|---|---|",
        ]
        for row in manifest:
            target = report["targets"].get(row["id"], {})
            lines.append(
                f"| {row['id']} | `{row['mips_addr']}` | {target.get('preflight', {}).get('status', 'NOT_CHECKED')} | "
                f"{target.get('edit', {}).get('status', 'NOT_ATTEMPTED')} | {target.get('readback', {}).get('status', 'NOT_ATTEMPTED')} | "
                f"{target.get('save', {}).get('status', 'NOT_CALLED')} |")
        lines += ["", f"Machine-readable target states and response caches are in `{relative(report_json)}` and `{relative(work)}`. Token drift alone is not treated as failure.", ""]
        report_md.write_text("\n".join(lines))
        write_conflicts()

    def read_bytes(row, target, phase):
        pre = target["preflight"]
        start = int(pre["byte_start"], 16)
        length = pre["byte_length"]
        path = work / f"{phase}_bytes_{row['id']}.json"
        data = call("read_memory", path, address=pre["byte_start"], length=length)
        live = bytes.fromhex(data["hex"])
        if len(live) != length or data.get("length") != length or bytes(data["data"]) != live:
            raise BatchFailure(f"{row['id']}: {phase} memory length/content encoding mismatch")
        offset = start - IMAGE_BASE
        canonical = canonical_image[offset:offset + length]
        if offset < 0 or len(canonical) != length or live != canonical:
            raise BatchFailure(f"{row['id']}: {phase} bytes differ from canonical image")
        digest = hashlib.sha256(live).hexdigest()
        if phase == "pre":
            pre["bytes_cache"] = relative(path)
            pre["bytes_sha256"] = digest
        else:
            if digest != pre["bytes_sha256"]:
                raise BatchFailure(f"{row['id']}: body bytes changed")
            target["readback"]["bytes_cache"] = relative(path)
            target["readback"]["bytes_sha256"] = digest
            target["readback"]["bytes_unchanged"] = True

    try:
        token = call("get_change_token", work / "preflight_change_token.json")
        report["tokens"]["preflight"] = token
        if token.get("unsaved_changes") is not False and not args.resume:
            raise BatchFailure(f"preflight has unsaved changes: {token}")
        count = call("get_function_count", work / "preflight_function_count.json")
        report["function_counts"]["preflight"] = count["function_count"]
        if count["function_count"] != EXPECTED_FUNCTION_COUNT:
            raise BatchFailure(f"preflight function count {count['function_count']} != {EXPECTED_FUNCTION_COUNT}")

        addresses = [row["mips_addr"] for row in manifest]
        pre_functions = {}
        for page, start in enumerate(range(0, len(manifest), 20), 1):
            chunk = manifest[start:start + 20]
            data = call("get_functions", work / f"preflight_functions_{page:02d}.json",
                        functions=",".join(row["mips_addr"] for row in chunk),
                        fields="signature,entry_point,body_start,body_end,plate_comment,comments",
                        include_call_context="false", variant="default")
            pre_functions.update(data["functions"])
        comment_data = call("get_comment", work / "preflight_comments.json", addresses=",".join(addresses))
        if comment_data.get("requested") != expected_count or comment_data.get("returned") != expected_count:
            raise BatchFailure("preflight comment response does not cover every target")
        pre_comments = {"0x" + row["address"]: row for row in comment_data["results"]}

        standalone_rows = [row for row in manifest if row["actions"] == ["preflight_then_rename_and_plate"]]
        proposed_names = {}
        for page, start in enumerate(range(0, len(standalone_rows), 20), 1):
            chunk = standalone_rows[start:start + 20]
            data = call("get_functions", work / f"preflight_proposed_names_{page:02d}.json",
                        functions=",".join(row["proposed_name"] for row in chunk),
                        fields="entry_point", include_call_context="false", variant="default")
            proposed_names.update(data["functions"])

        address_rows = {}
        for row in manifest:
            address_rows.setdefault(row["mips_addr"], []).append(row)

        def expected_kind_for(row):
            function = pre_functions[row["mips_addr"]]
            exact = "error" not in function and normalized_address(function.get("entry_point", "")) == normalized_address(row["mips_addr"])
            return "plate" if row["actions"] == ["preflight_then_rename_and_plate"] and exact else "eol"

        for row in manifest:
            ident, address = row["id"], row["mips_addr"]
            addr = normalized_address(address)
            function = pre_functions.get(address)
            annotation = pre_comments.get(address)
            if function is None or annotation is None:
                raise BatchFailure(f"{ident}: incomplete identity response")
            old_annotations = annotations(annotation)
            function_error = function.get("error")
            if function_error and "Function not found" not in function_error:
                raise BatchFailure(f"{ident}: function identity error: {function_error}")
            exact_function = bool(function_error is None and normalized_address(function.get("entry_point", "")) == addr)
            containing_function = bool(function_error is None and not exact_function)
            standalone_action = row["actions"] == ["preflight_then_rename_and_plate"]
            comment_kind = "plate" if standalone_action and exact_function else "eol"
            sibling_rows = address_rows[address]
            same_kind_rows = [sibling for sibling in sibling_rows if expected_kind_for(sibling) == comment_kind]
            canonical_same = same_kind_rows[0]
            duplicate_later = len(same_kind_rows) > 1 and canonical_same["id"] != ident
            allowed_same_comments = {sibling["comment"] for sibling in same_kind_rows}
            other_expected = {
                expected_kind_for(sibling): sibling["comment"]
                for sibling in sibling_rows if expected_kind_for(sibling) != comment_kind
            }
            annotation_state, annotation_reason = evaluate_annotation(
                annotation, comment_kind, row["comment"], allowed_same_comments, other_expected)
            rename_required = False
            status, reason = None, None
            canonical_duplicate_id = canonical_same["id"] if duplicate_later else None
            proposed_collision = proposed_names.get(row["proposed_name"])
            collision = False
            if standalone_action and exact_function:
                if proposed_collision is None:
                    raise BatchFailure(f"{ident}: missing proposed-name response")
                if "error" not in proposed_collision:
                    collision = normalized_address(proposed_collision.get("entry_point", "")) != addr
                elif "Function not found" not in proposed_collision["error"]:
                    raise BatchFailure(f"{ident}: proposed-name query error: {proposed_collision['error']}")
            if duplicate_later:
                status, reason = "SKIP_REVIEW", f"duplicate {comment_kind} annotation; canonical row {canonical_same['id']} owns the shared address"
            elif collision:
                status, reason = "SKIP_REVIEW", f"proposed name is used at {proposed_collision.get('entry_point')}"
            elif standalone_action and exact_function:
                current_name = function.get("name", "")
                default_name = current_name == f"FUN_{addr}"
                desired_name = current_name == row["proposed_name"]
                sibling_name = current_name in {sibling["proposed_name"] for sibling in same_kind_rows}
                if not default_name and not desired_name and not sibling_name:
                    status, reason = "SKIP_REVIEW", f"existing user name {current_name}"
                elif annotation_state == "CONFLICT":
                    status, reason = "SKIP_REVIEW", f"{annotation_reason}: {old_annotations}"
                elif desired_name and annotation_state == "MATCHING":
                    status, reason = "ALREADY_MATCHING", "standalone name, plate and sibling annotations already match"
                else:
                    rename_required = not desired_name
                    status = "ELIGIBLE_RENAME_PLATE" if rename_required else "ELIGIBLE_PLATE_ONLY"
                    reason = annotation_reason if not rename_required else "default or manifest-owned standalone identity"
            else:
                if annotation_state == "CONFLICT":
                    status, reason = "SKIP_REVIEW", f"{annotation_reason}: {old_annotations}"
                elif annotation_state == "MATCHING":
                    status, reason = "ALREADY_MATCHING", "instruction comment and sibling annotations already match"
                elif annotation_state == "REPLACE":
                    status, reason = "ELIGIBLE_DUPLICATE_RECOVERY", annotation_reason
                elif function_error:
                    status, reason = "ELIGIBLE_RAW_FALLBACK", "no function at or containing target"
                elif containing_function:
                    status, reason = "ELIGIBLE_EOL_CONTAINING", "instruction site within containing function"
                else:
                    status, reason = "ELIGIBLE_EOL", "instruction-only target"
            if function_error:
                byte_start, byte_length = address, 4
                body_start = body_end = None
            else:
                body_start, body_end = function["body_start"], function["body_end"]
                byte_start = body_start
                byte_length = int(body_end, 16) - int(body_start, 16) + 1
                if byte_length <= 0:
                    raise BatchFailure(f"{ident}: invalid function body bounds")
            target = {
                "mips_addr": address, "arm_addr": row["arm_addr"], "proposed_name": row["proposed_name"],
                "preflight": {
                    "status": status, "reason": reason, "name": function.get("name"),
                    "signature": function.get("signature"), "entry_point": function.get("entry_point"),
                    "body_start": body_start, "body_end": body_end, "function_error": function_error,
                    "annotations": old_annotations, "generic_comment": annotation.get("comment"),
                    "comment_kind": comment_kind, "rename_required": rename_required,
                    "canonical_duplicate_id": canonical_duplicate_id,
                    "exact_function": exact_function, "containing_function": containing_function,
                    "byte_start": byte_start, "byte_length": byte_length,
                },
                "edit": {"status": "NOT_ATTEMPTED"}, "readback": {"status": "NOT_ATTEMPTED"},
                "save": {"status": "NOT_CALLED"},
            }
            report["targets"][ident] = target
            if status == "ALREADY_MATCHING":
                target["edit"]["status"] = "ALREADY_MATCHING"
                report["already_matching"] += 1
            elif status == "SKIP_REVIEW":
                target["edit"]["status"] = "SKIPPED_REVIEW"
                report["skipped"] += 1
                report["conflicts"].append({
                    "id": ident, "mips_addr": address, "review": "REVIEW: target skipped without overwrite",
                    "reason": reason, "existing_name": function.get("name"), "existing_annotations": old_annotations,
                    "proposed_name": row["proposed_name"], "proposed_comment": row["comment"],
                    "status": "proposed", "owner": "A2", "actions_applied": [],
                })
            read_bytes(row, target, "pre")

        report["status"] = "PREFLIGHT_PASSED"
        write_report()
        if args.preflight_only:
            print(json.dumps({key: report[key] for key in ("batch", "status", "entries", "already_matching", "skipped", "function_creations")}, indent=2))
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
                    rename = call("rename_function", work / f"edit_rename_{ident}.json",
                                  function=row["mips_addr"], new_name=row["proposed_name"], strict_mode="off")
                    target["edit"]["rename_cache"] = relative(work / f"edit_rename_{ident}.json")
                    target["edit"]["rename_completed"] = True
                    report["standalone_renames"] += 1
                target["edit"]["status"] = "COMMENTING"
                write_report()
                comment = call("set_comment", work / f"edit_comment_{ident}.json",
                               address=row["mips_addr"], comment=row["comment"], type=pre["comment_kind"])
                target["edit"]["comment_cache"] = relative(work / f"edit_comment_{ident}.json")
                target["edit"]["comment_completed"] = True
                if pre["comment_kind"] == "plate":
                    report["standalone_plate_comments"] += 1
                else:
                    report["inline_raw_comments"] += 1
                    if pre["function_error"]:
                        report["raw_no_function_fallback_comments"] += 1
                target["edit"]["status"] = "EDITED"
                report["applied_targets"] += 1
                write_report()
            except BatchFailure as error:
                target["edit"]["status"] = "COMMENT_FAILED_AFTER_RENAME" if target["edit"].get("rename_completed") and not target["edit"].get("comment_completed") else "EDIT_FAILED"
                target["edit"]["error"] = str(error)
                raise

        report["status"] = "VERIFYING"
        write_report()
        existing = {}
        for row in manifest:
            function = pre_functions[row["mips_addr"]]
            if "error" not in function:
                existing[function["entry_point"]] = row["mips_addr"]
        for number, (entry, address) in enumerate(existing.items(), 1):
            call("force_decompile", work / f"force_decompile_{number:03d}_{entry}.json", function=address, variant="default")
            report["fresh_decompilations"] += 1

        post_functions = {}
        for page, start in enumerate(range(0, len(manifest), 20), 1):
            chunk = manifest[start:start + 20]
            data = call("get_functions", work / f"post_functions_{page:02d}.json",
                        functions=",".join(row["mips_addr"] for row in chunk),
                        fields="signature,entry_point,body_start,body_end,decompiled_code",
                        include_call_context="false", variant="default")
            post_functions.update(data["functions"])
        post_comment_data = call("get_comment", work / "post_comments.json", addresses=",".join(addresses))
        if post_comment_data.get("requested") != expected_count or post_comment_data.get("returned") != expected_count:
            raise BatchFailure("post comment response does not cover every target")
        post_comments = {"0x" + row["address"]: row for row in post_comment_data["results"]}

        approved_containing_names = {
            normalized_address(target["preflight"]["entry_point"]): target["proposed_name"]
            for target in report["targets"].values()
            if target["preflight"]["comment_kind"] == "plate"
            and target["edit"]["status"] in ("EDITED", "ALREADY_MATCHING")
        }
        expected_final_comments = {}
        for row in manifest:
            target = report["targets"][row["id"]]
            pre = target["preflight"]
            if pre["canonical_duplicate_id"] or pre["status"] == "SKIP_REVIEW":
                continue
            expected_final_comments.setdefault(row["mips_addr"], {}).setdefault(pre["comment_kind"], row["comment"])
        for row in manifest:
            ident, address = row["id"], row["mips_addr"]
            target = report["targets"][ident]
            pre = target["preflight"]
            pre_function = pre_functions[address]
            current = post_functions.get(address)
            annotation = post_comments.get(address)
            if current is None or annotation is None:
                raise BatchFailure(f"{ident}: incomplete post-readback")
            errors = []
            if pre["function_error"]:
                if "error" not in current or "Function not found" not in current["error"]:
                    errors.append("raw fallback acquired a function")
            else:
                if "error" in current:
                    errors.append(f"function missing: {current['error']}")
                else:
                    for field in ("entry_point", "body_start", "body_end"):
                        if current.get(field) != pre_function.get(field):
                            errors.append(f"{field} changed")
                    old_signature = normalized_signature(pre_function.get("signature", ""), pre_function.get("name", ""))
                    new_signature = normalized_signature(current.get("signature", ""), current.get("name", ""))
                    if old_signature != new_signature:
                        errors.append("signature changed beyond approved name")
                    if not current.get("decompiled_code"):
                        errors.append("fresh decompiled code is empty")
            if pre["status"] == "SKIP_REVIEW":
                if pre["canonical_duplicate_id"]:
                    canonical = report["targets"][pre["canonical_duplicate_id"]]
                    expected_name = canonical["proposed_name"] if canonical["preflight"]["comment_kind"] == "plate" else pre_function.get("name")
                    if "error" not in pre_function and "error" not in current and current.get("name") != expected_name:
                        errors.append("canonical standalone name mismatch at duplicate address")
                    for kind in COMMENT_KINDS:
                        expected = expected_final_comments.get(address, {}).get(kind)
                        if expected is not None:
                            if annotation.get(kind) != expected:
                                errors.append(f"canonical {kind} comment mismatch at duplicate address")
                        elif annotation.get(kind) != pre["annotations"].get(kind):
                            errors.append(f"unrelated {kind} annotation changed at duplicate address")
                else:
                    if "error" not in pre_function and "error" not in current and current.get("name") != pre_function.get("name"):
                        errors.append("conflicting function name changed")
                    if annotations(annotation) != pre["annotations"] or annotation.get("comment") != pre["generic_comment"]:
                        errors.append("conflicting annotations changed")
            elif pre["comment_kind"] == "plate":
                if "error" in current or current.get("name") != row["proposed_name"]:
                    errors.append("standalone name mismatch")
                if annotation.get("plate") != row["comment"]:
                    errors.append("plate comment mismatch")
            else:
                if annotation.get("eol") != row["comment"]:
                    errors.append("EOL comment mismatch")
                if "error" not in pre_function and "error" not in current:
                    approved_name = approved_containing_names.get(normalized_address(pre_function["entry_point"]))
                    if current.get("name") != pre_function.get("name") and current.get("name") != approved_name:
                        errors.append("containing function was renamed outside the approved manifest")
            target["readback"]["function_cache_identity"] = {
                "name": current.get("name"), "entry_point": current.get("entry_point"),
                "body_start": current.get("body_start"), "body_end": current.get("body_end"),
                "error": current.get("error"),
            }
            target["readback"]["annotations"] = annotations(annotation)
            target["readback"]["fresh_decompilation"] = "error" not in current
            read_bytes(row, target, "post")
            if errors:
                target["readback"]["status"] = "FAILED"
                target["readback"]["errors"] = errors
                raise BatchFailure(f"{ident}: readback failed: {'; '.join(errors)}")
            target["readback"]["status"] = "PASSED"
            report["readbacks_passed"] += 1
            write_report()

        pre_save_count = call("get_function_count", work / "pre_save_function_count.json")
        report["function_counts"]["pre_save"] = pre_save_count["function_count"]
        if pre_save_count["function_count"] != EXPECTED_FUNCTION_COUNT:
            raise BatchFailure(f"pre-save function count {pre_save_count['function_count']} != {EXPECTED_FUNCTION_COUNT}")
        pre_save_token = call("get_change_token", work / "pre_save_change_token.json")
        report["tokens"]["pre_save"] = pre_save_token
        report["status"] = "SAVING"
        report["save"]["called"] = True
        report["save"]["calls"] = 1
        write_report()
        save = call("save_program", work / "save_program.json")
        report["save"]["response_cache"] = relative(work / "save_program.json")
        report["save"]["response"] = save
        final_token = call("get_change_token", work / "final_change_token.json")
        report["tokens"]["final"] = final_token
        report["final_revision"] = final_token["token"]
        final_count = call("get_function_count", work / "final_function_count.json")
        report["function_counts"]["final"] = final_count["function_count"]
        if final_count["function_count"] != EXPECTED_FUNCTION_COUNT:
            raise BatchFailure(f"final function count {final_count['function_count']} != {EXPECTED_FUNCTION_COUNT}")
        if final_token.get("unsaved_changes") is not False:
            raise BatchFailure(f"unsaved changes remain after save: {final_token}")
        report["save"]["success"] = True
        report["save"]["status"] = "SAVED"
        report["save"]["token"] = final_token["token"]
        report["save"]["unsaved_changes"] = False
        report["status"] = "SAVED"
        for target in report["targets"].values():
            target["save"]["status"] = "SAVED"
            target["save"]["revision"] = final_token["token"]
        write_report()
        print(json.dumps({
            "batch": report["batch"], "status": report["status"], "applied_targets": report["applied_targets"],
            "standalone_renames": report["standalone_renames"], "standalone_plate_comments": report["standalone_plate_comments"],
            "inline_raw_comments": report["inline_raw_comments"], "raw_fallbacks": report["raw_no_function_fallback_comments"],
            "already_matching": report["already_matching"], "skipped": report["skipped"],
            "function_creations": report["function_creations"], "readbacks_passed": report["readbacks_passed"],
            "save": report["save"]["status"], "final_revision": report["final_revision"],
        }, indent=2))
        return 0
    except Exception as error:
        report["status"] = "ABORTED_NOT_SAVED" if not report["save"]["called"] else "FAILED_AFTER_SAVE_CALL"
        report["error"] = str(error)
        report["failed"] += 1
        report["not_attempted"] = sum(
            1 for row in manifest
            if report["targets"].get(row["id"], {}).get("edit", {}).get("status") == "NOT_ATTEMPTED"
            and report["targets"].get(row["id"], {}).get("preflight", {}).get("status") not in ("ALREADY_MATCHING", "SKIP_REVIEW"))
        for row in manifest:
            target = report["targets"].get(row["id"])
            if not target:
                continue
            if target["edit"]["status"] == "NOT_ATTEMPTED" and target["preflight"]["status"] not in ("ALREADY_MATCHING", "SKIP_REVIEW"):
                target["edit"]["status"] = "NOT_ATTEMPTED_AFTER_ABORT"
            target["save"]["status"] = "NOT_SAVED"
        try:
            abort_token = call("get_change_token", work / "abort_change_token.json")
            report["tokens"]["abort"] = abort_token
            report["final_revision"] = abort_token["token"]
        except Exception as token_error:
            report["token_readback_error"] = str(token_error)
        write_report()
        print(json.dumps({
            "batch": report["batch"], "status": report["status"], "error": str(error),
            "applied_targets": report["applied_targets"], "standalone_renames": report["standalone_renames"],
            "standalone_plate_comments": report["standalone_plate_comments"], "inline_raw_comments": report["inline_raw_comments"],
            "already_matching": report["already_matching"], "skipped": report["skipped"],
            "not_attempted": report["not_attempted"], "save": report["save"], "final_revision": report["final_revision"],
        }, indent=2))
        return 1


if __name__ == "__main__":
    sys.exit(main())
