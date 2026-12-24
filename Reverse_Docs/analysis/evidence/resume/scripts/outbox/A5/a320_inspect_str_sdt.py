#!/usr/bin/env python3
import hashlib
import struct
import sys
from pathlib import Path

TARGET = ".\\ui\\str.sdt"
PATH_BYTES = 64
ENTRY_BYTES = 68


def read_entry(archive_path):
    data = archive_path.read_bytes()
    count = struct.unpack_from("<H", data, 0)[0]
    offsets = []
    selected = None
    for index in range(count):
        record = 2 + index * ENTRY_BYTES
        raw_name = data[record:record + PATH_BYTES].split(b"\0", 1)[0]
        name = raw_name.decode("latin-1")
        offset = struct.unpack_from("<I", data, record + PATH_BYTES)[0]
        offsets.append(offset)
        if name == TARGET:
            selected = index, offset
    if selected is None:
        raise RuntimeError(f"missing {TARGET} in {archive_path}")
    index, offset = selected
    end = offsets[index + 1] if index + 1 < count else len(data)
    return data[offset:end], index, count


def read32(data, offset):
    if offset + 4 > len(data):
        raise ValueError("truncated 32-bit word")
    return struct.unpack_from("<I", data, offset)[0], offset + 4


def inspect(label, payload, index, count):
    print(f"ARCHIVE {label} entryIndex={index} entryCount={count} bytes={len(payload)}")
    print(f"SHA256 {hashlib.sha256(payload).hexdigest()}")
    try:
        texture_count, offset = read32(payload, 0)
        reserved, offset = read32(payload, offset)
        print(f"textureCount={texture_count} reserved0={reserved}")
        for item in range(texture_count):
            if offset + 24 > len(payload):
                print(f"FORMAT texture record {item} truncated at 0x{offset:x}")
                return
            record = payload[offset:offset + 24]
            length = int.from_bytes(record[:2], "big")
            if length > 22:
                print(f"FORMAT texture record {item} nameLength={length} at 0x{offset:x}")
                return
            name = record[2:2 + length].decode("latin-1")
            print(f"texture[{item}]={name}")
            offset += 24
        sound_count, offset = read32(payload, offset)
        print(f"soundCount={sound_count} soundTableOffset=0x{offset - 4:x}")
        for item in range(sound_count):
            if offset + 24 > len(payload):
                print(f"FORMAT sound record {item} truncated at 0x{offset:x}")
                return
            record = payload[offset:offset + 24]
            length = int.from_bytes(record[:2], "big")
            if length > 22:
                print(f"FORMAT sound record {item} nameLength={length} at 0x{offset:x}")
                return
            name = record[2:2 + length].decode("latin-1")
            print(f"sound[{item}]={name}")
            offset += 24
        remaining = len(payload) - offset
        print(f"recordsEnd=0x{offset:x} remaining={remaining}")
        if remaining:
            print(f"TRAILING {payload[offset:offset + 32].hex()}")
            print("FORMAT trailing data")
        else:
            print("STRUCTURE OK")
    except ValueError as error:
        print(f"FORMAT {error}")


def main():
    if len(sys.argv) != 3:
        raise SystemExit("usage: inspect A320_SPK SYMBIAN_SPK")
    for label, argument in zip(("A320", "SYMBIAN"), sys.argv[1:]):
        payload, index, count = read_entry(Path(argument))
        inspect(label, payload, index, count)


if __name__ == "__main__":
    main()
