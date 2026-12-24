#!/usr/bin/env python3
import json
from collections import Counter
from pathlib import Path

ROOT = Path(__file__).resolve().parent
OUT = ROOT.parent / "outbox" / "A1"
PROGRAM = "/7days.bin"
REVISION = "1797165507590:5169d957:3"
CURRENT_FUNCTIONS = ".agent_work/arm/errata_current_functions.json"
CURRENT_LAYOUTS = ".agent_work/arm/errata_current_layouts.json"
SIGNATURES = {
    "ResourceCache_Insert": "int __stdcall ResourceCache_Insert(ResourceCache * this, wchar16 * key, void * * resource)",
    "ResManager_GetResource": "void * __stdcall ResManager_GetResource(void * this, uint resourceType, int cacheLevel, wchar16 * name, wchar16 * directory)",
    "Stream_CtorSize": "Stream * __stdcall Stream_CtorSize(Stream * this, int size)",
    "InputFileStream_Ctor": "InputFileStream * __stdcall InputFileStream_Ctor(InputFileStream * this, wchar16 * path, void * engine)",
    "InputFileStream_CtorDuplicate": "InputFileStream * __stdcall InputFileStream_CtorDuplicate(InputFileStream * this, wchar16 * path, void * engine)",
    "OutputFileStream_Ctor": "OutputFileStream * __stdcall OutputFileStream_Ctor(OutputFileStream * this, wchar16 * path, void * engine)",
    "OutputFileStream_CtorDuplicate": "OutputFileStream * __stdcall OutputFileStream_CtorDuplicate(OutputFileStream * this, wchar16 * path, void * engine)",
    "OutputFileStream_Flush": "int __stdcall OutputFileStream_Flush(OutputFileStream * this)",
}


def evidence(cache, offsets, anchor):
    return {"cache_path": cache, "instruction_offsets": offsets, "anchor": anchor}


def read_function(address, fields, expectation):
    query = {
        "tool": "get_functions",
        "params": {"program": PROGRAM, "function": address, "fields": fields, "include_call_context": False},
        "expect": expectation,
    }
    if "decompiled_code" in fields:
        query["refresh_before"] = {
            "tool": "force_decompile",
            "params": {"program": PROGRAM, "function": address, "variant": "v5t"},
            "condition": "Execute in the paused writeback window before this readback query; never accept decompilation cached before the edit.",
        }
    return query


def read_struct(name, expectation):
    return {
        "tool": "get_struct_layout",
        "params": {"program": PROGRAM, "struct_name": name},
        "expect": expectation,
    }


def conflict(text):
    return {
        "preflight": "Require exact current value/layout/comment in this entry and the baseline revision; abort this entry on any mismatch or newer unreviewed ARM change.",
        "on_conflict": text,
        "apply_condition": "A0 explicitly approves the batch after A3 native reads are quiesced; dry-run each supported operation first and inspect Hungarian-normalized field names.",
        "rollback": "If an operation fails mid-batch, stop without saving and let A0 restore the pre-batch snapshot; do not improvise inverse edits.",
    }


def comment_entry(edit_id, area, a1, xbb, address, name, current, proposed, evidences, conflict_text, batch, related_a1=None, related_xbb=None):
    return {
        "id": edit_id,
        "correction_area": area,
        "a1_claim_id": a1,
        "related_a1_claim_ids": related_a1 or [],
        "xbb_id": xbb,
        "related_xbb_ids": related_xbb or [],
        "program": PROGRAM,
        "action": "set_comment",
        "target": {"kind": "function_plate_comment", "address": address, "name": name, "comment_type": "plate"},
        "current": {"comment": current, "signature": SIGNATURES[name]},
        "proposed": {"comment": proposed, "signature": SIGNATURES[name], "name_and_prototype": "preserve current"},
        "operation": {
            "tool": "set_comment",
            "params": {"program": PROGRAM, "address": address, "type": "plate", "comment": proposed},
            "dry_run_required_before_apply": True,
        },
        "instruction_evidence": evidences,
        "conflict_handling": conflict(conflict_text),
        "required_readback": [
            read_function(address, "signature,plate_comment,comments", "Existing name/signature unchanged and plate comment exactly equals proposed.comment."),
            read_function(address, "decompiled_code", "Corrected comment is visible with the native body; no code bytes or function boundaries changed."),
        ],
        "batch": batch,
        "status": "proposed-awaiting-A0-gate",
    }


def prototype_entry(edit_id, a1, xbb, address, name, current, proposed, evidences, batch="B2-resource-audio", related_xbb=None):
    return {
        "id": edit_id,
        "correction_area": "Resource and AudioData extents/fields",
        "a1_claim_id": a1,
        "related_a1_claim_ids": ["A1-R-032", "A1-R-041"],
        "xbb_id": xbb,
        "related_xbb_ids": related_xbb or [],
        "program": PROGRAM,
        "action": "set_function_prototype",
        "target": {"kind": "function_prototype", "address": address, "name": name},
        "current": {"signature": current},
        "proposed": {"signature": proposed, "name": name},
        "operation": {
            "tool": "set_function_prototype",
            "params": {"program": PROGRAM, "address": address, "prototype": proposed},
            "dry_run_required_before_apply": True,
            "apply_after": ["Resource and AudioData layouts both pass readback"],
        },
        "instruction_evidence": evidences,
        "conflict_handling": conflict("Keep the existing function name and calling convention. Abort if the current signature or either corrected layout differs; do not infer or copy MIPS narrow-layout offsets."),
        "required_readback": [
            read_function(address, "signature,decompiled_code", "Signature exactly equals proposed.signature and field accesses use ARM offsets; name remains unchanged."),
        ],
        "batch": batch,
        "status": "proposed-awaiting-A0-gate",
    }


node_current = {
    "path": "/ResourceCacheNode",
    "size": "0x108",
    "fields": [
        {"offset": "0x000", "type": "uint", "name": "dwHash", "size": "0x004"},
        {"offset": "0x004", "type": "wchar16[64]", "name": "aKey", "size": "0x080"},
        {"offset": "0x100", "type": "void *", "name": "pResource", "size": "0x004"},
        {"offset": "0x104", "type": "ResourceCacheNode *", "name": "pNext", "size": "0x004"},
    ],
}
node_proposed = {
    "path": "/ResourceCacheNode",
    "size": "0x108",
    "fields": [
        {"offset": "0x000", "type": "wchar16[1]", "name": "aKey", "size": "0x002", "role": "Key-base marker only; the one-element type is not a capacity claim."},
        {"offset": "0x002", "type": "undefined1[0xfe]", "name": "aUnverified02", "size": "0x0fe", "role": "Unverified key/tail storage; do not name a hash or infer field purpose."},
        {"offset": "0x100", "type": "void *", "name": "pResource", "size": "0x004"},
        {"offset": "0x104", "type": "ResourceCacheNode *", "name": "pNext", "size": "0x004"},
    ],
    "invariant": "No dwHash/persistent-hash field is declared. Total extent and +0x100/+0x104 fields are unchanged. Key capacity remains UNVERIFIED.",
}
resource_current = {
    "path": "/Resource",
    "size": "0x118",
    "fields": [
        {"offset": "0x000", "type": "undefined1[20]", "name": "aBaseIoLog", "size": "0x014"},
        {"offset": "0x014", "type": "wchar16[64]", "name": "aFullPath", "size": "0x080"},
        {"offset": "0x094", "type": "wchar16[32]", "name": "aFileName", "size": "0x040"},
        {"offset": "0x0d4", "type": "wchar16[32]", "name": "aDirectory", "size": "0x040"},
        {"offset": "0x114", "type": "uint", "name": "dwUnknown128", "size": "0x004"},
    ],
}
resource_proposed = {
    "path": "/Resource",
    "size": "0x12c",
    "fields": [
        {"offset": "0x000", "type": "s3dBase", "name": "base", "size": "0x008"},
        {"offset": "0x008", "type": "s3dIO", "name": "io", "size": "0x00c"},
        {"offset": "0x014", "type": "s3dLog", "name": "log", "size": "0x014"},
        {"offset": "0x028", "type": "wchar16[64]", "name": "aFullPath", "size": "0x080"},
        {"offset": "0x0a8", "type": "wchar16[32]", "name": "aFileName", "size": "0x040"},
        {"offset": "0x0e8", "type": "wchar16[32]", "name": "aDirectory", "size": "0x040"},
        {"offset": "0x128", "type": "uint", "name": "dwUnknown128", "size": "0x004"},
    ],
    "guard": "Target /Resource only. Do not resize the partial /RTTI_Resource RTTI record.",
}
audio_current = {
    "path": "/AudioData",
    "size": "0x120",
    "fields": [
        {"offset": "0x000", "type": "Resource", "name": "base", "size": "0x118"},
        {"offset": "0x118", "type": "uint", "name": "dwPcmSampleCount", "size": "0x004"},
        {"offset": "0x11c", "type": "short *", "name": "pPcmBuffer", "size": "0x004"},
    ],
}
audio_proposed = {
    "path": "/AudioData",
    "size": "0x134",
    "fields": [
        {"offset": "0x000", "type": "Resource", "name": "base", "size": "0x12c"},
        {"offset": "0x12c", "type": "uint", "name": "dwPcmSampleCount", "size": "0x004"},
        {"offset": "0x130", "type": "short *", "name": "pPcmBuffer", "size": "0x004"},
    ],
}

proposed = []
proposed.append({
    "id": "A1-E-001",
    "correction_area": "ResourceCacheNode key/base and unverified tail",
    "a1_claim_id": "A1-R-024",
    "related_a1_claim_ids": ["A1-R-022"],
    "xbb_id": "XBB-019",
    "related_xbb_ids": ["XBB-017"],
    "program": PROGRAM,
    "action": "modify_struct_layout_in_place",
    "target": {"kind": "struct", "name": "ResourceCacheNode", "path": "/ResourceCacheNode"},
    "current": node_current,
    "proposed": node_proposed,
    "operation": {
        "sequence": [
            {"tool": "remove_struct_field", "params": {"program": PROGRAM, "struct_name": "ResourceCacheNode", "field_name": "dwHash"}},
            {"tool": "remove_struct_field", "params": {"program": PROGRAM, "struct_name": "ResourceCacheNode", "field_name": "aKey"}},
            {"tool": "add_struct_field", "params": {"program": PROGRAM, "struct_name": "ResourceCacheNode", "field_name": "aKey", "field_type": "wchar16[1]", "offset": 0}},
            {"tool": "add_struct_field", "params": {"program": PROGRAM, "struct_name": "ResourceCacheNode", "field_name": "aUnverified02", "field_type": "undefined1[0xfe]", "offset": 2}},
        ],
        "dry_run_required_before_apply": True,
        "do_not_use": "recreate_struct: this production type is referenced, and deletion/recreation risks breaking users.",
    },
    "instruction_evidence": [
        evidence(".agent_work/arm/000e5584.asm", ["0x000e55ec", "0x000e55f0", "0x000e55f4", "0x000e5608"], "Find passes node base to wcscmp and loads resource at node+0x100."),
        evidence(".agent_work/arm/000e570c.asm", ["0x000e583c", "0x000e5840", "0x000e5844", "0x000e5848", "0x000e584c", "0x000e5850"], "Insert stores bucket number at [node,#0], then calls CopyWideString with the same node base."),
        evidence(".agent_work/arm/00098bd4.asm", ["0x00098bf4", "0x00098bf8", "0x00098bfc", "0x00098c00"], "CopyWideString stores the first UTF-16 code unit at destination+0."),
        evidence(".agent_work/arm/000e5c5c.asm", ["0x000e5c74", "0x000e5c78"], "DeleteNode reads next at node+0x104."),
        evidence(".agent_work/arm/errata_current_layouts.json", ["ResourceCacheNode"], "Current referenced layout captured for conflict preflight; this is annotation evidence, not semantic authority."),
    ],
    "conflict_handling": conflict("XBB-017 notes stale ARM key+0x04 and XBB-019 independently records MIPS key+0x00/bucket overwrite. Preserve ledger for A0 reconciliation; abort on any native layout change. Never promote a key capacity or tail purpose during conflict resolution."),
    "required_readback": [
        read_struct("ResourceCacheNode", "Exactly proposed layout: size 0x108, key marker at 0, unverified tail 2..0xff, pResource 0x100, pNext 0x104, no dwHash."),
        read_function("0x000e5584", "decompiled_code", "wcscmp uses key storage at node base and resource at +0x100; no key+4 access is introduced."),
        read_function("0x000e570c", "decompiled_code", "Bucket store and key copy both resolve at node base; no persistent hash field appears."),
    ],
    "batch": "B1-cache-node",
    "status": "proposed-awaiting-A0-gate",
})

insert_current = "Verified native cache duplicate-key defect.\nInsertion compares bucket-record garbage and never compares the last actual node, so duplicate keys can link successfully. Portable rejects duplicates deterministically as an ownership-safety difference; normal GetResource lookup-before-insert does not reach this edge."
insert_proposed = insert_current + " The bucket number is stored at node+0x00 and then overwritten by CopyWideString at the same address; key storage starts at node+0x00 and no persistent hash is established. Key capacity and bytes +0x02..+0xff are UNVERIFIED."
proposed.append(comment_entry(
    "A1-E-002", "ResourceCacheNode key/base and unverified tail", "A1-R-024", "XBB-019", "0x000e570c", "ResourceCache_Insert",
    insert_current, insert_proposed,
    [
        evidence(".agent_work/arm/000e570c.asm", ["0x000e5844", "0x000e5850"], "Bucket store at node+0 precedes CopyWideString(node,key)."),
        evidence(".agent_work/arm/00098bd4.asm", ["0x00098c00"], "The key copy writes destination+0."),
        evidence(".agent_work/arm/errata_current_functions.json", ["0x000e570c", "plate_comment"], "Exact current plate baseline."),
    ],
    "Append to the verified duplicate-key note without deleting it. Reconcile XBB-017/019 notes through A0. Keep capacity/tail explicitly unresolved.",
    "B1-cache-node", related_a1=["A1-R-022"], related_xbb=["XBB-017"],
))

manager_current = "Verified resource manager lookup and construction.\nTypes 0..3 map sau/soj/sai/stx. Normalizes directory, searches cache levels 0..3, promotes only to a lower requested level, otherwise constructs/loads/inserts. Cached type is not checked; load failure deletes and returns null."
manager_proposed = manager_current + " For resourceType>3, the first switch skips extension initialization and proceeds through directory/key construction and all-cache Find using indeterminate stack contents. Default-null is reached only on the later construction miss path; no deterministic invalid-type result is asserted."
proposed.append(comment_entry(
    "A1-E-003", "Invalid resource-type control-flow wording", "A1-R-014", "XBB-009", "0x000e4e78", "ResManager_GetResource",
    manager_current, manager_proposed,
    [
        evidence(".agent_work/arm/000e4e78.asm", ["0x000e4ed0", "0x000e4ed4", "0x000e4ed8", "0x000e4edc"], "Type>3 branches directly to 0x000e4f3c without initializing the extension buffer."),
        evidence(".agent_work/arm/000e4e78.asm", ["0x000e4ff4", "0x000e500c", "0x000e5054"], "Directory/key formatting and cache Find occur before the later construction default."),
        evidence(".agent_work/arm/errata_current_functions.json", ["0x000e4e78", "signature", "plate_comment"], "Current name/signature/plate baseline."),
    ],
    "Preserve the valid-type note and exact prototype. XBB-009 class/direction remains A3 work; do not add a deterministic invalid-type return claim or edit active documentation from this manifest.",
    "B3-comments",
))

proposed.append({
    "id": "A1-E-004",
    "correction_area": "Resource and AudioData extents/fields",
    "a1_claim_id": "A1-R-032",
    "related_a1_claim_ids": ["A1-R-029", "A1-R-030", "A1-R-031", "A1-R-041"],
    "xbb_id": None,
    "related_xbb_ids": ["XBB-012", "XBB-013", "XBB-024"],
    "program": PROGRAM,
    "action": "modify_struct_layout_in_place",
    "target": {"kind": "struct", "name": "Resource", "path": "/Resource"},
    "current": resource_current,
    "proposed": resource_proposed,
    "operation": {
        "before_this_entry": "Execute A1-E-005.pre_steps so AudioData's old PCM fields are detached before Resource grows.",
        "sequence": [
            {"tool": "remove_struct_field", "params": {"program": PROGRAM, "struct_name": "Resource", "field_name": f}} for f in ["aBaseIoLog", "aFullPath", "aFileName", "aDirectory", "dwUnknown128"]
        ] + [
            {"tool": "add_struct_field", "params": {"program": PROGRAM, "struct_name": "Resource", "field_name": "base", "field_type": "s3dBase", "offset": 0}},
            {"tool": "add_struct_field", "params": {"program": PROGRAM, "struct_name": "Resource", "field_name": "io", "field_type": "s3dIO", "offset": 8}},
            {"tool": "add_struct_field", "params": {"program": PROGRAM, "struct_name": "Resource", "field_name": "log", "field_type": "s3dLog", "offset": 20}},
            {"tool": "add_struct_field", "params": {"program": PROGRAM, "struct_name": "Resource", "field_name": "aFullPath", "field_type": "wchar16[64]", "offset": 40}},
            {"tool": "add_struct_field", "params": {"program": PROGRAM, "struct_name": "Resource", "field_name": "aFileName", "field_type": "wchar16[32]", "offset": 168}},
            {"tool": "add_struct_field", "params": {"program": PROGRAM, "struct_name": "Resource", "field_name": "aDirectory", "field_type": "wchar16[32]", "offset": 232}},
            {"tool": "add_struct_field", "params": {"program": PROGRAM, "struct_name": "Resource", "field_name": "dwUnknown128", "field_type": "uint", "offset": 296}},
        ],
        "dry_run_required_before_apply": True,
        "do_not_use": "recreate_struct or /RTTI_Resource. Preserve the referenced /Resource type identity and rebuild only after all old fields are undefined.",
    },
    "instruction_evidence": [
        evidence(".agent_work/arm/0000f0c0.asm", ["0x0000f0ec", "0x0000f0f8", "0x0000f104", "0x0000f10c", "0x0000f118", "0x0000f120", "0x0000f12c", "0x0000f134", "0x0000f144"], "Ctor addresses IO +0x08, log +0x14, path +0x28/0x80, name +0xa8/0x40, directory +0xe8/0x40, trailing word +0x128."),
        evidence(".agent_work/arm/000e4db8.asm", ["0x000e4ddc", "0x000e4dec", "0x000e4dfc", "0x000e4e28..0x000e4e40"], "Initialize uses directory +0xe8, name +0xa8, full path +0x28 and extension-store addressing."),
        evidence(".agent_work/arm/000e555c.asm", ["0x000e5574"], "GetPath returns +0x28."),
        evidence(".agent_work/arm/errata_current_layouts.json", ["Resource", "s3dBase", "s3dIO", "s3dLog"], "Current Resource layout and existing component types/sizes captured for in-place rebuild."),
    ],
    "conflict_handling": conflict("Target /Resource, never partial /RTTI_Resource. Abort if any current field differs or AudioData pre-detach was not completed. Keep native names aFullPath/aFileName/aDirectory/dwUnknown128 and do not import MIPS narrow offsets."),
    "required_readback": [
        read_struct("Resource", "Exactly proposed layout, total 0x12c, typed base/io/log and fields at +0x28/+0xa8/+0xe8/+0x128."),
        read_struct("RTTI_Resource", "Unchanged partial RTTI layout and size 0x08."),
        read_function("0x0000f0c0", "decompiled_code", "Ctor resolves all fields at the corrected offsets and contains no stale +0x14 path/+0x114 trailing-word layout."),
    ],
    "batch": "B2-resource-audio",
    "status": "proposed-awaiting-A0-gate",
})

proposed.append({
    "id": "A1-E-005",
    "correction_area": "Resource and AudioData extents/fields",
    "a1_claim_id": "A1-R-041",
    "related_a1_claim_ids": ["A1-R-032", "A1-R-043", "A1-R-044"],
    "xbb_id": "XBB-024",
    "related_xbb_ids": [],
    "program": PROGRAM,
    "action": "modify_struct_layout_in_place",
    "target": {"kind": "struct", "name": "AudioData", "path": "/AudioData"},
    "current": audio_current,
    "proposed": audio_proposed,
    "operation": {
        "pre_steps": [
            {"tool": "remove_struct_field", "params": {"program": PROGRAM, "struct_name": "AudioData", "field_name": "dwPcmSampleCount"}},
            {"tool": "remove_struct_field", "params": {"program": PROGRAM, "struct_name": "AudioData", "field_name": "pPcmBuffer"}},
        ],
        "sequence": [
            {"tool": "add_struct_field", "params": {"program": PROGRAM, "struct_name": "AudioData", "field_name": "dwPcmSampleCount", "field_type": "uint", "offset": 300}},
            {"tool": "add_struct_field", "params": {"program": PROGRAM, "struct_name": "AudioData", "field_name": "pPcmBuffer", "field_type": "short *", "offset": 304}},
        ],
        "ordering": "pre_steps -> A1-E-004 Resource rebuild/readback -> sequence. Do not decompile AudioData users between these steps.",
        "dry_run_required_before_apply": True,
    },
    "instruction_evidence": [
        evidence(".agent_work/arm/00114b30.asm", ["0x00114ba8", "0x00114c04", "0x00114c10", "0x00114c18", "0x00114c6c", "0x00114c74", "0x00114c94"], "Loader stores/loads sample count +0x12c and PCM pointer +0x130."),
        evidence(".agent_work/arm/001145c8.asm", ["0x001145e0"], "Sample-count accessor loads +0x12c."),
        evidence(".agent_work/arm/001145f0.asm", ["0x00114608"], "PCM-buffer accessor loads +0x130."),
        evidence(".agent_work/arm/000e4e78.asm", ["0x000e50fc"], "Manager allocates 0x134 bytes for type 0."),
        evidence(".agent_work/arm/errata_current_layouts.json", ["AudioData", "Resource"], "Current undersized base and fields captured for ordered in-place correction."),
    ],
    "conflict_handling": conflict("Keep the Resource base field and PCM field names. XBB-024's MIPS +0xac/+0xb0 offsets are narrow-layout evidence only; abort rather than copying them to ARM."),
    "required_readback": [
        read_struct("AudioData", "Exactly proposed layout: Resource base size 0x12c, PCM fields +0x12c/+0x130, total 0x134."),
        read_function("0x00114b30", "decompiled_code", "Sample count and PCM accesses resolve at +0x12c/+0x130 with no overlap in Resource base."),
        read_function("0x001145c8", "decompiled_code", "Accessor returns dwPcmSampleCount at +0x12c."),
        read_function("0x001145f0", "decompiled_code", "Accessor returns pPcmBuffer at +0x130."),
    ],
    "batch": "B2-resource-audio",
    "status": "proposed-awaiting-A0-gate",
})

proposed.append(prototype_entry(
    "A1-E-006", "A1-R-032", None, "0x0000f0c0", "Resource_Ctor",
    "void * __stdcall Resource_Ctor(void * this)",
    "Resource * __stdcall Resource_Ctor(Resource * this)",
    [evidence(".agent_work/arm/0000f0c0.asm", ["0x0000f0c0..0x0000f1ac"], "Body constructs and returns the Resource this pointer with corrected Resource fields."), evidence(".agent_work/arm/errata_current_functions.json", ["0x0000f0c0", "signature"], "Current prototype baseline.")],
))
proposed.append(prototype_entry(
    "A1-E-007", "A1-R-041", "XBB-024", "0x00114b30", "LoadSauResource",
    "int __stdcall LoadSauResource(void * audioData, short * entryName, s3dFilePak * filePak)",
    "int __stdcall LoadSauResource(AudioData * audioData, wchar16 * entryName, s3dFilePak * filePak)",
    [evidence(".agent_work/arm/00114b30.asm", ["0x00114ba8", "0x00114c10"], "audioData is the AudioData this pointer; PCM fields are +0x12c/+0x130."), evidence(".agent_work/arm/0009fe60.asm", ["0x0009fe60..0x000a00e7"], "The shared Select API consumes wchar16 entry names."), evidence(".agent_work/arm/errata_current_functions.json", ["0x00114b30", "signature"], "Current prototype baseline.")],
))
proposed.append(prototype_entry(
    "A1-E-008", "A1-R-043", None, "0x001145c8", "GetAudioDataPcmSampleCount",
    "uint __stdcall GetAudioDataPcmSampleCount(void * this)",
    "uint __stdcall GetAudioDataPcmSampleCount(AudioData * this)",
    [evidence(".agent_work/arm/001145c8.asm", ["0x001145e0"], "Accessor loads AudioData sample count at +0x12c."), evidence(".agent_work/arm/errata_current_functions.json", ["0x001145c8", "signature"], "Current prototype baseline.")],
    related_xbb=["XBB-024"],
))
proposed.append(prototype_entry(
    "A1-E-009", "A1-R-044", None, "0x001145f0", "GetAudioDataPcmBuffer",
    "undefined4 __stdcall GetAudioDataPcmBuffer(int param_1)",
    "short * __stdcall GetAudioDataPcmBuffer(AudioData * this)",
    [evidence(".agent_work/arm/001145f0.asm", ["0x00114608"], "Accessor returns AudioData PCM pointer at +0x130."), evidence(".agent_work/arm/00114b30.asm", ["0x00114c10", "0x00114c94"], "The pointer is an int16/short PCM allocation passed to DecodeSauAdpcm."), evidence(".agent_work/arm/errata_current_functions.json", ["0x001145f0", "signature"], "Current prototype baseline.")],
    related_xbb=["XBB-024"],
))

stream_current = "Allocate size bytes and clear the first four bytes. The cursor remains zero."
stream_proposed = "Set the vtable and stored size. If size>0, allocate size bytes and clear only the first four bytes. nPosition +0x0c is not written by this constructor. If size<=0, pBuffer +0x04 is also not written; both fields retain whatever contents were already in the caller-provided storage rather than receiving empty-stream defaults."
proposed.append(comment_entry(
    "A1-E-010", "Sized Stream constructor cursor comment", "A1-R-058", None, "0x00117298", "Stream_CtorSize",
    stream_current, stream_proposed,
    [
        evidence(".agent_work/arm/00117298.asm", ["0x001172b0..0x00117308"], "Body writes vtable/size and positive-only buffer, with no +0x0c cursor store and no nonpositive +0x04 buffer store."),
        evidence(".agent_work/arm/001174b8.asm", ["0x001174d4..0x0011752c"], "Independent raw-memory constructor follows the same missing-initialization rule."),
        evidence(".agent_work/arm/errata_current_functions.json", ["0x00117298", "plate_comment"], "Current incorrect 'cursor remains zero' plate baseline."),
    ],
    "Replace only the incorrect initialization comment; preserve name/prototype. Do not claim deterministic IsValid/read/seek results for indeterminate fields.",
    "B3-comments",
))

input_primary_current = "Open rb and buffer the entire file. Stored size equals file size, making the last file byte a sentinel. Missing files leave an empty stream that IsValid reports as valid."
input_primary_proposed = "Open rb and buffer the entire file. Stored size equals file size, making the last file byte a sentinel. The base chain does not initialize pBuffer or nPosition at size zero and never writes nPosition. Open failure leaves nSize=0, so GetSize=-1 and IsValid=true, while pBuffer/nPosition retain their prior storage contents. Tell failure stores and retains nSize=-1, so GetSize=-2, closes the file, and likewise does not initialize buffer/cursor. Allocation and read results are unchecked; no deterministic read result is asserted for these states."
input_evidence = [
    evidence(".agent_work/arm/0011851c.asm", ["0x001185b0", "0x001185b4", "0x001185bc", "0x001185c8", "0x001185cc"], "Tell result is stored at nSize+0x08 before the -1 branch; no reset to zero follows."),
    evidence(".agent_work/arm/00117b34.asm", ["0x00117b50..0x00117b78"], "InputDataStream base only forwards and sets vtable."),
    evidence(".agent_work/arm/001178ec.asm", ["0x00117904..0x00117930"], "InputStream base only forwards and sets vtable."),
    evidence(".agent_work/arm/001174b8.asm", ["0x001174d4..0x0011752c"], "Raw constructor writes size and positive-only buffer, never cursor; size zero leaves buffer untouched."),
    evidence(".agent_work/arm/0011773c.asm", ["0x00117754", "0x00117758"], "GetSize subtracts one from stored size, yielding -2 after Tell=-1."),
    evidence(".agent_work/arm/errata_current_functions.json", ["0x0011851c", "signature", "plate_comment"], "Current signature and incomplete failure-state comment baseline."),
]
proposed.append(comment_entry(
    "A1-E-011", "InputFileStream open/tell states", "A1-R-076", "XBB-041", "0x0011851c", "InputFileStream_Ctor",
    input_primary_current, input_primary_proposed, input_evidence,
    "Preserve the correct rb/sentinel note and exact signature. XBB-041 classification and any runtime behavior beyond stored field state remain A3/runtime work; do not write 'reads always fail' or initialized-buffer claims.",
    "B3-comments",
))

input_duplicate_current = "Duplicate whole-file constructor: open rb, take file length as sentinel-inclusive size, read all bytes, and close immediately."
input_duplicate_proposed = "Duplicate whole-file constructor: open rb, take file length as sentinel-inclusive size, read all bytes, and close immediately. It has the same initialization/failure states as the primary: nPosition is not written on any constructor path; open failure retains size=0 with buffer/cursor untouched; Tell failure stores and retains size=-1 (GetSize=-2). Buffer and cursor retain their prior storage contents, and no deterministic read result is asserted for those states."
proposed.append(comment_entry(
    "A1-E-012", "InputFileStream open/tell states", "A1-R-097", None, "0x001183ac", "InputFileStream_CtorDuplicate",
    input_duplicate_current, input_duplicate_proposed,
    [
        evidence(".agent_work/arm/001183ac.asm", ["0x00118440", "0x00118444", "0x0011844c", "0x00118458", "0x0011845c"], "Duplicate independently stores Tell result before the -1 test."),
        evidence(".agent_work/arm/00117b34.asm", ["0x00117b50..0x00117b78"], "Duplicate uses the same base chain that adds no buffer/cursor initialization."),
        evidence(".agent_work/arm/001174b8.asm", ["0x001174d4..0x0011752c"], "Raw base leaves cursor untouched and buffer untouched at size zero."),
        evidence(".agent_work/arm/errata_current_functions.json", ["0x001183ac", "signature", "plate_comment"], "Current duplicate signature/comment baseline."),
    ],
    "Append the duplicate's exact static states and preserve name/prototype. No XBB ID exists for this duplicate; do not borrow XBB-041 or claim a pair classification.",
    "B3-comments", related_a1=["A1-R-076"], related_xbb=["XBB-041"],
))

output_primary_current = "Verified OutputFileStream constructor body.\nFull ordinary body ends at 0x00119933. The former SoundInstance_StopFragment/FUN_001198e4 entries were false interior functions. IO is allocated even when wb open fails; open flag at +0x18 records the result."
output_primary_proposed = "Verified OutputFileStream constructor body.\nFull ordinary body ends at 0x00119933. The former SoundInstance_StopFragment/FUN_001198e4 entries were false interior functions. IO is allocated before the wb open attempt and open flag +0x18 records the result. On open failure, the IO deleting destructor is called and pFile +0x14 is set to null; success retains the owner. Consequently failed-open Flush returns 3 through its null-IO branch."
proposed.append(comment_entry(
    "A1-E-013", "OutputFileStream failed-open cleanup and Flush", "A1-R-091", "XBB-049", "0x001197c8", "OutputFileStream_Ctor",
    output_primary_current, output_primary_proposed,
    [
        evidence(".agent_work/arm/001197c8.asm", ["0x00119898", "0x001198a0", "0x001198c4..0x001198e4", "0x001198e8", "0x001198f0"], "Open failure clears nOpen, calls the IO deleting destructor, and stores null at pFile+0x14."),
        evidence(".agent_work/arm/00119cc4.asm", ["0x00119cd8", "0x00119cdc", "0x00119ce8"], "Flush returns 3 on null pFile."),
        evidence(".agent_work/arm/errata_current_functions.json", ["0x001197c8", "signature", "plate_comment"], "Current body-boundary/signature/comment baseline."),
    ],
    "Preserve the verified body-boundary correction and exact signature. XBB-049 says ARM retains the allocation; that stale ledger note is for A0/A3 reconciliation, not for silent overwrite here.",
    "B3-comments", related_a1=["A1-R-092", "A1-R-098"], related_xbb=["XBB-050"],
))

output_duplicate_current = "Duplicate output-file constructor; open wb and retain an s3dIO owner for explicit Flush."
output_duplicate_proposed = "Duplicate output-file constructor; open wb and retain an s3dIO owner for explicit Flush only on success. On open failure, nOpen=0, the IO owner is deleted, and pFile +0x14 is set to null, matching the primary constructor. Failed-open Flush therefore returns 3 and does not call WriteIoFile."
proposed.append(comment_entry(
    "A1-E-014", "OutputFileStream failed-open cleanup and Flush", "A1-R-098", None, "0x00119654", "OutputFileStream_CtorDuplicate",
    output_duplicate_current, output_duplicate_proposed,
    [
        evidence(".agent_work/arm/00119654.asm", ["0x00119724", "0x0011972c", "0x00119750..0x00119770", "0x00119774", "0x0011977c"], "Duplicate independently clears nOpen, deletes IO, and nulls pFile on failure."),
        evidence(".agent_work/arm/00119cc4.asm", ["0x00119cd8..0x00119d0c"], "Null pFile takes status-3 branch; WriteIoFile exists only on non-null branch."),
        evidence(".agent_work/arm/errata_current_functions.json", ["0x00119654", "signature", "plate_comment"], "Current duplicate signature and unconditional-retain comment baseline."),
    ],
    "Replace the unconditional-retain wording and preserve name/prototype. No XBB ID exists for this duplicate; link it as evidence for XBB-049/050 adjudication without assigning a new pair.",
    "B3-comments", related_a1=["A1-R-091", "A1-R-092"], related_xbb=["XBB-049", "XBB-050"],
))

flush_current = "Verified output file flush sentinel behavior.\nTests only IO pointer +0x14, not open flag +0x18. Writes stored size including sentinel, ignores the write result, and returns zero; null IO pointer returns 3. Portable uses the open flag to avoid failed-open native writes."
flush_proposed = "Verified output file flush sentinel behavior.\nTests only IO pointer +0x14, not open flag +0x18. Null IO returns 3. Non-null IO writes stored size including the sentinel, ignores the write result, and returns zero. Both native constructors delete and null pFile on open failure, so failed-open objects take the status-3 path and do not call WriteIoFile."
proposed.append(comment_entry(
    "A1-E-015", "OutputFileStream failed-open cleanup and Flush", "A1-R-092", "XBB-050", "0x00119cc4", "OutputFileStream_Flush",
    flush_current, flush_proposed,
    [
        evidence(".agent_work/arm/00119cc4.asm", ["0x00119cd8", "0x00119cdc", "0x00119ce8", "0x00119d04", "0x00119d08", "0x00119d0c"], "Flush tests pFile only, returns 3 on null, and otherwise writes nSize including sentinel while ignoring the result."),
        evidence(".agent_work/arm/001197c8.asm", ["0x001198e4", "0x001198f0"], "Primary constructor deletes/nulls pFile on open failure."),
        evidence(".agent_work/arm/00119654.asm", ["0x00119770", "0x0011977c"], "Duplicate constructor independently deletes/nulls pFile on open failure."),
        evidence(".agent_work/arm/errata_current_functions.json", ["0x00119cc4", "signature", "plate_comment"], "Current Flush signature and incorrect failed-open-native-write comment baseline."),
    ],
    "Preserve the correct non-null sentinel behavior and exact signature. Remove the native failed-open-write rationale; portable/ledger text remains A0/A5/A3 work. Do not alter XBB-050's pair classification from this manifest.",
    "B3-comments", related_a1=["A1-R-091", "A1-R-098"], related_xbb=["XBB-049"],
))

deferred = [
    {
        "id": "A1-D-001",
        "area": "ResourceCacheNode capacity/tail/hash",
        "deferred_change": "Replacing wchar16[1] key-base marker with a sized key array, naming or typing bytes +0x02..+0xff, or reintroducing any persistent hash field.",
        "reason": "Current evidence establishes only key base and +0x100/+0x104 fields. Capacity and tail purpose are UNVERIFIED.",
        "requires": ["A3 pair adjudication for XBB-017/XBB-019", "Additional native field-use evidence if capacity is to be asserted"],
        "xbb_ids": ["XBB-017", "XBB-019"],
        "a1_claim_ids": ["A1-R-022", "A1-R-024"],
    },
    {
        "id": "A1-D-002",
        "area": "Invalid resource-type outcomes",
        "deferred_change": "Any deterministic invalid-type return/cache-hit statement, runtime expectation, guard, portable disposition, or XBB-009 class/direction update.",
        "reason": "The extension buffer is indeterminate; only control flow is proven.",
        "requires": ["A3 pair adjudication", "Targeted native runtime harness for deterministic outcomes"],
        "xbb_ids": ["XBB-009"],
        "a1_claim_ids": ["A1-R-014"],
    },
    {
        "id": "A1-D-003",
        "area": "InputFileStream and sized-stream indeterminate states",
        "deferred_change": "Any claim that reads/seeks always fail or succeed, initialized buffer/cursor values, deterministic IsEnd behavior, or tests requiring those uninitialized results.",
        "reason": "Static instructions establish missing initialization, not the values in a particular stack frame.",
        "requires": ["A3 pair adjudication for XBB-041", "Targeted native runtime harness for deterministic outcomes"],
        "xbb_ids": ["XBB-041"],
        "a1_claim_ids": ["A1-R-058", "A1-R-076", "A1-R-097"],
    },
    {
        "id": "A1-D-004",
        "area": "OutputFileStream pair classification and ledger conflicts",
        "deferred_change": "Changing XBB-049/XBB-050 class/direction, writing MIPS annotations, or further semantic claims beyond the proposed static ARM comments.",
        "reason": "XBB-049 contains a stale ARM-retains-allocation note and XBB-050 was matched at Flush level; constructor+Flush must be adjudicated together.",
        "requires": ["A3 constructor/consumer pair adjudication", "A0 ledger reconciliation", "A2 for any MIPS writeback"],
        "xbb_ids": ["XBB-049", "XBB-050"],
        "a1_claim_ids": ["A1-R-091", "A1-R-092", "A1-R-098"],
    },
    {
        "id": "A1-D-005",
        "area": "Additional native annotations outside this manifest",
        "deferred_change": "Any other ARM rename/prototype/layout/comment edit, including /RTTI_Resource, other resource-derived classes, InputFileStream/OutputFileStream signature changes, or broad Resource prototype cleanup.",
        "reason": "Current InputFileStream/OutputFileStream names and signatures are correct and need comment-only errata. /RTTI_Resource is a partial RTTI record, not the functional /Resource layout.",
        "requires": ["New evidence and manifest amendment", "A3 pair adjudication where a pair is affected", "A0 approval"],
        "xbb_ids": ["XBB-009", "XBB-017", "XBB-019", "XBB-024", "XBB-041", "XBB-049", "XBB-050"],
        "a1_claim_ids": [],
    },
    {
        "id": "A1-D-006",
        "area": "Documents and portable implementation",
        "deferred_change": "Reverse_Docs text, ledger notes, portable source, tests, and portable dispositions for all six correction areas.",
        "reason": "These are explicitly outside this ARM-only manifest.",
        "requires": ["A0 owns active-document and ledger edits", "A3 supplies pair verdicts", "A5 handles portable review after A0 disposition"],
        "xbb_ids": ["XBB-009", "XBB-017", "XBB-019", "XBB-024", "XBB-041", "XBB-049", "XBB-050"],
        "a1_claim_ids": [],
    },
]

conflicts = [
    {"id": "C-001", "target": "XBB-017", "conflict": "Ledger notes say ARM key storage begins +0x04; ARM Find/Insert/CopyWideString instructions prove node+0x00. XBB-019's MIPS note independently matches the ARM overwrite pattern.", "handling": "A0 reconciles ledger after A3; proposed native type/comment uses exact baseline preflight."},
    {"id": "C-002", "target": "XBB-049 / XBB-050", "conflict": "XBB-049 says ARM retains failed-open allocation, contradicting both ARM constructors and its own MIPS note. XBB-050's Flush-only SAME proposal does not establish constructor behavior.", "handling": "A3 adjudicates constructor+consumer; A0 edits ledger. Proposed ARM comments preserve non-null Flush semantics."},
    {"id": "C-003", "target": "XBB-009", "conflict": "Pair class/direction is pending and current ARM comment omits the invalid-type first-switch path.", "handling": "Proposed comment states only static ARM control flow; deterministic outcome and taxonomy remain deferred."},
    {"id": "C-004", "target": "/ResourceCacheNode, /Resource, /AudioData", "conflict": "All are referenced production types; recreate_struct deletion/recreation can fail or disturb users. Resource growth also overlaps old AudioData PCM offsets if sequenced incorrectly.", "handling": "Use in-place remove/add operations. Detach AudioData PCM fields first, rebuild Resource, then add PCM fields at corrected offsets. Do not decompile users mid-layout rebuild."},
    {"id": "C-005", "target": "Unpaired A1 claims", "conflict": "A1-R-032, A1-R-043, A1-R-044, A1-R-058, A1-R-097, and A1-R-098 have no matching XBB ID in the current ledger.", "handling": "xbb_id=null. Do not invent IDs; related XBB IDs are evidence links only, not pair claims."},
    {"id": "C-006", "target": "Annotation tooling", "conflict": "Field tools apply Hungarian normalization and each in-place operation exposes an intermediate layout.", "handling": "Dry-run first, inspect returned stored names, require exact final readback, quiesce A3 for the whole layout batch, and abort on unexpected names or offsets."},
]

batch_plan = [
    {
        "batch": "P0-preflight",
        "entries": [],
        "ordered_actions": [
            "A0 confirms the writeback gate and pauses A3 decompilation and every ARM writer for the complete edit/readback/save window.",
            "Record current change token and verify revision baseline " + REVISION + " plus every current value/layout/comment in the manifest. A newer revision requires review, not automatic application.",
            "Resolve or explicitly carry the listed ledger conflicts. Dry-run each operation and compare returned field names/types/offsets; abort on any mismatch.",
        ],
        "readback": ["No native mutation occurs in preflight."],
        "save": False,
    },
    {
        "batch": "B1-cache-node",
        "entries": ["A1-E-001", "A1-E-002"],
        "ordered_actions": [
            "Apply the exact in-place ResourceCacheNode remove/add sequence.",
            "Read back ResourceCacheNode before any dependent decompilation; require size 0x108 and marker/unverified-tail layout.",
            "Apply ResourceCache_Insert plate comment and read back Find/Insert decompilations and comment/signature.",
        ],
        "readback": ["All A1-E-001 and A1-E-002 required_readback queries pass before save."],
        "save": {"tool": "save_program", "params": {"program": PROGRAM}, "condition": "Only after all B1 readbacks pass."},
    },
    {
        "batch": "B2-resource-audio",
        "entries": ["A1-E-005.pre_steps", "A1-E-004", "A1-E-005.sequence", "A1-E-006", "A1-E-007", "A1-E-008", "A1-E-009"],
        "ordered_actions": [
            "Detach AudioData dwPcmSampleCount and pPcmBuffer with A1-E-005.pre_steps.",
            "Rebuild /Resource in place with A1-E-004 and read back both /Resource and unchanged /RTTI_Resource.",
            "Add AudioData PCM fields at 0x12c/0x130 with A1-E-005.sequence and read back total size 0x134.",
            "Apply the four exact Resource/AudioData prototypes only after both layouts pass; read back signatures and affected decompilations.",
        ],
        "readback": ["All A1-E-004 through A1-E-009 required_readback queries pass before save; no stale Resource/AudioData offsets remain."],
        "save": {"tool": "save_program", "params": {"program": PROGRAM}, "condition": "Only after all B2 readbacks pass."},
    },
    {
        "batch": "B3-comments",
        "entries": ["A1-E-003", "A1-E-010", "A1-E-011", "A1-E-012", "A1-E-013", "A1-E-014", "A1-E-015"],
        "ordered_actions": [
            "Apply each exact plate comment with set_comment while preserving names/prototypes and existing correct body-boundary notes.",
            "Read back every signature/comment and decompilation. Confirm no deterministic uninitialized-state claims were introduced.",
        ],
        "readback": ["All seven comment entries' required_readback queries pass before save."],
        "save": {"tool": "save_program", "params": {"program": PROGRAM}, "condition": "Only after all B3 readbacks pass."},
    },
    {
        "batch": "P4-close",
        "entries": [],
        "ordered_actions": [
            "Record the new change token/readback caches and writeback summary for A0; resume A3 only after saves and caches are complete.",
            "Keep all deferred items untouched. A0 separately owns active-document/ledger edits; A2 owns MIPS; A5 owns portable follow-up.",
        ],
        "readback": ["Confirm saved program has no unsaved changes and final layouts/comments/signatures match the manifest."],
        "save": False,
    },
]

counts = {
    "proposed_edits": len(proposed),
    "proposed_by_action": dict(sorted(Counter(e["action"] for e in proposed).items())),
    "proposed_by_area": dict(sorted(Counter(e["correction_area"] for e in proposed).items())),
    "deferred_items": len(deferred),
    "current_conflicts": len(conflicts),
    "native_edits_applied": 0,
}
manifest = {
    "schema_version": 1,
    "manifest_id": "A1-ARM-ERRATA-001",
    "program": PROGRAM,
    "display_name": "out.bin",
    "language": "ARM:LE:32:v5t",
    "endianness": "little",
    "status": "plan-only-awaiting-A0-gate",
    "native_edits_applied": False,
    "active_document_edits_included": False,
    "mips_edits_included": False,
    "baseline": {
        "revision_token": REVISION,
        "unsaved_changes": False,
        "current_function_snapshot": CURRENT_FUNCTIONS,
        "current_layout_snapshot": CURRENT_LAYOUTS,
        "ledger_snapshot": ".agent_work/ledger.jsonl",
        "prior_requests": ".agent_work/outbox/A1/requests.md",
        "address_rule": "Corrected native offsets; image base 0x8000 is already handled and is never added again.",
    },
    "global_rules": [
        "No operation in this manifest has been executed. All apply sequences are for a later explicit A0 gate.",
        "Quiesce A3 decompilation and all ARM writers before each edit/readback/save window; type and plate-comment changes invalidate decompilation.",
        "Preserve current function names and prototypes except A1-E-006 through A1-E-009. No InputFileStream/OutputFileStream name or prototype changes are proposed.",
        "Use exact baseline preflight and abort on conflicts. Never overwrite a newer unreviewed value.",
        "Do not infer key capacity or deterministic results for uninitialized state. Do not edit /RTTI_Resource or copy MIPS narrow-layout offsets to ARM.",
        "Active-document text edits are excluded and remain A0's job.",
    ],
    "proposed_edits": proposed,
    "deferred_items_requiring_pair_adjudication_or_other_gate": deferred,
    "current_conflicts": conflicts,
    "safe_batching_readback_save_order": batch_plan,
    "counts": counts,
}
OUT.mkdir(parents=True, exist_ok=True)
(OUT / "arm_errata_writeback_manifest.json").write_text(json.dumps(manifest, indent=2, ensure_ascii=False) + "\n", encoding="utf-8")

area_order = [
    "ResourceCacheNode key/base and unverified tail",
    "Resource and AudioData extents/fields",
    "Invalid resource-type control-flow wording",
    "Sized Stream constructor cursor comment",
    "InputFileStream open/tell states",
    "OutputFileStream failed-open cleanup and Flush",
]
md = [
    "# A1 ARM errata writeback manifest",
    "",
    "Plan only. No native, ledger, document, source, or existing outbox-package edits were made. Target is `/7days.bin` (`out.bin`), ARM:LE:32:v5t LE, using corrected native offsets.",
    "",
    f"Proposed concrete edits: **{len(proposed)}** — {counts['proposed_by_action']}. Deferred items: **{len(deferred)}**. Current conflict records: **{len(conflicts)}**. Baseline revision: `{REVISION}` with no unsaved changes.",
    "",
    "## Proposed edits",
    "",
]
for area in area_order:
    md.extend([f"### {area}", ""])
    for e in proposed:
        if e["correction_area"] != area:
            continue
        if e["xbb_id"] is not None:
            xbb = e["xbb_id"]
        elif e["related_xbb_ids"]:
            xbb = "none; related " + ",".join(e["related_xbb_ids"])
        else:
            xbb = "none"
        md.append(f"- **{e['id']} / {e['a1_claim_id']} / {xbb}** — `{e['action']}` in `{e['batch']}`.")
        if e["action"] == "set_comment":
            md.append(f"  - Target `{e['target']['address']}` `{e['target']['name']}` plate. Current: `{e['current']['comment']}`")
            md.append(f"  - Proposed: `{e['proposed']['comment']}`")
            md.append(f"  - Name unchanged; preserved signature: `{e['proposed']['signature']}`.")
        elif e["action"] == "set_function_prototype":
            md.append(f"  - Target `{e['target']['address']}`: current `{e['current']['signature']}`.")
            md.append(f"  - Proposed `{e['proposed']['signature']}`; function name is preserved.")
        else:
            md.append(f"  - Target `{e['target']['path']}`: current size `{e['current']['size']}`, proposed size `{e['proposed']['size']}`.")
            md.append("  - Exact current/proposed fields and in-place operation sequence are in the JSON entry.")
        md.append(f"  - Evidence: " + "; ".join(f"`{x['cache_path']}` at {', '.join(x['instruction_offsets'])}" for x in e["instruction_evidence"]))
        md.append("  - Readback: " + " ".join(f"`{('force_decompile -> ' if q.get('refresh_before') else '')}{q['tool']}` ({q['expect']})" for q in e["required_readback"]))
        md.append("")

md.extend([
    "### Conservative layout choices",
    "",
    "- `ResourceCacheNode` stays 0x108 bytes. The proposed `wchar16[1]` at +0x00 is only a key-base marker, not a capacity claim. `undefined1[0xfe]` at +0x02 leaves all remaining key/tail semantics unverified. `pResource +0x100` and `pNext +0x104` stay fixed; no persistent hash field is declared.",
    "- `/Resource` becomes 0x12c with typed `s3dBase`/`s3dIO`/`s3dLog`, path +0x28, name +0xa8, directory +0xe8, trailing word +0x128. `/RTTI_Resource` remains untouched.",
    "- `/AudioData` becomes 0x134 with Resource base 0x12c, sample count +0x12c, PCM pointer +0x130. Its old PCM fields are detached before Resource grows.",
    "- InputFileStream and OutputFileStream corrections are comment-only. Their current names/prototypes are correct. ResManager_GetResource and Stream_CtorSize are also comment-only.",
    "",
    "## Deferred pending A3 pair adjudication or other gates",
    "",
])
for d in deferred:
    md.append(f"- **{d['id']} — {d['area']}**: {d['deferred_change']}")
    md.append(f"  - Reason: {d['reason']}")
    md.append(f"  - Required: {', '.join(d['requires'])}. A1 claims: {', '.join(d['a1_claim_ids']) or 'manifest-wide'}; XBB: {', '.join(d['xbb_ids']) or 'none'}.")
md.extend(["", "## Current conflicts", ""])
for c in conflicts:
    md.append(f"- **{c['id']} / {c['target']}**: {c['conflict']} {c['handling']}")
md.extend(["", "## Safe later batching, readback and save order", ""])
for b in batch_plan:
    md.append(f"### {b['batch']}")
    md.append("")
    for action in b["ordered_actions"]:
        md.append(f"1. {action}")
    for r in b["readback"]:
        md.append(f"- Readback gate: {r}")
    if b["save"]:
        md.append(f"- Save gate: `save_program(program=/7days.bin)` — {b['save']['condition']}")
    else:
        md.append("- Save: none in this phase.")
    md.append("")
md.extend([
    "A failed preflight or operation stops the batch without saving; A0 restores the pre-batch snapshot. No inverse edits are guessed. A3 resumes only after final readbacks, caches, and saves complete.",
    "",
])
(OUT / "arm_errata_writeback_manifest.md").write_text("\n".join(md), encoding="utf-8")
print(json.dumps(counts, sort_keys=True))
