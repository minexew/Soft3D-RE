#!/usr/bin/env python3
import json
from collections import Counter
from pathlib import Path

ROOT = Path(__file__).resolve().parents[2]
OUT = ROOT / ".agent_work" / "outbox" / "A2"
OUT.mkdir(parents=True, exist_ok=True)
rows = []

E = {
    "rtti": ".agent_work/a320/rtti_resource_candidates.tsv",
    "functions": ".agent_work/a320/find_functions.json",
    "strings": ".agent_work/a320/resource_string_xrefs.tsv",
    "filepak": ".agent_work/a320/native/filepak_methods.json",
    "filepak_asm": ".agent_work/a320/native/80a006c8.asm.json",
    "archive_base": ".agent_work/a320/native/archive_base.json",
    "manager": ".agent_work/a320/native/80a70770.json",
    "cache": ".agent_work/a320/native/resmanager_cache_methods.json",
    "cache_more": ".agent_work/a320/native/cache_missing_methods.json",
    "cache_asm": ".agent_work/a320/native/80ae50d4.asm.json",
    "release_asm": ".agent_work/a320/native/80a70c30.asm.json",
    "ctor": ".agent_work/a320/native/resource_ctor_dtor_methods.json",
    "loaders": ".agent_work/a320/native/resource_loaders.json",
    "parsers": ".agent_work/a320/native/parser_methods.json",
    "sau_asm": ".agent_work/a320/native/80a4af20.asm.json",
    "stream1": ".agent_work/a320/native/stream_methods_1.json",
    "stream2": ".agent_work/a320/native/stream_methods_2.json",
    "read16_asm": ".agent_work/a320/native/80a5def8.asm.json",
    "read32_asm": ".agent_work/a320/native/80a5df48.asm.json",
    "readstr_asm": ".agent_work/a320/native/80a5dfb4.asm.json",
    "write16_asm": ".agent_work/a320/native/80a5eb24.asm.json",
    "write32_asm": ".agent_work/a320/native/80a5ebe0.asm.json",
    "outfile_asm": ".agent_work/a320/native/80a5f104.asm.json",
    "doc_filepak": "Reverse_Docs/formats/filepak_api.md",
    "doc_manager": "Reverse_Docs/engine/resmanager_api.md",
    "doc_resource": "Reverse_Docs/engine/resource_parsing_api.md",
    "doc_stream": "Reverse_Docs/engine/symbian3rd_streams.md",
}


def add(arm, mips, method, name, subsystem, confidence, anchors, classification, impact, notes, refs):
    direction = "n/a" if classification == "SAME" else "MIPS" if classification == "DELTA" else "unknown"
    row = {
        "id": f"A2-R-{len(rows) + 1:03d}",
        "arm_addr": f"0x{arm:08x}",
        "mips_addr": f"0x{mips:08x}",
        "class_method": method,
        "proposed_name": name,
        "subsystem": subsystem,
        "match": {"confidence": confidence, "anchors": anchors},
        "class": classification,
        "direction": direction,
        "evidence_refs": [E[key] for key in refs],
        "portable_impact": impact,
        "actions_applied": [],
        "status": "proposed",
        "owner": "A2",
        "notes": f"from ARM 0x{arm:08x}, {confidence}, <{'; '.join(anchors)}>. {notes} Semantic spot-check recorded in the cited MIPS cache; proposal only, native edits=0.",
    }
    rows.append(row)


C = "CONFIRMED"
P = "PROBABLE"

add(0x0009f8bc, 0x80a0059c, "S3dFilePak_Ctor", "S3dFilePak_Ctor", "FilePak", C,
    ["RTTI s3dFilePak vtable 0x80ae1d18", "manager+0x28 constructor call"],
    "SAME", "none", "MIPS stores allocationBase=0 at +0x18, entryCount=0 at +0x1c, selectedEntryIndex=-1 at +0x1e, and the same 0x48-byte embedded extent.",
    ["rtti", "ctor", "doc_filepak"])
add(0x0009fbd8, 0x80a006c8, "S3dFilePak_Open", "S3dFilePak_Open", "FilePak", C,
    ["0x44-byte entry records", "global archive base 0x150000", "rb mode 0x80aea9f0"],
    "DELTA", "platform", "MIPS seeks to 0x150000, subtracts that base from archive size, and uses narrow paths; streaming and resident table initialization otherwise follow the ARM candidate.",
    ["rtti", "filepak", "filepak_asm", "archive_base", "strings", "doc_filepak"])
add(0x0009fdf8, 0x80a00844, "S3dFilePak_Close", "S3dFilePak_Close", "FilePak", C,
    ["FilePak destructor call neighborhood", "+0x18/+0x1c/+0x1e resets"],
    "SAME", "none", "MIPS conditionally frees allocationBase and closes file, then resets selected index and count while retaining other fields.",
    ["rtti", "filepak", "ctor", "doc_filepak"])
add(0x0009fe60, 0x80a00890, "S3dFilePak_Select", "S3dFilePak_Select", "FilePak", C,
    ["16 loader callers", "0x44 binary-search stride", "entry bounds +0x24/+0x28/+0x2c"],
    "DELTA", "version-delta", "MIPS performs case-sensitive narrow strcmp directly on the 64-byte path field, derives end from the next offset or archive size, and returns 5 on failure; ARM candidate first narrows UTF-16.",
    ["rtti", "filepak", "loaders", "doc_filepak"])
add(0x000a00e8, 0x80a00a04, "S3dFilePak_Seek", "S3dFilePak_Seek", "FilePak", C,
    ["shared FilePak call graph", "origin branches 0/1/2 and unsigned clamps"],
    "SAME", "none", "MIPS clamps to selected start/end inclusively and returns 5 without a selection, matching the ARM candidate.",
    ["filepak", "loaders", "doc_filepak"])
add(0x000a01f0, 0x80a00a90, "S3dFilePak_Tell", "S3dFilePak_Tell", "FilePak", C,
    ["shared FilePak call graph", "current-start subtraction at +0x2c/+0x24"],
    "SAME", "none", "MIPS returns currentPosition-selectedEntryStart or -1 when selectedEntryIndex is -1.",
    ["filepak", "loaders", "doc_filepak"])
add(0x000a0244, 0x80a00ab4, "S3dFilePak_Read", "S3dFilePak_Read", "FilePak", C,
    ["shared FilePak call graph", "end-current+1 boundary", "0x150000 streaming bias"],
    "DELTA", "platform", "MIPS retains the ARM candidate's end-current+1 over-end byte count and mode split, but streaming seek adds the appended-SPK base 0x150000 after subtracting allocationBase.",
    ["filepak", "archive_base", "doc_filepak"])
add(0x000a0370, 0x80a00b98, "S3dFilePak_SetEngine", "S3dFilePak_SetEngine", "FilePak", C,
    ["s3dFilePak vtable slot 2", "+0x0c/+0x04 stores and log propagation"],
    "SAME", "none", "MIPS propagates engine to embedded IO, this object, and log at +0x34.",
    ["rtti", "filepak", "doc_filepak"])

add(0x000e4e78, 0x80a70770, "ResManager_GetResource", "ResManager_GetResource", "ResourceManager", C,
    ["four unique extension strings", "four concrete RTTI vtables", "four-level cache call graph"],
    "DELTA", "version-delta", "MIPS uses narrow keys and allocation sizes 0xb4/0xdc/0xf8/0x104 for SAU/SOJ/SAI/STX, normalizes directories, searches/promotes four caches, and constructs through manager+0x28.",
    ["strings", "manager", "rtti", "doc_manager"])
add(0x000e549c, 0x80a70c30, "ResManager_ReleaseResource", "ResManager_ReleaseResource", "ResourceManager", C,
    ["ResourceCache_Remove call graph", "lw/addiu/sw at resource+0xa8"],
    "DELTA", "version-delta", "MIPS decrements the word at resource+0xa8 and skips removal/deletion while the result is positive; at zero or below it searches four caches using path+0x28 and invokes the deleting destructor. ARM candidate documents unconditional deletion.",
    ["release_asm", "cache", "doc_manager"])
add(0x000e5390, 0x80a70b7c, "ResManager_ClearCache", "ResManager_ClearCache", "ResourceManager", C,
    ["ResManager destructor call graph", "64-entry pointer gather then ResourceCache_ClearNodes"],
    "SAME", "none", "MIPS gathers resource pointers from the selected cache, deletes each through vtable slot +4, then frees nodes, preserving the ARM candidate's ordering.",
    ["cache", "cache_more", "ctor", "doc_manager"])
add(0x000e4db8, 0x80a70cc0, "Resource_Initialize", "Resource_Initialize", "Resource", C,
    ["sole ResManager_GetResource caller", "four-character extension removal", "virtual loader slot +0x0c"],
    "DELTA", "version-delta", "MIPS narrow layout is path+0x28, filename+0x68, directory+0x88, trailing word+0xa8; the extension terminator stores at +0x64+strlen(filename), exactly filename[length-4].",
    ["manager", "cache", "doc_resource"])
add(0x0000f3d4, 0x80ae124c, "Resource_SetEngine", "Resource_SetEngine", "Resource", C,
    ["Resource vtable slot 2", "+0x0c IO, +0x14 log, +0x04 base propagation"],
    "SAME", "none", "MIPS updates embedded IO, then log, then base in the ARM candidate's order.",
    ["rtti", "parsers", "doc_resource"])
add(0x0000f538, 0x80ae1344, "TextureRes_SetEngine", "TextureRes_SetEngine", "Resource", C,
    ["TextureRes vtable slot 2", "embedded Texture engine/log/base stores"],
    "SAME", "none", "MIPS updates the embedded Texture at resource+0xac before applying the ordinary Resource propagation; the smaller base offset is independently derived from MIPS stores.",
    ["rtti", "parsers", "doc_resource"])
add(0x000f385c, 0x80ae41c8, "ResourceCache_Ctor", "ResourceCache_Ctor", "ResourceCache", P,
    ["four calls with 0x100 from engine constructors", "0x108-byte bucket allocation"],
    "SAME", "none", "MIPS stores bucket count and allocates count*0x108 bytes, clearing each bucket head at +0x104.",
    ["ctor", "doc_manager"])
add(0x000f3908, 0x80ae19bc, "ResourceCache_Dtor", "ResourceCache_Dtor", "ResourceCache", P,
    ["ResManager destructor loop", "ClearNodes then bucket-array free"],
    "SAME", "none", "MIPS clears nodes before freeing and nulling the bucket array.",
    ["cache_more", "ctor", "doc_manager"])
add(0x000e5584, 0x80ae4fa0, "ResourceCache_Find", "ResourceCache_Find", "ResourceCache", C,
    ["ResManager_GetResource callee", "0x108 bucket stride and +0x100/+0x104 fields"],
    "DELTA", "version-delta", "MIPS hashes a narrow key, compares key bytes at node+0x00, and returns resource+0x100; ARM candidate key storage begins at +0x04.",
    ["manager", "cache", "doc_manager"])
add(0x000e5640, 0x80ae5034, "ResourceCache_Remove", "ResourceCache_Remove", "ResourceCache", C,
    ["GetResource and ReleaseResource callers", "bucket/previous/next chain updates"],
    "DELTA", "version-delta", "MIPS unlinks through +0x104 and deletes through the same helper while comparing narrow key bytes at node+0x00.",
    ["manager", "cache", "release_asm", "doc_manager"])
add(0x000e570c, 0x80ae50d4, "ResourceCache_Insert", "ResourceCache_Insert", "ResourceCache", C,
    ["ResManager_GetResource callee", "instruction-level 0x108-node stores"],
    "DELTA", "version-delta", "MIPS stores bucket number at node+0x00 and then strcpy overwrites it with narrow key bytes; resource=+0x100 and next=+0x104. It retains the bucket-record comparison and skipped-last-node duplicate defect.",
    ["cache", "cache_asm", "doc_manager"])
add(0x000e5b18, 0x80ae19f8, "ResourceCache_ClearNodes", "ResourceCache_ClearNodes", "ResourceCache", P,
    ["ResManager_ClearCache callee", "bucket loop and iterative DeleteNode"],
    "SAME", "none", "MIPS deletes every chain node and sets each bucket head at +0x104 to null.",
    ["cache", "cache_more", "doc_manager"])
add(0x000e5c5c, 0x80ae1a88, "ResourceCache_DeleteNode", "ResourceCache_DeleteNode", "ResourceCache", P,
    ["ClearNodes and Remove callers", "next pointer read before operator delete"],
    "SAME", "none", "MIPS returns next from +0x104 after deleting the supplied node.",
    ["cache_more", "doc_manager"])
add(0x000e5bd0, 0x80ae5374, "ResourceCache_Hash", "ResourceCache_Hash", "ResourceCache", C,
    ["Find/Remove/Insert shared callee", "multiply-by-33 and unsigned bucket remainder"],
    "DELTA", "version-delta", "MIPS accumulates hash=hash*33+signed narrow char and returns hash%bucketCount; ARM candidate iterates UTF-16 code units.",
    ["cache_more", "cache", "doc_manager"])
add(0x000f3bf4, 0x80ae13a0, "ResManager_Dtor", "ResManager_Dtor", "ResourceManager", C,
    ["ResManager vtable slot 0", "four ClearCache calls and embedded FilePak destruction"],
    "SAME", "none", "MIPS clears levels 0..3, closes/destroys FilePak at +0x28, then destroys caches and base.",
    ["rtti", "ctor", "doc_manager"])

add(0x00114b30, 0x80a4ade4, "LoadSauResource", "LoadSauResource", "ResourceParser", C,
    ["AudioData vtable loader slot 3", "whole-entry FilePak sequence", "PCM fields +0xac/+0xb0"],
    "DELTA", "version-delta", "MIPS stores sampleCount=compressedBytes*2 at +0xac and PCM allocation at +0xb0, allocating two bytes per sample; the smaller offsets reflect the narrow Resource base.",
    ["rtti", "loaders", "doc_resource"])
add(0x00114ce0, 0x80a4af20, "DecodeSauAdpcm", "DecodeSauAdpcm", "ResourceParser", C,
    ["sole LoadSauResource callee", "index/step tables 0x80b2f9bc/0x80b2f9dc", "shift sequence 0 then 4"],
    "SAME", "none", "MIPS consumes low nibble then high nibble, clamps step index to 0..88, saturates signed 16-bit output, and emits two samples per byte. The t3 packed word is an ABI register, not uninitialized input.",
    ["sau_asm", "parsers", "doc_resource"])
add(0x000e8198, 0x80a6e5f8, "LoadSojResource", "LoadSojResource", "ResourceParser", C,
    ["ObjectRes vtable loader slot 3", "whole-entry FilePak sequence", "selection failure translated to 3"],
    "SAME", "none", "MIPS selects, seeks end, tells, allocates, reads, invokes ParseSojModel, and frees temporary storage with statuses 3/4/8.",
    ["rtti", "loaders", "doc_resource"])
add(0x000e829c, 0x80a6e6dc, "ParseSojModel", "ParseSojModel", "ResourceParser", C,
    ["sole LoadSojResource callee", "0x34 materials, 0x30 surfaces, six-word bounds"],
    "SAME", "none", "MIPS parses materials, surfaces, and trailer with the same record sizes, frees arrays on material failure and zero surfaces, and returns 6 for material parse errors.",
    ["parsers", "doc_resource"])
add(0x00115184, 0x80a497ec, "LoadSaiResource", "LoadSaiResource", "ResourceParser", C,
    ["Animation vtable loader slot 3", "three unique Load Animation strings", "whole-entry FilePak sequence"],
    "SAME", "none", "MIPS propagates selection failure, returns 8 for tell failure and 4 for allocation failure, then calls ParseSaiAnimation and frees temporary storage.",
    ["rtti", "strings", "loaders", "doc_resource"])
add(0x001152b0, 0x80a49904, "ParseSaiAnimation", "ParseSaiAnimation", "ResourceParser", C,
    ["sole LoadSaiResource callee", "0x44 keyframes and sign/magnitude tracks", "optional morph pairs"],
    "SAME", "none", "MIPS parses start/end, bounds with one-bounds duplication, 0x44-byte keyframes, nine signed rotation terms, three translations, fixed identity constants, and optional two-target morph records.",
    ["parsers", "doc_resource"])
add(0x0000f500, 0x80ae1328, "TextureRes_LoadStxResource", "TextureRes_LoadStxResource", "ResourceParser", C,
    ["TextureRes vtable loader slot 3", "single forward to Texture+0xac loader"],
    "SAME", "none", "MIPS forwards entry name and FilePak to the embedded Texture loader at +0xac; this is a thunk edge, not a separate parser body.",
    ["rtti", "parsers", "doc_resource"])
add(0x000d818c, 0x80a222d4, "ParseStxTexture", "ParseStxTexture", "ResourceParser", C,
    ["shared archive/file loader callee", "12-byte header and palette/depth masks"],
    "SAME", "none", "MIPS uses depth bits 4-5 with zero->4, palette bits 6-7 with 0x40->64-byte entries, signed16 transparency, four-byte cursor alignment, direct pixel copy, and GetPow2.",
    ["parsers", "doc_resource"])
add(0x000d85d4, 0x80a22594, "Texture_LoadStxFile", "Texture_LoadStxFile", "ResourceParser", C,
    ["TextureRes loader neighborhood", "rb mode 0x80aeb804", "shared ParseStxTexture callee"],
    "DELTA", "version-delta", "MIPS uses a narrow standalone path and retains success-path close before parsing; open/tell/allocation early exits and parser constants otherwise follow the ARM candidate.",
    ["loaders", "parsers", "strings", "doc_resource"])

add(0x001177b8, 0x80a5dc30, "Stream_IsEnd", "Stream_IsEnd", "Stream", P,
    ["Stream +0x08/+0x0c layout", "signed size-1 comparison"],
    "SAME", "none", "MIPS returns position>=size-1 using signed arithmetic.",
    ["rtti", "stream1", "doc_stream"])
add(0x001177f8, 0x80a5dc48, "Stream_Seek", "Stream_Seek", "Stream", C,
    ["Stream +0x08/+0x0c layout", "origin/status branches 0/1/2, 2/5"],
    "SAME", "none", "MIPS rejects invalid origins with 2 and enforces 0<=destination<size with status 5, including the end-origin base of stored size.",
    ["stream1", "doc_stream"])
add(0x001179fc, 0x80a5dda0, "InputStream_Read", "InputStream_Read", "Stream", P,
    ["Stream buffer/cursor fields +0x04/+0x0c", "strict position+bytes<size check"],
    "SAME", "none", "MIPS copies from buffer+position, advances only on success, and returns 5 at the sentinel boundary.",
    ["stream1", "doc_stream"])
add(0x00117d60, 0x80a5def8, "InputStream_ReadInt16BE", "InputStream_ReadInt16LE", "Stream", C,
    ["Stream raw-read neighborhood", "lbu byte0 | lbu byte1<<8 instructions"],
    "DELTA", "version-delta", "MIPS reads a little-endian signed 16-bit value with the same sentinel check and status 5; ARM candidate is big-endian.",
    ["read16_asm", "stream1", "doc_stream"])
add(0x00117e18, 0x80a5df48, "InputStream_ReadInt32BE", "InputStream_ReadInt32LE", "Stream", C,
    ["20 typed-read callers", "four lbu/or shifts 0/8/16/24"],
    "DELTA", "version-delta", "MIPS assembles a little-endian 32-bit value byte by byte and advances four bytes on success; ARM candidate is big-endian.",
    ["read32_asm", "stream1", "doc_stream"])
add(0x00117f18, 0x80a5dfb4, "InputStream_ReadWideString", "InputStream_ReadNarrowStringLE", "Stream", C,
    ["little-endian int16 prefix", "capacity-byte memset and raw memcpy"],
    "DELTA", "version-delta", "MIPS reads a little-endian signed byte count, rejects negative/over-capacity values, clears exactly capacity bytes, and copies narrow payload bytes without a serialized terminator. ARM candidate clears capacity*2 for UTF-16.",
    ["readstr_asm", "stream1", "doc_stream"])
add(0x0011800c, 0x80a5e094, "InputStream_ReadFixedBE", "InputStream_ReadFixedLE", "Stream", P,
    ["ReadInt32 adjacent body and identical bounds", "four-byte raw fixed-point load"],
    "DELTA", "version-delta", "MIPS reads the fixed-point word in little-endian order with the same cursor/sentinel semantics.",
    ["stream1", "read32_asm", "doc_stream"])
add(0x00118190, 0x80a5e1d4, "InputStream_ReadVec3BE", "InputStream_ReadVec3LE", "Stream", P,
    ["three sequential little-endian word reads", "first-error propagation"],
    "DELTA", "version-delta", "MIPS reads three little-endian fixed-point words and stops at the first sentinel error.",
    ["stream1", "read32_asm", "doc_stream"])
add(0x0011851c, 0x80a5e51c, "InputFileStream_Ctor", "InputFileStream_Ctor", "Stream", C,
    ["InputFileStream RTTI vtable 0x80ae34e8", "rb mode and whole-file buffering"],
    "DELTA", "version-delta", "MIPS uses a narrow path, stores file length directly as stored size, allocates/reads that many bytes, and closes immediately; missing files retain empty-stream behavior.",
    ["rtti", "stream1", "strings", "doc_stream"])
add(0x00118a2c, 0x80a5e894, "OutputStream_Write", "OutputStream_Write", "Stream", P,
    ["OutputStream +0x10 capacity and Reserve callee", "position+1 sentinel maintenance"],
    "SAME", "none", "MIPS grows while position+bytes>=capacity, copies at buffer+position, advances, and raises stored size to at least position+1.",
    ["stream2", "doc_stream"])
add(0x00118b08, 0x80a5e94c, "OutputStream_Reserve", "OutputStream_Reserve", "Stream", P,
    ["seven typed/raw write callers", "old capacity plus twice requested or plus one"],
    "SAME", "none", "MIPS computes newCapacity=old+2*bytes, adds one if unchanged, copies old capacity bytes, and frees the old buffer only after a nonnull replacement.",
    ["stream2", "doc_stream"])
add(0x00118eb8, 0x80a5eb24, "OutputStream_WriteInt16BE", "OutputStream_WriteInt16LE", "Stream", C,
    ["Reserve/OutputStream call graph", "sb low byte then sb high byte"],
    "DELTA", "version-delta", "MIPS writes low then high byte with the same growth and sentinel rules; ARM candidate writes big-endian.",
    ["write16_asm", "stream2", "doc_stream"])
add(0x00118fcc, 0x80a5ebe0, "OutputStream_WriteInt32BE", "OutputStream_WriteInt32LE", "Stream", C,
    ["20 typed-write callers", "four sb shifts 0/8/16/24"],
    "DELTA", "version-delta", "MIPS writes least-significant byte first and updates size to position+1; ARM candidate writes big-endian.",
    ["write32_asm", "stream2", "doc_stream"])
add(0x00119150, 0x80a5ecc0, "OutputStream_WriteWideString", "OutputStream_WriteNarrowStringLE", "Stream", C,
    ["narrow strlen and little-endian int16 prefix", "raw narrow payload copy"],
    "DELTA", "version-delta", "MIPS writes narrow string byte length as little-endian signed16 followed by exactly that many narrow bytes, with null returning 2; ARM candidate serializes UTF-16 code units.",
    ["stream2", "write16_asm", "doc_stream"])
add(0x001191e8, 0x80a5ee40, "OutputStream_WriteFixedBE", "OutputStream_WriteFixedLE", "Stream", P,
    ["WriteInt32 adjacent body and vector-helper callers", "four little-endian byte stores"],
    "DELTA", "version-delta", "MIPS serializes fixed-point words little-endian with the same growth and sentinel maintenance.",
    ["stream2", "write32_asm", "doc_stream"])
add(0x00119400, 0x80a5ef70, "OutputStream_WriteVec3BE", "OutputStream_WriteVec3LE", "Stream", P,
    ["three sequential WriteFixedLE calls", "first-error propagation"],
    "DELTA", "version-delta", "MIPS writes three little-endian words in vector order and stops at the first error.",
    ["stream2", "write32_asm", "doc_stream"])
add(0x001197c8, 0x80a5f104, "OutputFileStream_Ctor", "OutputFileStream_Ctor", "Stream", C,
    ["OutputFileStream RTTI vtable 0x80ae3488", "wb mode and +0x14/+0x18 fields"],
    "DELTA", "version-delta", "MIPS uses a narrow path and, on open failure, clears +0x18, deletes the allocated IO at +0x14, and nulls it. ARM candidate retains that allocation, producing different failed-open Flush behavior.",
    ["rtti", "outfile_asm", "stream2", "strings", "doc_stream"])
add(0x00119cc4, 0x80a5f4ec, "OutputFileStream_Flush", "OutputFileStream_Flush", "Stream", P,
    ["OutputFileStream +0x14 IO check", "stored-size write including sentinel"],
    "SAME", "none", "MIPS returns 3 only when IO pointer +0x14 is null; otherwise it writes buffer at stored size, ignores the underlying write result, and returns zero.",
    ["stream2", "doc_stream"])

assert len(rows) == 50, len(rows)
functions = json.loads((ROOT / ".agent_work" / "a320" / "find_functions.json").read_text())["functions"]
live = {int(row["address"], 16): row["name"] for row in functions}
conflicts = []
for row in rows:
    address = int(row["mips_addr"], 16)
    current = live.get(address)
    if current is None:
        raise SystemExit(f"missing live function for {row['id']} {row['mips_addr']}")
    if not current.startswith("FUN_"):
        conflicts.append({
            "id": row["id"], "mips_addr": row["mips_addr"], "existing_name": current,
            "proposed_name": row["proposed_name"],
            "proposal": f"REVIEW: from ARM {row['arm_addr']}; preserve existing name pending A0 arbitration",
            "status": "proposed", "owner": "A2", "actions_applied": [],
        })
    if not row["notes"].startswith("from ARM "):
        raise SystemExit(f"missing provenance: {row['id']}")

jsonl = "".join(json.dumps(row, ensure_ascii=False, separators=(",", ":")) + "\n" for row in rows)
(OUT / "mips_resource_matches.jsonl").write_text(jsonl)
(OUT / "conflicts.jsonl").write_text("".join(json.dumps(row) + "\n" for row in conflicts))

confidence = Counter(row["match"]["confidence"] for row in rows)
classes = Counter(row["class"] for row in rows)
subsystems = Counter(row["subsystem"] for row in rows)
summary = [
    "# A2 MIPS resource/core correspondence checkpoint",
    "",
    "Program: `/7days_a320.bin`, `MIPS:LE:32:default`, little-endian, base `0x80a00000`, 2,741 functions. All 50 rows are ungated proposals; `actions_applied` is empty and native edits are zero.",
    "",
    "## Bootstrap evidence",
    "",
    "- Image SHA-256 and two-block layout verified; all 72 CCDL import names, addresses, and eight-byte placeholder stubs verified with zero conflicts.",
    f"- Defined strings: 776; focused resource/mode strings: 43; RTTI-shaped names: 127; independently scanned typeinfo candidates: 121; vtable-bearing candidates: 88; focused resource/stream classes: 18.",
    "- The RTTI scan uses MIPS name-pointer and function-pointer graphs. It does not import ARM typeinfo or structure layouts.",
    "- MIPS resource layout is narrow-character: SAU/SOJ/SAI/STX allocations are `0xb4/0xdc/0xf8/0x104`; Resource path/name/directory/trailing word are `+0x28/+0x68/+0x88/+0xa8`.",
    "- MIPS SPK access is based at appended-archive offset `0x150000`. Cache nodes use narrow key bytes at `+0x00`, resource at `+0x100`, next at `+0x104`; insertion overwrites the earlier bucket-number store with the key.",
    "- A320 typed stream integers and string lengths are little-endian; stream strings are narrow. SAU is low-nibble-first, matching the ARM SAU candidate.",
    "",
    "## Counts",
    "",
    f"- Confidence: {dict(confidence)}",
    f"- Taxonomy: {dict(classes)}",
    f"- Subsystems: {dict(subsystems)}",
    f"- Proposed writeback names/comments: {len(rows) - len(conflicts)}; naming conflicts requiring REVIEW: {len(conflicts)}.",
    "",
    "## Correspondences",
    "",
    "| ID | Confidence | Class | ARM | MIPS | Proposed name |",
    "|---|---|---|---:|---:|---|",
]
for row in rows:
    summary.append(f"| {row['id']} | {row['match']['confidence']} | {row['class']} | `{row['arm_addr']}` | `{row['mips_addr']}` | `{row['proposed_name']}` |")
summary += [
    "",
    "Each row's `notes` carries its short semantic excerpt and provenance. `evidence_refs` points to the cached native decompilation/disassembly and the ARM claim-candidate document.",
    "",
    "## Proposed writeback batches (A0 gate required)",
    "",
    "1. `A2-R-001`–`A2-R-023`: FilePak, ResManager, Resource, and ResourceCache names plus provenance comments.",
    "2. `A2-R-024`–`A2-R-032`: SAU/SOJ/SAI/STX loader/parser names plus provenance comments.",
    "3. `A2-R-033`–`A2-R-050`: stream names plus provenance comments; LE/narrow suffixes are intentional MIPS behavior names.",
    "",
    "Apply names and comments only in the first gated pass. Do not import ARM structure types: MIPS member offsets and string widths are independently recovered and differ in the rows marked DELTA. No prototype/type writeback is proposed in this checkpoint.",
    "",
]
(OUT / "mips_resource_matches.md").write_text("\n".join(summary))

requests = """# A2 requests and open follow-up

1. A0: gate the three name/comment batches listed in `mips_resource_matches.md`; all 50 rows have empty `actions_applied` and no native edits were made.
2. A0/A1: route the confirmed MIPS deltas for adjudication: appended-SPK base `0x150000`, narrow resource/cache keys, ReleaseResource's `+0xa8` decrement guard, little-endian/narrow streams, and OutputFileStream open-failure cleanup. These are version/platform evidence, not requests to change the ARM-faithful portable baseline.
3. Follow-up mapper: resolve helpers outside this 50-row checkpoint, including Stream GetSize/Tell/IsValid/SetData, ReadVec2/ReadVec4, OutputStream Clear/Assign/Append, GetFilePakFromManager, and cache pointer-array helpers. Search call sites and undefined/inlined bodies before any ONLY classification.
4. No `res.spk` literal was found in the defined-string inventory. The open path calls FilePak with a global path object and the native archive base is independently fixed at `0x150000`.
5. A1's outbox package was absent at the single initial check; this checkpoint used only the specified ARM documents and independent MIPS evidence.
"""
(OUT / "requests.md").write_text(requests)
print(json.dumps({"rows": len(rows), "confidence": confidence, "classes": classes,
                  "conflicts": len(conflicts), "output": str(OUT)}, default=dict, indent=2))
