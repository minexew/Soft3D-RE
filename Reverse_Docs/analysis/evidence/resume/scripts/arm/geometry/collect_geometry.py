#!/usr/bin/env python3
import json
import re
import sys
import urllib.parse
import urllib.request
from collections import Counter
from pathlib import Path

ROOT = Path(__file__).resolve().parent
BASE = "http://127.0.0.1:8089"
PROGRAM = "/7days.bin"

PHASES = {
    "1": [
        "00011158", "000111e4", "00011608", "000116c8", "000115d0",
        "000114dc", "0001151c", "00011654", "00013ab4", "0001de6c",
        "0001deac", "0009c608", "0009b908", "000e7a88", "00011230",
        "00124244", "00124870", "00061b38", "00061ac4", "00061af4",
        "00124e78", "00124fb0", "001240e8", "0012a0e4", "0012a17c",
    ],
    "2": [
        "0009a270", "0009a29c", "0001dda4", "00061d0c", "000e4990",
        "00061bf8", "00061ca0", "0012968c", "00129200", "001292a0",
        "001293c0", "0012959c", "00127e84", "00127ec0", "00127a04",
        "00127b90", "00128a1c", "00128d5c", "00128944", "0011ac98",
        "0011b110", "0011b804", "0011b708", "0011b370", "0011b874",
    ],
    "3": [
        "0011bbac", "0011be64", "001291c8", "0011cc90", "0011d698",
        "0011d3f0", "0012116c", "001214b8", "00127678", "00130414",
        "00121738", "00121a08", "001223ac", "00122674", "00123564",
        "0012ac38", "00081298", "0012ab14", "00126968",
    ],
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


def load_store_offsets(instruction):
    offsets = []
    for match in re.finditer(r"\b(?:ldr|str)(?:b|h|sb|sh)?\s+[^,]+,\s*\[[^\]]+#(0x[0-9a-f]+|-0x[0-9a-f]+)\]", instruction):
        offsets.append(match.group(1))
    return offsets


def collect(address):
    c_path = ROOT / f"{address}.c"
    asm_path = ROOT / f"{address}.asm"
    if c_path.exists() and asm_path.exists():
        c_text = c_path.read_text(encoding="utf-8")
        name = re.search(r"^// Existing name: (.*)$", c_text, re.MULTILINE).group(1)
        signature = re.search(r"^// Exact native signature: (.*)$", c_text, re.MULTILINE).group(1)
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
        body_end = c.get("body_end", "")
        callers = c.get("callers", [])
        callees = c.get("callees", [])
        refs = c.get("refs", [])
        lines = [
            f"// Program: {PROGRAM} (display out.bin), ARM:LE:32:v5t LE",
            f"// Tool: get_functions; corrected native offset: 0x{address}",
            f"// Existing name: {name}",
            f"// Exact native signature: {signature}",
            f"// Body: 0x{c.get('body_start', '')}..0x{body_end}",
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

    instructions = [line for line in asm_text.splitlines() if line.startswith("0x")]
    mnemonics = Counter()
    offsets = Counter()
    for line in instructions:
        instruction = line.split(": ", 1)[1].split(" ;", 1)[0]
        mnemonic = instruction.split(None, 1)[0]
        mnemonics[mnemonic] += 1
        offsets.update(load_store_offsets(instruction))
    return {
        "address": address,
        "name": name,
        "signature": signature,
        "body_end": body_end,
        "instruction_count": len(instructions),
        "callers": callers,
        "callees": callees,
        "refs": refs,
        "mnemonics": dict(sorted(mnemonics.items())),
        "load_store_offsets": dict(sorted(offsets.items())),
        "c_cache": str(c_path),
        "asm_cache": str(asm_path),
        "refreshed": refreshed,
    }


def write_index(records):
    lines = ["address\tname\tsignature\tbody_end\tinstructions\tcallees\tcallers\trefs\tc_cache\tasm_cache"]
    for record in records:
        callees = ";".join(f"{item['address']}:{item['name']}" for item in record["callees"])
        callers = ";".join(f"{item['address']}:{item['name']}" for item in record["callers"])
        refs = ";".join(record["refs"])
        lines.append("\t".join([
            f"0x{record['address']}", record["name"], record["signature"], f"0x{record['body_end']}",
            str(record["instruction_count"]), callees, callers, refs,
            record["c_cache"], record["asm_cache"],
        ]))
    (ROOT / "cache_index.tsv").write_text("\n".join(lines) + "\n", encoding="utf-8")
    fingerprints = ["address\tname\tmnemonics\tload_store_offsets"]
    for record in records:
        fingerprints.append("\t".join([
            f"0x{record['address']}", record["name"], json.dumps(record["mnemonics"], sort_keys=True),
            json.dumps(record["load_store_offsets"], sort_keys=True),
        ]))
    (ROOT / "native_fingerprints.tsv").write_text("\n".join(fingerprints) + "\n", encoding="utf-8")


def main():
    phase = sys.argv[1] if len(sys.argv) > 1 else "1"
    if phase == "all":
        addresses = PHASES["1"] + PHASES["2"] + PHASES["3"]
    else:
        addresses = PHASES[phase]
    current = []
    for index, address in enumerate(addresses, 1):
        record = collect(address)
        current.append(record)
        print(f"[{index:02d}/{len(addresses)}] 0x{address} {record['name']} ({record['instruction_count']} instructions)", flush=True)
    (ROOT / f"collection_phase{phase}_summary.json").write_text(json.dumps(current, indent=2) + "\n", encoding="utf-8")
    all_records = []
    for file_phase in ("1", "2", "3"):
        path = ROOT / f"collection_phase{file_phase}_summary.json"
        if path.exists():
            all_records.extend(json.loads(path.read_text()))
    write_index(all_records)
    print(f"Indexed {len(all_records)} bodies")


if __name__ == "__main__":
    main()
