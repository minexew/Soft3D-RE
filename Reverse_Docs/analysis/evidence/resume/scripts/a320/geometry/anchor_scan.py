#!/usr/bin/env python3
import csv
import hashlib
import json
import re
import struct
from pathlib import Path

ROOT = Path(__file__).resolve().parents[3]
OUT = ROOT / ".agent_work" / "a320" / "geometry"
ARM = (ROOT / "7DaysGhidra" / "out.bin").read_bytes()
MIPS = (ROOT / "Raw_Binaries" / "7days_a320.bin").read_bytes()
assert hashlib.sha256(ARM).hexdigest() == "9d2f4701d43e3d107edae733d8a9a5a8ba091f42b98edd109a097aee38265d38"
assert hashlib.sha256(MIPS).hexdigest() == "040ef60443cf937f3bd73f403593251a25d91aeb0021df9be69faeaa86123234"
BASE = 0x80A00000
SPECS = [
    ("sine_2049_s32le", 0x001A0080, 2049, ROOT / "Reversed_Game/src/soft3d/FixedSinTable.inc"),
    ("tangent_2049_s32le", 0x001A2084, 2049, ROOT / "Reversed_Game/src/soft3d/FixedTanTable.inc"),
    ("reciprocal_65536_u32le", 0x00160080, 65536, None),
]


def sha(data):
    return hashlib.sha256(data).hexdigest()


def inc_values(path):
    values = []
    for token in re.findall(r"0x[0-9a-fA-F]+|(?<![\w])-?\d+", path.read_text()):
        value = int(token, 0)
        values.append(value & 0xFFFFFFFF)
    return values


results = []
for name, arm_address, count, inc_path in SPECS:
    byte_length = count * 4
    arm_offset = arm_address - 0x8000
    table = ARM[arm_offset:arm_offset + byte_length]
    assert len(table) == byte_length
    arm_hash = sha(table)
    position = MIPS.find(table)
    status = "EXACT_MATCH"
    if position < 0:
        position = MIPS.find(table[:64])
        if position >= 0 and sha(MIPS[position:position + byte_length]) == arm_hash:
            status = "EXACT_MATCH"
        else:
            status = "NOT_FOUND"
    a320_address = BASE + position if position >= 0 else None
    a320_hash = sha(MIPS[position:position + byte_length]) if position >= 0 else None
    portable_hash = None
    portable_count = None
    if inc_path:
        values = inc_values(inc_path)
        portable_count = len(values)
        portable_bytes = b"".join(struct.pack("<I", value) for value in values)
        portable_hash = sha(portable_bytes)
        assert portable_bytes == table
    results.append({
        "table": name,
        "arm_address": arm_address,
        "arm_raw_offset": arm_offset,
        "byte_length": byte_length,
        "entries": count,
        "arm_sha256": arm_hash,
        "a320_address": a320_address,
        "a320_raw_offset": position if position >= 0 else None,
        "a320_sha256": a320_hash,
        "status": status,
        "portable_inc": str(inc_path.relative_to(ROOT)) if inc_path else None,
        "portable_entries": portable_count,
        "portable_sha256": portable_hash,
        "evidence": "7DaysGhidra/out.bin;Raw_Binaries/7days_a320.bin;.agent_work/a320/geometry/anchor_scan.py",
    })

(OUT / "anchor_scan.json").write_text(json.dumps(results, indent=2) + "\n")
with (OUT / "table_anchors.tsv").open("w", newline="") as output:
    fields = ["table", "arm_addr", "arm_sha256", "a320_addr", "a320_sha256", "entries",
              "byte_length", "status", "portable_inc", "portable_sha256", "evidence"]
    writer = csv.DictWriter(output, fieldnames=fields, delimiter="\t", lineterminator="\n")
    writer.writeheader()
    for row in results:
        writer.writerow({
            "table": row["table"],
            "arm_addr": f"0x{row['arm_address']:08x}",
            "arm_sha256": row["arm_sha256"],
            "a320_addr": f"0x{row['a320_address']:08x}" if row["a320_address"] else "UNRESOLVED",
            "a320_sha256": row["a320_sha256"] or "UNRESOLVED",
            "entries": row["entries"],
            "byte_length": row["byte_length"],
            "status": row["status"],
            "portable_inc": row["portable_inc"] or "",
            "portable_sha256": row["portable_sha256"] or "",
            "evidence": row["evidence"],
        })
print(json.dumps(results, indent=2))
