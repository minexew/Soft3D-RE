#!/usr/bin/env python3
import copy
import hashlib
import json
import shutil
import struct
from collections import Counter
from pathlib import Path

ROOT = Path(__file__).resolve().parents[3]
CACHE = ROOT / ".agent_work/a320/blitter"
OUT = ROOT / ".agent_work/outbox/A2"
ARM_CLAIMS = ROOT / ".agent_work/outbox/A1/arm_blitter_claims.jsonl"
MANIFEST = ROOT / ".agent_work/outbox/A2/arm_blitter_unpaired_manifest.jsonl"
DESCRIPTOR_REF = ".agent_work/a320/blitter/descriptor_table_decoded.json"
PRIMARY_REF = ".agent_work/a320/blitter/functions_primary.json"
ARITHMETIC_REF = ".agent_work/a320/blitter/functions_arithmetic.json"


def R(arm, mips, method, proposed, subsystem, anchors, notes, cls="SAME", direction="n/a", impact="none", function_addr=None, raw_source=None, descriptor=None, inline=False, full_disasm=None, extra_refs=None):
    return {
        "arm_addr": arm, "mips_addr": mips, "class_method": method, "proposed_name": proposed,
        "subsystem": subsystem, "class": cls, "direction": direction, "portable_impact": impact,
        "anchors": anchors, "notes": notes, "function_addr": function_addr or mips,
        "raw_source": raw_source, "descriptor": descriptor, "inline": inline,
        "full_disasm": full_disasm, "extra_refs": extra_refs or [],
    }


ROWS = [
    R("0x000d49c8", "0x80a0cff8", "ScreenBlitter::BlitUnscaled", "ScreenBlitter_BlitUnscaled", "blitter-setup",
      ["negative X/Y subtract the coordinates from sourceLeft/sourceTop and clamp the destination coordinate to zero at 0x80a0d068..0x80a0d080/0x80a0d0b8..0x80a0d0d0", "target +0x20, source +0x2c..+0x38, primary +0x28 and optional secondary +0x24 are prepared before SelectMode(0) at 0x80a0d170", "target +0x12c/auxiliary +0x130 dispatch ends in jalr at 0x80a0d1b8"],
      "Matches null/full source selection, X then Y clipping, source adjustment, pointer preparation and direct/auxiliary dispatch. Malformed rectangles/memory and nonpositive remaining extents are UNVERIFIED.",
      extra_refs=[".agent_work/a320/blitter/blit_unscaled_dispatch_window.json", DESCRIPTOR_REF]),
    R("0x000d4cb0", "0x80a0d1d0", "ScreenBlitter::BlitScaled", "ScreenBlitter_BlitScaled", "blitter-setup",
      ["scaleX/scaleY stores at 0x80a0d2b4/0x80a0d32c follow soft-float conversion, 2^-16 scaling, division, 2^16 scaling and signed-integer conversion", "right/left/bottom/top clipping occupies 0x80a0d330..0x80a0d5c4 with inline mult/madd/mflo fixed products and source-edge adjustment", "destination/source fields and pointers are stored before SelectMode(1) at 0x80a0d688 and jalr dispatch at 0x80a0d6d0"],
      "REWRITE: scale ratios use the reviewed soft-float conversion/division/truncation chain rather than ARM FixedDivide; clipping order and final prepared layout correspond. Zero divisors, malformed rectangles/memory and nonpositive destination extents are UNVERIFIED.",
      cls="REWRITE", direction="unknown", impact="version-delta", full_disasm="disasm_80a0d1d0.json",
      extra_refs=[".agent_work/a320/blitter/blit_scaled_scale_windows.json", ".agent_work/a320/blitter/blit_scaled_clipping_window.json", ".agent_work/a320/blitter/blit_scaled_dispatch_window.json", ".agent_work/a320/blitter/scale_float_constants.json", ARITHMETIC_REF, DESCRIPTOR_REF]),
    R("0x000d53c0", "0x80ae1efc", "ScreenBlitter::SelectMode", "ScreenBlitter_SelectMode", "blitter-dispatch",
      ["transparent byte +0x18 is normalized and mode +6*transparent selects unscaled/scaled descriptor groups with a 12-slot scaled bias", "secondary paths copy descriptors 24/25 from +0x11c/+0x120 or +0x124/+0x128", "every path stores active target +0x12c and auxiliary +0x130, with the final auxiliary store in the return delay slot at 0x80ae1f38"],
      "Matches normal and secondary selection for all 26 descriptor choices. The decoded table has zero auxiliary words; the wrappers retain their alternate auxiliary-callback path. No clipping or texture validation occurs here.",
      extra_refs=[DESCRIPTOR_REF]),
    R("0x000d48f8", "0x80a0cf98", "ScreenBlitter::Clear", "ScreenBlitter_Clear", "blitter-clear",
      ["width*height and pixels+count*4 are formed at 0x80a0cfb8..0x80a0cfcc, followed by count-1 and pointer-4 in the first branch/delay slot", "the loop at 0x80a0cfe0..0x80a0cfec uses a full 32-bit store and stops when the decremented count reaches zero"],
      "For every positive count, writes zero-extended packed RGB565 as 32-bit words at indices count-1 down through 1 and leaves pixel 0 unchanged. Zero/negative counts, overflowed dimensions and invalid target memory are UNVERIFIED.",
      extra_refs=[".agent_work/a320/blitter/clear_loop.json"]),
    R("0x000cff90", "0x80a0d870", "ScreenBlitter::UnscaledCopy", "ScreenBlitter_UnscaledCopy", "blitter-unscaled",
      ["descriptor slot 0 target 0x80a0d870; inline palette load uses lbu index, index*2 and texture palette +0x54", "pixelHigh +0x58 is ORed with RGB565 and stored with sw in the inner-branch delay slot at 0x80a0d8dc", "target advances width*4 and primary advances texture width +0x28 at 0x80a0d8e0..0x80a0d908"],
      "Matches descriptor 0 copy behavior with no transparent-index test or additional clipping. Raw 164-byte body bounded by descriptor 1; instruction-comment candidate with no standalone absence claim. Nonpositive prepared counts and malformed memory are UNVERIFIED.",
      raw_source="raw_unscaled_copy_80a0d870.json", descriptor=0, extra_refs=[DESCRIPTOR_REF]),
    R("0x000d0138", "0x80a0d914", "ScreenBlitter::UnscaledAdd", "ScreenBlitter_UnscaledAdd", "blitter-unscaled",
      ["descriptor slot 1 target 0x80a0d914; pixelHigh is ORed with a 32-bit target before palette lookup and AddRgb565 at 0x80ae1f98", "helper independently saturates blue/green/red to 0x1f/0x7e0/f800 and stores the result with sh at 0x80ae200c", "prepared source rectangle and row strides match the unscaled loop family"],
      "Matches descriptor 1 addition and upper-16-bit preservation. Nonpositive prepared counts and malformed memory are UNVERIFIED.",
      descriptor=1, extra_refs=[DESCRIPTOR_REF, ARITHMETIC_REF]),
    R("0x000d0314", "0x80a0da10", "ScreenBlitter::UnscaledSubtract", "ScreenBlitter_UnscaledSubtract", "blitter-unscaled",
      ["descriptor slot 2 target 0x80a0da10; pixelHigh OR precedes palette lookup and SubtractRgb565 at 0x80ae2010", "helper retains each destination-source channel only for an in-range nonnegative result and otherwise zeroes it", "the RGB565 result is a halfword store in the helper return delay slot at 0x80ae208c"],
      "Matches descriptor 2 subtraction and upper-16-bit preservation. Nonpositive prepared counts and malformed memory are UNVERIFIED.",
      descriptor=2, extra_refs=[DESCRIPTOR_REF, ARITHMETIC_REF]),
    R("0x000d04f0", "0x80a0db0c", "ScreenBlitter::UnscaledBlend75Dst25Src", "ScreenBlitter_UnscaledBlend75Dst25Src", "blitter-unscaled",
      ["descriptor slot 3 target 0x80a0db0c; inlined formula is ((dst&0xf7de)>>1)+((dst&0xe79c)>>2)+((src&0xe79c)>>2)", "RGB565 result uses sh in the inner-branch delay slot at 0x80a0dbac after the 32-bit pixelHigh OR", "source palette lookup and target/primary row strides match the unscaled family"],
      "Matches descriptor 3 masked 75% destination +25% source arithmetic without a saturation stage. Raw 216-byte body; instruction-comment candidate with no standalone absence claim. Nonpositive prepared counts and malformed memory are UNVERIFIED.",
      raw_source="raw_unscaled_blend75_80a0db0c.json", descriptor=3, extra_refs=[DESCRIPTOR_REF]),
    R("0x000d06cc", "0x80a0dbe4", "ScreenBlitter::UnscaledBlend50", "ScreenBlitter_UnscaledBlend50", "blitter-unscaled",
      ["descriptor slot 4 target 0x80a0dbe4; inlined formula is ((dst&0xf7de)>>1)+((src&0xf7de)>>1)", "RGB565 result uses sh in the inner-branch delay slot at 0x80a0dc78 after the 32-bit pixelHigh OR", "source palette lookup and target/primary row strides match the unscaled family"],
      "Matches descriptor 4 masked 50/50 arithmetic without a saturation stage. Raw 204-byte body; instruction-comment candidate with no standalone absence claim. Nonpositive prepared counts and malformed memory are UNVERIFIED.",
      raw_source="raw_unscaled_blend50_80a0dbe4.json", descriptor=4, extra_refs=[DESCRIPTOR_REF]),
    R("0x000d08a8", "0x80a0dcb0", "ScreenBlitter::UnscaledBlend25Dst75Src", "ScreenBlitter_UnscaledBlend25Dst75Src", "blitter-unscaled",
      ["descriptor slot 5 target 0x80a0dcb0; inlined formula is ((dst&0xe79c)>>2)+((src&0xf7de)>>1)+((src&0xe79c)>>2)", "RGB565 result uses sh in the inner-branch delay slot at 0x80a0dd50 after the 32-bit pixelHigh OR", "source palette lookup and target/primary row strides match the unscaled family"],
      "Matches descriptor 5 masked 25% destination +75% source arithmetic without a saturation stage. Raw 216-byte body; instruction-comment candidate with no standalone absence claim. Nonpositive prepared counts and malformed memory are UNVERIFIED.",
      raw_source="raw_unscaled_blend25_80a0dcb0.json", descriptor=5, extra_refs=[DESCRIPTOR_REF]),
    R("0x000d32c8", "0x80a0f0bc", "ScreenBlitter::UnscaledSecondary", "ScreenBlitter_UnscaledSecondary", "blitter-secondary",
      ["descriptor slot 24 target 0x80a0f0bc; palette lookup at 0x80a0f0f8..0x80a0f110 precedes secondary alpha load at 0x80a0f11c", "alpha<=1 branches past pixelHigh/blending; alpha>1 performs the 32-bit OR at 0x80a0f144 before inline alpha handling", "target advances width*4 and both source streams advance texture width at 0x80a0f1f0..0x80a0f224"],
      "Matches descriptor 24 with no transparent-key test; palette lookup still occurs for alpha 0/1 and alpha>1 gates pixelHigh/blending. Nonpositive prepared counts and malformed memory are UNVERIFIED.",
      descriptor=24, extra_refs=[DESCRIPTOR_REF, ".agent_work/a320/blitter/blend_secondary_unscaled_window.json"]),
    R("0x000d3500", "0x80a0f230", "ScreenBlitter::ScaledSecondary", "ScreenBlitter_ScaledSecondary", "blitter-secondary",
      ["descriptor slot 25 target 0x80a0f230; fixedX>>16 at 0x80a0f274 is compared with transparent byte +0x19 at 0x80a0f278..0x80a0f27c before sampled-index load at 0x80a0f290 and palette load at 0x80a0f2a0", "a passing key comparison performs pixelHigh OR before the alpha load/test, including alpha 0/1", "fixedX adds scaleX +0x4c; each row adds scaleY +0x50 to fixedY and rebuilds primary/secondary from sourceLeft+sourceY*sourceWidth"],
      "Matches descriptor 25 nearest sampling and the native fixed-X key bug. Malformed coordinates/memory and nonpositive destination dimensions are UNVERIFIED.",
      descriptor=25, extra_refs=[DESCRIPTOR_REF, ".agent_work/a320/blitter/scaled_secondary_key_window.json", ".agent_work/a320/blitter/blend_secondary_scaled_window.json"]),
    R("0x000c80bc", "0x80a0f2d4", "ScreenBlitter::BlendSecondaryAlpha", "ScreenBlitter_BlendSecondaryAlpha_Inlined", "blitter-secondary",
      ["inline helper in ScaledSecondary starts with unsigned alpha<2 test at 0x80a0f2d4; alpha>=31 copies with sh at 0x80a0f2ec", "alpha 2..30 computes oldColor*32+(newColor-oldColor)*alpha with 32-bit mul/add wrapping at 0x80a0f338..0x80a0f344 and packs a halfword at 0x80a0f368", "independent unscaled expansion repeats the alpha>=31 and interpolation operations at 0x80a0f150..0x80a0f1e0 after its outer alpha>1 gate"],
      "Matches alpha 0/1 unchanged, alpha>=31 halfword copy and alpha 2..30 packed interpolation; the helper does not set pixelHigh. Comment-only inline candidate within 0x80a0f230, with independent unscaled corroboration and no standalone absence claim. Malformed memory is UNVERIFIED.",
      function_addr="0x80a0f230", inline=True,
      extra_refs=[".agent_work/a320/blitter/blend_secondary_unscaled_window.json", ".agent_work/a320/blitter/blend_secondary_scaled_window.json"]),
]

assert len(ROWS) == 13


def read_jsonl(path):
    return [json.loads(line) for line in path.read_text().splitlines() if line.strip()]


def write_json(path, data):
    path.parent.mkdir(parents=True, exist_ok=True)
    path.write_text(json.dumps(data, indent=2, ensure_ascii=False) + "\n")


def load_function(primary, address):
    function = primary["functions"][address]
    assert "error" not in function, (address, function)
    return function


def normalized_instructions(instruction):
    if "instruction" in instruction:
        return instruction["instruction"]
    return (instruction["mnemonic"] + " " + instruction.get("operands", "")).strip()


def main():
    OUT.mkdir(parents=True, exist_ok=True)
    arm_rows = read_jsonl(ARM_CLAIMS)
    manifest = read_jsonl(MANIFEST)
    assert len(arm_rows) == len(manifest) == len(ROWS)
    assert [r["arm_addr"] for r in arm_rows] == [r["arm_addr"] for r in ROWS]
    assert [r["arm_addr"] for r in manifest] == [r["arm_addr"] for r in ROWS]
    primary = json.loads((CACHE / "functions_primary.json").read_text())
    raw_descriptor = json.loads((CACHE / "descriptor_table_80aeb230.json").read_text())
    arm_descriptor = json.loads((ROOT / ".agent_work/arm/presentation/descriptor_table_0x0015b9d8.json").read_text())
    descriptor_bytes = bytes(raw_descriptor["data"])
    assert len(descriptor_bytes) == 208
    descriptors = []
    for slot in range(26):
        target, auxiliary = struct.unpack_from("<II", descriptor_bytes, slot * 8)
        arm_entry = arm_descriptor["descriptors"][slot]
        assert auxiliary == 0
        descriptors.append({
            "descriptor": slot, "table_offset": f"0x{slot * 8:02x}",
            "target": f"0x{target:08x}", "auxiliary": "0x00000000",
            "arm_target": arm_entry["target"], "target_name": arm_entry["target_name"],
        })
    expected_targets = {0: 0x80a0d870, 1: 0x80a0d914, 2: 0x80a0da10, 3: 0x80a0db0c, 4: 0x80a0dbe4, 5: 0x80a0dcb0, 24: 0x80a0f0bc, 25: 0x80a0f230}
    for slot, target in expected_targets.items():
        assert int(descriptors[slot]["target"], 16) == target
    decoded = {
        "program": "7days_a320.bin", "table_address": "0x80aeb230", "descriptor_count": 26,
        "words_per_descriptor": 2, "byte_length": 208,
        "sha256": hashlib.sha256(descriptor_bytes).hexdigest(),
        "source_cache": ".agent_work/a320/blitter/descriptor_table_80aeb230.json",
        "arm_source_cache": ".agent_work/arm/presentation/descriptor_table_0x0015b9d8.json",
        "all_auxiliary_words_zero": True, "scoped_descriptor_slots": [0, 1, 2, 3, 4, 5, 24, 25],
        "descriptors": descriptors,
    }
    write_json(CACHE / "descriptor_table_decoded.json", decoded)

    def instructions(address):
        if address == "0x80a0d1d0":
            return json.loads((CACHE / "disasm_80a0d1d0.json").read_text())["instructions"]
        return [dict(address=i["address"], instruction=normalized_instructions(i)) for i in load_function(primary, address)["disassembly"]]

    def window(name, address, start, end, segments=None):
        if segments is None:
            selected = [i for i in instructions(address) if start <= int(i["address"], 16) < end]
            data = {"source_function": address, "start": f"0x{start:08x}", "end_exclusive": f"0x{end:08x}", "instructions": selected}
        else:
            data = {"source_function": address, "segments": []}
            for segment_start, segment_end in segments:
                data["segments"].append({
                    "start": f"0x{segment_start:08x}", "end_exclusive": f"0x{segment_end:08x}",
                    "instructions": [i for i in instructions(address) if segment_start <= int(i["address"], 16) < segment_end],
                })
        write_json(CACHE / name, data)

    window("blit_unscaled_dispatch_window.json", "0x80a0cff8", 0x80a0d170, 0x80a0d1c0)
    window("blit_scaled_scale_windows.json", "0x80a0d1d0", 0, 0, [(0x80a0d25c, 0x80a0d2b8), (0x80a0d2d4, 0x80a0d330)])
    window("blit_scaled_clipping_window.json", "0x80a0d1d0", 0x80a0d330, 0x80a0d608)
    window("blit_scaled_dispatch_window.json", "0x80a0d1d0", 0x80a0d688, 0x80a0d6d8)
    window("clear_loop.json", "0x80a0cf98", 0x80a0cfb8, 0x80a0cff8)
    window("scaled_secondary_key_window.json", "0x80a0f230", 0x80a0f274, 0x80a0f2a8)
    window("blend_secondary_unscaled_window.json", "0x80a0f0bc", 0x80a0f11c, 0x80a0f1e8)
    window("blend_secondary_scaled_window.json", "0x80a0f230", 0x80a0f2c8, 0x80a0f370)

    field_layout = {
        "source": "MIPS loads/stores in functions_primary.json and raw descriptor bodies",
        "object_fields": {
            "0x00": "target width", "0x04": "target height", "0x08": "target pixels",
            "0x10": "primary texture", "0x14": "secondary texture", "0x18": "transparent-enabled byte",
            "0x19": "transparent key byte", "0x1c": "mode", "0x20": "target cursor",
            "0x24": "secondary cursor", "0x28": "primary cursor", "0x2c": "sourceLeft",
            "0x30": "sourceTop", "0x34": "sourceRight", "0x38": "sourceBottom",
            "0x3c": "destinationLeft", "0x40": "destinationTop", "0x44": "destinationRight",
            "0x48": "destinationBottom", "0x4c": "scaleX", "0x50": "scaleY",
            "0x58": "pixelHigh", "0x5c": "descriptor array base (8-byte entries)",
            "0x11c/0x120": "descriptor 24 target/auxiliary", "0x124/0x128": "descriptor 25 target/auxiliary",
            "0x12c": "active target", "0x130": "active auxiliary",
        },
        "texture_fields": {"0x28": "width", "0x2c": "height", "0x4c": "pixels", "0x54": "palette"},
        "notes": "Offsets are independently derived from MIPS accesses; ARM padding and layouts were not imported.",
    }
    write_json(CACHE / "field_layout.json", field_layout)

    output = []
    cache_index = []
    for index, (row, arm_row, manifest_row) in enumerate(zip(ROWS, arm_rows, manifest), 1):
        ident = f"A2-B-{index:03d}"
        disasm_path = CACHE / f"{ident}_disasm.json"
        function_path = None
        if row["raw_source"]:
            shutil.copyfile(CACHE / row["raw_source"], disasm_path)
        else:
            function = load_function(primary, row["function_addr"])
            if row["full_disasm"]:
                full = json.loads((CACHE / row["full_disasm"]).read_text())
                instruction_data = full["instructions"]
            else:
                instruction_data = [dict(address=i["address"], instruction=normalized_instructions(i)) for i in function["disassembly"]]
            disasm_data = {
                "program": "7days_a320.bin", "instructions": instruction_data,
                "count": len(instruction_data),
                "resolved_function": {"name": function["name"], "address": function["address"]},
            }
            if row["inline"]:
                disasm_data["inline_site"] = {"address": row["mips_addr"], "comment_only": True}
            write_json(disasm_path, disasm_data)
            bundled_function = copy.deepcopy(function)
            bundled_function["disassembly"] = instruction_data
            bundled_function.pop("truncation", None)
            function_path = CACHE / f"{ident}_function.json"
            write_json(function_path, {
                "source_cache": PRIMARY_REF, "requested_address": row["mips_addr"],
                "containing_function": row["function_addr"], "inline_site": row["inline"],
                "function": bundled_function,
            })
        evidence = list(arm_row["evidence_refs"])
        evidence.append(str(disasm_path.relative_to(ROOT)))
        if function_path:
            evidence.append(str(function_path.relative_to(ROOT)))
        evidence.extend(row["extra_refs"])
        evidence.append(".agent_work/a320/blitter/field_layout.json")
        evidence = list(dict.fromkeys(evidence))
        item = {
            "id": ident, "arm_addr": row["arm_addr"], "mips_addr": row["mips_addr"],
            "class_method": row["class_method"], "proposed_name": row["proposed_name"],
            "subsystem": row["subsystem"], "match": {"confidence": "CONFIRMED", "anchors": row["anchors"]},
            "class": row["class"], "direction": row["direction"], "evidence_refs": evidence,
            "portable_impact": row["portable_impact"], "actions_applied": [], "status": "proposed",
            "owner": "A2", "notes": f"source={manifest_row['id']}/{arm_row['id']}; descriptor_slot={row['descriptor'] if row['descriptor'] is not None else 'n/a'}. {row['notes']}",
        }
        output.append(item)
        cache_index.append({
            "id": ident, "source_xbb": manifest_row["id"], "arm_addr": row["arm_addr"],
            "mips_addr": row["mips_addr"], "disassembly": str(disasm_path.relative_to(ROOT)),
            "function": str(function_path.relative_to(ROOT)) if function_path else None,
            "raw_instruction_site": bool(row["raw_source"]), "inline_site": row["inline"],
            "descriptor_slot": row["descriptor"],
        })

    (OUT / "mips_blitter_matches.jsonl").write_text("".join(json.dumps(row, separators=(",", ":"), ensure_ascii=False) + "\n" for row in output))
    write_json(CACHE / "target_cache_index.json", cache_index)
    classes = Counter(row["class"] for row in output)
    confidence = Counter(row["match"]["confidence"] for row in output)
    lines = [
        "# A2 B06 blitter follow-up mapping", "",
        "Program: `/7days_a320.bin` (`MIPS:LE:32:default`, little-endian). Read-only analysis; every row has `owner=A2`, `status=proposed`, and `actions_applied=[]`. ARM sources are A1-B-001..013, now XBB-523..535. The earlier B06 core 50 and A4 LCD/platform mappings are outside this package.", "",
        f"- Coverage: {len(output)}/13 bodies; setup/dispatch/clear=4, unscaled arithmetic=6, secondary loops=2, secondary-alpha helper=1.",
        f"- Confidence: CONFIRMED={confidence['CONFIRMED']}, PROBABLE=0, SPECULATIVE=0.",
        f"- Classes: SAME={classes['SAME']}, REWRITE={classes['REWRITE']}, DELTA=0, UNRESOLVED=0.",
        "- Raw instruction-comment bodies: 4 (descriptor slots 0, 3, 4, 5). Inline comment-only helper: 1 (BlendSecondaryAlpha). No native functions were created.", "",
        "## Required semantic checks", "",
        "- **Clear:** for positive `width*height`, `0x80a0cf98` forms the last-pixel pointer and uses full-word stores from index `count-1` through index 1. Pixel 0 is unchanged. Zero/negative counts and malformed memory remain UNVERIFIED.",
        "- **SelectMode:** `0x80ae1efc` normalizes transparency, selects `mode+6*transparent` with a 12-slot scaled bias, or secondary slots 24/25. Every branch writes active target `+0x12c` and auxiliary `+0x130`.",
        "- **ScaledSecondary:** `0x80a0f274..0x80a0f27c` compares `fixedX>>16` with key byte `+0x19`; sampled index load `0x80a0f290` and palette load `0x80a0f2a0` occur afterward. The compared value is the fixed-X offset, preserving the native key bug.",
        "- **BlitScaled:** `0x80a0d1d0` retains right/left/bottom/top clipping and source adjustment, but computes scale ratios with soft-float conversion/division/truncation. This arithmetic difference is the sole REWRITE. Constants at `0x80aeaac0` decode as float32 `2^-16` and `2^16`.",
        "- **Store widths:** Clear and UnscaledCopy use 32-bit stores. Add/Subtract/blend 75/50/25 and secondary-alpha RGB565 results use 16-bit stores; pixelHigh updates use 32-bit OR/store operations before those halfword writes.", "",
        "## Coverage and unresolved next steps", "",
        "All 13 mappings are CONFIRMED and no mapping row is UNRESOLVED, so no identity-mapping next step remains. Zero/negative dimensions or counts, zero scale divisors, overflowed coordinates, malformed rectangles, invalid pointers, and out-of-range sampling remain UNVERIFIED. Any future claim for those outcomes requires explicit target-native or runtime evidence; this package does not infer them.", "",
        "## MIPS field layout", "",
        "MIPS accesses independently establish target width/height/pixels at `+0x00/+0x04/+0x08`, textures at `+0x10/+0x14`, cursors at `+0x20/+0x24/+0x28`, source rectangle `+0x2c..+0x38`, destination rectangle `+0x3c..+0x48`, scales `+0x4c/+0x50`, pixelHigh `+0x58`, descriptors from `+0x5c`, and active target/auxiliary `+0x12c/+0x130`. Texture width/height/pixels/palette are `+0x28/+0x2c/+0x4c/+0x54`. See `field_layout.json`.", "",
        "## Complete MIPS descriptor table", "",
        f"Address `0x80aeb230`; 26 two-word descriptors; 208 bytes; SHA-256 `{decoded['sha256']}`. Every auxiliary word is zero. Raw cache: `descriptor_table_80aeb230.json`; decoded comparison: `descriptor_table_decoded.json`.", "",
        "| Slot | Offset | MIPS target | Auxiliary | Role |",
        "|---:|---:|---:|---:|---|",
    ]
    for entry in descriptors:
        lines.append(f"| {entry['descriptor']} | `{entry['table_offset']}` | `{entry['target']}` | `0x00000000` | {entry['target_name']} |")
    lines.extend(["", "## Targets", "", "| ID | Source | ARM | MIPS | Method | Confidence | Class |", "|---|---|---:|---:|---|---|---|"])
    for row, cache_row in zip(output, cache_index):
        lines.append(f"| {row['id']} | {cache_row['source_xbb']} | `{row['arm_addr']}` | `{row['mips_addr']}` | {row['class_method']} | {row['match']['confidence']} | {row['class']} |")
    lines.extend([
        "", "## MIPS review checklist", "",
        "All 12 mandatory pitfalls were applied: branch/jump delay slots (including result stores) were assigned to their sites; Ghidra lifting was checked against instructions; no PC-anchor/bal phantom body was introduced; signed immediates and LUI compensation were normalized; no unaligned pair was used for layout inference; mult/madd/mflo, three-operand mul and signedness were checked; slt/sltu conditions and branch polarity were used instead of ARM flags; `$zero` and pseudo-ops were normalized; ordinary MIPS32 little-endian/no-FPU decoding was confirmed and soft-float helpers remained runtime evidence with a real arithmetic REWRITE at the wrapper; expected callers, descriptors, inline expansions and raw bodies were checked without ONLY claims; save/frame patterns were not treated as deltas; and table/instruction bytes were decoded little-endian. Field offsets come from MIPS loads/stores.", "",
        "Per-target caches are indexed by `.agent_work/a320/blitter/target_cache_index.json`. No `blitter_conflicts.jsonl` was needed.", "",
    ])
    (OUT / "mips_blitter_matches.md").write_text("\n".join(lines))
    print(json.dumps({"targets": len(output), "classes": classes, "confidence": confidence, "raw_sites": 4, "inline_sites": 1}, default=dict, indent=2))


if __name__ == "__main__":
    main()
