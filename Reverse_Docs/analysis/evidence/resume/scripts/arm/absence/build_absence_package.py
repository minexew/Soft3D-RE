#!/usr/bin/env python3
import json
from collections import Counter
from pathlib import Path

ROOT = Path(__file__).resolve().parent
OUT = ROOT.parent.parent / "outbox" / "A1"
ORDER = [
    "0000edbc", "0000f850", "000e5868", "000e5924", "000e5a24", "000e5a4c",
    "000e5cac", "000e5d54", "000ab69c", "000a01f0", "00117768",
    "000114dc", "000e4990", "00061bf8", "00061ca0", "000ce8a4",
]
INFO = {
    "0000edbc": ("OutputDataStream::~OutputDataStream", "stream", "source=A2-R-125; Vtable slot 0 at 0x0013aee8 installs the base OutputDataStream vtable and calls OutputStream_DtorDuplicate, returning this. The delete branch uses constant 1&2 and is never taken; decompiler removal of that block is expected. No name/prototype error was found.", "slot-0 vtable pointer and constant-zero delete guard at 0x0000ede4..0x0000edf4"),
    "0000f850": ("OutputDataStream::DeletingDtor", "stream", "source=A2-R-126; Vtable slot 1 at 0x0013aeec installs the base vtable, calls OutputStream_DtorDuplicate, then unconditionally calls operator_delete because 1&3 is nonzero, and returns this. No name/prototype error was found.", "slot-1 vtable pointer and constant-nonzero delete guard at 0x0000f878..0x0000f888"),
    "000e5868": ("PointerVector::Ctor", "cache", "source=A2-R-128; Initializes count=0, capacity=max(param_2,0) at +0x04, growth=max(param_3,0) at +0x08, and data at +0x0c to null for capacity<1 or operator_new_array(capacity*4) otherwise. Called by ResManager_ClearCache at 0x000e53b4 with (0,0x40). No vtable is involved.", "negative clamps and capacity*4 allocation; direct caller ResManager_ClearCache"),
    "000e5924": ("PointerVector::Dtor", "cache", "source=A2-R-129; Deletes data at +0x0c when nonnull and then writes null back, returning this. ResManager_ClearCache calls it after resource/node cleanup at 0x000e547c/0x000e5490. No vtable is involved.", "operator_delete_array(+0x0c) followed by null store; direct caller ResManager_ClearCache"),
    "000e5a24": ("PointerVector::GetCount", "cache", "source=A2-R-130; Returns the 32-bit count word at +0x00 without modification. ResManager_ClearCache uses it as the deletion-loop bound at 0x000e53e4. Existing name SizeDuplicate2 is a role alias, not a prototype error.", "single LDR +0x00 and ResManager loop-bound call at 0x000e53e4"),
    "000e5a4c": ("PointerVector::GetOrExpand", "cache", "source=A2-R-131; For index>=count, sets count=index+1 and grows capacity by max(shortfall,growth) with preserve=1, then returns data+4*index. Called by ResManager_ClearCache at 0x000e53fc and itself calls Reserve at 0x000e5af4. Existing AtDuplicate3 performs growth; GetOrExpand is a role alias, not a prototype error.", "count update, conditional Reserve call, and data+4*index return"),
    "000e5cac": ("PointerVector::PushBack", "cache", "source=A2-R-132; Increments count, reserves old capacity+growth with preserve=1 when needed, stores the pointer at the new last slot, and returns its index. CollectCacheResourcePointers calls it at 0x000e59f8 with &node->pResource at node +0x100. The former Bsp_CollectDynamicLights caller name was wrong; the collector is CollectCacheResourcePointers.", "count increment and last-slot store at 0x000e5d10..0x000e5d34; resource node +0x100 caller pattern"),
    "000e5d54": ("PointerVector::Reserve", "cache", "source=A2-R-133; No-ops when capacity==requested. Zero frees data and clears count/capacity. Otherwise allocates requested*4, resets count when preserve=0, otherwise copies min(old capacity,requested) words and clamps count to requested, frees the old array, and installs the new one. Called by GetOrExpand and PushBack at 0x000e5af4/0x000e5d0c.", "capacity*4 allocation, preserve-prefix loop, delete-old and new-capacity stores"),
    "000ab69c": ("Stream::Tell", "stream", "source=A2-R-134; TellIoFile loads platformFile +0x08, calls RFile::Seek at RFile+0x04 with origin 2 into a zero local cursor, and returns that cursor. InputFileStream_Ctor calls at 0x001185b4 and stores it at stream+0x08; duplicate calls at 0x00118444. This is the whole-file cursor body, not S3dFilePak_Tell and not Stream_IsValid.", "platformFile+0x08/RFile seek origin 2 and exact constructor call/store windows"),
    "000a01f0": ("S3dFilePak::Tell", "stream", "Returns -1 when selected entry index at +0x1e is -1; otherwise returns currentPosition +0x2c minus selectedEntryStart +0x24. LoadSojResource calls it after seek-end at 0x000e81f4 and rejects -1. This archive-entry-relative accessor is distinct from TellIoFile and Stream_IsValid.", "signed-half selected-index test and cursor-minus-entry-start subtraction at 0x000a0220..0x000a0234"),
    "00117768": ("Stream::IsValid", "stream", "source=A2-R-134 identity correction; Returns one when buffer +0x04 is nonnull or size +0x08 is zero, and zero otherwise. A2's terminal candidate at 0x80a5dc0c has exactly this boolean shape and is not Tell. The raw +0x08 getter at 0x80a5dc04 remains unresolved because ARM Stream_GetSize at 0x0011773c subtracts one. No unified standalone Stream::Tell identity is asserted.", "buffer-null test followed by size-zero test and boolean result; ARM/MIPS control-flow identity comparison only"),
    "000114dc": ("Fixed::Equal", "geometry", "Returns one exactly when two pointed-to 32-bit values match. ClipPositiveInPlace and its two siblings each make six calls in X/Y/Z order, comparing each plane normal component to +1 and -1; +1 selects -distance, -1 selects +distance, and other values use the interpolation branch. A2 should search this repeated two-sided pattern for inline/moved code.", "LDR/CMP/MOVNE sequence and six two-sided comparisons per ClipPositive body"),
    "000e4990": ("TwistShader::ExpandRgb565", "geometry", "Expands RGB565 as (pixel&f800)<<8 | (pixel&07e0)<<5 | (pixel&001f)<<3 without replication and stores one 32-bit word. TwistShader_Render calls it at 0x000e4554 and 0x000e46fc; both sites use a full 32-bit source load followed by LSL16/LSR16 truncation, not a simple halfword-load pattern.", "f800/07e0/001f masks and shifts 8/5/3 plus two full-word-load caller windows"),
    "00061bf8": ("Vec2::Length", "geometry", "Computes separate x*x and y*y fixed products, one wrapped add, then FixedSqrtFromPointer. Shared GameUIDlg_RenderMap computes Dot, Length(flat), Length(direction), multiplies lengths, divides dot by that product, and applies FixedArcCosine. Exact call sites are 0x0005c7d4/0x0005c8ec for flat and 0x0005c7f8/0x0005c910 for direction.", "separate fixed products/add and the shared Dot-Length-Length-Multiply-Divide-ArcCosine sequence"),
    "00061ca0": ("Vec2::Dot", "geometry", "Computes separate fixed products for X and Y and one wrapped add, not one 64-bit accumulator. GameUIDlg_RenderMap uses direction table this+0x4e4+index*8: map 1061 forms flat=(Z,X), ordinary maps use (X,Z), then calls Dot at 0x0005c7c4/0x0005c8dc before the two Length calls.", "separate fixed products/add, direction table offset, and two map-specific flat-component orders"),
    "000ce8a4": ("Texture::PrepareClippedDraw", "raster", "Has no direct caller. ScreenBlitter_BlitUnscaled instead inlines analogous setup: source rect +0x2c/+0x30/+0x34/+0x38, primary/secondary pointers +0x28/+0x24, target +0x20, and mode-0 descriptor dispatch at 0x000d4c30/0x000d4ca4. Secondary descriptor 0x0015b9d8+0xc0 targets 0x000d32c8. Use these inline/store patterns for A2, not a helper-call assumption.", "four clipping paths and unique unscaled source/target stores plus secondary loop at 0x000d32c8"),
}

EXTRA = {
    "0000edbc": [".agent_work/arm/absence/output_datastream_vtable.json", ".agent_work/arm/absence/xrefs_to.json"],
    "0000f850": [".agent_work/arm/absence/output_datastream_vtable.json", ".agent_work/arm/absence/xrefs_to.json"],
    "000e5868": [".agent_work/arm/absence/000e5390.c", ".agent_work/arm/absence/000e5390.asm", ".agent_work/arm/absence/call_windows.json"],
    "000e5924": [".agent_work/arm/absence/000e5390.c", ".agent_work/arm/absence/000e5390.asm", ".agent_work/arm/absence/call_windows.json"],
    "000e5a24": [".agent_work/arm/absence/000e5390.c", ".agent_work/arm/absence/000e5390.asm", ".agent_work/arm/absence/call_windows.json"],
    "000e5a4c": [".agent_work/arm/absence/000e5390.c", ".agent_work/arm/absence/000e5390.asm", ".agent_work/arm/absence/call_windows.json"],
    "000e5cac": [".agent_work/arm/absence/000e5980.c", ".agent_work/arm/absence/000e5980.asm", ".agent_work/arm/absence/call_windows.json"],
    "000e5d54": [".agent_work/arm/absence/call_windows.json"],
    "000ab69c": [".agent_work/arm/absence/0011851c.c", ".agent_work/arm/absence/0011851c.asm", ".agent_work/arm/absence/001183ac.c", ".agent_work/arm/absence/001183ac.asm", ".agent_work/arm/absence/call_windows.json", ".agent_work/arm/absence/absence_patterns.json"],
    "000a01f0": [".agent_work/arm/absence/000e8198.c", ".agent_work/arm/absence/000e8198.asm", ".agent_work/arm/absence/support_xrefs.json", ".agent_work/arm/absence/call_windows.json"],
    "00117768": [".agent_work/arm/absence/00117714.asm", ".agent_work/arm/absence/0011773c.asm", ".agent_work/arm/absence/support_xrefs.json", ".agent_work/arm/absence/absence_patterns.json", ".agent_work/a320/round2/native/stream_gap_80a5dbfc.asm.json"],
    "000114dc": [".agent_work/arm/absence/0012dbd4.c", ".agent_work/arm/absence/0012dbd4.asm", ".agent_work/arm/absence/0012e56c.c", ".agent_work/arm/absence/0012e56c.asm", ".agent_work/arm/absence/0012ef20.c", ".agent_work/arm/absence/0012ef20.asm", ".agent_work/arm/absence/call_windows.json", ".agent_work/arm/absence/absence_patterns.json"],
    "000e4990": [".agent_work/arm/absence/000e43f0.c", ".agent_work/arm/absence/000e43f0.asm", ".agent_work/arm/absence/call_windows.json", ".agent_work/arm/absence/absence_patterns.json"],
    "00061bf8": [".agent_work/arm/absence/0005af24.c", ".agent_work/arm/absence/0005af24.asm", ".agent_work/arm/absence/call_windows.json", ".agent_work/arm/absence/absence_patterns.json"],
    "00061ca0": [".agent_work/arm/absence/0005af24.c", ".agent_work/arm/absence/0005af24.asm", ".agent_work/arm/absence/call_windows.json", ".agent_work/arm/absence/absence_patterns.json"],
    "000ce8a4": [".agent_work/arm/absence/000d49c8.c", ".agent_work/arm/absence/000d49c8.asm", ".agent_work/arm/absence/000d32c8.c", ".agent_work/arm/absence/000d32c8.asm", ".agent_work/arm/absence/000d53c0.c", ".agent_work/arm/absence/000d53c0.asm", ".agent_work/arm/absence/000d4568.c", ".agent_work/arm/absence/screenblitter_descriptors.json", ".agent_work/arm/absence/call_windows.json", ".agent_work/arm/absence/absence_patterns.json"],
}


def load_natives():
    records = {}
    for name in ("collection_summary.json", "support_collection_summary.json", "gap_caller_collection_summary.json", "blitter_dispatch_support.json"):
        for record in json.loads((ROOT / name).read_text()):
            records[record["address"]] = record
    return records


def make_record(native, number):
    address = native["address"]
    class_method, subsystem, behavior, anchor = INFO[address]
    callers = ", ".join(f"{item['name']}(0x{item['address']})" for item in native["callers"]) or "none direct"
    callees = ", ".join(f"{item['name']}(0x{item['address']})" for item in native["callees"]) or "none"
    refs = [f".agent_work/arm/absence/{address}.c", f".agent_work/arm/absence/{address}.asm"] + EXTRA[address]
    return {
        "id": f"A1-ABS-{number:03d}",
        "arm_addr": f"0x{address}",
        "mips_addr": None,
        "class_method": class_method,
        "proposed_name": native["name"],
        "subsystem": subsystem,
        "match": {"confidence": "CONFIRMED", "anchors": [anchor, f"resolved call neighborhood ({len(native['callers'])} callers/{len(native['callees'])} callees)"]},
        "class": "UNRESOLVED",
        "direction": "n/a",
        "evidence_refs": refs,
        "portable_impact": "none",
        "actions_applied": [],
        "status": "arm-curated",
        "owner": "A1",
        "notes": f"native_signature={native['signature']}; body_end=0x{native['body_end']}; instructions={native['instruction_count']}; callers={callers}; callees={callees}. {behavior} Anchor: {anchor}.",
        "_signature": native["signature"],
        "_behavior": behavior,
    }


def public(record):
    return {key: value for key, value in record.items() if not key.startswith("_")}


def main():
    natives = load_natives()
    records = [make_record(natives[address], index) for index, address in enumerate(ORDER, 1)]
    (OUT / "arm_absence_support.jsonl").write_text("".join(json.dumps(public(record), separators=(",", ":")) + "\n" for record in records))
    index_lines = ["address\tname\tsignature\tkind/anchors\tcache_path"]
    for record in records:
        address = record["arm_addr"][2:]
        index_lines.append("\t".join([record["arm_addr"], record["proposed_name"], record["_signature"], "; ".join(record["match"]["anchors"]), f".agent_work/arm/absence/{address}.c;.agent_work/arm/absence/{address}.asm"]))
    (OUT / "arm_absence_support_index.tsv").write_text("\n".join(index_lines) + "\n")
    md = [
        "# A1 targeted ARM absence-support package",
        "",
        "Scope: 16 ARM roots in two small packages: 11 resource-identity rows and five absence-support roots. All are CONFIRMED at the ARM body/caller level. Every row retains `mips_addr=null`, `class=UNRESOLVED`, `direction=n/a`, `status=arm-curated`, and `owner=A1`; no A320 correspondence class is adopted.",
        "",
        "Exact signatures and complete caller/callee lists are in JSONL notes. The index repeats signatures and primary C/asm paths. `call_windows.json` contains 39 exact call/dispatch windows, and `absence_patterns.json` contains the inline/moved-code search patterns.",
        "",
        "## Identity corrections and unresolved names",
        "",
        "- OutputDataStream slot 0 is `0x0000edbc` at `0x0013aee8`: ordinary destruction with the delete branch compiled out. Slot 1 is `0x0000f850` at `0x0013aeec`: base destruction followed by unconditional operator deletion. Their pointer-returning prototypes match the instructions; no edit is needed.",
        "- PointerVector identities are ctor `0x000e5868`, dtor `0x000e5924`, GetCount `0x000e5a24`, GetOrExpand `0x000e5a4c`, PushBack `0x000e5cac`, and Reserve `0x000e5d54`. Existing Size/At names are role aliases, not prototype errors. PushBack's caller is CollectCacheResourcePointers; the former Bsp_CollectDynamicLights name was wrong.",
        "- TellIoFile `0x000ab69c` is the whole-file cursor getter used by both InputFileStream constructors. S3dFilePak_Tell `0x000a01f0` is a separate archive-entry-relative getter. No unified standalone Stream::Tell identity is asserted.",
        "- A2's terminal body at `0x80a5dc0c` matches Stream_IsValid `0x00117768`: buffer nonnull OR size zero. The raw +0x08 getter at `0x80a5dc04` remains unresolved because ARM GetSize subtracts one and the raw getter does not. This is an identity correction, not a proposed pair class.",
        "- Texture_PrepareClippedDraw has no direct caller. Unscaled blit inlines its source clipping/pointer setup; descriptor `0x0015b9d8+0xc0` targets `0x000d32c8` with auxiliary zero. The unique source/target stores and loop are recorded for A2.",
        "",
        "## Package A — supplemental resource identities",
        "",
    ]
    for record in records[:11]:
        md.append(f"- **{record['id']} · {record['arm_addr']} · CONFIRMED — {record['class_method']}**  ")
        md.append(f"  Existing `{record['proposed_name']}`; native `{record['_signature']}`.  ")
        md.append(f"  {record['_behavior']}  ")
        md.append(f"  Anchors: {'; '.join(record['match']['anchors'])}. Evidence: `{record['evidence_refs'][0]}`, `{record['evidence_refs'][1]}`.")
        md.append("")
    md.extend(["## Package B — geometry/raster absence caller support", ""])
    for record in records[11:]:
        md.append(f"- **{record['id']} · {record['arm_addr']} · CONFIRMED — {record['class_method']}**  ")
        md.append(f"  Existing `{record['proposed_name']}`; native `{record['_signature']}`.  ")
        md.append(f"  {record['_behavior']}  ")
        md.append(f"  Anchors: {'; '.join(record['match']['anchors'])}. Evidence: `{record['evidence_refs'][0]}`, `{record['evidence_refs'][1]}`.")
        md.append("")
    md.extend([
        "## UNVERIFIED and scope boundaries",
        "",
        "- The raw +0x08 accessor role in A2's gap remains unresolved. No Stream::Tell symbol is invented, and no semantic verdict is inferred from a boolean-shape match alone.",
        "- Negative PointerVector indices, allocation failures, invalid palette/memory addresses, and malformed direct-call behavior were not executed and remain UNVERIFIED.",
        "- Caller support identifies constants, field/store patterns, and exact ARM call sites only. A2 must independently re-derive A320 layouts and rule out inlining, thunks, and moved bodies before any classification.",
        "",
    ])
    (OUT / "arm_absence_support.md").write_text("\n".join(md), encoding="utf-8")
    print(f"wrote {len(records)} absence-support rows; confidence={dict(Counter(record['match']['confidence'] for record in records))}")


if __name__ == "__main__":
    main()
