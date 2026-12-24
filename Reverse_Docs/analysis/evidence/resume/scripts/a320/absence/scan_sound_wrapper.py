#!/usr/bin/env python3
import hashlib
import json
import struct
from pathlib import Path

ROOT = Path(__file__).resolve().parents[3]
BASE = 0x80A00000
PLAY_NAME = 0x80A4B694
raw = (ROOT / "Raw_Binaries/7days_a320.bin").read_bytes()
assert hashlib.sha256(raw).hexdigest() == "040ef60443cf937f3bd73f403593251a25d91aeb0021df9be69faeaa86123234"
words = list(struct.unpack_from(f"<{len(raw) // 4}I", raw))
loads = {0x2C: 0, 0x28: 0}
load_addresses = {0x2C: [], 0x28: []}
jal = []
tail = []
pointers = []
for index, word in enumerate(words):
    address = BASE + index * 4
    if word >> 26 == 0x23:
        offset = word & 0xFFFF
        if offset in loads:
            loads[offset] += 1
            load_addresses[offset].append(f"0x{address:08x}")
    if word >> 26 == 3 and ((word & 0x3FFFFFF) << 2) | (BASE & 0xF0000000) == PLAY_NAME:
        jal.append(address)
    if word >> 26 == 2 and ((word & 0x3FFFFFF) << 2) | (BASE & 0xF0000000) == PLAY_NAME:
        tail.append(address)
    if word == PLAY_NAME:
        pointers.append(address)
call_sites = []
candidates = []
for call in jal:
    before = []
    for address in range(max(BASE, call - 16 * 4), call, 4):
        word = words[(address - BASE) // 4]
        before.append({"address": f"0x{address:08x}", "word": f"0x{word:08x}",
                       "lw2c": word >> 26 == 0x23 and word & 0xFFFF == 0x2C,
                       "lw28": word >> 26 == 0x23 and word & 0xFFFF == 0x28,
                       "sll7": word >> 26 == 0 and word & 0x1F == 7})
    required = [item["address"] for item in before if item["lw2c"]]
    manager = [item["address"] for item in before if item["lw28"]]
    scaling = [item["address"] for item in before if item["sll7"]]
    record = {"call": f"0x{call:08x}", "preceding_lw_0x2c": required,
              "preceding_lw_0x28": manager, "preceding_sll_7": scaling}
    call_sites.append(record)
    if required and manager and scaling:
        candidates.append(record)
result = {
    "program": "/7days_a320.bin",
    "source": "Raw_Binaries/7days_a320.bin",
    "sha256": hashlib.sha256(raw).hexdigest(),
    "image_base": f"0x{BASE:08x}",
    "aligned_words_scanned": len(words),
    "instruction_scope": "every aligned word in the canonical image, including undefined and orphaned bytes",
    "lw_0x2c_count": loads[0x2C],
    "lw_0x28_count": loads[0x28],
    "direct_jal_play_name": [f"0x{address:08x}" for address in jal],
    "direct_j_play_name": [f"0x{address:08x}" for address in tail],
    "play_name_pointer_words": [f"0x{address:08x}" for address in pointers],
    "window_instructions_before_call": 16,
    "call_sites": call_sites,
    "candidate_windows_with_lw_0x2c_lw_0x28_sll_7": candidates,
    "candidate_count": len(candidates),
    "note": "Raw call matches are independent of Ghidra function discovery. A direct or tail-call wrapper must appear here; an indirect pointer thunk would require a PlaySoundByName pointer word.",
}
assert len(jal) == 7
assert not tail
assert not pointers
assert not candidates
(ROOT / ".agent_work/a320/absence/sound_wrapper_scan.json").write_text(json.dumps(result, indent=2) + "\n")
print(json.dumps({k: result[k] for k in ("aligned_words_scanned", "lw_0x2c_count", "lw_0x28_count", "candidate_count")}, indent=2))
print("jal", result["direct_jal_play_name"])
print("tail", result["direct_j_play_name"], "pointers", result["play_name_pointer_words"])
