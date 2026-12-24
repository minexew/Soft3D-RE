#!/usr/bin/env python3
import json
from collections import Counter
from pathlib import Path

ROOT = Path(__file__).resolve().parent
OUT = ROOT.parent.parent / "outbox" / "A1"
ADDRESSES = [
    "000f4ecc", "000f50a0", "000f6838", "000f3f40", "00112fe0",
    "000f5460", "00113950", "0006ebc0", "00071ae4", "00088594",
    "001137d4",
]
INFO = {
    "000f4ecc": (
        "DialogManager::LoadStrSdtResource", "str.sdt-loader",
        "Selects the entry, seeks end/tells size, allocates the full input, seeks start, reads it, calls ParseStrSdtTable, and frees the buffer. The native signature is undefined/void: selection/tell/allocation failures only log; tell/allocation failure still reaches seek/read/parse rather than returning a status.",
        "S3dFilePak_Select/Seek/Tell/Read order at 0x000f4eec..0x000f4f9c and void return",
    ),
    "000f50a0": (
        "DialogManager::ParseStrSdtTable", "str.sdt-parser",
        "Reads LE32 textureCount at input+0 and starts records at input+8, skipping the reserved word at +4. Each 24-byte record has u16be length and 22-byte text area; cursor advances 0x18. It converts/copies/interns textures, then reads LE32 soundCount and converts sound records into a newly allocated table of 0x80-byte wide-name slots at this+0x2c. No input-length/status/trailing-byte checks exist.",
        "input+8 initial cursor, u16be assembly, 0x18 stride, soundCount load, soundCount<<7 allocation and this+0x2c store",
    ),
    "000f6838": (
        "DialogManager::InternTextureName", "str.sdt-consumer",
        "Scans existing names backward and returns the last duplicate index. Otherwise allocates/zeroes 0x44 bytes, copies the name at +4, loads type-3 TextureRes at cache level 1 using ui or uien according to this+0x40==2, and pushes the record only when the resource is non-null. Names longer than 30 UTF-16 units or a failed load return 0.",
        "backward wcscmp loop, length #0x1e check, ResManager_GetResource(3,1) and directory branches",
    ),
    "000f3f40": (
        "DialogManager::DialogManager", "str.sdt-consumer",
        "Constructs the dialog manager and name vector but does not initialize the sound-name pointer at +0x2c; that pointer is populated later by ParseStrSdtTable.",
        "constructor field stores with no +0x2c write and ParseStrSdtTable's later store",
    ),
    "00112fe0": (
        "AudioManager::AudioManager", "sound-names",
        "Initializes the AudioManager sound-name table pointer at +0x00 to null and initializes volumes/player/scheduling. GameEngine_Init later installs the GameState table through AudioManager_SetSoundNameTable.",
        "STR zero at manager+0 at 0x00112ffc and later GameEngine setter call",
    ),
    "000f5460": (
        "AudioManager::PlaySoundByIndex (DialogManager table)", "sound-names",
        "Computes nameAddress = *(param_1+0x2c) + index*0x80 and calls AudioManager_PlaySoundByName(*(param_1+0x28), nameAddress, looping). This is a direct consumer for the str.sdt sound table, including slots 0..2 in the reference, but it has zero native callers and a void return.",
        "LSL #7 index scaling, LDR +0x2c, LDR +0x28, direct call 0x00113950, xref_count=0",
    ),
    "00113950": (
        "AudioManager::PlaySoundByName", "sound-names",
        "When effects volume is nonzero, loads type-0 AudioData at cache level 3 through ResManager_GetResource with directory .\\audio\\, then plays PCM in the first free voice 1..15 and returns that voice. Returns -1 when muted, missing, or no free voice.",
        "type 0/cache 3 resource call, .\\audio\\ directory, voice loop and -1 exits",
    ),
    "0006ebc0": (
        "GameEngine::Init", "startup",
        "Loads .\\uien\\str.sdt when language==2 and .\\ui\\str.sdt otherwise, then initializes the separate GameState sound-name list and sets that list on AudioManager. This separates str.sdt's DialogManager+0x2c names from the ordinary indexed UI sounds. Normal return is 0; the common message-file open failure returns 3.",
        "language branch at 0x0006ec6c, LoadStrSdtResource calls, InitializeSoundResourceNames then AudioManager_SetSoundNameTable",
    ),
    "00071ae4": (
        "AudioManager::SetSoundNameTable", "sound-names",
        "Stores the supplied base pointer at manager+0. GameEngine passes GameEngine+0x82a8, one 0x80-byte slot before the first initialized name at +0x8328.",
        "single STR names,[manager,#0] and caller's GameEngine+0x82a8 computation",
    ),
    "00088594": (
        "GameEngine::InitializeSoundResourceNames", "sound-names",
        "Initializes the separate GameState sound table, starting ui_select at GameEngine+0x8328 and ui_selectitem/ui_confirm/ui_cancel/ui_item/ui_false/ui_paper/t_lock_open at successive 0x80-byte slots. These are ordinary UI sounds 1..8, not the three str.sdt sound records.",
        "direct CopyWideString addresses +0x8328..+0x86a8 in 0x80 increments",
    ),
    "001137d4": (
        "AudioManager::PlaySoundByIndex (GameState table)", "sound-names",
        "Passes the wide name at manager's table base plus nameIndex*0x80 to AudioManager_PlaySoundByName. The table base includes reserved empty slot 0; the first initialized ordinary UI sound is at index 1.",
        "nameIndex LSL #7, table-base load and direct call to PlaySoundByName",
    ),
}


def summary(address):
    for record in json.loads((ROOT / "collection_summary.json").read_text()):
        if record["address"] == address:
            return record
    raise KeyError(address)


def make_record(address, number):
    class_method, subsystem, behavior, anchor = INFO[address]
    native = summary(address)
    refs = [f".agent_work/arm/sdt/{address}.c", f".agent_work/arm/sdt/{address}.asm"]
    if address in ("000f4ecc", "000f50a0", "000f5460", "0006ebc0"):
        refs.append(".agent_work/arm/sdt/symbian_ui_str_analysis.json")
    notes = f"native_signature={native['signature']}; body_end=0x{native['body_end']}; {behavior} Anchor: {anchor}."
    return {
        "id": f"A1-SDT-{number:03d}",
        "arm_addr": f"0x{address}",
        "mips_addr": None,
        "class_method": class_method,
        "proposed_name": native["name"],
        "subsystem": subsystem,
        "match": {"confidence": "CONFIRMED", "anchors": [anchor, f"resolved call neighborhood ({len(native['callers'])} callers/{len(native['callees'])} callees)"]},
        "class": "UNRESOLVED",
        "direction": "n/a",
        "evidence_refs": refs,
        "portable_impact": "version-delta",
        "actions_applied": [],
        "status": "arm-curated",
        "owner": "A1",
        "notes": notes,
        "_signature": native["signature"],
        "_behavior": behavior,
    }


def main():
    records = [make_record(address, index) for index, address in enumerate(ADDRESSES, 1)]
    (OUT / "arm_sdt_claims.jsonl").write_text("".join(json.dumps({k: v for k, v in record.items() if not k.startswith("_")}, separators=(",", ":")) + "\n" for record in records), encoding="utf-8")
    lines = ["address\tname\tsignature\tkind/anchors\tcache_path"]
    for record in records:
        address = record["arm_addr"][2:]
        lines.append("\t".join([record["arm_addr"], record["proposed_name"], record["_signature"], "; ".join(record["match"]["anchors"]), f".agent_work/arm/sdt/{address}.c;.agent_work/arm/sdt/{address}.asm"]))
    (OUT / "arm_sdt_index.tsv").write_text("\n".join(lines) + "\n", encoding="utf-8")
    md = [
        "# A1 targeted ARM str.sdt claim package",
        "",
        f"Scope: {len(records)} ARM bodies for the str.sdt parser and the minimum sound-name initialization/consumer chain. Native edits=0. All addresses are corrected native offsets in `/7days.bin` (`out.bin`), ARM:LE:32:v5t LE. All claims are CONFIRMED for their stated ARM semantics.",
        "",
        "## Parser and intern claims",
        "",
    ]
    for record in records[:4]:
        md.append(f"- **{record['id']} · {record['arm_addr']} — {record['class_method']}**  ")
        md.append(f"  Existing `{record['proposed_name']}`; native `{record['_signature']}`.  ")
        md.append(f"  {record['_behavior']}  ")
        md.append(f"  Anchors: {'; '.join(record['match']['anchors'])}. Evidence: `{record['evidence_refs'][0]}`, `{record['evidence_refs'][1]}`.")
        md.append("")
    md.extend([
        "### Exact native grammar",
        "",
        "| Element | ARM behavior |",
        "|---|---|",
        "| Texture count | LE32 at `input+0x00` |",
        "| Reserved word | Skipped by starting at `input+0x08`; no consumer in this chain |",
        "| Texture/sound records | 24 bytes: u16be length + 22-byte text area |",
        "| Name conversion | `length*2+2` allocation, ASCII copy, NUL at `input_00[length]`, ConvertAsciiToWide, NUL at `wide[length]` |",
        "| Texture handling | Convert all, intern all, free temporary names/table |",
        "| Sound count | LE32 read from the cursor after all texture records, then cursor+4 |",
        "| Sound table | `AllocateMemory(soundCount<<7)` at `this+0x2c`; each wide name copied at `index*0x80` |",
        "| End/status handling | Void parser/loader; no input bounds, status, count, or trailing-byte validation |",
        "",
        "## Sound-name initialization and use",
        "",
    ])
    for record in records[4:]:
        md.append(f"- **{record['id']} · {record['arm_addr']} — {record['class_method']}**  ")
        md.append(f"  Existing `{record['proposed_name']}`; native `{record['_signature']}`.  ")
        md.append(f"  {record['_behavior']}  ")
        md.append(f"  Anchors: {'; '.join(record['match']['anchors'])}. Evidence: `{record['evidence_refs'][0]}`, `{record['evidence_refs'][1]}`.")
        md.append("")
    md.extend([
        "## Resource facts versus direct semantics",
        "",
        "Direct `Reversed_Game/src/resources/res.spk` inspection (`symbian_ui_str_analysis.json`, payload also cached as `symbian_ui_str.bin`) confirms 3,348 bytes: 136 texture records, reserved=5, sound count 3, and names `aaa`, `sound`, `5stday`, with zero trailing bytes. These are content facts, not extra native xrefs. The strings did not appear in the binary's defined-string search.",
        "",
        "The direct code semantics show that those three names are converted into slots 0, 1, and 2 of DialogManager's `+0x2c` table. The wrapper at `0x000f5460` can consume them by those indices, but has no callers, so this package does not claim any actual playback. GameEngine's separate GameState table supplies ordinary UI sounds 1..8 and must not be confused with the three str.sdt names.",
        "",
        "## DOC-WRONG candidates",
        "",
        "No contradiction was found in the current str.sdt section. In particular, it correctly identifies the reserved word as ignored and distinguishes str.sdt names from the ordinary UI sound table. A possible documentation **omission** for A0 is the concrete DialogManager `+0x2c` table and the uncalled indexed wrapper at `0x000f5460`; this is not marked DOC-WRONG.",
        "",
        "## Targeted A2/A3 pairing requests",
        "",
        "1. Compare parser record starts: ARM begins at input+8 after a skipped reserved word, while A320 resource bytes begin the first record at offset 4. Compare count width, reserved handling, 24-byte stride, big-endian length, conversion/interning order, and the absence of status/trailing checks at instruction level.",
        "2. For sound semantics, compare ARM's DialogManager `+0x2c` allocation/store and indexed `0x80` wrapper against native A320 initialization and consumers before claiming `soundCount=0` or ARM-ONLY/MIPS-ONLY behavior. Check inlined initialization and alternate tables first.",
        "3. Keep GameState's ordinary UI sound-name table separate from str.sdt's three names during pairing. `AudioManager_SetSoundNameTable` and `0x001137d4` are anchors for that separate path.",
        "4. Use `DialogManager_InternTextureName`'s backward duplicate search, type-3/cache-1 load, and ui/uien language directory to compare language/resource handling without treating resource-content differences as parser-code deltas. Direction remains unknown.",
        "5. The portable startup error return 6 must not be projected onto the void ARM loader/parser. The A320 payload incompatibility is established by A5, but A320 native parser and sound initialization still require independent evidence.",
        "",
        "Native edits=0. No state.sdt or broader game-UI analysis is included.",
        "",
    ])
    (OUT / "arm_sdt_claims.md").write_text("\n".join(md), encoding="utf-8")
    print(f"wrote {len(records)} SDT claims")


if __name__ == "__main__":
    main()
