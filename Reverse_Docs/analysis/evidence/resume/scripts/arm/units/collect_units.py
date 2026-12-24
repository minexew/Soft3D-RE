#!/usr/bin/env python3
import importlib.util
import json
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parent
SOURCE = ROOT.parent / "geometry" / "collect_geometry.py"
SPEC = importlib.util.spec_from_file_location("collect_geometry", SOURCE)
native = importlib.util.module_from_spec(SPEC)
SPEC.loader.exec_module(native)
native.ROOT = ROOT

CORE = [
    "000119c8", "000119ac", "000ecb98", "000ecc8c", "000ece68",
    "00026ba4", "00049924", "00026914", "0002682c", "0002689c",
    "000267a0", "00026334", "000ef53c", "000ef6d0", "00049860",
    "000ef95c", "000efa74", "000ef8dc", "000efb90", "000f0274",
    "000f0318", "000f03b4", "000ef854", "000efc60", "000efe64",
    "000f0070", "000d9374", "000ee190", "000ee0a8", "000d98c0",
    "000d9780", "000d9fdc", "000dc07c", "000da08c", "000da37c",
    "000263b8", "00025eac", "000e5f10", "000e64b8", "000e6b78",
    "000e74b4", "000e75f4", "000e6238", "000e78a8", "000db5e0",
    "000db698", "000dbc18", "000dbf3c", "000dbf90", "0003261c",
]
SUPPORT = [
    "0003276c", "000dbac0", "00076698", "00076c94", "00076aec",
    "00077a18", "00077818", "0003e884", "0003e93c", "0003e900",
    "0003e9ac", "0003eac4", "0003ea30", "00032194", "00031058",
    "00032c24", "0003e730",
]


def collect(addresses, summary_name, xref_name):
    records = []
    for index, address in enumerate(addresses, 1):
        record = native.collect(address)
        records.append(record)
        print(f"[{index:02d}/{len(addresses)}] 0x{address} {record['name']} ({record['instruction_count']} instructions; {len(record['callers'])} callers/{len(record['callees'])} callees)", flush=True)
    (ROOT / summary_name).write_text(json.dumps(records, indent=2) + "\n")
    native.write_index(records)
    xrefs = native.call("get_xrefs_to", addresses=",".join(f"0x{address}" for address in addresses), limit=0)
    (ROOT / xref_name).write_text(json.dumps(xrefs, indent=2) + "\n")
    return records


def main():
    mode = sys.argv[1] if len(sys.argv) > 1 else "all"
    if mode in ("25", "all"):
        collect(CORE[:25], "collection_summary.checkpoint-025.json", "xrefs_to.checkpoint-025.json")
        for name in ("cache_index.tsv", "native_fingerprints.tsv"):
            source = ROOT / name
            (ROOT / f"{Path(name).stem}.checkpoint-025.tsv").write_text(source.read_text())
    if mode in ("50", "all"):
        collect(CORE, "collection_summary.json", "xrefs_to.json")
        for name in ("cache_index.tsv", "native_fingerprints.tsv"):
            source = ROOT / name
            (ROOT / f"{Path(name).stem}.checkpoint-050.tsv").write_text(source.read_text())
        (ROOT / "collection_summary.checkpoint-050.json").write_text((ROOT / "collection_summary.json").read_text())
        (ROOT / "xrefs_to.checkpoint-050.json").write_text((ROOT / "xrefs_to.json").read_text())
    if mode in ("support", "all"):
        records = []
        for index, address in enumerate(SUPPORT, 1):
            record = native.collect(address)
            records.append(record)
            print(f"[support {index:02d}/{len(SUPPORT)}] 0x{address} {record['name']} ({record['instruction_count']} instructions)", flush=True)
        (ROOT / "support_collection_summary.json").write_text(json.dumps(records, indent=2) + "\n")
        xrefs = native.call("get_xrefs_to", addresses=",".join(f"0x{address}" for address in SUPPORT), limit=0)
        (ROOT / "support_xrefs.json").write_text(json.dumps(xrefs, indent=2) + "\n")
    if mode in ("strings", "all"):
        strings = native.call("search_strings", search_term="MsgReceiver|GameUnit|VisUnit|PhysicUnit|Things|Creature|PlayerStateSet|StateMachine", limit=500, min_length=4)
        (ROOT / "strings_rtti.json").write_text(json.dumps(strings, indent=2) + "\n")
        addresses = ",".join(f"0x{item['address']}" for item in strings["matches"])
        xrefs = native.call("get_xrefs_to", addresses=addresses, limit=0)
        (ROOT / "rtti_string_xrefs.json").write_text(json.dumps(xrefs, indent=2) + "\n")


if __name__ == "__main__":
    main()
