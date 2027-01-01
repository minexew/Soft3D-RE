#!/usr/bin/env python3
"""Restore native mixed-endian manager payloads in portable slot saves.

The native Symbian 3rd stream stores script timers, door states, enemy waypoints, and
numeric game-item spawn fields as little-endian words. Enemy/item group counts and
headers, enemy spawn vectors and halfword scalars, the 100 item runtime words, typed
unit records, and typed scene fields are big-endian; packed model names and event
blocks are raw bytes.

Overbroad-BE builds introduced by commit 04c9847 ("Use big-endian for savegames")
incorrectly wrote those four native little-endian regions as big-endian. Auto mode
converts plausible overbroad-BE input back to the native mixed format and skips
plausible native input. le-to-be exists only to recreate the broken intermediate
format for comparison or migration testing.

Only slotN.sav scene streams are handled. Script sidecars under spt/ use a different
format and must never be passed or converted.
"""

import argparse
import os
import stat
import struct
import sys
import tempfile
from dataclasses import dataclass
from pathlib import Path

HEADER_SIZE = 44
TIMER_BLOCK_BYTES = 0x100
DOOR_BLOCK_BYTES = 0x1000
EVENT_BLOCKS_BYTES = 0x2800 * 2
ENEMY_GROUP_CAPACITY = 64
ENEMY_RECORD_CAPACITY = 32
ENEMY_RECORD_HEADER_BYTES = 32
WAYPOINT_BYTES = 0x1C
ITEM_GROUP_HEADER_BYTES = 4
ITEM_RECORD_BYTES = 0x60
ITEM_NAME_OFFSET = 8
ITEM_NAME_BYTES = 16
ITEM_TAIL_OFFSET = ITEM_NAME_OFFSET + ITEM_NAME_BYTES
RUNTIME_WORDS_BYTES = 100 * 4
VIS_OBJECT_BYTES = 88
PLAYER_FIXED_TAIL_BYTES = 1148
WIDE_STRING_MAX_BYTES = 256
SENTINEL_SIZE = 1

DIRECTIONS = ("auto", "le-to-be", "be-to-le")


class SaveFormatError(ValueError):
    pass


@dataclass
class ManagerLayout:
    spans: list
    timers_offset: int
    doors_offset: int
    waypoint_offsets: list
    item_offsets: list
    day: int
    map_id: int


class Cursor:
    def __init__(self, data: bytes):
        if len(data) <= HEADER_SIZE + SENTINEL_SIZE:
            raise SaveFormatError("file too small to be a slot save")
        self.data = data
        self.logical_end = len(data) - SENTINEL_SIZE
        self.pos = 0

    def need(self, pos: int, count: int) -> None:
        if count < 0 or pos < 0 or pos + count > self.logical_end:
            raise SaveFormatError(
                f"truncated or out-of-bounds field at offset {pos} "
                f"(need {count} bytes, {max(0, self.logical_end - pos)} available)"
            )

    def skip(self, count: int) -> None:
        self.need(self.pos, count)
        self.pos += count

    def u16be(self) -> int:
        self.need(self.pos, 2)
        value = struct.unpack_from(">H", self.data, self.pos)[0]
        self.pos += 2
        return value

    def u8(self) -> int:
        self.need(self.pos, 1)
        value = self.data[self.pos]
        self.pos += 1
        return value

    def i16be(self) -> int:
        self.need(self.pos, 2)
        value = struct.unpack_from(">h", self.data, self.pos)[0]
        self.pos += 2
        return value

    def u32be(self) -> int:
        self.need(self.pos, 4)
        value = struct.unpack_from(">I", self.data, self.pos)[0]
        self.pos += 4
        return value

    def i32be(self) -> int:
        self.need(self.pos, 4)
        value = struct.unpack_from(">i", self.data, self.pos)[0]
        self.pos += 4
        return value

    def wide_string(self) -> None:
        byte_count = self.u16be()
        if byte_count % 2 != 0 or byte_count > WIDE_STRING_MAX_BYTES:
            raise SaveFormatError(
                f"invalid wide string byte count {byte_count} at offset {self.pos - 2}"
            )
        self.skip(byte_count)


def parse_manager_layout(data: bytes) -> ManagerLayout:
    cur = Cursor(data)
    header_day, header_map = struct.unpack_from("<II", data, 0)

    cur.pos = HEADER_SIZE
    day = cur.u32be()
    map_id = cur.u32be()
    if not 1 <= day <= 7:
        raise SaveFormatError(f"invalid day {day} (expected 1..7)")
    if day != header_day or map_id != header_map:
        raise SaveFormatError(
            f"header/body mismatch (header day/map {header_day}/{header_map}, "
            f"body {day}/{map_id})"
        )

    cur.wide_string()
    for _ in range(2):
        cur.skip(8)
        resource_count = cur.i32be()
        if not 0 <= resource_count <= 4:
            raise SaveFormatError(f"invalid environment resource count {resource_count}")
        for _ in range(resource_count):
            cur.wide_string()

    cur.skip(EVENT_BLOCKS_BYTES)
    cur.skip(4)

    # Player_SaveState: GameUnit block + VisUnit variable part + Player fields.
    cur.skip(72)
    cur.skip(4)
    object_count = cur.u32be()
    if object_count:
        cur.wide_string()
        cur.wide_string()
        cur.skip(object_count * VIS_OBJECT_BYTES)
    cur.skip(2)
    shadow_present = cur.u8()
    if shadow_present != 0:
        cur.wide_string()
    animation_present = cur.u8()
    if animation_present != 0:
        cur.wide_string()
        cur.wide_string()
    cur.skip(8 + PLAYER_FIXED_TAIL_BYTES)

    mpos = cur.pos
    spans = [
        (mpos, mpos + TIMER_BLOCK_BYTES),
        (mpos + TIMER_BLOCK_BYTES, mpos + TIMER_BLOCK_BYTES + DOOR_BLOCK_BYTES),
    ]
    timers_offset = mpos
    doors_offset = mpos + TIMER_BLOCK_BYTES
    cur.skip(TIMER_BLOCK_BYTES + DOOR_BLOCK_BYTES)

    waypoint_offsets = []
    enemy_group_count = cur.i32be()
    if not 0 <= enemy_group_count <= ENEMY_GROUP_CAPACITY:
        raise SaveFormatError(f"invalid enemy group count {enemy_group_count}")
    for _ in range(enemy_group_count):
        cur.i16be()
        record_count = cur.i16be()
        if not 0 <= record_count <= ENEMY_RECORD_CAPACITY:
            raise SaveFormatError(f"invalid enemy record count {record_count}")
        for _ in range(record_count):
            cur.skip(ENEMY_RECORD_HEADER_BYTES - 2)
            waypoint_count = cur.i16be()
            if waypoint_count < 0 or waypoint_count * WAYPOINT_BYTES > cur.logical_end - cur.pos:
                raise SaveFormatError(f"invalid waypoint count {waypoint_count}")
            for waypoint_index in range(waypoint_count):
                waypoint_offsets.append(cur.pos + waypoint_index * WAYPOINT_BYTES)
            byte_count = waypoint_count * WAYPOINT_BYTES
            if byte_count:
                spans.append((cur.pos, cur.pos + byte_count))
            cur.skip(byte_count)

    item_offsets = []
    item_group_count = cur.i32be()
    remaining_groups = (cur.logical_end - cur.pos) // ITEM_GROUP_HEADER_BYTES
    if item_group_count < 0 or item_group_count > remaining_groups:
        raise SaveFormatError(f"invalid item group count {item_group_count}")
    for _ in range(item_group_count):
        cur.i16be()
        record_count = cur.i16be()
        if record_count < 0 or record_count * ITEM_RECORD_BYTES > cur.logical_end - cur.pos:
            raise SaveFormatError(f"invalid item record count {record_count}")
        for _ in range(record_count):
            item_offsets.append(cur.pos)
            spans.append((cur.pos, cur.pos + ITEM_NAME_OFFSET))
            spans.append(
                (cur.pos + ITEM_TAIL_OFFSET, cur.pos + ITEM_RECORD_BYTES)
            )
            cur.skip(ITEM_RECORD_BYTES)

    # Item runtime words (100 x BE32), unit records, and the final sentinel stay unchanged.
    cur.skip(RUNTIME_WORDS_BYTES)

    return ManagerLayout(
        spans=spans,
        timers_offset=timers_offset,
        doors_offset=doors_offset,
        waypoint_offsets=waypoint_offsets,
        item_offsets=item_offsets,
        day=day,
        map_id=map_id,
    )


def swap_words(data: bytes, spans: list) -> bytes:
    out = bytearray(data)
    for start, end in spans:
        for offset in range(start, end, 4):
            out[offset:offset + 4] = data[offset:offset + 4][::-1]
    return bytes(out)


def score_endianness(data: bytes, layout: ManagerLayout, fmt: str) -> int:
    score = 0
    for index in range(64):
        value = struct.unpack_from(fmt + "i", data, layout.timers_offset + 4 * index)[0]
        if value in (-1, 0):
            pass
        elif 1 <= value < 0x10000000:
            score += 1
        elif value < -1:
            score -= 2
        else:
            score -= 1

    for index in range(1024):
        value = struct.unpack_from(fmt + "i", data, layout.doors_offset + 4 * index)[0]
        if value == 0:
            pass
        elif value in (1, 2, 3):
            score += 4
        elif 4 <= value <= 64:
            score += 1
        elif abs(value) > 4096:
            score -= 4

    for offset in layout.waypoint_offsets:
        wait_time = struct.unpack_from(fmt + "i", data, offset + 12)[0]
        if 0 <= wait_time < 0x10000000:
            score += 1
        elif wait_time < 0:
            score -= 1
        for component_offset in (16, 20, 24):
            component = struct.unpack_from(fmt + "i", data, offset + component_offset)[0]
            score += 1 if abs(component) <= 0x20000 else -1

    for offset in layout.item_offsets:
        item_id, pickup_text_id = struct.unpack_from(fmt + "2i", data, offset)
        if 0 <= item_id < 2100:
            score += 6
        elif item_id < 0:
            score -= 6
        elif item_id >= 100000:
            score -= 4
        if 0 <= pickup_text_id < 100000:
            score += 1
        elif pickup_text_id < 0:
            score -= 1
        for word in range(12):
            axis = struct.unpack_from(fmt + "i", data, offset + ITEM_TAIL_OFFSET + 4 * word)[0]
            score += 1 if abs(axis) <= 0x10000000 else -1

    return score


def convert_bytes(data: bytes, direction: str = "auto"):
    layout = parse_manager_layout(data)
    scores = None
    if direction == "auto":
        le_score = score_endianness(data, layout, "<")
        be_score = score_endianness(data, layout, ">")
        scores = (le_score, be_score)
        if le_score > be_score:
            resolved = "already-native"
        elif be_score > le_score:
            resolved = "be-to-le"
        else:
            if swap_words(data, layout.spans) == data:
                return data, "endian-neutral", layout, scores
            raise SaveFormatError(
                f"ambiguous endianness scores (LE={le_score}, BE={be_score}); "
                "re-run with --direction be-to-le for an overbroad-BE save from "
                "04c9847-era builds, or --direction le-to-be only to recreate "
                "the broken intermediate format"
            )
    else:
        resolved = direction

    if resolved == "already-native":
        return data, "already-native-mixed-endian", layout, scores

    result = swap_words(data, layout.spans)
    if result == data:
        return data, "endian-neutral", layout, scores
    action = ("converted le-to-be to broken intermediate format" if resolved == "le-to-be"
              else "converted be-to-le to native mixed-endian format")
    return result, action, layout, scores


def write_atomic(path: Path, data: bytes) -> None:
    mode = stat.S_IMODE(path.stat().st_mode) if path.exists() else None
    fd, tmp_name = tempfile.mkstemp(dir=str(path.parent), prefix=path.name + ".", suffix=".tmp")
    try:
        with os.fdopen(fd, "wb") as handle:
            handle.write(data)
        if mode is not None:
            os.chmod(tmp_name, mode)
        else:
            umask = os.umask(0)
            os.umask(umask)
            os.chmod(tmp_name, 0o666 & ~umask)
        os.replace(tmp_name, path)
    except BaseException:
        try:
            os.unlink(tmp_name)
        except OSError:
            pass
        raise


def process_file(path: Path, args) -> None:
    original = path.read_bytes()
    result, action, layout, scores = convert_bytes(original, args.direction)
    changed = result != original

    if not args.dry_run:
        if args.output is not None:
            write_atomic(args.output, result)
        elif changed:
            if not args.no_backup:
                backup = path.with_name(path.name + ".bak")
                write_atomic(backup, original)
            write_atomic(path, result)

    score_text = ""
    if scores is not None:
        score_text = f" (LE score {scores[0]}, BE score {scores[1]})"
    print(
        f"{path}: {action}{score_text}; day={layout.day} map={layout.map_id} "
        f"size={len(original)} changed={changed}"
    )


def collect_inputs(paths: list) -> tuple:
    files = []
    seen = set()
    errors = []
    for raw in paths:
        path = Path(raw)
        if path.is_dir():
            entries = sorted(
                entry for entry in path.iterdir()
                if entry.is_file()
                and entry.name.startswith("slot")
                and entry.suffix == ".sav"
            )
            if not entries:
                errors.append(f"{path}: no top-level slot*.sav files found")
            for entry in entries:
                key = entry.resolve()
                if key not in seen:
                    seen.add(key)
                    files.append(entry)
        elif path.is_file():
            key = path.resolve()
            if key not in seen:
                seen.add(key)
                files.append(path)
        else:
            errors.append(f"{path}: not a file or directory")
    return files, errors


def main(argv=None) -> int:
    parser = argparse.ArgumentParser(
        description=(
            "Restore native mixed-endian manager payloads in slot saves written by "
            "overbroad-BE builds introduced by commit 04c9847. Native LE timers, doors, "
            "waypoints, and game-item fields are preserved; other regions keep their "
            "native encodings. Script sidecars in spt/ are never converted."
        )
    )
    parser.add_argument(
        "paths",
        nargs="+",
        help="slot save files (e.g. slot1.sav) or save/persistence directories "
        "(only top-level slot*.sav files in a directory are processed)",
    )
    parser.add_argument(
        "--direction",
        choices=DIRECTIONS,
        default="auto",
        help="auto (default): convert plausible overbroad-BE input to the native mixed "
        "format and skip plausible native LE-payload input; "
        "be-to-le: force conversion from the broken intermediate format to native; "
        "le-to-be: force native input back to the broken intermediate format",
    )
    parser.add_argument(
        "-o",
        "--output",
        type=Path,
        default=None,
        help="write result to this path instead of modifying the single input file in place",
    )
    parser.add_argument(
        "--no-backup",
        action="store_true",
        help="do not write a .bak backup when modifying files in place",
    )
    parser.add_argument(
        "--dry-run",
        action="store_true",
        help="parse, validate, and report the planned action without writing anything",
    )
    args = parser.parse_args(argv)

    if args.output is not None:
        if len(args.paths) != 1 or Path(args.paths[0]).is_dir():
            parser.error("--output requires a single input file (not a directory or multiple paths)")
        input_path = Path(args.paths[0])
        if input_path.exists() and input_path.resolve() == args.output.resolve():
            parser.error("--output must differ from the input path; omit --output for in-place conversion")

    files, errors = collect_inputs(args.paths)
    for message in errors:
        print(message, file=sys.stderr)

    failed = len(errors)
    ok = 0
    for path in files:
        try:
            process_file(path, args)
            ok += 1
        except (OSError, SaveFormatError) as exc:
            failed += 1
            print(f"{path}: error: {exc}", file=sys.stderr)

    if not files and failed == 0:
        print("no input save files found", file=sys.stderr)
        failed += 1

    print(f"{ok} file(s) processed, {failed} error(s)")
    return 1 if failed else 0


if __name__ == "__main__":
    sys.exit(main())
