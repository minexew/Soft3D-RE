#!/usr/bin/env python3
import argparse
import csv
import hashlib
import json
import re
import struct
import urllib.parse
import urllib.request
from collections import defaultdict
from pathlib import Path

ROOT = Path(__file__).resolve().parents[2]
OUT = ROOT / ".agent_work" / "a320"
PROGRAM = "/7days_a320.bin"
BASE = 0x80A00000
IMPORT_STUB_HEX = "0100008c00000000"


def fetch(endpoint, **params):
    params = {"program": PROGRAM, **params}
    url = "http://127.0.0.1:8089/" + endpoint + "?" + urllib.parse.urlencode(params)
    opener = urllib.request.build_opener(urllib.request.ProxyHandler({}))
    with opener.open(url, timeout=60) as response:
        data = response.read()
    parsed = json.loads(data)
    path = OUT / (endpoint + ".json")
    path.write_bytes(data + (b"" if data.endswith(b"\n") else b"\n"))
    return parsed


def u32(data, offset):
    return struct.unpack_from("<I", data, offset)[0]


def i32(data, offset):
    return struct.unpack_from("<i", data, offset)[0]


def main():
    parser = argparse.ArgumentParser()
    parser.add_argument("--binary", type=Path, default=ROOT / "Raw_Binaries" / "7days_a320.bin")
    args = parser.parse_args()
    OUT.mkdir(parents=True, exist_ok=True)
    binary = args.binary.read_bytes()
    digest = hashlib.sha256(binary).hexdigest()
    if len(binary) != 0x139CE0:
        raise SystemExit(f"unexpected A320 size: {len(binary):#x}")
    if digest != "040ef60443cf937f3bd73f403593251a25d91aeb0021df9be69faeaa86123234":
        raise SystemExit(f"unexpected A320 SHA-256: {digest}")

    functions = fetch("find_functions", limit=0, sort_by="address")
    strings = fetch("list_strings", limit=0)
    function_rows = functions["functions"]
    function_addresses = {int(row["address"], 16) for row in function_rows}
    function_names = {int(row["address"], 16): row["name"] for row in function_rows}
    string_rows = strings["strings"]

    imports_path = ROOT / "Reverse_Docs" / "analysis" / "a320_imports.tsv"
    with imports_path.open(newline="") as source:
        expected_imports = list(csv.DictReader(source, delimiter="\t"))
    import_results = []
    for row in expected_imports:
        address = int(row["address"], 16)
        offset = int(row["raw_file_offset"], 16)
        live_name = function_names.get(address, "<missing>")
        stub_hex = binary[offset:offset + 8].hex()
        checks = {
            "name": live_name == row["symbol"],
            "address": address == BASE + offset,
            "stub": stub_hex == IMPORT_STUB_HEX,
        }
        status = "VERIFIED" if all(checks.values()) else "CONFLICT:" + ",".join(
            key for key, value in checks.items() if not value)
        import_results.append({
            "index": int(row["import_index_zero_based"]),
            "address": address,
            "offset": offset,
            "expected_name": row["symbol"],
            "live_name": live_name,
            "stub_hex": stub_hex,
            "status": status,
        })
    with (OUT / "bootstrap_imports.tsv").open("w", newline="") as output:
        fields = ["import_index_zero_based", "address", "raw_file_offset", "expected_name",
                  "live_name", "stub_hex", "status", "evidence_refs"]
        writer = csv.DictWriter(output, fieldnames=fields, delimiter="\t", lineterminator="\n")
        writer.writeheader()
        for row in import_results:
            writer.writerow({
                "import_index_zero_based": row["index"],
                "address": f"0x{row['address']:08x}",
                "raw_file_offset": f"0x{row['offset']:08x}",
                "expected_name": row["expected_name"],
                "live_name": row["live_name"],
                "stub_hex": row["stub_hex"],
                "status": row["status"],
                "evidence_refs": ".agent_work/a320/find_functions.json;Raw_Binaries/7days_a320.bin;Reverse_Docs/analysis/a320_imports.tsv",
            })
    (OUT / "bootstrap_imports.json").write_text(json.dumps({
        "program": PROGRAM,
        "sha256": digest,
        "verified": sum(row["status"] == "VERIFIED" for row in import_results),
        "conflicts": sum(row["status"] != "VERIFIED" for row in import_results),
        "imports": import_results,
    }, indent=2) + "\n")

    resource_pattern = re.compile(
        r"(?i)(\.sau|\.soj|\.sai|\.stx|\.spk|filepak|resource|"
        r"load (animation|object|texture|audio)|ftell return|memory out|can.t find|"
        r"stream source|^rb$|^wb$|^%s%s$|^\.\\common\\$|^\.\\$|^\\$)")
    resource_strings = [row for row in string_rows if resource_pattern.search(row["value"])]
    resource_strings.extend([
        {"address": "80aea9f0", "value": "rb", "evidence": ".agent_work/a320/native/filepak_mode_string.json"},
        {"address": "80b306d0", "value": "rb", "evidence": ".agent_work/a320/native/mode_strings.json"},
        {"address": "80b306d4", "value": "wb", "evidence": ".agent_work/a320/native/mode_strings.json"},
        {"address": "80aeb804", "value": "rb", "evidence": ".agent_work/a320/native/texture_mode_string.json"},
    ])
    addresses = ",".join("0x" + row["address"] for row in resource_strings)
    resource_xrefs = fetch("get_xrefs_to", addresses=addresses, limit=100) if resource_strings else {
        "references_by_address": {}}
    (OUT / "resource_strings.json").write_text(json.dumps(resource_strings, indent=2) + "\n")
    with (OUT / "resource_string_xrefs.tsv").open("w", newline="") as output:
        fields = ["string_address", "string", "xref_from", "xref_type", "from_function",
                  "evidence_refs"]
        writer = csv.DictWriter(output, fieldnames=fields, delimiter="\t", lineterminator="\n")
        writer.writeheader()
        for row in resource_strings:
            key = "0x" + row["address"]
            refs = resource_xrefs.get("references_by_address", {}).get(key, [])
            if not refs:
                writer.writerow({
                    "string_address": key,
                    "string": row["value"].replace("\r", "\\r").replace("\n", "\\n"),
                    "xref_from": "",
                    "xref_type": "NONE_REPORTED",
                    "from_function": "",
                    "evidence_refs": row.get("evidence", ".agent_work/a320/list_strings.json") + ";.agent_work/a320/get_xrefs_to.json",
                })
            for ref in refs:
                writer.writerow({
                    "string_address": key,
                    "string": row["value"].replace("\r", "\\r").replace("\n", "\\n"),
                    "xref_from": "0x" + ref["from_address"],
                    "xref_type": ref["type"],
                    "from_function": ref.get("from_function", ""),
                    "evidence_refs": row.get("evidence", ".agent_work/a320/list_strings.json") + ";.agent_work/a320/get_xrefs_to.json",
                })

    rtti_pattern = re.compile(r"^(?:[1-9][0-9]*[A-Za-z_].*|N10__cxxabiv1.*|St9type_info$)")
    rtti_names = [row for row in string_rows if rtti_pattern.match(row["value"])]
    name_addresses = {int(row["address"], 16) for row in rtti_names}
    name_rows = {int(row["address"], 16): row["value"] for row in rtti_names}
    pointers_to_names = defaultdict(list)
    for offset in range(0, len(binary) - 3, 4):
        value = u32(binary, offset)
        if value in name_addresses:
            pointers_to_names[value].append(BASE + offset)

    records = []
    record_by_address = {}
    for name_address in sorted(name_addresses):
        for name_field in pointers_to_names.get(name_address, []):
            record_address = name_field - 4
            record_offset = record_address - BASE
            if record_offset < 0 or record_offset + 12 > len(binary):
                continue
            record = {
                "class_name": name_rows[name_address],
                "name_address": name_address,
                "name_field": name_field,
                "typeinfo": record_address,
                "typeinfo_vtable": u32(binary, record_offset),
            }
            records.append(record)
            record_by_address[record_address] = record

    pointers_to_records = defaultdict(list)
    record_addresses = set(record_by_address)
    for offset in range(0, len(binary) - 3, 4):
        value = u32(binary, offset)
        if value in record_addresses:
            pointers_to_records[value].append(BASE + offset)

    for record in records:
        base_pointer = u32(binary, record["typeinfo"] - BASE + 8)
        record["base_typeinfo"] = base_pointer if base_pointer in record_by_address else 0
        if record["base_typeinfo"]:
            record["base_class_name"] = record_by_address[base_pointer]["class_name"]
        vtables = []
        for typeinfo_field in pointers_to_records.get(record["typeinfo"], []):
            header_offset = typeinfo_field - 4 - BASE
            if header_offset < 0 or header_offset + 12 > len(binary):
                continue
            offset_to_top = i32(binary, header_offset)
            first_virtual = u32(binary, header_offset + 8)
            if first_virtual not in function_addresses or not -0x100000 <= offset_to_top <= 0:
                continue
            slots = []
            cursor = header_offset + 8
            while cursor + 4 <= len(binary) and len(slots) < 256:
                target = u32(binary, cursor)
                if target not in function_addresses:
                    break
                slots.append({
                    "slot": len(slots),
                    "target": target,
                    "name": function_names[target],
                })
                cursor += 4
            if slots:
                vtables.append({
                    "vtable_start": BASE + header_offset,
                    "address_point": typeinfo_field + 4,
                    "offset_to_top": offset_to_top,
                    "slot_count": len(slots),
                    "slots": slots,
                })
        record["vtables"] = sorted(vtables, key=lambda table: table["vtable_start"])

    rtti_dump = {
        "program": PROGRAM,
        "binary_sha256": digest,
        "method": "MIPS raw pointer scan: name pointer at typeinfo+4; vtable candidates require signed offset-to-top at -4 and a live Ghidra function pointer at +4; no ARM layout imported",
        "record_count": len(records),
        "records": records,
    }
    (OUT / "rtti_scan.json").write_text(json.dumps(rtti_dump, indent=2) + "\n")
    focused_classes = re.compile(
        r"(?:Resource|ResManager|FilePak|TextureRes|ObjectRes|Animation|AudioData|"
        r"Stream|s3dBase|s3dIO|s3dLog|Texture$)")
    with (OUT / "rtti_resource_candidates.tsv").open("w", newline="") as output:
        fields = ["class_name", "name_address", "typeinfo", "typeinfo_vtable", "base_class",
                  "vtable_start", "address_point", "offset_to_top", "slot_count", "slots",
                  "evidence_refs"]
        writer = csv.DictWriter(output, fieldnames=fields, delimiter="\t", lineterminator="\n")
        writer.writeheader()
        for record in records:
            if not focused_classes.search(record["class_name"]):
                continue
            tables = record["vtables"] or [None]
            for table in tables:
                writer.writerow({
                    "class_name": record["class_name"],
                    "name_address": f"0x{record['name_address']:08x}",
                    "typeinfo": f"0x{record['typeinfo']:08x}",
                    "typeinfo_vtable": f"0x{record['typeinfo_vtable']:08x}",
                    "base_class": record.get("base_class_name", ""),
                    "vtable_start": f"0x{table['vtable_start']:08x}" if table else "",
                    "address_point": f"0x{table['address_point']:08x}" if table else "",
                    "offset_to_top": table["offset_to_top"] if table else "",
                    "slot_count": table["slot_count"] if table else 0,
                    "slots": ";".join(
                        f"{slot['slot']}:0x{slot['target']:08x}:{slot['name']}"
                        for slot in table["slots"]) if table else "",
                    "evidence_refs": ".agent_work/a320/rtti_scan.json;.agent_work/a320/list_strings.json;.agent_work/a320/find_functions.json",
                })

    summary = {
        "functions": len(function_rows),
        "defined_strings": len(string_rows),
        "imports_verified": sum(row["status"] == "VERIFIED" for row in import_results),
        "imports_conflicts": sum(row["status"] != "VERIFIED" for row in import_results),
        "resource_strings": len(resource_strings),
        "rtti_name_strings": len(rtti_names),
        "rtti_records": len(records),
        "rtti_records_with_vtables": sum(bool(record["vtables"]) for record in records),
        "focused_rtti_records": sum(bool(focused_classes.search(record["class_name"])) for record in records),
    }
    (OUT / "bootstrap_summary.json").write_text(json.dumps(summary, indent=2) + "\n")
    print(json.dumps(summary, indent=2))


if __name__ == "__main__":
    main()
