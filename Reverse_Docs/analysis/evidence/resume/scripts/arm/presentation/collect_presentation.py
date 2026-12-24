#!/usr/bin/env python3
import hashlib
import json
import re
import struct
import sys
import urllib.parse
import urllib.request
from collections import Counter
from pathlib import Path

ROOT = Path(__file__).resolve().parent
BASE = "http://127.0.0.1:8089"
PROGRAM = "/7days.bin"
INITIAL_TOKEN = "1797243878478:f9cca9e6:231"
DESCRIPTOR_SHA256 = "b52a223551734f178d9906579f3d788c901548e50b5bfa7de76ab7bdb4324de9"

CORE = [
    "000f2ec4", "000f30e8", "000f3138", "000f3794", "000ca118",
    "00031dc4", "0003193c", "00071c14", "000f2ce0", "000f2dac",
    "000f2e20", "000f2c8c", "000f31bc", "000aeb30", "000aec50",
    "000aec98", "000aeff4", "000af658", "000af940", "000af3e4",
    "000e2710", "000e2680", "000e2928", "000e2950", "00030fdc",
    "000e3064", "000e32f0", "000e3270", "0003173c", "000e3370",
    "000e3414", "000e3448", "000e347c", "000e34d0", "000e3908",
    "000e3830", "000e39ac", "000e39e0", "000e3a80", "000e3ae4",
    "000e3e58", "000e3e8c", "000e3ec0", "000e4824", "00030f98",
    "000e3f00", "00030f30", "000e43f0", "000e4990", "000d4568",
]

SYMBOLS = {
    "Raster_SetFogEnabled": "0003193c",
    "Raster_SetShaderEnabled": "00071c14",
    "FogShader_Render": "000af3e4",
    "ScreenBlitter_Clear": "000d48f8",
}

FIXED_VTABLES = {
    "Engine": ("0015d7b0", 0x48),
    "GameEngine": ("00141888", 0x48),
    "Renderer": ("0015b600", 0x20),
    "Raster": ("0015b970", 0x20),
    "Texture": ("0015bcd0", 0x40),
}

SHADER_RENDER_SLOTS = {
    "BasicShader": ("000aeb30", "000aec98"),
    "FogShader": ("000aeff4", "000af3e4"),
    "MotionBlurShader": ("000e2710", "000e2950"),
    "GrayShader": ("00030fdc", "000e3064"),
    "FadeShader": ("000e32f0", "000e34d0"),
    "InkShader": ("000e3908", "000e3ae4"),
    "BlindShader": ("00030f98", "000e3f00"),
    "TwistShader": ("00030f30", "000e43f0"),
}


def call(tool, **params):
    params["program"] = PROGRAM
    url = f"{BASE}/{tool}?{urllib.parse.urlencode(params)}"
    request = urllib.request.Request(url, headers={"Accept": "application/json"})
    opener = urllib.request.build_opener(urllib.request.ProxyHandler({}))
    with opener.open(request, timeout=120) as response:
        result = json.load(response)
    if not isinstance(result, dict) or "error" in result:
        raise RuntimeError(f"{tool} failed: {result}")
    return result


def write_json(name, value):
    (ROOT / name).write_text(json.dumps(value, indent=2) + "\n", encoding="utf-8")


def load_store_offsets(instruction):
    return re.findall(
        r"\b(?:ldr|str)(?:b|h|sb|sh)?\s+[^,]+,\s*\[[^\]]+#(0x[0-9a-f]+|-0x[0-9a-f]+)\]",
        instruction,
    )


def collect(address):
    c_path = ROOT / f"{address}.c"
    asm_path = ROOT / f"{address}.asm"
    if c_path.exists() and asm_path.exists():
        c_text = c_path.read_text(encoding="utf-8")
        name = re.search(r"^// Existing name: (.*)$", c_text, re.MULTILINE).group(1)
        signature = re.search(r"^// Exact native signature: (.*)$", c_text, re.MULTILINE).group(1)
        body_start = re.search(r"^// Body: 0x([0-9a-f]+)\.\.", c_text, re.MULTILINE).group(1)
        body_end = re.search(r"^// Body: 0x[0-9a-f]+\.\.0x([0-9a-f]+)$", c_text, re.MULTILINE).group(1)
        callers = json.loads(re.search(r"^// callers: (.*)$", c_text, re.MULTILINE).group(1))
        callees = json.loads(re.search(r"^// callees: (.*)$", c_text, re.MULTILINE).group(1))
        refs = json.loads(re.search(r"^// refs: (.*)$", c_text, re.MULTILINE).group(1))
        asm_text = asm_path.read_text(encoding="utf-8")
        refreshed = False
    else:
        c = call(
            "get_functions",
            function=f"0x{address}",
            fields="signature,entry_point,body_start,body_end,decompiled_code,callees,callers,refs,labels",
            include_call_context="false",
            variant="v5t",
        )
        if c.get("entry_point") != address or not c.get("decompiled_code"):
            raise RuntimeError(f"bad decompile identity/body at {address}: {c}")
        name = c["name"]
        signature = c.get("signature", "")
        body_start = c.get("body_start", "")
        body_end = c.get("body_end", "")
        callers = c.get("callers", [])
        callees = c.get("callees", [])
        refs = c.get("refs", [])
        lines = [
            f"// Program: {PROGRAM} (display out.bin), ARM:LE:32:v5t LE",
            f"// Tool: get_functions; corrected native offset: 0x{address}",
            f"// Existing name: {name}",
            f"// Exact native signature: {signature}",
            f"// Body: 0x{body_start}..0x{body_end}",
            f"// Revision: {json.dumps(c.get('revision', {}), sort_keys=True)}",
            f"// labels: {json.dumps(c.get('labels', []), sort_keys=True)}",
            f"// callers: {json.dumps(callers, sort_keys=True)}",
            f"// callees: {json.dumps(callees, sort_keys=True)}",
            f"// refs: {json.dumps(refs, sort_keys=True)}",
            "",
            c["decompiled_code"],
        ]
        c_path.write_text("\n".join(lines), encoding="utf-8")
        asm = call("disassemble_function", function=f"0x{address}")
        resolved = asm.get("resolved_function", {})
        if resolved.get("name") != name or resolved.get("address") != address:
            raise RuntimeError(f"disassembly identity mismatch at {address}: {resolved}")
        instructions = asm.get("instructions", [])
        if not instructions:
            raise RuntimeError(f"missing disassembly at {address}")
        lines = [
            f"# Program: {PROGRAM} (display out.bin), ARM:LE:32:v5t LE",
            f"# Tool: disassemble_function; corrected native offset: 0x{address}",
            f"# Existing name: {name}",
            f"# Instruction count: {asm.get('count', len(instructions))}",
        ]
        for item in instructions:
            comment = f" ; {item['comment']}" if item.get("comment") else ""
            lines.append(f"0x{item['address']}: {item['instruction']}{comment}")
        asm_path.write_text("\n".join(lines) + "\n", encoding="utf-8")
        asm_text = "\n".join(lines)
        refreshed = True
    if body_start != address:
        raise RuntimeError(f"cached entry mismatch at {address}: {body_start}")
    instructions = [line for line in asm_text.splitlines() if line.startswith("0x")]
    mnemonics = Counter()
    offsets = Counter()
    for line in instructions:
        instruction = line.split(": ", 1)[1].split(" ;", 1)[0]
        mnemonics[instruction.split(None, 1)[0]] += 1
        offsets.update(load_store_offsets(instruction))
    return {
        "address": address,
        "name": name,
        "signature": signature,
        "body_start": body_start,
        "body_end": body_end,
        "instruction_count": len(instructions),
        "callers": callers,
        "callees": callees,
        "refs": refs,
        "mnemonics": dict(sorted(mnemonics.items())),
        "load_store_offsets": dict(sorted(offsets.items())),
        "c_cache": f".agent_work/arm/presentation/{address}.c",
        "asm_cache": f".agent_work/arm/presentation/{address}.asm",
        "refreshed": refreshed,
    }


def target_info(targets, strict=True):
    result = {}
    targets = sorted(set(targets))
    for start in range(0, len(targets), 20):
        batch = targets[start:start + 20]
        response = call(
            "get_functions",
            functions=",".join(f"0x{target:08x}" for target in batch),
            fields="signature,entry_point,body_start,body_end",
            include_call_context="false",
            variant="v5t",
        )
        for reference, item in response["functions"].items():
            if "entry_point" not in item:
                if strict:
                    raise RuntimeError(f"missing target entry at {reference}: {item}")
                continue
            target = int(item["entry_point"], 16)
            exact = target in batch and item.get("address", item["entry_point"]) == item["entry_point"]
            if not exact:
                if strict:
                    raise RuntimeError(f"target identity mismatch at {reference}: {item}")
                continue
            result[target] = item
    return result


def read_bytes(address, length):
    response = call("read_memory", address=f"0x{address}", length=length)
    data = bytes(response["data"])
    if len(data) != length:
        raise RuntimeError(f"short memory read at 0x{address}: {len(data)} != {length}")
    return data


def collect_symbols_and_token():
    token = call("get_change_token")
    if token["token"] != INITIAL_TOKEN or token["unsaved_changes"]:
        raise RuntimeError(f"unexpected initial native revision: {token}")
    write_json("initial_change_token.json", token)
    resolutions = {}
    for name, expected in SYMBOLS.items():
        response = call("find_functions", name_pattern=name, limit=20)
        matches = response.get("functions", [])
        if len(matches) != 1 or matches[0]["name"] != name or matches[0]["address"] != expected:
            raise RuntimeError(f"symbol resolution mismatch for {name}: {response}")
        resolutions[name] = matches[0]
    write_json("symbol_resolutions.json", resolutions)


def collect_descriptors():
    data = read_bytes("0015b9d8", 208)
    digest = hashlib.sha256(data).hexdigest()
    if digest != DESCRIPTOR_SHA256:
        raise RuntimeError(f"descriptor hash mismatch: {digest}")
    (ROOT / "descriptor_table_0x0015b9d8.bin").write_bytes(data)
    targets = [struct.unpack_from("<I", data, offset)[0] for offset in range(0, 208, 8)]
    info = target_info(targets)
    descriptors = []
    for index in range(26):
        target, auxiliary = struct.unpack_from("<II", data, index * 8)
        item = info[target]
        descriptors.append({
            "descriptor": index,
            "table_offset": f"0x{index * 8:02x}",
            "target": f"0x{target:08x}",
            "auxiliary": f"0x{auxiliary:08x}",
            "target_name": item["name"],
            "target_signature": item.get("signature", ""),
            "target_body_end": f"0x{item['body_end']}",
        })
    secondary = descriptors[24]
    if secondary["target"] != "0x000d32c8" or secondary["auxiliary"] != "0x00000000":
        raise RuntimeError(f"unscaled secondary descriptor mismatch: {secondary}")
    result = {
        "program": PROGRAM,
        "table_address": "0x0015b9d8",
        "descriptor_count": 26,
        "words_per_descriptor": 2,
        "byte_length": 208,
        "sha256": digest,
        "raw_hex": data.hex(),
        "raw_data": list(data),
        "target_lookup_fields": "signature,entry_point,body_start,body_end",
        "target_lookup_decompiled": False,
        "unique_target_count": len(set(targets)),
        "descriptors": descriptors,
        "unscaled_secondary": secondary,
    }
    write_json("descriptor_table_0x0015b9d8.json", result)
    write_json("descriptor_table_xrefs.json", call("get_xrefs_to", address="0x0015b9d8", limit=0))
    return result


def collect_fixed_vtables():
    tables = {}
    all_targets = []
    for name, (address, length) in FIXED_VTABLES.items():
        data = read_bytes(address, length)
        (ROOT / f"vtable_{name}.bin").write_bytes(data)
        words = [struct.unpack_from("<I", data, offset)[0] for offset in range(0, length, 4)]
        tables[name] = {
            "address": f"0x{address}",
            "byte_length": length,
            "sha256": hashlib.sha256(data).hexdigest(),
            "raw_hex": data.hex(),
            "words": [f"0x{word:08x}" for word in words],
        }
        all_targets.extend(word for word in words if 0x8000 <= word < 0x140000)
    info = target_info(all_targets, strict=False)
    for table in tables.values():
        table["resolved_words"] = {
            f"0x{target:08x}": {
                "name": item["name"],
                "signature": item.get("signature", ""),
                "body_end": f"0x{item['body_end']}",
            }
            for target, item in sorted(info.items())
            if f"0x{target:08x}" in table["words"]
        }
    engine_words = [int(word, 16) for word in tables["Engine"]["words"]]
    game_words = [int(word, 16) for word in tables["GameEngine"]["words"]]
    if engine_words[7] != 0x000f2dac or engine_words[8] != 0x000f2e20:
        raise RuntimeError("Engine Suspend/Resume slot mismatch")
    expected_game = {3: 0x0006ebc0, 4: 0x000705b4, 7: 0x000f2dac, 8: 0x000f2e20}
    for slot, target in expected_game.items():
        if game_words[slot] != target:
            raise RuntimeError(f"GameEngine slot {slot} mismatch: 0x{game_words[slot]:08x}")
    for helper in (0x000f30e8, 0x000f3138):
        if helper in engine_words or helper in game_words:
            raise RuntimeError(f"nonvirtual helper unexpectedly present in vtable: 0x{helper:08x}")
    write_json("rtti_vtable_memory.json", tables)
    addresses = ",".join(f"0x{address}" for address, _ in FIXED_VTABLES.values())
    write_json("rtti_vtable_xrefs.json", call("get_xrefs_to", addresses=addresses, limit=0))


def collect_strings_and_layouts():
    strings = call(
        "search_strings",
        search_term="Engine|GameEngine|Renderer|Raster|Texture|BasicShader|FogShader|MotionBlurShader|GrayShader|FadeShader|InkShader|BlindShader|TwistShader|ScreenBlitter",
        limit=500,
        min_length=4,
    )
    write_json("strings_rtti.json", strings)
    matches = strings.get("matches", [])
    if matches:
        addresses = ",".join(f"0x{item['address']}" for item in matches)
        write_json("rtti_string_xrefs.json", call("get_xrefs_to", addresses=addresses, limit=0))
    else:
        write_json("rtti_string_xrefs.json", {"matches": []})
    layouts = {}
    for name in ["Engine", "GameEngine", "Renderer", "Raster", "Texture", "BasicShader", "FogShader", "ScreenBlitter"]:
        try:
            layouts[name] = call("get_struct_layout", struct_name=name)
        except RuntimeError as error:
            layouts[name] = {"unavailable": str(error)}
    write_json("native_struct_layouts.json", layouts)


def collect_shader_vtables():
    tables = {}
    for class_name, (ctor, render) in SHADER_RENDER_SLOTS.items():
        c_text = (ROOT / f"{ctor}.c").read_text(encoding="utf-8")
        candidates = sorted({int(value, 16) for value in re.findall(r"0x[0-9a-fA-F]+", c_text)
                             if 0x130000 <= int(value, 16) < 0x160000})
        found = None
        attempts = []
        for candidate in candidates:
            data = read_bytes(f"{candidate:08x}", 12)
            words = struct.unpack("<III", data)
            attempts.append({"address": f"0x{candidate:08x}", "words": [f"0x{word:08x}" for word in words]})
            if words[2] == int(render, 16):
                found = (candidate, data, words)
                break
        if found is None:
            raise RuntimeError(f"no Render slot +0x08 found for {class_name}: {attempts}")
        candidate, data, words = found
        info = target_info(list(words))
        tables[class_name] = {
            "constructor": f"0x{ctor}",
            "vtable_pointer": f"0x{candidate:08x}",
            "render_slot_offset": "0x08",
            "render_target": f"0x{render}",
            "raw_hex": data.hex(),
            "sha256": hashlib.sha256(data).hexdigest(),
            "slots": [{
                "offset": f"0x{index * 4:02x}",
                "target": f"0x{word:08x}",
                "name": info[word]["name"],
                "signature": info[word].get("signature", ""),
            } for index, word in enumerate(words)],
            "candidate_attempts": attempts,
        }
        (ROOT / f"vtable_{class_name}.bin").write_bytes(data)
    write_json("shader_vtable_slots.json", tables)


def write_index(records, suffix=""):
    lines = ["address\tname\tsignature\tbody_start\tbody_end\tinstructions\tcallees\tcallers\trefs\tc_cache\tasm_cache"]
    for record in records:
        callees = ";".join(f"{item['address']}:{item['name']}" for item in record["callees"])
        callers = ";".join(f"{item['address']}:{item['name']}" for item in record["callers"])
        lines.append("\t".join([
            f"0x{record['address']}", record["name"], record["signature"],
            f"0x{record['body_start']}", f"0x{record['body_end']}", str(record["instruction_count"]),
            callees, callers, ";".join(record["refs"]), record["c_cache"], record["asm_cache"],
        ]))
    (ROOT / f"cache_index{suffix}.tsv").write_text("\n".join(lines) + "\n", encoding="utf-8")
    fingerprints = ["address\tname\tmnemonics\tload_store_offsets"]
    for record in records:
        fingerprints.append("\t".join([
            f"0x{record['address']}", record["name"], json.dumps(record["mnemonics"], sort_keys=True),
            json.dumps(record["load_store_offsets"], sort_keys=True),
        ]))
    (ROOT / f"native_fingerprints{suffix}.tsv").write_text("\n".join(fingerprints) + "\n", encoding="utf-8")


def collect_bodies(count):
    records = []
    for index, address in enumerate(CORE[:count], 1):
        record = collect(address)
        records.append(record)
        print(f"core [{index:02d}/{count}] 0x{address} {record['name']} ({record['instruction_count']} instructions)", flush=True)
    suffix = f".checkpoint-{count:03d}" if count < 50 else ""
    write_json(f"collection_summary{suffix}.json", records)
    write_index(records, suffix)
    xrefs = call("get_xrefs_to", addresses=",".join(f"0x{address}" for address in CORE[:count]), limit=0)
    write_json(f"xrefs_to{suffix}.json", xrefs)
    if count == 50:
        for stem in ("collection_summary", "cache_index", "native_fingerprints", "xrefs_to"):
            extension = "json" if stem in ("collection_summary", "xrefs_to") else "tsv"
            source = ROOT / f"{stem}.{extension}"
            (ROOT / f"{stem}.checkpoint-050.{extension}").write_bytes(source.read_bytes())


def collect_support(descriptors):
    selected = [0, 1, 2, 3, 4, 5, 24, 25]
    addresses = ["000d49c8", "000d4cb0", "000d53c0", "000d48f8"]
    addresses += [descriptors["descriptors"][index]["target"][2:] for index in selected]
    addresses += ["000c80bc"]
    records = []
    for index, address in enumerate(addresses, 1):
        record = collect(address)
        record["descriptor"] = next((item["descriptor"] for item in descriptors["descriptors"]
                                     if item["target"][2:] == address), None)
        records.append(record)
        print(f"support [{index:02d}/{len(addresses)}] 0x{address} {record['name']} ({record['instruction_count']} instructions)", flush=True)
    write_json("support_collection_summary.json", records)
    write_index(records, ".support")
    write_json("support_xrefs.json", call(
        "get_xrefs_to", addresses=",".join(f"0x{address}" for address in addresses), limit=0))
    unscaled_asm = (ROOT / "000d49c8.asm").read_text(encoding="utf-8")
    if "0x000d4c30:" not in unscaled_asm or "0x000d4ca4:" not in unscaled_asm:
        raise RuntimeError("missing ScreenBlitter unscaled dispatch call sites")
    call_window = [line for line in unscaled_asm.splitlines()
                   if line.startswith("0x") and 0x000d4c10 <= int(line[2:10], 16) <= 0x000d4cac]
    write_json("blitter_dispatch.json", {
        "select_mode_call": "0x000d4c30",
        "indirect_blx": "0x000d4ca4",
        "target_offset": "0x12c",
        "auxiliary_offset": "0x130",
        "unscaled_secondary_descriptor": "0x0015b9d8+0xc0 -> 0x000d32c8; auxiliary=0",
        "call_window": call_window,
    })


def main():
    mode = sys.argv[1] if len(sys.argv) > 1 else "all"
    if mode not in ("anchor", "25", "50", "support", "all"):
        raise SystemExit("usage: collect_presentation.py [anchor|25|50|support|all]")
    if mode in ("anchor", "all"):
        collect_symbols_and_token()
        descriptors = collect_descriptors()
        collect_fixed_vtables()
        collect_strings_and_layouts()
        write_json("descriptor_selection.json", {"core_support_descriptor_indexes": [0, 1, 2, 3, 4, 5, 24, 25]})
    if mode in ("25", "all"):
        collect_bodies(25)
    if mode in ("50", "all"):
        collect_bodies(50)
    if mode in ("support", "all"):
        descriptors = json.loads((ROOT / "descriptor_table_0x0015b9d8.json").read_text(encoding="utf-8"))
        collect_support(descriptors)
    if mode in ("50", "all"):
        collect_shader_vtables()
    print(f"presentation native collection complete: {mode}")


if __name__ == "__main__":
    main()
