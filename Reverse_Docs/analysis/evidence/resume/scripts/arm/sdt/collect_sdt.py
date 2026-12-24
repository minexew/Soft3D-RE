#!/usr/bin/env python3
import json
import urllib.parse
import urllib.request
from pathlib import Path

ROOT = Path(__file__).resolve().parent
BASE = "http://127.0.0.1:8089"
PROGRAM = "/7days.bin"
ADDRESSES = [
    "000f4ecc", "000f50a0", "000f6838", "000f3f40", "000f1584",
    "0006ebc0", "00112fe0", "00113950", "00113820", "00088594",
    "00071ae4", "000f5460", "001137d4", "000f7760", "0006e4dc",
]


def call(tool, **params):
    params["program"] = PROGRAM
    url = f"{BASE}/{tool}?{urllib.parse.urlencode(params)}"
    opener = urllib.request.build_opener(urllib.request.ProxyHandler({}))
    with opener.open(url, timeout=120) as response:
        result = json.load(response)
    if "error" in result:
        raise RuntimeError(result)
    return result


def main():
    summary = []
    for address in ADDRESSES:
        c = call("get_functions", function=f"0x{address}", fields="signature,entry_point,body_start,body_end,decompiled_code,callees,callers,refs,labels", include_call_context="false", variant="v5t")
        if c.get("entry_point") != address or not c.get("decompiled_code"):
            raise RuntimeError(f"bad decompilation at {address}: {c}")
        name = c["name"]
        lines = [
            f"// Program: {PROGRAM} (display out.bin), ARM:LE:32:v5t LE",
            f"// Tool: get_functions; corrected native offset: 0x{address}",
            f"// Existing name: {name}",
            f"// Exact native signature: {c.get('signature', '')}",
            f"// Body: 0x{c.get('body_start', '')}..0x{c.get('body_end', '')}",
            f"// Revision: {json.dumps(c.get('revision', {}), sort_keys=True)}",
            f"// labels: {json.dumps(c.get('labels', []), sort_keys=True)}",
            f"// callers: {json.dumps(c.get('callers', []), sort_keys=True)}",
            f"// callees: {json.dumps(c.get('callees', []), sort_keys=True)}",
            f"// refs: {json.dumps(c.get('refs', []), sort_keys=True)}",
            "",
            c["decompiled_code"],
        ]
        (ROOT / f"{address}.c").write_text("\n".join(lines), encoding="utf-8")
        asm = call("disassemble_function", function=f"0x{address}")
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
        (ROOT / f"{address}.asm").write_text("\n".join(lines) + "\n", encoding="utf-8")
        summary.append({"address": address, "name": name, "signature": c.get("signature", ""), "body_end": c.get("body_end", ""), "instruction_count": len(instructions), "callers": c.get("callers", []), "callees": c.get("callees", []), "refs": c.get("refs", [])})
        print(f"0x{address} {name} ({len(instructions)} instructions)", flush=True)
    (ROOT / "collection_summary.json").write_text(json.dumps(summary, indent=2) + "\n", encoding="utf-8")
    lines = ["address\tname\tsignature\tbody_end\tinstructions\tcallees\tcallers\trefs"]
    for record in summary:
        lines.append("\t".join([
            f"0x{record['address']}", record["name"], record["signature"], f"0x{record['body_end']}",
            str(record["instruction_count"]),
            ";".join(f"{item['address']}:{item['name']}" for item in record["callees"]),
            ";".join(f"{item['address']}:{item['name']}" for item in record["callers"]),
            ";".join(record["refs"]),
        ]))
    (ROOT / "cache_index.tsv").write_text("\n".join(lines) + "\n", encoding="utf-8")


if __name__ == "__main__":
    main()
