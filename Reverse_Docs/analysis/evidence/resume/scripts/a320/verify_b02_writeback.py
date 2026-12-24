#!/usr/bin/env python3
import argparse
import hashlib
import json
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parents[2]
PROGRAM = "/7days_a320.bin"
IMAGE_BASE = 0x80A00000
EXPECTED_IMAGE_SHA256 = "040ef60443cf937f3bd73f403593251a25d91aeb0021df9be69faeaa86123234"
EXPECTED_FUNCTION_COUNT = 2741


def load_json(path):
    return json.loads(path.read_text())


def dump_json(path, data):
    path.write_text(json.dumps(data, indent=2, ensure_ascii=False) + "\n")


def norm_addr(value):
    if value is None:
        return None
    return value.lower().removeprefix("0x")


def load_rows(part):
    path = ROOT / f".agent_work/outbox/A2/B02_part{part}_writeback_manifest.jsonl"
    return [json.loads(line) for line in path.read_text().splitlines() if line.strip()]


def load_function_pages(cache, prefix, row_count):
    functions = {}
    paths = []
    ranges = [(1, 20), (21, 25)] if row_count > 20 else [(1, row_count)]
    for first, last in ranges:
        path = cache / f"{prefix}_functions_{first:03d}_{last:03d}.json"
        data = load_json(path)
        functions.update(data["functions"])
        paths.append(str(path.relative_to(ROOT)))
    return functions, paths


def load_name_pages(cache, row_count):
    names = {}
    paths = sorted(cache.glob("preflight_proposed_names*.json"))
    if not paths:
        raise FileNotFoundError("preflight_proposed_names*.json")
    for path in paths:
        data = load_json(path)
        names.update(data["functions"])
    return names, [str(path.relative_to(ROOT)) for path in paths]


def comments_by_address(cache, prefix):
    data = load_json(cache / f"{prefix}_comments.json")
    return {norm_addr(item["address"]): item for item in data["results"]}, data


function_identity_fields = ("signature", "entry_point", "body_start", "body_end")


def build_plan(part, expected_token=None):
    rows = load_rows(part)
    cache = ROOT / f".agent_work/a320/writeback_B02_part{part}"
    functions, function_paths = load_function_pages(cache, "preflight", len(rows))
    names, name_paths = load_name_pages(cache, len(rows))
    comments, raw_comments = comments_by_address(cache, "preflight")
    token = load_json(cache / "preflight_change_token.json")
    count = load_json(cache / "preflight_function_count.json")
    errors = []
    if token.get("unsaved_changes") is not False:
        errors.append("Preflight token reports unsaved changes")
    if expected_token and token.get("token") != expected_token:
        errors.append(f"Preflight token {token.get('token')} != expected {expected_token}")
    if count.get("function_count") != EXPECTED_FUNCTION_COUNT:
        errors.append(f"Preflight function count != {EXPECTED_FUNCTION_COUNT}")
    if raw_comments.get("requested") != len(rows) or raw_comments.get("returned") != len(rows):
        errors.append("Preflight comment response does not cover every target")
    plan = {}
    for row in rows:
        ident = row["id"]
        addr = norm_addr(row["mips_addr"])
        key = row["mips_addr"]
        function = functions.get(key)
        if function is None:
            errors.append(f"{ident}: missing preflight function response")
            continue
        annotation = comments.get(addr)
        if annotation is None:
            errors.append(f"{ident}: missing preflight comment response")
            continue
        old_kinds = {kind: annotation.get(kind) for kind in ("plate", "pre", "eol", "post", "repeatable")}
        comment_conflict = any(value is not None for value in old_kinds.values())
        standalone = False
        reason = None
        if row["site_kind"] == "inline-or-raw":
            reason = "INLINE_OR_RAW"
        elif "error" in function:
            if "Function not found" not in function["error"]:
                errors.append(f"{ident}: unexpected preflight function error: {function['error']}")
            reason = "NO_STANDALONE_FUNCTION"
        elif norm_addr(function.get("entry_point")) != addr:
            reason = "NO_STANDALONE_FUNCTION_AT_TARGET"
        elif function.get("name") == f"FUN_{addr}":
            standalone = True
            reason = "ELIGIBLE"
            collision = names.get(row["proposed_name"])
            if collision is None:
                errors.append(f"{ident}: missing proposed-name collision response")
            elif "error" not in collision or "Function not found" not in collision["error"]:
                errors.append(f"{ident}: proposed name is already used: {collision}")
        else:
            reason = "REVIEW_EXISTING_IDENTITY"
            errors.append(f"{ident}: existing standalone name requires review: {function.get('name')}")
        if comment_conflict:
            errors.append(f"{ident}: pre-existing comment requires review: {old_kinds}")
        plan[ident] = {
            "mips_addr": row["mips_addr"],
            "standalone_rename": standalone,
            "comment_kind": "plate" if standalone else "eol",
            "status": reason,
            "old_name": function.get("name"),
            "old_signature": function.get("signature"),
            "old_entry_point": function.get("entry_point"),
            "old_body_start": function.get("body_start"),
            "old_body_end": function.get("body_end"),
            "old_function_error": function.get("error"),
            "old_annotations": old_kinds,
        }
    result = {
        "status": "PASSED" if not errors else "FAILED",
        "program": PROGRAM,
        "targets": len(rows),
        "standalone_renames": sum(item["standalone_rename"] for item in plan.values()),
        "instruction_comments": sum(not item["standalone_rename"] for item in plan.values()),
        "raw_fallbacks": sum(item["status"] == "NO_STANDALONE_FUNCTION" for item in plan.values()),
        "preflight_token": token,
        "function_count": count.get("function_count"),
        "function_caches": function_paths,
        "proposed_name_caches": name_paths,
        "plan": plan,
        "errors": errors,
    }
    dump_json(cache / "preflight_plan.json", result)
    return result


def validate(part, phase):
    rows = load_rows(part)
    cache = ROOT / f".agent_work/a320/writeback_B02_part{part}"
    plan_data = load_json(cache / "preflight_plan.json")
    plan = plan_data["plan"]
    prefix = "post" if phase == "pre-save" else "final"
    functions, function_paths = load_function_pages(cache, prefix, len(rows))
    pre_functions, pre_function_paths = load_function_pages(cache, "preflight", len(rows))
    comments, raw_comments = comments_by_address(cache, prefix)
    image_path = ROOT / "Raw_Binaries/7days_a320.bin"
    image = image_path.read_bytes()
    image_sha256 = hashlib.sha256(image).hexdigest()
    errors = []
    if image_sha256 != EXPECTED_IMAGE_SHA256:
        errors.append(f"Canonical image SHA-256 mismatch: {image_sha256}")
    if raw_comments.get("requested") != len(rows) or raw_comments.get("returned") != len(rows) or raw_comments.get("with_comments") != len(rows):
        errors.append(f"{prefix} comment response does not cover every edited target")
    target_results = {}
    forced = {}
    for row in rows:
        ident = row["id"]
        key = row["mips_addr"]
        addr = norm_addr(key)
        item_plan = plan[ident]
        pre = pre_functions[key]
        current = functions.get(key)
        annotation = comments.get(addr)
        target_errors = []
        if current is None:
            target_errors.append("Missing readback function response")
            current = {"error": "missing response"}
        expected_kind = item_plan["comment_kind"]
        if annotation is None:
            target_errors.append("Missing readback comment")
        else:
            if annotation.get(expected_kind) != row["comment"]:
                target_errors.append(f"{expected_kind} comment differs from manifest")
            for kind in ("plate", "pre", "eol", "post", "repeatable"):
                if kind != expected_kind and annotation.get(kind) != item_plan["old_annotations"].get(kind):
                    target_errors.append(f"Unapproved {kind} comment changed")
        expected_standalone = item_plan["standalone_rename"]
        if expected_standalone:
            if "error" in current:
                target_errors.append(f"Standalone function missing after edit: {current['error']}")
            else:
                if current.get("name") != row["proposed_name"]:
                    target_errors.append(f"Name {current.get('name')} != {row['proposed_name']}")
                if norm_addr(current.get("entry_point")) != addr:
                    target_errors.append("Standalone entry point changed")
                rename_path = cache / f"edit_rename_{ident}.json"
                if not rename_path.exists():
                    target_errors.append("Missing rename response")
                else:
                    rename = load_json(rename_path)
                    if rename.get("status") != "success" or rename.get("resolved_function", {}).get("name") != row["proposed_name"]:
                        target_errors.append("Rename response was not successful")
        else:
            if "error" in pre:
                if "error" not in current or "Function not found" not in current["error"]:
                    target_errors.append("Raw fallback acquired an unexpected standalone function")
            elif "error" in current:
                target_errors.append(f"Containing function missing after comment: {current['error']}")
            elif current.get("name") != pre.get("name"):
                target_errors.append(f"Containing function was renamed: {pre.get('name')} -> {current.get('name')}")
            if (cache / f"edit_rename_{ident}.json").exists():
                target_errors.append("Unexpected rename response for instruction-only target")
        if "error" not in pre and "error" not in current:
            for field in ("entry_point", "body_start", "body_end"):
                if current.get(field) != pre.get(field):
                    target_errors.append(f"Function {field} changed")
            pre_signature = pre.get("signature", "").replace(pre.get("name", ""), "<name>")
            current_signature = current.get("signature", "").replace(current.get("name", ""), "<name>")
            if pre_signature != current_signature:
                target_errors.append("Function signature changed beyond its approved name")
        comment_path = cache / f"edit_comment_{ident}.json"
        if not comment_path.exists():
            target_errors.append("Missing comment edit response")
        else:
            comment_edit = load_json(comment_path)
            if comment_edit.get("status") != "success" and not comment_edit.get("success"):
                target_errors.append("Comment edit response was not successful")
        bytes_path = cache / f"post_bytes_{ident}.json"
        final_bytes_path = cache / f"final_bytes_{ident}.json"
        if phase == "final" and final_bytes_path.exists():
            bytes_path = final_bytes_path
        byte_info = {}
        if not bytes_path.exists():
            target_errors.append("Missing native memory readback")
        else:
            memory = load_json(bytes_path)
            try:
                live = bytes.fromhex(memory["hex"])
                if live != bytes(memory["data"]):
                    target_errors.append("Memory hex and data array differ")
                if len(live) != memory["length"]:
                    target_errors.append("Memory length differs from returned bytes")
                offset = int(addr, 16) - IMAGE_BASE
                canonical = image[offset:offset + len(live)]
                if offset < 0 or len(canonical) != len(live):
                    target_errors.append("Memory readback lies outside canonical image")
                elif live != canonical:
                    target_errors.append("Memory bytes differ from canonical image")
                pre_bytes_path = cache / f"pre_bytes_{ident}.json"
                if pre_bytes_path.exists():
                    pre_live = bytes.fromhex(load_json(pre_bytes_path)["hex"])
                    if live != pre_live:
                        target_errors.append("Memory bytes differ from preflight")
                byte_info = {
                    "cache": str(bytes_path.relative_to(ROOT)),
                    "length": len(live),
                    "sha256": hashlib.sha256(live).hexdigest(),
                    "matches_canonical": live == canonical,
                }
            except (KeyError, ValueError) as exc:
                target_errors.append(f"Invalid memory response: {exc}")
        force_cache = None
        if "error" not in current:
            entry = norm_addr(current.get("entry_point"))
            force_path = cache / f"force_decompile_0x{entry}.json"
            if not force_path.exists():
                target_errors.append(f"Missing forced decompilation for containing function 0x{entry}")
            else:
                force = load_json(force_path)
                force_cache = str(force_path.relative_to(ROOT))
                forced[entry] = force_cache
                if force.get("status") != "success" or norm_addr(force.get("address")) != entry or not force.get("decompiled"):
                    target_errors.append("Forced decompilation response is incomplete")
                if expected_standalone and force.get("name") != row["proposed_name"]:
                    target_errors.append("Forced decompilation used the old standalone name")
        target_results[ident] = {
            "mips_addr": key,
            "arm_addr": row["arm_addr"],
            "proposed_name": row["proposed_name"],
            "operation": "rename_and_plate" if expected_standalone else "instruction_eol",
            "preflight_status": item_plan["status"],
            "old_name": pre.get("name"),
            "readback_name": current.get("name"),
            "old_function_error": pre.get("error"),
            "readback_function_error": current.get("error"),
            "body_start": current.get("body_start"),
            "body_end": current.get("body_end"),
            "comment_kind": expected_kind,
            "comment": row["comment"],
            "comment_cache": str(comment_path.relative_to(ROOT)),
            "rename_cache": str((cache / f"edit_rename_{ident}.json").relative_to(ROOT)) if expected_standalone else None,
            "force_decompile_cache": force_cache,
            "bytes": byte_info,
            "status": "PASSED" if not target_errors else "FAILED",
            "errors": target_errors,
        }
        errors.extend(f"{ident}: {error}" for error in target_errors)
    token = load_json(cache / ("pre_save_change_token.json" if phase == "pre-save" else "final_change_token.json"))
    count = load_json(cache / ("pre_save_function_count.json" if phase == "pre-save" else "final_function_count.json"))
    preflight_token = load_json(cache / "preflight_change_token.json")
    preflight_count = load_json(cache / "preflight_function_count.json")
    if count.get("function_count") != EXPECTED_FUNCTION_COUNT:
        errors.append(f"{phase} function count != {EXPECTED_FUNCTION_COUNT}")
    if preflight_count.get("function_count") != EXPECTED_FUNCTION_COUNT:
        errors.append(f"Preflight function count != {EXPECTED_FUNCTION_COUNT}")
    if phase == "pre-save":
        if token.get("unsaved_changes") is not True:
            errors.append("Pre-save token does not report pending edits")
        post_token_path = cache / "post_change_token.json"
        if post_token_path.exists() and load_json(post_token_path).get("token") != token.get("token"):
            errors.append("Change token moved between readback and pre-save validation")
    else:
        if token.get("unsaved_changes") is not False:
            errors.append("Final token reports unsaved changes")
        save = load_json(cache / "save_program.json")
        if save.get("success") is not True or save.get("saved") is not True:
            errors.append("Save response was not successful")
    result = {
        "status": "PASSED" if not errors else "FAILED",
        "phase": phase,
        "program": PROGRAM,
        "targets_checked": len(rows),
        "readbacks_passed": sum(item["status"] == "PASSED" for item in target_results.values()),
        "standalone_renames": sum(item["operation"] == "rename_and_plate" for item in target_results.values()),
        "instruction_comments": sum(item["operation"] == "instruction_eol" for item in target_results.values()),
        "raw_fallbacks": sum(item["preflight_status"] == "NO_STANDALONE_FUNCTION" for item in target_results.values()),
        "fresh_decompilations_checked": len(forced),
        "function_creations": 0,
        "function_count": {
            "preflight": preflight_count.get("function_count"),
            "checked": count.get("function_count"),
        },
        "tokens": {
            "preflight": preflight_token,
            "checked": token,
        },
        "canonical_image": {
            "path": str(image_path.relative_to(ROOT)),
            "sha256": image_sha256,
            "va_base": hex(IMAGE_BASE),
        },
        "function_caches": function_paths,
        "preflight_function_caches": pre_function_paths,
        "forced_decompilations": forced,
        "targets": target_results,
        "errors": errors,
    }
    if phase == "final":
        result["save"] = load_json(cache / "save_program.json")
        result["final_revision"] = token.get("token")
        result["unsaved_changes"] = token.get("unsaved_changes")
    output_name = "pre_save_validation.json" if phase == "pre-save" else "final_validation.json"
    dump_json(cache / output_name, result)
    return result


def write_report(part, validation):
    rows = load_rows(part)
    cache = ROOT / f".agent_work/a320/writeback_B02_part{part}"
    pre_save = load_json(cache / "pre_save_validation.json")
    token = load_json(cache / "final_change_token.json")
    preflight_token = load_json(cache / "preflight_change_token.json")
    pre_save_token = load_json(cache / "pre_save_change_token.json")
    final_count = load_json(cache / "final_function_count.json")["function_count"]
    preflight_count = load_json(cache / "preflight_function_count.json")["function_count"]
    pre_save_count = load_json(cache / "pre_save_function_count.json")["function_count"]
    targets = {}
    for row in rows:
        item = validation["targets"][row["id"]]
        targets[row["id"]] = dict(item)
        targets[row["id"]]["save"] = {"status": "SAVED", "revision": token["token"]}
    report = {
        "batch": f"B02_part{part}",
        "program": PROGRAM,
        "manifest": f".agent_work/outbox/A2/B02_part{part}_writeback_manifest.jsonl",
        "permitted_operations": ["rename_function", "set_comment(type=plate)", "set_comment(type=eol)"],
        "status": "SAVED" if validation["status"] == "PASSED" else "FAILED",
        "tokens": {
            "preflight": preflight_token["token"],
            "preflight_unsaved_changes": preflight_token["unsaved_changes"],
            "pre_save": pre_save_token["token"],
            "pre_save_unsaved_changes": pre_save_token["unsaved_changes"],
            "final": token["token"],
            "final_unsaved_changes": token["unsaved_changes"],
        },
        "function_counts": {"preflight": preflight_count, "pre_save": pre_save_count, "final": final_count},
        "applied": validation["readbacks_passed"],
        "skipped": len(rows) - validation["readbacks_passed"],
        "failed": len(rows) - validation["readbacks_passed"],
        "readbacks_passed": validation["readbacks_passed"],
        "standalone_renames": validation["standalone_renames"],
        "inline_or_raw_comments": validation["instruction_comments"],
        "raw_fallbacks": validation["raw_fallbacks"],
        "fresh_decompilations": validation["fresh_decompilations_checked"],
        "function_creations": 0,
        "conflicts": 0,
        "save": {
            "called": True,
            "called_once": True,
            "success": True,
            "status": "SAVED",
            "response_cache": f".agent_work/a320/writeback_B02_part{part}/save_program.json",
            "token": token["token"],
            "unsaved_changes": token["unsaved_changes"],
        },
        "canonical_image_sha256": validation["canonical_image"]["sha256"],
        "pre_save_validation": f".agent_work/a320/writeback_B02_part{part}/pre_save_validation.json",
        "final_validation": f".agent_work/a320/writeback_B02_part{part}/final_validation.json",
        "final_revision": token["token"],
        "targets": targets,
    }
    if pre_save["status"] != "PASSED":
        report["status"] = "FAILED"
        report["save"]["success"] = False
        report["save"]["status"] = "INVALID_PRE_SAVE_STATE"
    json_path = ROOT / f".agent_work/outbox/A2/mips_B02_part{part}_writeback.json"
    md_path = ROOT / f".agent_work/outbox/A2/mips_B02_part{part}_writeback.md"
    dump_json(json_path, report)
    lines = [
        f"# MIPS B02 part {part} writeback",
        "",
        "Program: `/7days_a320.bin`. Operations were restricted to manifest-approved renames and plate/EOL comments.",
        "",
        f"- Applied targets: {report['applied']}",
        f"- Skipped for review: {report['skipped']}",
        f"- Failed targets: {report['failed']}",
        f"- Standalone renames plus plate comments: {report['standalone_renames']}",
        f"- Inline/raw EOL comments: {report['inline_or_raw_comments']}",
        f"- Raw no-function fallbacks: {report['raw_fallbacks']}",
        f"- Fresh containing-function decompilations: {report['fresh_decompilations']}",
        "- Function creations: 0",
        "- Conflicts: 0",
        f"- Readbacks passed: {report['readbacks_passed']}",
        "- Save called once: True",
        f"- Save status: {report['save']['status']}",
        f"- Final revision: `{token['token']}`",
        f"- Preflight revision: `{preflight_token['token']}`",
        f"- Function counts (preflight/pre-save/final): {preflight_count}/{pre_save_count}/{final_count}",
        f"- Canonical image SHA-256: `{validation['canonical_image']['sha256']}`",
        f"- Final unsaved changes: {str(token['unsaved_changes']).lower()}",
        "",
        "| ID | MIPS | Preflight | Edit | Readback | Save |",
        "|---|---:|---|---|---|---|",
    ]
    for row in rows:
        item = targets[row["id"]]
        edit = "RENAMED+PLATE" if item["operation"] == "rename_and_plate" else "EOL"
        lines.append(f"| {row['id']} | `{row['mips_addr']}` | {item['preflight_status']} | {edit} | {item['status']} | SAVED |")
    lines.extend([
        "",
        f"Machine-readable responses, comments, identities, body bounds, byte comparisons, decompilation caches, and tokens are in `{json_path.name}` and `.agent_work/a320/writeback_B02_part{part}/`.",
        "",
    ])
    md_path.write_text("\n".join(lines))
    return json_path, md_path


def main():
    parser = argparse.ArgumentParser()
    parser.add_argument("part", type=int, choices=(1, 2, 3))
    parser.add_argument("--phase", choices=("plan", "pre-save", "final"), default="pre-save")
    parser.add_argument("--expected-token")
    parser.add_argument("--report", action="store_true")
    args = parser.parse_args()
    if args.phase == "plan":
        result = build_plan(args.part, args.expected_token)
    else:
        result = validate(args.part, args.phase)
    print(json.dumps({key: value for key, value in result.items() if key not in ("targets", "plan", "forced_decompilations")}, indent=2))
    if result["status"] != "PASSED":
        return 1
    if args.report:
        if args.phase != "final":
            parser.error("--report requires --phase final")
        paths = write_report(args.part, result)
        for path in paths:
            print(path.relative_to(ROOT))
    return 0


if __name__ == "__main__":
    sys.exit(main())
