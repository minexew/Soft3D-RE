#!/usr/bin/env python3
import hashlib
import importlib.util
import json
import struct
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parent
SOURCE = ROOT.parent / "geometry" / "collect_geometry.py"
SPEC = importlib.util.spec_from_file_location("collect_geometry", SOURCE)
native = importlib.util.module_from_spec(SPEC)
SPEC.loader.exec_module(native)
native.ROOT = ROOT

ADDRESSES = [
    "000b0454", "000b106c", "000b1404", "000b1c38", "000b5144",
    "00050e4c", "000b3bb4", "000b5988", "000d77a8", "000b4a6c",
    "000b4be8", "000b5490", "000b446c", "000b2d54", "000b20d4",
    "000b23e0", "000d5f2c", "000d5504", "000d75e0", "000c98c8",
    "000ca194", "000b5918", "000ca29c", "000ca600", "000cba40",
    "000cbd38", "000cc24c", "000cdcb8", "000ce170", "000c93ac",
    "000ce27c", "000b60c8", "000b5d98", "000ba10c", "000beb58",
    "000c36f4", "000c3b24", "000c4a18", "000b6f2c", "000b7b34",
    "000c8024", "000c80bc", "000cec48", "000ce6b8", "000ce804",
    "000ee7f8", "000eeb08", "001127c8", "000f1328", "000ce8a4",
]


def collect_anchor():
    table = native.call("read_memory", address="0x0015b650", length=800)
    data = bytes(table["data"])
    assert len(data) == 800
    digest = hashlib.sha256(data).hexdigest()
    (ROOT / "descriptor_table_0x0015b650.bin").write_bytes(data)
    targets = sorted({struct.unpack_from("<I", data, offset)[0] for offset in range(0, 800, 8)})
    target_info = {}
    for start in range(0, len(targets), 20):
        batch = targets[start:start + 20]
        response = native.call(
            "get_functions",
            functions=",".join(f"0x{target:08x}" for target in batch),
            fields="signature,entry_point,body_start,body_end",
            include_call_context="false",
            variant="v5t",
        )
        for reference, item in response["functions"].items():
            target_info[int(reference, 16)] = item
    descriptors = []
    for index in range(100):
        target, auxiliary = struct.unpack_from("<II", data, index * 8)
        item = target_info.get(target, {})
        descriptors.append({
            "selector": index,
            "descriptor_offset": f"0x{index * 8:02x}",
            "target": f"0x{target:08x}",
            "auxiliary": f"0x{auxiliary:08x}",
            "target_name": item.get("name"),
            "target_signature": item.get("signature"),
            "target_body_end": f"0x{item['body_end']}" if item.get("body_end") else None,
        })
    result = {
        "program": "/7days.bin",
        "table_address": "0x0015b650",
        "descriptor_count": 100,
        "words_per_descriptor": 2,
        "byte_length": 800,
        "sha256": digest,
        "raw_hex": data.hex(),
        "raw_data": list(data),
        "target_lookup_fields": "signature,entry_point,body_start,body_end",
        "target_lookup_decompiled": False,
        "unique_target_count": len(targets),
        "descriptors": descriptors,
    }
    (ROOT / "descriptor_table_0x0015b650.json").write_text(json.dumps(result, indent=2) + "\n")
    xrefs = native.call("get_xrefs_to", address="0x0015b650", limit=0)
    (ROOT / "descriptor_table_xrefs.json").write_text(json.dumps(xrefs, indent=2) + "\n")
    strings = native.call(
        "search_strings",
        search_term="Renderer|Raster|Lensflare|BillboardGroup|FakeShadow|Renderable|ScreenBlitter|Viewport",
        limit=500,
        min_length=4,
    )
    (ROOT / "strings_rtti.json").write_text(json.dumps(strings, indent=2) + "\n")
    addresses = ",".join(f"0x{item['address']}" for item in strings["matches"])
    string_xrefs = native.call("get_xrefs_to", addresses=addresses, limit=0)
    (ROOT / "rtti_string_xrefs.json").write_text(json.dumps(string_xrefs, indent=2) + "\n")
    print(f"descriptor anchors: 100 slots, {len(targets)} unique targets, sha256={digest}")


def collect_bodies(count):
    records = []
    for index, address in enumerate(ADDRESSES[:count], 1):
        record = native.collect(address)
        records.append(record)
        print(
            f"[{index:02d}/{count}] 0x{address} {record['name']} "
            f"({record['instruction_count']} instructions; {len(record['callers'])} callers/"
            f"{len(record['callees'])} callees)",
            flush=True,
        )
    suffix = f".checkpoint-{count:03d}" if count < 50 else ""
    (ROOT / f"collection_summary{suffix}.json").write_text(json.dumps(records, indent=2) + "\n")
    native.write_index(records)
    if count == 25:
        (ROOT / "cache_index.checkpoint-025.tsv").write_text((ROOT / "cache_index.tsv").read_text())
        (ROOT / "native_fingerprints.checkpoint-025.tsv").write_text((ROOT / "native_fingerprints.tsv").read_text())
    else:
        (ROOT / "collection_summary.checkpoint-050.json").write_text((ROOT / "collection_summary.json").read_text())
        (ROOT / "cache_index.checkpoint-050.tsv").write_text((ROOT / "cache_index.tsv").read_text())
        (ROOT / "native_fingerprints.checkpoint-050.tsv").write_text((ROOT / "native_fingerprints.tsv").read_text())
    xrefs = native.call(
        "get_xrefs_to",
        addresses=",".join(f"0x{address}" for address in ADDRESSES[:count]),
        limit=0,
    )
    (ROOT / f"xrefs_to{suffix}.json").write_text(json.dumps(xrefs, indent=2) + "\n")
    if count == 50:
        (ROOT / "xrefs_to.checkpoint-050.json").write_text(json.dumps(xrefs, indent=2) + "\n")
    print(f"indexed {len(records)} bodies")


def main():
    mode = sys.argv[1] if len(sys.argv) > 1 else "anchor"
    if mode == "anchor":
        collect_anchor()
    elif mode == "25":
        collect_bodies(25)
    elif mode == "50":
        collect_bodies(50)
    elif mode == "all":
        collect_anchor()
        collect_bodies(25)
        collect_bodies(50)
    else:
        raise SystemExit("usage: collect_raster.py [anchor|25|50|all]")


if __name__ == "__main__":
    main()
