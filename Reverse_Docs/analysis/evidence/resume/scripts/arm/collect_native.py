#!/usr/bin/env python3
import json
import sys
import urllib.parse
import urllib.request
from pathlib import Path

ROOT = Path(__file__).resolve().parent
BASE = "http://127.0.0.1:8089"
PROGRAM = "/7days.bin"

PHASE1 = [
    ("000317c8", "GetFilePakFromManager"),
    ("00071b5c", "OpenGameResourceArchive"),
    ("0009f8bc", "S3dFilePak_Ctor"),
    ("0009fa38", "S3dFilePak_Dtor"),
    ("0009fb08", "S3dFilePak_DeletingDtor"),
    ("0009fbd8", "S3dFilePak_Open"),
    ("0009fdf8", "S3dFilePak_Close"),
    ("0009fe60", "S3dFilePak_Select"),
    ("000a00e8", "S3dFilePak_Seek"),
    ("000a01f0", "S3dFilePak_Tell"),
    ("000a0244", "S3dFilePak_Read"),
    ("000a0348", "S3dFilePak_GetEntryCount"),
    ("000a0370", "S3dFilePak_SetEngine"),
    ("000e4e78", "ResManager_GetResource"),
    ("000e5390", "ResManager_ClearCache"),
    ("000e549c", "ResManager_ReleaseResource"),
    ("000f3450", "ResManager_Ctor"),
    ("000f3bf4", "ResManager_Dtor"),
    ("000f3a74", "ResManager_DeletingDtor"),
    ("000f385c", "ResourceCache_Ctor"),
    ("000f3908", "ResourceCache_Dtor"),
    ("000e5584", "ResourceCache_Find"),
    ("000e5640", "ResourceCache_Remove"),
    ("000e570c", "ResourceCache_Insert"),
    ("000e5b18", "ResourceCache_ClearNodes"),
    ("000e5bd0", "ResourceCache_Hash"),
    ("000e5c5c", "ResourceCache_DeleteNode"),
    ("000e5980", "CollectCacheResourcePointers"),
    ("000e4db8", "Resource_Initialize"),
    ("000e555c", "Resource_GetPath"),
    ("0000f3d4", "Resource_SetEngine"),
    ("0000f0c0", "Resource_Ctor"),
    ("0000ef0c", "Resource_Dtor"),
    ("0000f490", "Resource_VtableDtor"),
    ("0000f500", "TextureRes_LoadStx"),
    ("000d818c", "ParseStxTexture"),
    ("000e8198", "LoadSojResource"),
    ("000e829c", "ParseSojModel"),
    ("00115184", "LoadSaiResource"),
    ("001152b0", "ParseSaiAnimation"),
    ("00114b30", "LoadSauResource"),
    ("00114ce0", "DecodeSauAdpcm"),
    ("001145c8", "GetAudioDataPcmSampleCount"),
    ("001145f0", "GetAudioDataPcmBuffer"),
    ("0011773c", "Stream_GetSize"),
    ("00117768", "Stream_IsValid"),
    ("001177b8", "Stream_IsEnd"),
    ("001177f8", "Stream_Seek"),
    ("001179fc", "InputStream_Read"),
    ("00118a2c", "OutputStream_Write"),
]

PHASE2 = [
    ("00026750", "Resource_GetDirectory"),
    ("00026778", "Resource_GetName"),
    ("0000f538", "TextureRes_SetEngine"),
    ("000d7ff8", "Texture_Resize"),
    ("000d85d4", "Texture_LoadStxFile"),
    ("000d8744", "Texture_Reset"),
    ("001171e8", "Stream_CtorDefault"),
    ("00117298", "Stream_CtorSize"),
    ("00117388", "Stream_CtorCopy"),
    ("001174b8", "Stream_CtorFromMemory"),
    ("001175b0", "Stream_DtorHelper"),
    ("00117714", "Stream_GetData"),
    ("001178ec", "InputStream_CtorFromMemory"),
    ("00117984", "InputStream_CtorDefault"),
    ("00117a94", "InputStream_SetData"),
    ("00117c44", "InputStream_ReadBool"),
    ("00117cd8", "InputStream_ReadByte"),
    ("00117d60", "InputStream_ReadInt16BE"),
    ("00117e18", "InputStream_ReadInt32BE"),
    ("00117f18", "InputStream_ReadWideString"),
    ("0011800c", "InputStream_ReadFixedBE"),
    ("0011810c", "InputStream_ReadVec2BE"),
    ("00118190", "InputStream_ReadVec3BE"),
    ("00118244", "InputStream_ReadVec4BE"),
    ("00118328", "InputStream_ReadBoundsBE"),
    ("0011851c", "InputFileStream_Ctor"),
    ("00118b08", "OutputStream_Reserve"),
    ("00118be4", "OutputStream_Clear"),
    ("00118c18", "OutputStream_Assign"),
    ("00118ccc", "OutputStream_Append"),
    ("00118d18", "OutputStream_WriteBool"),
    ("00118de8", "OutputStream_WriteByte"),
    ("00118eb8", "OutputStream_WriteInt16BE"),
    ("00118fcc", "OutputStream_WriteInt32BE"),
    ("00119150", "OutputStream_WriteWideString"),
    ("001191e8", "OutputStream_WriteFixedBE"),
    ("0011936c", "OutputStream_WriteVec2BE"),
    ("00119400", "OutputStream_WriteVec3BE"),
    ("001194cc", "OutputStream_WriteVec4BE"),
    ("001195d0", "OutputStream_WriteBoundsBE"),
    ("001197c8", "OutputFileStream_Ctor"),
    ("00119cc4", "OutputFileStream_Flush"),
    ("00117b34", "InputDataStream_CtorFromMemory"),
    ("00117c08", "InputDataStream_CtorDefault"),
    ("0011885c", "OutputStream_CtorDefault"),
    ("00119e68", "OutputDataStream_CtorDefault"),
    ("001183ac", "InputFileStream_CtorDuplicate"),
    ("00119654", "OutputFileStream_CtorDuplicate"),
    ("00119adc", "OutputFileStream_Dtor"),
]


def call(tool, **params):
    params["program"] = PROGRAM
    url = f"{BASE}/{tool}?{urllib.parse.urlencode(params)}"
    request = urllib.request.Request(url, headers={"Accept": "application/json"})
    opener = urllib.request.build_opener(urllib.request.ProxyHandler({}))
    with opener.open(request, timeout=90) as response:
        result = json.load(response)
    if not isinstance(result, dict) or "error" in result:
        raise RuntimeError(f"{tool} failed: {result}")
    return result


def collect(address, expected_name):
    if not (ROOT / f"{address}.c").exists():
        c = call(
            "get_functions",
            function=f"0x{address}",
            fields="signature,entry_point,body_start,body_end,decompiled_code,callees,callers,refs,labels",
            include_call_context="false",
        )
        if c.get("name") != expected_name or c.get("entry_point") != address:
            raise RuntimeError(f"identity mismatch at {address}: {c.get('name')} {c.get('entry_point')}")
        lines = [
            f"// Program: {PROGRAM} (display out.bin), ARM:LE:32:v5t LE",
            f"// Tool: get_functions; corrected native offset: 0x{address}",
            f"// Existing name: {c['name']}",
            f"// Exact native signature: {c.get('signature', '')}",
            f"// Body: 0x{c.get('body_start', '')}..0x{c.get('body_end', '')}",
            f"// Revision: {json.dumps(c.get('revision', {}), sort_keys=True)}",
        ]
        for field in ("labels", "callers", "callees", "refs"):
            lines.append(f"// {field}: {json.dumps(c.get(field, []), sort_keys=True)}")
        lines.extend(["", c.get("decompiled_code", "")])
        if not c.get("decompiled_code"):
            raise RuntimeError(f"missing decompilation at {address}")
        (ROOT / f"{address}.c").write_text("\n".join(lines), encoding="utf-8")
    else:
        c = None

    if not (ROOT / f"{address}.asm").exists():
        asm = call("disassemble_function", function=f"0x{address}")
        resolved = asm.get("resolved_function", {})
        if resolved.get("name") != expected_name or resolved.get("address") != address:
            raise RuntimeError(f"disassembly identity mismatch at {address}: {resolved}")
        instructions = asm.get("instructions", [])
        if not instructions:
            raise RuntimeError(f"missing disassembly at {address}")
        lines = [
            f"# Program: {PROGRAM} (display out.bin), ARM:LE:32:v5t LE",
            f"# Tool: disassemble_function; corrected native offset: 0x{address}",
            f"# Existing name: {expected_name}",
            f"# Instruction count: {asm.get('count', len(instructions))}",
        ]
        for item in instructions:
            comment = f" ; {item['comment']}" if item.get("comment") else ""
            lines.append(f"0x{item['address']}: {item['instruction']}{comment}")
        (ROOT / f"{address}.asm").write_text("\n".join(lines) + "\n", encoding="utf-8")
        instruction_count = len(instructions)
    else:
        instruction_count = sum(1 for line in (ROOT / f"{address}.asm").read_text(encoding="utf-8").splitlines() if line.startswith("0x"))

    return {
        "address": address,
        "expected_name": expected_name,
        "c_cache": str(ROOT / f"{address}.c"),
        "asm_cache": str(ROOT / f"{address}.asm"),
        "instruction_count": instruction_count,
        "decompile_refreshed": c is not None,
    }


def main():
    phase = sys.argv[1] if len(sys.argv) > 1 else "1"
    bodies = {"1": PHASE1, "2": PHASE2, "all": PHASE1 + PHASE2}.get(phase)
    if bodies is None:
        raise SystemExit("usage: collect_native.py [1|2|all]")
    summary = []
    for index, (address, name) in enumerate(bodies, 1):
        result = collect(address, name)
        summary.append(result)
        print(f"[{index:02d}/{len(bodies)}] 0x{address} {name} ({result['instruction_count']} instructions)", flush=True)
    output = ROOT / f"collection_phase{phase}_summary.json"
    output.write_text(json.dumps(summary, indent=2) + "\n", encoding="utf-8")
    print(f"Wrote {output}")


if __name__ == "__main__":
    main()
