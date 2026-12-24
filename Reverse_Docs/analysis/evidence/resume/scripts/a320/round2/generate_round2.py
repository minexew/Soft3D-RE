#!/usr/bin/env python3
import json
from collections import Counter
from pathlib import Path

ROOT = Path(__file__).resolve().parents[3]
OUT = ROOT / ".agent_work" / "outbox" / "A2"
R2 = ROOT / ".agent_work" / "a320" / "round2"
N = R2 / "native"
rows = []
row_scope = {}
row_action = {}
a1_to_round2 = {}

A1_ROWS = [json.loads(line) for line in (OUT.parent / "A1" / "arm_resource_claims.jsonl").read_text().splitlines()]
A1 = {row["id"]: row for row in A1_ROWS}
ROUND1 = [json.loads(line) for line in (OUT / "mips_resource_matches.jsonl").read_text().splitlines()]
ROUND1_ARM = {row["arm_addr"] for row in ROUND1}
ROUND1_MIPS = {row["mips_addr"] for row in ROUND1}
EXPECTED_REMAINING = [row["id"] for row in A1_ROWS if row["arm_addr"] not in ROUND1_ARM]
assert len(EXPECTED_REMAINING) == 49

M = {
    "resource": str(N / "resource_methods.json"),
    "dtors": str(N / "resource_dtors.json"),
    "stream": str(N / "stream_methods_a.json"),
    "stream_dtors": str(N / "stream_dtors.json"),
    "open_inline": str(N / "open_archive_inline.asm.json"),
    "open_call": str(N / "open_archive_callsite.json"),
    "entry_count": str(N / "filepak_entry_count_80a00b90.asm.json"),
    "sau_inline": str(N / "sau_getters_inline.asm.json"),
    "name_inline": str(N / "resource_name_inline.asm.json"),
    "directory_inline": str(N / "resource_directory_inline.asm.json"),
    "release_inline": str(ROOT / ".agent_work/a320/native/80a70c30.asm.json"),
    "manager_inline": str(ROOT / ".agent_work/a320/native/cache_missing_methods.json"),
    "default_gap": str(N / "stream_gap_80a5dac4.asm.json"),
    "accessor_gap": str(N / "stream_gap_80a5dbfc.asm.json"),
    "output_gap": str(N / "output_gap_80a5e874.asm.json"),
    "vec2": str(N / "readvec2_80a5e100.asm.json"),
    "vec4": str(N / "readvec4_80a5e31c.asm.json"),
    "input_dtor": str(N / "input_stream_dtor_80ae3510.asm.json"),
    "ctor_xrefs": str(N / "input_ctor_xrefs.json"),
    "vtable_xrefs": str(N / "stream_vtable_xrefs.json"),
    "typeinfo_xrefs": str(N / "stream_typeinfo_xrefs.json"),
    "tell_search": str(N / "search_tell_byte_pattern.json"),
    "tell_alt": str(N / "search_tell_alt_raw.json"),
    "setdata_a": str(N / "search_setdata_pattern_a.json"),
    "setdata_b": str(N / "search_setdata_pattern_b.json"),
    "clear_search": str(N / "search_clear_byte_pattern.json"),
    "clear_reverse": str(N / "search_clear_reverse_raw.json"),
    "write_xrefs": str(N / "output_write_xrefs.json"),
    "write_raw": str(N / "search_output_write_calls_raw.json"),
    "assets": ".agent_work/reports/resource_asset_anchors.json",
    "a320_manifest": ".agent_work/reports/a320_spk_manifest.tsv",
    "symbian_manifest": ".agent_work/reports/symbian_spk_manifest.tsv",
    "arm_vtables": ".agent_work/arm/vtables_all.txt",
    "doc_manager": "Reverse_Docs/engine/resmanager_api.md",
    "doc_resource": "Reverse_Docs/engine/resource_parsing_api.md",
    "doc_stream": "Reverse_Docs/engine/symbian3rd_streams.md",
}


def fmt(address):
    return None if address is None else f"0x{address:08x}"


def add(a1_id, mips, name, classification, confidence, anchors, note, refs,
        action="rename", portable_impact=None):
    source = A1[a1_id]
    if portable_impact is None:
        portable_impact = "none" if classification in {"SAME", "UNRESOLVED"} else "version-delta"
    row = {
        "id": f"A2-R-{len(rows) + 51:03d}",
        "arm_addr": source["arm_addr"],
        "mips_addr": fmt(mips),
        "class_method": source["class_method"],
        "proposed_name": name,
        "subsystem": source["subsystem"],
        "match": {"confidence": confidence, "anchors": anchors},
        "class": classification,
        "direction": "n/a" if classification == "SAME" else "MIPS" if classification == "DELTA" else "unknown",
        "evidence_refs": source["evidence_refs"] + [M[ref] for ref in refs],
        "portable_impact": portable_impact,
        "actions_applied": [],
        "status": "proposed",
        "owner": "A2",
        "notes": f"from ARM {source['arm_addr']}, {confidence}, <{'; '.join(anchors)}>. {note}",
    }
    if classification == "UNRESOLVED":
        assert "NEXT STEP:" in note
    else:
        assert "WRITEBACK:" in note
    rows.append(row)
    row_scope[row["id"]] = "A1-99"
    row_action[row["id"]] = action
    a1_to_round2[a1_id] = row["id"]
    return row


def add_supplement(arm, mips, method, name, subsystem, classification, confidence,
                   anchors, note, refs, action="rename", portable_impact=None):
    if portable_impact is None:
        portable_impact = "none" if classification in {"SAME", "UNRESOLVED"} else "version-delta"
    arm_text = "unpaired" if arm is None else f"0x{arm:08x}"
    row = {
        "id": f"A2-R-{len(rows) + 51:03d}",
        "arm_addr": fmt(arm),
        "mips_addr": fmt(mips),
        "class_method": method,
        "proposed_name": name,
        "subsystem": subsystem,
        "match": {"confidence": confidence, "anchors": anchors},
        "class": classification,
        "direction": "n/a" if classification == "SAME" else "MIPS" if classification == "DELTA" else "unknown",
        "evidence_refs": [M[ref] for ref in refs],
        "portable_impact": portable_impact,
        "actions_applied": [],
        "status": "proposed",
        "owner": "A2",
        "notes": f"from ARM {arm_text}, {confidence}, <{'; '.join(anchors)}>. {note}",
    }
    if classification == "UNRESOLVED":
        assert "NEXT STEP:" in note
    else:
        assert "WRITEBACK:" in note
    rows.append(row)
    row_scope[row["id"]] = "supplemental"
    row_action[row["id"]] = action
    return row


C = "CONFIRMED"
P = "PROBABLE"
S = "SPECULATIVE"

add("A1-R-001", 0x80a9ef14, "GetFilePakFromManager_Inlined", "SAME", C,
    ["lw manager at 0x80a9ef10 then addiu +0x28", "embedded FilePak used by Open"],
    "The manager+0x28 calculation is inlined immediately before FilePak Open. WRITEBACK: comment-only at 0x80a9ef14; do not rename the containing game-initialization function.",
    ["open_inline", "open_call"], "inline")
add("A1-R-002", 0x80a9ef20, "OpenGameResourceArchive_Inlined", "SAME", C,
    ["jal S3dFilePak_Open at 0x80a9ef20", "a2=0 in the delay slot", "64/68 SPK manifests"],
    "The inlined call opens manager+0x28 in streaming mode and discards the result. WRITEBACK: comment-only at the call site; do not rename the containing function.",
    ["open_inline", "open_call", "assets", "a320_manifest", "symbian_manifest"], "inline")
add("A1-R-004", 0x80a00630, "S3dFilePak_Dtor", "SAME", C,
    ["s3dFilePak vtable slot 0", "Close followed by member/base teardown"],
    "MIPS calls Close then restores log, IO, and base vtables. WRITEBACK: rename/comment after gate.", ["resource"])
add("A1-R-005", 0x80a00678, "S3dFilePak_DeletingDtor", "SAME", C,
    ["s3dFilePak vtable slot 1", "ordinary destruction plus operator delete"],
    "MIPS repeats the ordinary destructor and then deletes the object. WRITEBACK: rename/comment after gate.", ["resource"])
add("A1-R-012", 0x80a00b90, "S3dFilePak_GetEntryCount", "SAME", C,
    ["jr ra with lh v0,+0x1c(a0) in the delay slot", "64/68 archive layouts"],
    "The raw-stub search found an eight-byte getter between Read and SetEngine; it returns signed16 entryCount. WRITEBACK: create function and apply name/comment after gate.",
    ["entry_count", "assets", "a320_manifest", "symbian_manifest"], "create")
add("A1-R-017", 0x80a65350, "ResManager_Ctor_Inlined", "SAME", C,
    ["0x70-byte allocation and ResManager vtable", "four cache constructors with 0x100", "FilePak at +0x28"],
    "The complete manager construction is inlined in an engine constructor. WRITEBACK: comment-only on the inlined range; do not rename the containing engine constructor.",
    ["manager_inline"], "inline")
add("A1-R-019", 0x80ae1440, "ResManager_DeletingDtor", "SAME", C,
    ["ResManager vtable slot 1", "four ClearCache calls and operator delete"],
    "MIPS performs complete manager destruction before deleting the object. WRITEBACK: rename/comment after gate.", ["resource"])
add("A1-R-028", 0x80ae5260, "CollectCacheResourcePointers", "SAME", C,
    ["sole ResManager_ClearCache caller", "bucket/chain walk and node+0x100 passed to push-back"],
    "MIPS appends every node resource pointer to the temporary pointer vector. WRITEBACK: rename/comment after gate.", ["resource"])
add("A1-R-030", 0x80a70c74, "Resource_GetPath_Inlined", "SAME", C,
    ["addiu a1,s0,0x28 in ReleaseResource", "same full-path offset used by cache removal"],
    "Resource_GetPath is inlined as the path+0x28 argument to ResourceCache_Remove. WRITEBACK: comment-only at 0x80a70c74; do not rename the containing function.",
    ["release_inline"], "inline")
add("A1-R-032", 0x80a4ab90, "Resource_Ctor_Inlined", "DELTA", C,
    ["Resource vtable followed by AudioData vtable", "0x40/0x20/0x20 narrow array clears"],
    "The inlined Resource constructor clears narrow path/name/directory arrays at +0x28/+0x68/+0x88 and the trailing word at +0xa8. ARM uses wider arrays and +0x128. WRITEBACK: comment-only on the inlined range.",
    ["resource"], "inline")
add("A1-R-033", 0x80a4acc8, "Resource_Dtor_Inlined", "SAME", C,
    ["derived AudioData destructor body", "log/IO/base vtable restoration"],
    "The ordinary derived destructor contains the Resource member-destruction sequence inline. WRITEBACK: comment-only on the inlined range; do not rename it as a standalone Resource destructor.",
    ["resource"], "inline")
add("A1-R-034", 0x80ae11f8, "Resource_VtableDtor", "SAME", C,
    ["Resource vtable slot 0", "log/IO/base member teardown"],
    "MIPS restores the Resource member vtables in the same order without deleting the object. WRITEBACK: rename/comment after gate.", ["dtors"])
add("A1-R-043", 0x80a4b6f0, "GetAudioDataPcmSampleCount_Inlined", "SAME", C,
    ["lw a2,+0xac(s2) at 0x80a4b6f0", "same field written by LoadSauResource", "identical a_getitem.sau payload"],
    "The PCM sample-count getter is inlined directly into the mixer call argument setup. WRITEBACK: comment-only at the load; no standalone body is claimed.",
    ["sau_inline", "resource", "assets", "a320_manifest", "symbian_manifest"], "inline")
add("A1-R-044", 0x80a4b6ec, "GetAudioDataPcmBuffer_Inlined", "SAME", C,
    ["lw a1,+0xb0(s2) at 0x80a4b6ec", "same field written by LoadSauResource", "identical a_getitem.sau payload"],
    "The PCM buffer getter is inlined immediately before the sample-count load. WRITEBACK: comment-only at the load; no standalone body is claimed.",
    ["sau_inline", "resource", "assets", "a320_manifest", "symbian_manifest"], "inline")
add("A1-R-045", 0x80a5dc04, "Stream_GetSize", "DELTA", C,
    ["jr ra with lw v0,+0x8(a0) in the delay slot", "no size-minus-one instruction"],
    "The uncalled accessor returns raw stored size, whereas ARM GetSize returns size-1. This is an observed semantic delta. WRITEBACK: create function and apply name/comment after gate.",
    ["accessor_gap", "tell_search"], "create")
add("A1-R-046", 0x80a5dc0c, "Stream_IsValid", "SAME", C,
    ["buffer load and branch at 0x80a5dc0c", "size==0 alternative at 0x80a5dc18"],
    "MIPS returns true when buffer is non-null or size is zero, matching the ARM candidate. WRITEBACK: create function and apply name/comment after gate.", ["accessor_gap"], "create")
add("A1-R-051", 0x80ae5bc8, "Resource_GetDirectory_Inlined", "SAME", C,
    ["addiu a1,+0x88 before WriteNarrowStringLE", "Resource-derived directory serialization"],
    "The directory getter is inlined as a narrow-string argument in state serialization. WRITEBACK: comment-only at 0x80ae5bc8.",
    ["directory_inline"], "inline")
add("A1-R-052", 0x80a834f4, "Resource_GetName_Inlined", "SAME", C,
    ["addiu a1,+0x68 before WriteNarrowStringLE", "Resource-derived filename serialization"],
    "The filename getter is inlined as a narrow-string argument. WRITEBACK: comment-only at 0x80a834f4.", ["name_inline"], "inline")
add("A1-R-054", 0x80a221f4, "Texture_Resize", "SAME", C,
    ["Reset call and depth mask 0x30", "size+4 allocation/alignment and GetPow2", "identical av_zhiwu_a.stx payload"],
    "MIPS preserves STX type at +0x3c, uses newType only for depth, and derives dimensions/pixel storage exactly like ARM. WRITEBACK: rename/comment after gate.",
    ["resource", "assets", "a320_manifest", "symbian_manifest"])
add("A1-R-056", 0x80a226d8, "Texture_Reset", "SAME", C,
    ["four Resize/Load callers", "free/null +0x48/+0x54 and exact clear stores"],
    "MIPS clears width, height, depth, and fixed dimensions while retaining aligned pixels, pixel size, log2/type/palette/transparency fields. WRITEBACK: rename/comment after gate.",
    ["resource", "assets", "a320_manifest", "symbian_manifest"])
add("A1-R-057", 0x80a5dad0, "Stream_CtorDefault", "SAME", C,
    ["Stream vtable 0x80ae3498", "zero buffer/size/cursor stores"],
    "An uncalled default constructor sets the Stream vtable and all three base fields to zero. WRITEBACK: create function and apply name/comment after gate.", ["default_gap"], "create")
add("A1-R-058", None, "Stream_CtorSize", "UNRESOLVED", S,
    ["vtable/xref search found only default constructors and destructors", "stream gaps contain no sized-allocation constructor"],
    "No independently matching sized constructor was found in the expected stream region, raw vtable references, or nearby uncalled bodies. NEXT STEP: inspect moved/outlined bodies outside the current stream neighborhood and expected size-constructor call sites before proposing an address; no writeback proposed.",
    ["vtable_xrefs", "default_gap", "ctor_xrefs"])
add("A1-R-059", None, "Stream_CtorCopy", "UNRESOLVED", S,
    ["no size/cursor copy constructor in stream vtable/xref search", "adjacent default and from-memory bodies do not match copy semantics"],
    "The recovered default/from-memory bodies cannot be relabeled as copy construction. NEXT STEP: trace expected copy-constructor callers and inspect folded OutputStream copy construction before proposing an address; no writeback proposed.",
    ["vtable_xrefs", "stream", "ctor_xrefs"])
add("A1-R-060", None, "Stream_CtorFromMemory", "UNRESOLVED", S,
    ["candidate 0x80a5dcc0 installs InputStream vtable 0x80ae3508", "no raw Stream-vtable data-copy body found"],
    "The InputStream bodies contain the allocation/copy logic but install a derived vtable, so they are not proven raw Stream constructors. NEXT STEP: search for a moved body installing 0x80ae3498 with the same data/size behavior and check whether the raw constructor was folded into InputStream creation; no writeback proposed.",
    ["stream", "vtable_xrefs", "ctor_xrefs"])
add("A1-R-061", 0x80a5db28, "Stream_DtorHelper", "SAME", C,
    ["Stream vtable restoration", "free/null buffer at +0x04 with size/cursor retained"],
    "MIPS restores the Stream vtable and frees only the owned buffer. WRITEBACK: rename/comment after gate.", ["stream"])
add("A1-R-062", 0x80a5dbfc, "Stream_GetData", "SAME", C,
    ["jr ra with lw v0,+0x4(a0) in the delay slot", "raw byte-pattern hit in the stream accessor gap"],
    "The accessor returns the buffer pointer directly. WRITEBACK: create function and apply name/comment after gate.", ["accessor_gap"], "create")
add("A1-R-063", 0x80a5dcc0, "InputStream_CtorFromMemory", "DELTA", C,
    ["InputStream vtable 0x80ae3508", "positive-size allocation/copy", "unconditional zero buffer/cursor initialization"],
    "MIPS copies exactly size bytes and stores sentinel-inclusive size, but explicitly zeroes buffer/cursor even at size zero; ARM leaves those fields indeterminate in that case. WRITEBACK: rename/comment after gate.", ["stream"])
add("A1-R-064", None, "InputStream_CtorDefault", "UNRESOLVED", S,
    ["only two InputStream from-memory bodies reference 0x80ae3508", "no separate default body in ctor xrefs"],
    "A distinct default constructor was not found; passing null/zero to the from-memory body would be a folded-body hypothesis. NEXT STEP: inspect every caller passing zero to 0x80a5dcc0/0x80a5dd30 and prove whether default construction was folded before proposing a name; no writeback proposed.",
    ["vtable_xrefs", "ctor_xrefs"])
add("A1-R-065", None, "InputStream_SetData", "UNRESOLVED", S,
    ["raw size+1 store patterns returned no match", "constructor/call-xref search found no SetData callee"],
    "No body with the ARM size=bytes+1, cursor=0, allocate/copy sequence was identified. NEXT STEP: trace the expected SetData consumer and inspect inlined replacement in stream constructors and state loaders before proposing an address; no writeback proposed.",
    ["setdata_a", "setdata_b", "ctor_xrefs"])
add("A1-R-066", 0x80a5de6c, "InputStream_ReadBool", "SAME", C,
    ["one-byte sentinel check", "zero/nonzero normalization and cursor update"],
    "MIPS normalizes the loaded byte to 0/1 and advances only on success. WRITEBACK: rename/comment after gate.", ["stream"])
add("A1-R-067", 0x80a5deb4, "InputStream_ReadByte", "SAME", C,
    ["one-byte sentinel check", "raw byte store and cursor update"],
    "MIPS reads one raw byte with status 5 on failure and no cursor advance. WRITEBACK: rename/comment after gate.", ["stream"])
add("A1-R-072", 0x80a5e100, "InputStream_ReadVec2LE", "DELTA", C,
    ["complete dry-run body with two four-byte reads", "little-endian lbu/or assembly and first-error propagation"],
    "The uncalled body reads X then Y little-endian fixed-point words and stops at the first sentinel error. WRITEBACK: create function and apply name/comment after gate.", ["vec2"], "create")
add("A1-R-074", 0x80a5e31c, "InputStream_ReadVec4LE", "DELTA", C,
    ["complete dry-run body with four four-byte reads", "little-endian lbu/or assembly and first-error propagation"],
    "The uncalled body reads X/Y/Z/W little-endian fixed-point words and stops at the first error. WRITEBACK: create function and apply name/comment after gate.", ["vec4"], "create")
add("A1-R-075", 0x80a5e4d0, "InputStream_ReadBoundsLE", "DELTA", C,
    ["two ordered ReadVec3LE calls", "first-error propagation"],
    "MIPS reads minimum then maximum Vec3 records in little-endian order and stops at the first error. WRITEBACK: rename/comment after gate.", ["stream"])
add("A1-R-078", None, "OutputStream_Clear", "UNRESOLVED", S,
    ["both raw two-store/return byte patterns returned no match", "output gap contains only a duplicate constructor"],
    "No standalone body clearing size and cursor was found in the expected output-stream region or raw patterns. NEXT STEP: inspect Clear inlined into assignment/copy constructors and moved uncalled bodies before proposing an address; no writeback proposed.",
    ["clear_search", "clear_reverse", "output_gap"])
add("A1-R-079", None, "OutputStream_Assign", "UNRESOLVED", S,
    ["raw OutputStream_Write call pattern has only two save-state caller families", "no Clear-then-Write helper found"],
    "The expected Write callee has no Assign-like caller in analyzed or raw call-pattern searches. NEXT STEP: inspect copy constructors and uncalled moved bodies for an inlined Clear/Write sequence before proposing an address; no writeback proposed.",
    ["write_xrefs", "write_raw", "clear_search"])
add("A1-R-080", None, "OutputStream_Append", "UNRESOLVED", S,
    ["raw OutputStream_Write call pattern has only two save-state caller families", "no size-1 cursor store plus Write helper found"],
    "No Append-like caller or body was identified. NEXT STEP: search for size-1 cursor stores in uncalled/moved bodies and inspect whether append was inlined before proposing an address; no writeback proposed.",
    ["write_xrefs", "write_raw", "clear_search"])
add("A1-R-081", 0x80a5e9d8, "OutputStream_WriteBool", "SAME", C,
    ["Reserve(1) loop and direct incoming-byte store", "sentinel size maintenance"],
    "MIPS writes the incoming byte without boolean normalization, matching ARM. WRITEBACK: rename/comment after gate.", ["stream"])
add("A1-R-082", 0x80a5ea7c, "OutputStream_WriteByte", "SAME", C,
    ["Reserve(1) loop and raw byte store", "sentinel size maintenance"],
    "MIPS writes one raw byte and advances only on success. WRITEBACK: rename/comment after gate.", ["stream"])
add("A1-R-087", 0x80a5ef20, "OutputStream_WriteVec2LE", "DELTA", C,
    ["two ordered WriteFixedLE calls", "first-error propagation"],
    "MIPS writes X then Y in little-endian order and stops at the first error. WRITEBACK: rename/comment after gate.", ["stream"])
add("A1-R-089", 0x80a5efd4, "OutputStream_WriteVec4LE", "DELTA", C,
    ["four ordered WriteFixedLE calls", "first-error propagation"],
    "MIPS writes X/Y/Z/W in little-endian order and stops at the first error. WRITEBACK: rename/comment after gate.", ["stream"])
add("A1-R-090", 0x80a5f04c, "OutputStream_WriteBoundsLE", "DELTA", C,
    ["six little-endian fixed-point writes in two Vec3 groups", "first-error propagation"],
    "MIPS writes minimum then maximum Vec3 records in little-endian order and stops at the first error. WRITEBACK: rename/comment after gate.", ["stream"])
add("A1-R-093", 0x80a5de0c, "InputDataStream_CtorFromMemory", "DELTA", C,
    ["InputStream_CtorFromMemory call then InputDataStream vtable", "zero-initialized base fields at size zero"],
    "MIPS installs InputDataStream vtable after the same raw copy chain, with deterministic zero initialization that differs from ARM's indeterminate size-zero fields. WRITEBACK: rename/comment after gate.", ["stream"])
add("A1-R-094", None, "InputDataStream_CtorDefault", "UNRESOLVED", S,
    ["only from-memory constructor bodies reference InputDataStream vtable", "no separate default constructor in ctor xrefs"],
    "A separate default body was not found. NEXT STEP: inspect zero-argument callers of 0x80a5de0c/0x80a5de3c and prove whether default construction was folded before proposing a name; no writeback proposed.",
    ["vtable_xrefs", "ctor_xrefs"])
add("A1-R-095", 0x80a5e854, "OutputStream_CtorDefault", "SAME", C,
    ["OutputStream vtable 0x80ae34d8", "zero buffer/size/cursor/capacity stores"],
    "MIPS performs the complete default construction inline, including capacity +0x10=0. WRITEBACK: rename/comment after gate.", ["stream"])
add("A1-R-096", 0x80a5f2ac, "OutputDataStream_CtorDefault_Inlined", "SAME", P,
    ["OutputStream_CtorDefault call", "derived OutputFileStream constructor overwrites final vtable"],
    "The containing constructor includes the fieldless OutputDataStream default-construction sequence before installing the final OutputFileStream vtable. WRITEBACK: comment-only on the inlined range; do not rename the containing constructor as a standalone OutputDataStream body.",
    ["stream", "ctor_xrefs"], "inline")
add("A1-R-097", 0x80a5e624, "InputFileStream_CtorDuplicate", "DELTA", C,
    ["independent duplicate body and InputFileStream vtable", "rb whole-file buffering", "deterministic zero base initialization"],
    "This duplicate independently buffers the file with stored size=file length and narrow path input; its base fields are zero-initialized, unlike ARM's indeterminate size-zero fields. WRITEBACK: rename/comment after gate.", ["stream"])
add("A1-R-098", 0x80a5f1d8, "OutputFileStream_CtorDuplicate", "DELTA", C,
    ["independent wb constructor and OutputFileStream vtable", "open-failure deleting destructor and +0x14 null store"],
    "This duplicate matches ARM's open-failure cleanup and differs in narrow path input. WRITEBACK: rename/comment after gate.", ["stream"])
add("A1-R-099", 0x80a5f3c4, "OutputFileStream_Dtor", "SAME", C,
    ["OutputFileStream vtable slot 0", "open-flag guarded close/delete and no Flush call"],
    "MIPS closes/deletes an open IO owner, nulls it, then destroys the output base without flushing. WRITEBACK: rename/comment after gate.", ["stream_dtors"])

assert len(rows) == 49
assert set(a1_to_round2) == set(EXPECTED_REMAINING)

add_supplement(0x000f3450, 0x80a65728, "ResManager::ResManager (duplicate inlined body)", "ResManager_Ctor_Inlined_Duplicate", "resmanager", "SAME", C,
    ["second independent engine constructor", "0x70 allocation, four 0x100 caches, FilePak +0x28"],
    "A second engine constructor contains the same complete inlined manager construction. WRITEBACK: comment-only on the duplicate inlined range; do not rename the containing engine constructor.",
    ["manager_inline"], "inline")
add_supplement(0x001171e8, 0x80a5daec, "Stream::Stream() (duplicate body)", "Stream_CtorDefaultDuplicate", "stream", "SAME", C,
    ["second Stream-vtable body in the default-constructor gap", "zero buffer/size/cursor stores"],
    "This independent duplicate also initializes all base fields to zero. WRITEBACK: create function and apply name/comment after gate.", ["default_gap"], "create")
add_supplement(0x001178ec, 0x80a5dd30, "InputStream::InputStream(data,size) (duplicate body)", "InputStream_CtorFromMemoryDuplicate", "stream", "DELTA", C,
    ["independent duplicate from-memory body", "InputStream vtable and deterministic zero initialization"],
    "This duplicate performs the same positive-size copy and zero initialization as the primary. WRITEBACK: rename/comment after gate.", ["stream"])
add_supplement(0x00117b34, 0x80a5de3c, "InputDataStream::InputDataStream(data,size) (duplicate body)", "InputDataStream_CtorFromMemoryDuplicate", "stream", "DELTA", C,
    ["independent InputDataStream constructor body", "InputStream call and final vtable"],
    "This duplicate independently chains the from-memory base constructor and installs InputDataStream vtable. WRITEBACK: rename/comment after gate.", ["stream"])
add_supplement(0x0011885c, 0x80a5e874, "OutputStream::OutputStream() (duplicate body)", "OutputStream_CtorDefaultDuplicate", "stream", "SAME", C,
    ["independent uncalled body in output constructor gap", "zero buffer/size/cursor/capacity and OutputStream vtable"],
    "This independent duplicate performs the same complete default construction. WRITEBACK: create function and apply name/comment after gate.", ["output_gap"], "create")
add_supplement(0x0000f420, 0x80ae121c, "Resource::DeletingDtor", "Resource_DeletingDtor", "resource", "SAME", C,
    ["Resource vtable slot 1", "ordinary member teardown plus operator delete"],
    "MIPS performs ordinary Resource destruction and then deletes the object. WRITEBACK: rename/comment after gate.", ["dtors", "arm_vtables"])
add_supplement(0x0000f8a8, 0x80ae1288, "TextureRes::~TextureRes", "TextureRes_Dtor", "resource", "SAME", C,
    ["TextureRes vtable slot 0", "embedded Texture destructor then Resource base teardown"],
    "MIPS destroys the embedded Texture at +0xac before restoring Resource members. WRITEBACK: rename/comment after gate.", ["dtors", "arm_vtables"])
add_supplement(0x0000f92c, 0x80ae12d4, "TextureRes::DeletingDtor", "TextureRes_DeletingDtor", "resource", "SAME", C,
    ["TextureRes vtable slot 1", "ordinary destruction plus operator delete"],
    "MIPS repeats TextureRes destruction and then deletes the object. WRITEBACK: rename/comment after gate.", ["dtors", "arm_vtables"])
add_supplement(0x000e7e28, 0x80a6e3a0, "ObjectRes::~ObjectRes", "ObjectRes_Dtor", "resource-parser", "SAME", C,
    ["ObjectRes vtable slot 0", "material/surface array teardown and Resource base"],
    "MIPS frees material and surface arrays before restoring Resource members. WRITEBACK: rename/comment after gate.", ["dtors", "arm_vtables"])
add_supplement(0x000e7fe0, 0x80a6e4c8, "ObjectRes::DeletingDtor", "ObjectRes_DeletingDtor", "resource-parser", "SAME", C,
    ["ObjectRes vtable slot 1", "ordinary destruction plus operator delete"],
    "MIPS repeats ObjectRes destruction and then deletes the object. WRITEBACK: rename/comment after gate.", ["dtors", "arm_vtables"])
add_supplement(0x00114a30, 0x80a4ad24, "AudioData::~AudioData", "AudioData_Dtor", "resource-parser", "SAME", C,
    ["AudioData vtable slot 0", "PCM free/null then Resource base teardown"],
    "MIPS frees the PCM allocation at +0xb0 before restoring Resource members. WRITEBACK: rename/comment after gate.", ["dtors", "arm_vtables"])
add_supplement(0x00114ab0, 0x80a4ad80, "AudioData::DeletingDtor", "AudioData_DeletingDtor", "resource-parser", "SAME", C,
    ["AudioData vtable slot 1", "ordinary destruction plus operator delete"],
    "MIPS repeats AudioData destruction and then deletes the object. WRITEBACK: rename/comment after gate.", ["dtors", "arm_vtables"])
add_supplement(0x00115084, 0x80a495ec, "Animation::~Animation", "Animation_Dtor", "resource-parser", "SAME", C,
    ["Animation vtable slot 0", "track/morph array teardown and Resource base"],
    "MIPS frees animation arrays before restoring Resource members. WRITEBACK: rename/comment after gate.", ["dtors", "arm_vtables"])
add_supplement(0x00115104, 0x80a496e8, "Animation::DeletingDtor", "Animation_DeletingDtor", "resource-parser", "SAME", C,
    ["Animation vtable slot 1", "ordinary destruction plus operator delete"],
    "MIPS repeats Animation destruction and then deletes the object. WRITEBACK: rename/comment after gate.", ["dtors", "arm_vtables"])
add_supplement(0x00117624, 0x80a5db6c, "Stream::~Stream (vtable body)", "Stream_VtableDtor", "stream", "SAME", C,
    ["Stream vtable slot 0", "owned-buffer free/null without object deletion"],
    "MIPS performs the ordinary Stream destruction. WRITEBACK: rename/comment after gate.", ["stream", "arm_vtables"])
add_supplement(0x0011769c, 0x80a5dbb0, "Stream::DeletingDtor", "Stream_DeletingDtor", "stream", "SAME", C,
    ["Stream vtable slot 1", "ordinary destruction plus operator delete"],
    "MIPS repeats Stream destruction and then deletes the object. WRITEBACK: rename/comment after gate.", ["stream", "arm_vtables"])
add_supplement(0x0000f660, 0x80ae3510, "InputStream::~InputStream", "InputStream_Dtor", "stream", "SAME", C,
    ["InputStream vtable slot 0 points to 0x80ae3510", "buffer free then Stream base teardown"],
    "The ordinary destructor begins at the vtable target rather than a currently defined function start. WRITEBACK: create function and apply name/comment after gate.", ["input_dtor", "arm_vtables"], "create")
add_supplement(0x0000f5c0, 0x80ae3578, "InputStream::DeletingDtor", "InputStream_DeletingDtor", "stream", "SAME", C,
    ["InputStream vtable slot 1", "InputStream/Stream teardown plus operator delete"],
    "MIPS performs InputStream and Stream destruction before deleting the object. WRITEBACK: rename/comment after gate.", ["stream_dtors", "arm_vtables"])
add_supplement(0x0000ec80, 0x80ae35e8, "InputDataStream::~InputDataStream", "InputDataStream_Dtor", "stream", "SAME", C,
    ["InputDataStream vtable slot 0", "derived/InputStream/Stream teardown"],
    "MIPS restores each hierarchy vtable and frees the owned buffer without deleting the object. WRITEBACK: rename/comment after gate.", ["stream_dtors", "arm_vtables"])
add_supplement(0x0000f700, 0x80ae367c, "InputDataStream::DeletingDtor", "InputDataStream_DeletingDtor", "stream", "SAME", C,
    ["InputDataStream vtable slot 1", "ordinary destruction plus operator delete"],
    "MIPS repeats the full hierarchy teardown and then deletes the object. WRITEBACK: rename/comment after gate.", ["stream_dtors", "arm_vtables"])
add_supplement(0x00119f44, 0x80ae3718, "InputFileStream::~InputFileStream", "InputFileStream_Dtor", "stream", "SAME", C,
    ["InputFileStream vtable slot 0", "full input hierarchy teardown"],
    "MIPS restores InputFileStream/InputDataStream/InputStream/Stream vtables and frees the buffer. WRITEBACK: rename/comment after gate.", ["stream_dtors", "arm_vtables"])
add_supplement(0x00119ea4, 0x80ae37d0, "InputFileStream::DeletingDtor", "InputFileStream_DeletingDtor", "stream", "SAME", C,
    ["InputFileStream vtable slot 1", "ordinary destruction plus operator delete"],
    "MIPS repeats the full input hierarchy teardown and then deletes the object. WRITEBACK: rename/comment after gate.", ["stream_dtors", "arm_vtables"])
add_supplement(0x0000f7f8, 0x80ae3898, "OutputStream::~OutputStream", "OutputStream_Dtor", "stream", "SAME", C,
    ["OutputStream vtable slot 0", "owned-buffer free/null"],
    "MIPS performs the ordinary output base destruction without deleting the object. WRITEBACK: rename/comment after gate.", ["stream_dtors", "arm_vtables"])
add_supplement(0x0000f7a0, 0x80ae38dc, "OutputStream::DeletingDtor", "OutputStream_DeletingDtor", "stream", "SAME", C,
    ["OutputStream vtable slot 1", "ordinary destruction plus operator delete"],
    "MIPS repeats output base destruction and then deletes the object. WRITEBACK: rename/comment after gate.", ["stream_dtors", "arm_vtables"])
add_supplement(0x00119bd0, 0x80a5f454, "OutputFileStream::DeletingDtor", "OutputFileStream_DeletingDtor", "stream", "SAME", C,
    ["OutputFileStream vtable slot 1", "ordinary file/base destruction plus operator delete"],
    "MIPS performs the open-flag guarded file/base teardown and then deletes the object. WRITEBACK: rename/comment after gate.", ["stream_dtors", "arm_vtables"])
add_supplement(0x0000edbc, None, "OutputDataStream::~OutputDataStream", "OutputDataStream_Dtor", "stream", "UNRESOLVED", S,
    ["OutputDataStream typeinfo exists", "no local vtable-shaped record found in the RTTI scan"],
    "The OutputFileStream typeinfo links to OutputDataStream, but no independent OutputDataStream vtable/destructor body was recovered. NEXT STEP: inspect whether its ordinary destruction is folded into OutputFileStream destructor bodies before assigning an address; no writeback proposed.",
    ["typeinfo_xrefs", "stream_dtors", "arm_vtables"])
add_supplement(0x0000f850, None, "OutputDataStream::DeletingDtor", "OutputDataStream_DeletingDtor", "stream", "UNRESOLVED", S,
    ["OutputDataStream typeinfo exists", "no independent deleting-destructor body found"],
    "No independent OutputDataStream deleting destructor was recovered. NEXT STEP: inspect folded OutputFileStream deleting-destructor paths and the absent local vtable before assigning an address; no writeback proposed.",
    ["typeinfo_xrefs", "stream_dtors", "arm_vtables"])
add_supplement(0x000d84a0, 0x80a22478, "Texture::LoadStx (archive)", "Texture_LoadStxResource", "resource-parser", "SAME", C,
    ["sole TextureRes loader callee", "Reset plus whole-entry FilePak sequence", "shared ParseStxTexture and identical av_zhiwu_a.stx"],
    "MIPS resets, selects/reads the whole entry, returns 3/8/4 on selection/tell/allocation failures, and invokes the shared parser. WRITEBACK: rename/comment after gate.",
    ["resource", "assets", "a320_manifest", "symbian_manifest"])
for arm, mips, method, name, note in [
    (None, 0x80ae51d8, "PointerVector::Ctor", "PointerVector_Ctor", "MIPS candidate clamps negative capacity/growth to zero, initializes count/capacity/growth, and allocates capacity*4 bytes."),
    (None, 0x80ae5228, "PointerVector::Dtor", "PointerVector_Dtor", "MIPS candidate frees and nulls the data array at +0x0c."),
    (None, 0x80ae52f0, "PointerVector::GetCount", "PointerVector_GetCount", "MIPS candidate returns the count word at +0x00."),
    (None, 0x80ae52f8, "PointerVector::GetOrExpand", "PointerVector_GetOrExpand", "MIPS candidate grows count/capacity as needed and returns data+4*index."),
    (None, 0x80ae53cc, "PointerVector::PushBack", "PointerVector_PushBack", "MIPS candidate increments count, grows by the configured increment, and stores the pointer at the new last slot."),
    (None, 0x80ae5440, "PointerVector::Reserve", "PointerVector_Reserve", "MIPS candidate reallocates capacity*4, copies the preserved prefix, optionally resets count, and frees the old array."),
]:
    add_supplement(arm, mips, method, name, "cache", "UNRESOLVED", S,
        ["ARM helper family is documented only as range 0x000e5868..0x000e5d54", "direct ResManager_ClearCache call neighborhood"],
        f"{note} The exact ARM body offset/signature for this helper is not present in A1's curated package. NEXT STEP: A1 should curate the corresponding ARM body in that range, then A2 can pair semantics and promote the name; no writeback proposed.",
        ["dtors", "doc_manager"])
add_supplement(None, None, "Stream::Tell", "Stream_Tell", "stream", "UNRESOLVED", S,
    ["raw jr-ra/lw-cursor patterns returned no match in either instruction order", "A1 package has no curated ARM Tell body"],
    "No tiny cursor-return accessor or alternative moved body was identified. NEXT STEP: A1 should identify the exact ARM Tell body/caller, after which A2 can inspect nonstandard outlined forms and inlined consumers; no writeback proposed.",
    ["tell_search", "tell_alt", "accessor_gap", "doc_stream"])

assert len(rows) == 84
assert len({row["mips_addr"] for row in rows if row["mips_addr"] is not None}) == len([row for row in rows if row["mips_addr"] is not None])
assert not ({row["mips_addr"] for row in rows if row["mips_addr"] is not None} & ROUND1_MIPS)

final_functions = json.loads((N / "final_find_functions.json").read_text())["functions"]
live = {int(row["address"], 16): row["name"] for row in final_functions}
conflicts = []
already_named = []
writeback_counts = Counter()
for row in rows:
    if row["class"] == "UNRESOLVED":
        continue
    address = int(row["mips_addr"], 16)
    current = live.get(address)
    action = row_action[row["id"]]
    if current is not None and current != row["proposed_name"] and not current.startswith("FUN_"):
        conflict = {
            "id": row["id"], "arm_addr": row["arm_addr"], "mips_addr": row["mips_addr"],
            "existing_name": current, "proposed_name": row["proposed_name"],
            "comment": f"REVIEW: existing MIPS name conflicts with proposal from ARM {row['arm_addr']}; A0 arbitration required",
            "status": "proposed", "owner": "A2", "actions_applied": [],
        }
        conflicts.append(conflict)
        row["notes"] += f" REVIEW: existing name {current} conflicts; no overwrite proposed."
        continue
    if current == row["proposed_name"]:
        already_named.append(row["id"])
        continue
    if action == "inline":
        writeback_counts["inline_comment_only"] += 1
    elif action == "create" and current is None:
        writeback_counts["create_and_name"] += 1
    else:
        writeback_counts["rename_and_comment"] += 1

jsonl = "".join(json.dumps(row, ensure_ascii=False, separators=(",", ":")) + "\n" for row in rows)
(OUT / "mips_resource_matches_round2.jsonl").write_text(jsonl)
(OUT / "conflicts_round2.jsonl").write_text("".join(json.dumps(row, separators=(",", ":")) + "\n" for row in conflicts))

resolved_a1 = [row for row in rows[:49] if row["class"] != "UNRESOLVED"]
unresolved_a1 = [row for row in rows[:49] if row["class"] == "UNRESOLVED"]
resolved_supp = [row for row in rows[49:] if row["class"] != "UNRESOLVED"]
unresolved_supp = [row for row in rows[49:] if row["class"] == "UNRESOLVED"]
assert len(resolved_a1) == 40
assert len(unresolved_a1) == 9
assert len(resolved_supp) == 26
assert len(unresolved_supp) == 9
coverage = (50 + len(resolved_a1)) / 99 * 100
confidence = Counter(row["match"]["confidence"] for row in rows)
classes = Counter(row["class"] for row in rows)
coverage_doc = {
    "denominator": 99,
    "denominator_source": ".agent_work/outbox/A1/arm_resource_claims.jsonl",
    "round1_resolved_a1_bodies": 50,
    "round2_a1_rows": 49,
    "round2_resolved_a1_bodies": len(resolved_a1),
    "round2_unresolved_a1_bodies": len(unresolved_a1),
    "resolved_a1_coverage": coverage,
    "a1_rows_triaged_percent": 100.0,
    "calculation": "(50 + 40) / 99 * 100 = 90.91%",
    "supplemental_rows": len(rows) - 49,
    "supplemental_resolved": len(resolved_supp),
    "supplemental_unresolved": len(unresolved_supp),
    "a1_to_round2_ids": a1_to_round2,
    "round2_unresolved_ids": [row["id"] for row in unresolved_a1 + unresolved_supp],
}
(R2 / "scope_coverage.json").write_text(json.dumps(coverage_doc, indent=2) + "\n")

md = [
    "# A2 round-2 MIPS resource/core mapping",
    "",
    "Read-only pass over `/7days_a320.bin`. Round-1 ARM/MIPS addresses were excluded. All 84 rows are proposals with `owner=A2`, `status=proposed`, and `actions_applied=[]`; native edits are zero.",
    "",
    "## Coverage",
    "",
    "The denominator is the **99 curated ARM bodies** in `.agent_work/outbox/A1/arm_resource_claims.jsonl`. This avoids adding ad hoc entries to the initial core scope.",
    "",
    f"- Round 1 resolved 50 of those bodies. Round 2 addresses all 49 remaining A1 rows: **{len(resolved_a1)} resolved + {len(unresolved_a1)} UNRESOLVED with concrete next steps**.",
    f"- Resolved initial-scope coverage: **(50 + {len(resolved_a1)}) / 99 = {coverage:.2f}%**.",
    "- A1-scope triage including explicit unresolved next steps: **99 / 99 = 100%**.",
    f"- Supplemental rows outside that denominator: {len(rows) - 49} ({len(resolved_supp)} resolved, {len(unresolved_supp)} unresolved). They cover duplicates/destructors, the underlying Texture archive loader, PointerVector candidates, OutputDataStream destructors, and Stream Tell.",
    f"- Round-2 totals: 84 rows; confidence {dict(confidence)}; taxonomy {dict(classes)}.",
    "",
    "Resolved includes exact instruction-level inline mappings. UNRESOLVED rows are excluded from the resolved numerator and never treated as ARM-ONLY or MIPS-ONLY.",
    "",
    "## Asset and A1 evidence",
    "",
    "Both archives use 64-byte paths/68-byte records: A320 has 3,216 entries and Symbian has 3,322. The manifests confirm identical `a_getitem.sau`, `av_zhiwu_a.stx`, `cg_dayefrank_aa.sai/.soj`, and `cg_bully_cc_aa.sai` payloads. The anchor report records 2,795 common names, 1,999 identical payloads, and all 3,322 unpacked Symbian files matching packed payloads. These assets support format correspondence; method identities come from native instructions/RTTI/call graphs.",
    "",
    "A1's native package supplies the ARM bodies and vtable slots used here. It also confirms key-at-node-base cache behavior and OutputFileStream open-failure cleanup; no round-1 row was re-emitted or edited.",
    "",
    "## Proposed writeback after a separate gate",
    "",
    f"- Existing-function rename/comment: {writeback_counts['rename_and_comment']}",
    f"- Create-function-and-name for validated uncalled bodies: {writeback_counts['create_and_name']}",
    f"- Inline instruction comments only: {writeback_counts['inline_comment_only']}",
    f"- Total resolved writeback candidates: {sum(writeback_counts.values())}",
    f"- Already carrying the proposed name: {len(already_named)}",
    f"- New REVIEW conflicts: {len(conflicts)}",
    "",
    "No type or prototype import is proposed. Narrow MIPS layouts and little-endian stream behavior remain independently derived.",
    "",
    "## Unresolved next steps",
    "",
    "| ID | Method | Next step |",
    "|---|---|---|",
]
for row in unresolved_a1 + unresolved_supp:
    next_step = row["notes"].split("NEXT STEP: ", 1)[1].split("; no writeback proposed", 1)[0]
    md.append(f"| {row['id']} | `{row['proposed_name']}` | {next_step} |")
md += [
    "",
    "## Row index",
    "",
    "| ID | Scope | Confidence | Class | ARM | MIPS | Proposed name |",
    "|---|---|---|---|---:|---:|---|",
]
for row in rows:
    md.append(f"| {row['id']} | {row_scope[row['id']]} | {row['match']['confidence']} | {row['class']} | `{row['arm_addr']}` | `{row['mips_addr']}` | `{row['proposed_name']}` |")
md.append("")
(OUT / "mips_resource_round2.md").write_text("\n".join(md))
print(json.dumps({
    "rows": len(rows), "a1_resolved": len(resolved_a1), "a1_unresolved": len(unresolved_a1),
    "coverage_percent": round(coverage, 2), "supplemental_resolved": len(resolved_supp),
    "supplemental_unresolved": len(unresolved_supp), "confidence": confidence,
    "classes": classes, "writebacks": writeback_counts, "conflicts": len(conflicts),
}, default=dict, indent=2))
