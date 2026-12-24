#!/usr/bin/env python3
import json
from pathlib import Path

from collect_presentation import collect

ROOT = Path(__file__).resolve().parent
ADDRESSES = ["000d3ea4", "000d4044", "000c7d38", "000c7f18"]


def main():
    records = []
    for address in ADDRESSES:
        record = collect(address)
        records.append(record)
        print(f"arithmetic evidence 0x{address} {record['name']} ({record['instruction_count']} instructions)")
    (ROOT / "arithmetic_support_summary.json").write_text(json.dumps(records, indent=2) + "\n", encoding="utf-8")


if __name__ == "__main__":
    main()
