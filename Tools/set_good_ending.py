#!/usr/bin/env python3
"""Set the event flags required for the Salvation (good) ending in a slot save.

Shipped day6/ep6107 checks event flags 55, 248, 508, 522, and 515 before setting
flag 699 (Salvation). This tool sets those five input flags plus 699 in the live
0x2800-byte event block of slotN.sav, leaving the day-start snapshot unchanged.
"""

import argparse
import struct
import sys
from pathlib import Path

HEADER_SIZE = 44
EVENT_FLAG_COUNT = 0x2800
GOOD_ENDING_EVENTS = (55, 248, 508, 515, 522, 699)


def event_block_offset(data: bytes) -> int:
    if len(data) < HEADER_SIZE + 8 + 2:
        raise ValueError("file too small to be a slot save")
    pos = HEADER_SIZE + 8

    def skip_wide_string(offset: int) -> int:
        if offset + 2 > len(data):
            raise ValueError("truncated wide string length")
        byte_count = struct.unpack_from(">H", data, offset)[0]
        end = offset + 2 + byte_count
        if byte_count % 2 or end > len(data):
            raise ValueError("invalid wide string in save prefix")
        return end

    pos = skip_wide_string(pos)
    for _ in range(2):
        if pos + 12 > len(data):
            raise ValueError("truncated environment channel")
        resource_count = struct.unpack_from(">i", data, pos + 8)[0]
        if not 0 <= resource_count <= 4:
            raise ValueError(f"invalid environment resource count {resource_count}")
        pos += 12
        for _ in range(resource_count):
            pos = skip_wide_string(pos)
    if pos + EVENT_FLAG_COUNT > len(data):
        raise ValueError("save truncated before event flag block")
    return pos


def main() -> int:
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("save", type=Path, help="slotN.sav file to patch")
    parser.add_argument("-o", "--output", type=Path, help="output path (default: modify in place)")
    parser.add_argument("--no-backup", action="store_true", help="skip .bak backup when writing in place")
    args = parser.parse_args()

    data = args.save.read_bytes()
    offset = event_block_offset(data)
    patched = bytearray(data)
    for event_id in GOOD_ENDING_EVENTS:
        patched[offset + event_id] = 1

    out_path = args.output or args.save
    if args.output is None and not args.no_backup:
        args.save.with_name(args.save.name + ".bak").write_bytes(data)
    out_path.write_bytes(patched)
    print(f"{out_path}: set event flags {list(GOOD_ENDING_EVENTS)} at offset {offset:#x}")
    return 0


if __name__ == "__main__":
    sys.exit(main())
