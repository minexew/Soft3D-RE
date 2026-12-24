#!/usr/bin/env python3
import json
import textwrap
from collections import Counter
from pathlib import Path

ROOT = Path(__file__).resolve().parent
OUT = ROOT.parent.parent / "outbox" / "A1"
P = ".agent_work/arm/presentation"
R = ".agent_work/arm/raster"

INFO = {
    "000d49c8": {
        "method": "ScreenBlitter::BlitUnscaled", "subsystem": "blitter-setup", "slot": "n/a (setup wrapper; SelectMode chooses 0..11 or 24)",
        "behavior": "Requires source texture +0x10 nonnull. A null sourceRect selects the full source texture; otherwise left/top/right/bottom are copied. X must be below target width +0x00 and Y below target height +0x04. Negative X advances sourceLeft-=x and sets clippedX=0; positive remaining width is required before right overflow trims sourceRight. Y applies the analogous sourceTop/clippedY/sourceBottom sequence. It then writes sourceRect +0x2c/+0x30/+0x34/+0x38, target +0x20=targetPixels+(clippedY*width+clippedX)*4, primary +0x28=sourcePixels+sourceTop*sourceWidth+sourceLeft, and secondary +0x24 at the same offset when secondary +0x14 is present. SelectMode(this,0) precedes target +0x12c/auxiliary +0x130 dispatch. Malformed rectangle and memory outcomes are UNVERIFIED.",
        "anchor": "negative-X/Y source adjustment at 0x000d4a70..0x000d4a84/0x000d4b04..0x000d4b18, target store +0x20 at 0x000d4ba0, SelectMode at 0x000d4c30, and indirect BLX at 0x000d4ca4",
        "extra": ["blitter_dispatch.json", "descriptor_table_0x0015b9d8.json", "descriptor_table_0x0015b9d8.bin"],
    },
    "000d4cb0": {
        "method": "ScreenBlitter::BlitScaled", "subsystem": "blitter-setup", "slot": "n/a (setup wrapper; SelectMode chooses 12..23 or 25)",
        "behavior": "Requires source +0x10 nonnull and accepts null sourceRect as the full texture. Before clipping it computes scaleX +0x4c=FixedDivide(sourceWidth<<16,destinationWidth<<16) and scaleY +0x50 analogously. It clips right, left, bottom, top in that order: right/bottom overflow subtracts fixed-scaled source extent and clamps the destination; negative left/top adds the fixed-scaled amount to sourceLeft/sourceTop and zeroes the destination coordinate. The input destination rectangle is modified in place, then stored at +0x3c/+0x40/+0x44/+0x48; adjusted source is +0x2c/+0x30/+0x34/+0x38. Target +0x20, primary +0x28, and optional secondary +0x24 are prepared before SelectMode(this,1) and indirect dispatch. ScaledSecondary supplies the cached nearest-sampling loop. Zero divisors and malformed rectangles/memory remain UNVERIFIED.",
        "anchor": "FixedDivide scale stores at 0x000d4d88..0x000d4da0/0x000d4dfc..0x000d4e14, right-left-bottom-top clipping at 0x000d4e2c..0x000d501c, and SelectMode/BLX at 0x000d513c/0x000d51b0",
        "extra": ["descriptor_table_0x0015b9d8.json", "descriptor_table_0x0015b9d8.bin", "000d3500.asm"],
    },
    "000d53c0": {
        "method": "ScreenBlitter::SelectMode", "subsystem": "blitter-dispatch", "slot": "selector: (scaled?12:0)+mode+6*transparent, or (scaled?25:24) for secondary",
        "behavior": "Normalizes transparent byte +0x18 to 0/1. With no secondary +0x14, index=mode +6*transparent and the unscaled branch copies a descriptor from object +0x5c+8*index, while the scaled branch uses +0xbc+8*index (12 slots later). Nonnull secondary bypasses mode/key selection: unscaled copies +0x11c/+0x120 (descriptor 24), scaled copies +0x124/+0x128 (descriptor 25). Every path writes active target +0x12c and auxiliary +0x130. No clipping or texture validation occurs here. The cached table has zero auxiliary words, so both blit wrappers load the direct target and BLX it; their alternate auxiliary-callback path is retained in the body evidence.",
        "anchor": "secondary LDMIA/STMIA into +0x12c at 0x000d5424..0x000d5454 and normal scaled/unscaled descriptor copies at 0x000d5468..0x000d54f8; indirect callers at 0x000d4ca4/0x000d51b0",
        "extra": ["descriptor_table_0x0015b9d8.json", "descriptor_table_0x0015b9d8.bin", "blitter_dispatch.json", "000d4cb0.asm"],
    },
    "000d48f8": {
        "method": "ScreenBlitter::Clear", "subsystem": "blitter-clear", "slot": "n/a",
        "behavior": "Packs red/green/blue bytes through PackRgb565, forms count=width(+0x00)*height(+0x04), and starts target at pixels +0x08 plus count*4-4 with counter count-1. For every positive count it writes a zero-extended 16-bit RGB565 color as a 32-bit word at indices count-1 down through 1, leaving pixel 0 unchanged. The body has no source rectangle or clipping. Zero/negative counts, overflowed dimensions, and invalid target memory are UNVERIFIED.",
        "anchor": "last-pixel pointer at 0x000d4958..0x000d496c, count-1 at 0x000d4984, and full-word store/decrement loop at 0x000d4998..0x000d49bc",
        "extra": [],
    },
    "000cff90": {
        "method": "ScreenBlitter::UnscaledCopy", "subsystem": "blitter-unscaled", "slot": 0,
        "behavior": "Descriptor 0. Uses prepared source width=+0x34-+0x2c and height=+0x38-+0x30, primary +0x28, and target +0x20; this loop performs no further clipping. Each source byte goes through ScreenBlitter_GetPaletteColor(source +0x10,index), then the target receives a full 32-bit pixelHigh(+0x58)|RGB565 word. There is no transparent-index test. Per row, target +0x20 advances targetWidth(+0x00)*4 and primary +0x28 advances source texture width; the local source cursor advances one byte per pixel.",
        "anchor": "descriptor slot 0 target 0x000cff90; palette lookup at 0x000d000c and full target write in the inner loop, with row-stride updates at 0x000d00dc..0x000d0130",
        "extra": ["descriptor_table_0x0015b9d8.json", "descriptor_table_0x0015b9d8.bin"],
    },
    "000d0138": {
        "method": "ScreenBlitter::UnscaledAdd", "subsystem": "blitter-unscaled", "slot": 1,
        "behavior": "Descriptor 1. Uses the prepared unscaled rectangle and pointers without additional clipping or a transparent-key test. Per pixel it first ORs the 32-bit target with pixelHigh +0x58, reads the source index and palette color, then calls ScreenBlitter_AddRgb565 at 0x000d02a4. The targeted helper evidence proves independent blue/green/red destination+source addition with saturation to 0x1f/0x7e0/f800 and a 16-bit result store; target upper 16 bits retain the ORed state. Target and primary advance by targetWidth*4 and sourceWidth per row.",
        "anchor": "descriptor slot 1 target 0x000d0138; AddRgb565 call at 0x000d02a4 and saturation branches at helper 0x000d3f10/0x000d3f7c/0x000d3fe8",
        "extra": ["descriptor_table_0x0015b9d8.json", "descriptor_table_0x0015b9d8.bin", "000d3ea4.c", "000d3ea4.asm", "arithmetic_support_summary.json"],
    },
    "000d0314": {
        "method": "ScreenBlitter::UnscaledSubtract", "subsystem": "blitter-unscaled", "slot": 2,
        "behavior": "Descriptor 2. Uses the prepared unscaled rectangle and pointers without additional clipping or a key test. It ORs target with pixelHigh +0x58 before source palette lookup and calls ScreenBlitter_SubtractRgb565 at 0x000d0480. The helper computes destination-source independently per RGB565 channel and retains the channel only when the subtraction is nonnegative/in range, otherwise zeroes it; the two result bytes are stored. Row advancement matches UnscaledAdd.",
        "anchor": "descriptor slot 2 target 0x000d0314; SubtractRgb565 call at 0x000d0480 and BIC/zero acceptance tests at helper 0x000d40b0,0x000d4118,0x000d4180",
        "extra": ["descriptor_table_0x0015b9d8.json", "descriptor_table_0x0015b9d8.bin", "000d4044.c", "000d4044.asm", "arithmetic_support_summary.json"],
    },
    "000d04f0": {
        "method": "ScreenBlitter::UnscaledBlend75Dst25Src", "subsystem": "blitter-unscaled", "slot": 3,
        "behavior": "Descriptor 3. Uses the prepared unscaled rectangle and pointers without additional clipping or a key test. It ORs target with pixelHigh +0x58, obtains the palette color, and calls ScreenBlitter_Blend75Dst25Src at 0x000d065c. The helper writes low16(((dst&0xf7de)>>1)+((dst&0xe79c)>>2)+((src&0xe79c)>>2)), implementing 75% destination+25% source with masked channel arithmetic rather than saturation. Target/primary row strides match the other unscaled modes.",
        "anchor": "descriptor slot 3 target 0x000d04f0; helper call at 0x000d065c and mask/shift networks at 0x000c7d70..0x000c7df0",
        "extra": ["descriptor_table_0x0015b9d8.json", "descriptor_table_0x0015b9d8.bin", "000c7d38.c", "000c7d38.asm", "arithmetic_support_summary.json"],
    },
    "000d06cc": {
        "method": "ScreenBlitter::UnscaledBlend50", "subsystem": "blitter-unscaled", "slot": 4,
        "behavior": "Descriptor 4. Uses the prepared unscaled rectangle and pointers without additional clipping or a key test. It ORs target with pixelHigh +0x58, obtains the palette color, and calls ScreenBlitter_Blend50Rgb565 at 0x000d0838. Cached ARM instructions prove low16(((dst&0xf7de)>>1)+((src&0xf7de)>>1)), with no saturation stage. Target/primary row advancement matches the other unscaled loops.",
        "anchor": "descriptor slot 4 target 0x000d06cc; helper call at 0x000d0838 and mask/shift/add sequence at 0x000c7e7c..0x000c7ec4",
        "extra": ["descriptor_table_0x0015b9d8.json", "descriptor_table_0x0015b9d8.bin", f"{R}/000c7e44.asm"],
    },
    "000d08a8": {
        "method": "ScreenBlitter::UnscaledBlend25Dst75Src", "subsystem": "blitter-unscaled", "slot": 5,
        "behavior": "Descriptor 5. Uses the prepared unscaled rectangle and pointers without additional clipping or a key test. It ORs target with pixelHigh +0x58, obtains the palette color, and calls ScreenBlitter_Blend25Dst75Src at 0x000d0a14. The helper writes low16(((dst&0xe79c)>>2)+((src&0xf7de)>>1)+((src&0xe79c)>>2)), implementing 25% destination+75% source with masked arithmetic. Row strides match the other unscaled modes.",
        "anchor": "descriptor slot 5 target 0x000d08a8; helper call at 0x000d0a14 and mask/shift/add networks at 0x000c7f50..0x000c7fd0",
        "extra": ["descriptor_table_0x0015b9d8.json", "descriptor_table_0x0015b9d8.bin", "000c7f18.c", "000c7f18.asm", "arithmetic_support_summary.json"],
    },
    "000d32c8": {
        "method": "ScreenBlitter::UnscaledSecondary", "subsystem": "blitter-secondary", "slot": 24,
        "behavior": "Descriptor 24. Uses prepared source width/height and pointers without further clipping or a transparent-key comparison. Per pixel it reads the source index and performs the palette lookup before reading secondary alpha +0x24. Alpha<=1 skips both pixelHigh OR and blending; alpha>1 first ORs target with pixelHigh +0x58, then calls BlendSecondaryAlpha at 0x000d3478. Each row advances target +0x20 by targetWidth*4 and both primary +0x28 and secondary +0x24 by sourceWidth. The palette lookup still occurs for alpha 0/1.",
        "anchor": "descriptor +0xc0/slot 24 target 0x000d32c8; alpha load/test at 0x000d33f8..0x000d3418, conditional OR at 0x000d344c..0x000d3454, and helper call at 0x000d3478",
        "extra": ["descriptor_table_0x0015b9d8.json", "descriptor_table_0x0015b9d8.bin", "000c80bc.c", "000c80bc.asm"],
    },
    "000d3500": {
        "method": "ScreenBlitter::ScaledSecondary", "subsystem": "blitter-secondary", "slot": 25,
        "behavior": "Descriptor 25. Uses prepared destination width=+0x44-+0x3c and height=+0x48-+0x40, with no additional clipping. fixedY starts at sourceTop<<16 and fixedX at zero each row. Per pixel, xOffset=fixedX>>16; the transparent byte +0x19 is compared with that fixed-X offset, before the palette index is loaded from primary +0x28+xOffset. It does not compare the sampled palette index, preserving the native key bug. On an unequal comparison it performs palette lookup, ORs target with pixelHigh even for alpha 0/1, samples secondary +0x24+xOffset, and calls BlendSecondaryAlpha at 0x000d36cc. fixedX advances by scaleX +0x4c; each row advances target, adds scaleY +0x50 to fixedY, and recomputes primary/secondary from sourceLeft+sourceY*sourceWidth, giving nearest sampling. Malformed coordinates/memory remain UNVERIFIED.",
        "anchor": "descriptor +0xc8/slot 25 target 0x000d3500; fixedX ASR16 and +0x19 comparison at 0x000d35a8..0x000d35c4 precede sampled-index load at 0x000d35dc and palette call at 0x000d35e8",
        "extra": ["descriptor_table_0x0015b9d8.json", "descriptor_table_0x0015b9d8.bin", "000c80bc.c", "000c80bc.asm"],
    },
    "000c80bc": {
        "method": "ScreenBlitter::BlendSecondaryAlpha", "subsystem": "blitter-secondary", "slot": "n/a (called by descriptors 24/25 and raster detail loops)",
        "behavior": "Performs no clipping and mutates only destination RGB565. Unsigned alpha 0/1 returns with no destination write; alpha>=31 copies the 16-bit source. Alpha 2..30 expands source and destination into packed channel multipliers and computes value=oldColor*32+(newColor-oldColor)*alpha with wrapping 32-bit arithmetic, then writes low16(((value&0x7c000000)>>15)|((value&0x1f8000)>>10)|((value&0x3e0)>>5)). It does not set pixelHigh itself; unscaled/scaled callers differ in when they OR that field.",
        "anchor": "unsigned alpha branches at 0x000c80e0/0x000c80f0, interpolation at 0x000c8244..0x000c8264, and masked extraction at 0x000c8268..0x000c8294; direct descriptor 24/25 callers",
        "extra": ["000d32c8.c", "000d32c8.asm", "000d3500.c", "000d3500.asm"],
    },
}

TITLES = {
    "blitter-setup": "Scaled and unscaled setup",
    "blitter-dispatch": "Mode selection and indirect dispatch",
    "blitter-clear": "Clear",
    "blitter-unscaled": "Unscaled descriptor loops 0..5",
    "blitter-secondary": "Secondary-alpha loops and arithmetic",
}


def read_json(name):
    return json.loads((ROOT / name).read_text(encoding="utf-8"))


def make_record(native, number):
    address = native["address"]
    info = INFO[address]
    callers = ", ".join(f"{item['name']}(0x{item['address']})" for item in native["callers"]) or "none direct"
    callees = ", ".join(f"{item['name']}(0x{item['address']})" for item in native["callees"]) or "none"
    refs = [f"{P}/{address}.c", f"{P}/{address}.asm", f"{P}/support_xrefs.json"]
    refs += [name if name.startswith(".agent_work/") else f"{P}/{name}" for name in info["extra"]]
    second = f"exact native entry/signature and call neighborhood ({len(native['callers'])} callers/{len(native['callees'])} callees)"
    if isinstance(info["slot"], int):
        second += f"; raw descriptor slot {info['slot']} with zero auxiliary"
    notes = (
        f"native_signature={native['signature']}; body_start=0x{native['body_start']}; "
        f"body_end=0x{native['body_end']}; instructions={native['instruction_count']}; "
        f"descriptor_slot={info['slot']}; callers={callers}; callees={callees}. "
        f"{info['behavior']} Anchor: {info['anchor']}."
    )
    return {
        "id": f"A1-B-{number:03d}", "arm_addr": f"0x{address}", "mips_addr": None,
        "class_method": info["method"], "proposed_name": native["name"], "subsystem": info["subsystem"],
        "match": {"confidence": "CONFIRMED", "anchors": [info["anchor"], second]},
        "class": "UNRESOLVED", "direction": "n/a", "evidence_refs": refs,
        "portable_impact": "none", "actions_applied": [], "status": "arm-curated", "owner": "A1",
        "notes": notes, "_signature": native["signature"], "_behavior": info["behavior"],
        "_slot": info["slot"], "_callers": callers, "_callees": callees,
        "_body_start": native["body_start"], "_body_end": native["body_end"], "_instructions": native["instruction_count"],
    }


def public(record):
    return {key: value for key, value in record.items() if not key.startswith("_")}


def descriptor_section(descriptor):
    lines = [
        "## Complete 26-descriptor table",
        "",
        f"Address `0x0015b9d8`; 26 two-word descriptors; 208 bytes; SHA-256 `{descriptor['sha256']}`. Raw file: `.agent_work/arm/presentation/descriptor_table_0x0015b9d8.bin`. Every auxiliary word is zero.",
        "",
        "Raw bytes (hex):",
        "",
        "```text",
        *textwrap.wrap(descriptor["raw_hex"], 104),
        "```",
        "",
        "| Slot | Table offset | Target | Auxiliary | Native target/signature |",
        "|---:|---:|---:|---:|---|",
    ]
    for item in descriptor["descriptors"]:
        lines.append(f"| {item['descriptor']} | {item['table_offset']} | {item['target']} | {item['auxiliary']} | `{item['target_name']}` — `{item['target_signature']}` |")
    lines.append("")
    return lines


def write_requests(records, descriptor):
    lines = [
        "# B06 follow-up blitter mapping requests",
        "",
        "## Scope",
        "",
        "Thirteen ARM rows `A1-B-001..013` cover the requested setup, dispatch, clear, unscaled mode, and secondary-alpha bodies. Keep `mips_addr=null`, `class=UNRESOLVED`, `direction=n/a`, `portable_impact=none`, and `actions_applied=[]` for downstream merge. A2 should independently derive MIPS widths, offsets, clipping, and arithmetic rather than carrying over ARM state layouts.",
        "",
        "Primary C/ARM evidence is under `.agent_work/arm/presentation/`. Four missing arithmetic helpers were added as targeted evidence only: `000d3ea4`, `000d4044`, `000c7d38`, and `000c7f18`; existing `raster/000c7e44.asm` verifies Blend50. These helpers do not add claim rows.",
        "",
        "## A2 mapping anchors",
        "",
    ]
    for record in records:
        lines.append(f"- **{record['id']} · {record['arm_addr']} · `{record['proposed_name']}` · descriptor {record['_slot']}** — {record['match']['anchors'][0]}.")
        lines.append("")
    lines += descriptor_section(descriptor)
    lines += [
        "## Required semantic checks",
        "",
        "- Clear: for positive width*height, `000d48f8.asm` starts at the final pixel and writes through index 1, preserving pixel 0. Do not infer zero/negative-count termination or malformed-memory behavior.",
        "- SelectMode: all branches write active target +0x12c and auxiliary +0x130. Unscaled dispatch calls SelectMode at `0x000d4c30` and BLX at `0x000d4ca4`; scaled calls it at `0x000d513c` and BLX at `0x000d51b0`.",
        "- ScaledSecondary: `0x000d35a8..0x000d35c4` compares transparent byte +0x19 against fixedX>>16. The sampled source index is loaded afterward at `0x000d35dc`; it is not the value compared. UnscaledSecondary has no transparent-key test and gates pixelHigh/blending on alpha>1.",
        "- Arithmetic helpers mutate destination RGB565. Add saturates each channel; Subtract clamps negative channels to zero; blend 75/50/25 uses the documented masks without a saturation stage. BlendSecondaryAlpha leaves 0/1 unchanged, copies >=31, and interpolates 2..30 with wrapping 32-bit arithmetic.",
        "",
        "## Unresolved boundaries",
        "",
        "Zero/negative dimensions and counts, zero scale divisors, overflowed coordinate calculations, invalid texture/palette/secondary pointers, out-of-range indices, malformed rectangles, and external helper/runtime outcomes remain UNVERIFIED. No portable bounds check, host exception, or A320 result supplies those outcomes.",
        "",
        "Native revision validation and `unsaved_changes=false` are recorded in `.agent_work/arm/presentation/blitter_validation.json`. A4 platform presentation and OS lifecycle mappings remain outside this package.",
        "",
    ]
    (OUT / "blitter_requests.md").write_text("\n".join(lines), encoding="utf-8")


def main():
    natives = read_json("support_collection_summary.json")
    descriptor = read_json("descriptor_table_0x0015b9d8.json")
    assert len(natives) == 13
    records = [make_record(native, index) for index, native in enumerate(natives, 1)]
    (OUT / "arm_blitter_claims.jsonl").write_text(
        "".join(json.dumps(public(record), separators=(",", ":")) + "\n" for record in records), encoding="utf-8")
    index = ["address\tname\tsignature\tkind/anchors\tcache_path"]
    for record in records:
        address = record["arm_addr"][2:]
        index.append("\t".join([
            record["arm_addr"], record["proposed_name"], record["_signature"],
            f"descriptor={record['_slot']}; " + "; ".join(record["match"]["anchors"]),
            f"{P}/{address}.c;{P}/{address}.asm",
        ]))
    (OUT / "arm_blitter_index.tsv").write_text("\n".join(index) + "\n", encoding="utf-8")
    counts = Counter(record["match"]["confidence"] for record in records)
    md = [
        "# A1 B06 follow-up ARM blitter claim package",
        "",
        f"Scope: 13 ARM bodies from `/7days.bin` at corrected native offsets. Confidence: {dict(counts)}.",
        "",
        "All rows retain `mips_addr=null`, `class=UNRESOLVED`, `direction=n/a`, `status=arm-curated`, `owner=A1`, `portable_impact=none`, and `actions_applied=[]`. Exact signatures, body extents, instruction counts, descriptor slots, callers, and callees are included below and in JSONL notes. Malformed memory and zero-count outcomes remain UNVERIFIED.",
        "",
    ] + descriptor_section(descriptor) + ["## Body claims", ""]
    current = None
    for record in records:
        if record["subsystem"] != current:
            current = record["subsystem"]
            md.extend([f"### {TITLES[current]}", ""])
        md.extend([
            f"- **{record['id']} · {record['arm_addr']} · CONFIRMED — {record['class_method']}**  ",
            f"  Existing `{record['proposed_name']}`; native `{record['_signature']}`.  ",
            f"  Descriptor: `{record['_slot']}`. Body `0x{record['_body_start']}..0x{record['_body_end']}`; {record['_instructions']} instructions.  ",
            f"  Callers: {record['_callers']}. Callees: {record['_callees']}.  ",
            f"  {record['_behavior']}  ",
            f"  Anchors: {'; '.join(record['match']['anchors'])}. Evidence: `{record['evidence_refs'][0]}`, `{record['evidence_refs'][1]}`; additional arithmetic/descriptor references are listed in JSONL.",
            "",
        ])
    md += [
        "## Native boundaries",
        "",
        "No claim assigns a result to zero/negative dimensions or counts, zero scale divisors, malformed rectangles, out-of-range source samples, or invalid pointers. The native instructions establish prepared-state behavior and explicit branches only; external runtime and malformed-memory outcomes remain UNVERIFIED.",
        "",
    ]
    (OUT / "arm_blitter_claims.md").write_text("\n".join(md), encoding="utf-8")
    write_requests(records, descriptor)
    print(f"wrote {len(records)} blitter claims; confidence={dict(counts)}; descriptors={len(descriptor['descriptors'])}")


if __name__ == "__main__":
    main()
