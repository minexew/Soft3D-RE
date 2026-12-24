#!/usr/bin/env python3
import json
import re
from collections import Counter
from pathlib import Path

ROOT = Path(__file__).resolve().parents[3]
WORK = ROOT / ".agent_work/a320/sdt"
OUT = ROOT / ".agent_work/outbox/A2"
MANIFEST = OUT / "arm_sdt_unpaired_manifest.jsonl"

SPECS = {
    "XBB-352": {
        "mips_addr": "0x80a634c0", "proposed_name": "LoadStrSdtResource", "class": "REWRITE",
        "confidence": "CONFIRMED",
        "anchors": [
            "Select/SeekEnd/Tell/Allocate/SeekStart/Read sequence at 0x80a634f4..0x80a6358c matches the ARM loader",
            "Compact texture parsing and interning are folded into the same void body at 0x80a63590..0x80a6366c",
        ],
        "refs": ["disasm_80a634c0.json", "core_candidates.json", "../round2/native/open_archive_callsite.json"],
        "notes": "The A320 loader continues after logged selection/tell/allocation failures and returns void, matching ARM control flow. Its parser is inlined and uses the compact narrow-texture form; no separate ParseStrSdtTable call or sound trailer is present.",
    },
    "XBB-353": {
        "mips_addr": "0x80a63590", "proposed_name": "ParseStrSdtTable_Inlined", "class": "REWRITE",
        "confidence": "CONFIRMED",
        "anchors": [
            "LE32 count at 0x80a63590 and cursor input+4 at 0x80a63598 replace ARM input+8/reserved handling",
            "u16be assembly at 0x80a635c4..0x80a635d0 and total 0x18 stride through delay-slot addiu at 0x80a6362c match the record format",
            "After the texture loop, 0x80a63630..0x80a636a8 interns and returns without a soundCount read or +0x2c table store",
        ],
        "refs": ["disasm_80a634c0.json", "disasm_80a636ac.json", "core_candidates.json", "state_and_direct_name_consumers.json"],
        "notes": "Inline-only correspondence at 0x80a63590 within 0x80a634c0; do not rename the containing loader as the standalone parser. The standalone-file body 0x80a636ac repeats the same compact grammar. Both parsers are void and lack input-length/status/trailing checks.",
    },
    "XBB-354": {
        "mips_addr": "0x80a64b9c", "proposed_name": "DialogManager_InternTextureName", "class": "REWRITE",
        "confidence": "CONFIRMED",
        "anchors": [
            "Backward duplicate scan at 0x80a64bd8..0x80a64c00 returns the matching index",
            "New record allocation is 0x24 at 0x80a64c04 with narrow name copy at 0x80a64c34..0x80a64c3c",
            "Type-3/cache-1 load and ui/uien selection occur at 0x80a64c40..0x80a64c7c; the record is pushed without a null-resource guard",
        ],
        "refs": ["disasm_80a64b9c.json", "core_candidates.json"],
        "notes": "The A320 body uses narrow strings and 36-byte records, has no ARM 30-unit length test, and pushes the record after the resource store without testing for a failed load. Directory selection remains type-3/cache-1 and uses this+0x34==2.",
    },
    "XBB-355": {
        "mips_addr": "0x80a62148", "proposed_name": "DialogManager_Ctor", "class": "DELTA",
        "confidence": "CONFIRMED",
        "anchors": [
            "DialogManager vtable 0x80ae3dd0 and name-vector initialization at 0x80a62178..0x80a621a0 match the owning type",
            "Stores at 0x80a621d0..0x80a621e4 copy param_2[0..2] to +0x28/+0x2c/+0x30; +0x2c receives the screen height, not a sound table",
        ],
        "refs": ["disasm_80a62148.json", "constructor_and_audio_candidates.json", "field_2c_search.json"],
        "notes": "The active constructor is 0x80a62148; 0x80a62070 is a duplicate. Unlike ARM, the A320 constructor writes +0x2c from the dimension structure. The startup dimension is 240, so this store cannot be interpreted as sound-table initialization.",
    },
    "XBB-356": {
        "mips_addr": "0x80a4b0dc", "proposed_name": "AudioManager_Ctor", "class": "SAME",
        "confidence": "CONFIRMED",
        "anchors": [
            "sw zero,0(a0) at 0x80a4b0f0 initializes the sound-name table pointer to null as on ARM",
            "Volume/player/scheduling initialization and the active Engine constructor callers match the ARM role",
        ],
        "refs": ["disasm_80a4b0dc.json", "disasm_80a4b000.json", "constructor_and_audio_candidates.json"],
        "notes": "Use the active constructor 0x80a4b0dc called by 0x80a65350/0x80a65728; 0x80a4b000 is the uncalled duplicate. GameEngine later replaces the null table pointer with the separate GameState table.",
    },
    "XBB-357": {
        "mips_addr": None, "proposed_name": "AudioManager_PlaySoundByIndex", "class": "UNRESOLVED",
        "confidence": "SPECULATIVE",
        "anchors": [
            "ARM requires a +0x2c table read, +0x28 AudioManager read, and 0x80 slot scaling",
            "The complete direct-call scan to 0x80a4b694 has no DialogManager +0x2c/+0x28 wrapper; the DialogManager field scan has no +0x2c read",
        ],
        "refs": ["disasm_80a4b5c0.json", "search_play_sound_by_name_calls.json", "field_2c_search.json", "state_and_direct_name_consumers.json", "core_candidates.json"],
        "notes": "No correspondence is assigned to GameState wrapper 0x80a4b5c0 because it consumes a different table and belongs to XBB-362. The SDT parser has no table initialization and no wrapper was found in direct callers, constructor/intern neighborhoods, state-SDT bodies, or inlined field uses. NEXT STEP: A3 should independently inspect undefined/moved bodies and thunk targets for a +0x2c/+0x28 wrapper before any ONLY classification; this package makes no ONLY claim.",
    },
    "XBB-358": {
        "mips_addr": "0x80a4b694", "proposed_name": "AudioManager_PlaySoundByName", "class": "DELTA",
        "confidence": "CONFIRMED",
        "anchors": [
            "Type-0/cache-3 resource load with .\\audio\\ at 0x80a4b6c8..0x80a4b6d4 matches ARM",
            "Voice scan 1..15 and first-free playback at 0x80a4b6e4..0x80a4b734 preserve voice/-1 results",
            "ARM checks manager+0x0c at 0x00113970..0x00113980 before loading; the complete 50-instruction MIPS body has no effects-volume guard",
        ],
        "refs": ["disasm_80a4b694.json", "core_candidates.json", "search_play_sound_by_name_calls.json", "constructor_and_audio_candidates.json"],
        "notes": "The narrow/wide name representation is normalized at the resource interface. The semantic delta is the missing effects-volume-zero early return; missing-resource and no-free-voice results remain -1.",
    },
    "XBB-359": {
        "mips_addr": "0x80a9eed4", "proposed_name": "GameEngine_Init", "class": "DELTA",
        "confidence": "CONFIRMED",
        "anchors": [
            "Language==2 selects uien at 0x80a9ef54..0x80a9ef88, otherwise ui, before calling 0x80a634c0",
            "InitializeSoundResourceNames at 0x80a9efb0 precedes the inlined AudioManager table store at 0x80a9efbc..0x80a9efc0",
            "The body returns zero at 0x80a9f234 and does not propagate the ARM common message-file error status 3",
        ],
        "refs": ["disasm_80a9eed4.json", "../round2/native/open_archive_callsite.json", "core_candidates.json"],
        "notes": "Startup preserves the SDT load, separate sound initialization, and table installation order. Narrow path strings are normalized at the platform interface; the status delta and separate table layout remain explicit.",
    },
    "XBB-360": {
        "mips_addr": "0x80a9efbc", "proposed_name": "AudioManager_SetSoundNameTable_Inlined", "class": "SAME",
        "confidence": "CONFIRMED",
        "anchors": [
            "lw v1,0x88(s2) loads the AudioManager pointer at 0x80a9efb8",
            "addiu v0,s2,0x3d20 followed by sw v0,0(v1) at 0x80a9efbc..0x80a9efc0 performs the ARM manager+0 store",
        ],
        "refs": ["disasm_80a9eed4.json", "core_candidates.json"],
        "notes": "Inline-only setter correspondence within GameEngine_Init. The setter semantics are unchanged; the separately supplied table layout is covered by XBB-361/362.",
    },
    "XBB-361": {
        "mips_addr": "0x80a7d3a0", "proposed_name": "InitializeSoundResourceNames", "class": "REWRITE",
        "confidence": "CONFIRMED",
        "anchors": [
            "Copies e_wind01 at +0x3d60 and ui_select at +0x3da0, then successive 0x40 slots for selectitem/confirm/cancel/item/false/paper",
            "The same body continues through t_lock_open at +0x4020 and the wider game sound set instead of the ARM eight-name UI-only initializer",
        ],
        "refs": ["disasm_80a7d3a0.json", "core_candidates.json"],
        "notes": "The table base installed at +0x3d20 has reserved slot 0. On A320 e_wind01 is slot 1 and ui_select is slot 2, unlike ARM's ui_select at slot 1; slots are 64-byte narrow names and the initialization is substantially expanded.",
    },
    "XBB-362": {
        "mips_addr": "0x80a4b5c0", "proposed_name": "AudioManager_PlaySoundByIndex", "class": "DELTA",
        "confidence": "CONFIRMED",
        "anchors": [
            "lw v0,0(a0) loads the manager table base at 0x80a4b5d0",
            "sll a1,a1,0x6 at 0x80a4b5cc selects a 0x40 narrow slot before the direct call to 0x80a4b694",
        ],
        "refs": ["disasm_80a4b5c0.json", "disasm_80a4b694.json", "core_candidates.json", "search_play_sound_by_name_calls.json"],
        "notes": "The wrapper preserves the GameState table-base-plus-index and by-name call behavior, with 0x40 narrow slots replacing ARM 0x80 wide slots. Fourteen callers match the ordinary UI-sound consumer role.",
    },
}


def load_rows():
    manifest = [json.loads(line) for line in MANIFEST.read_text().splitlines() if line.strip()]
    assert [row["id"] for row in manifest] == [f"XBB-{i}" for i in range(352, 363)]
    rows = []
    for index, base in enumerate(manifest, 1):
        spec = SPECS[base["id"]]
        cls = spec["class"]
        rows.append({
            "id": f"A2-SDT-{index:03d}",
            "arm_addr": base["arm_addr"],
            "mips_addr": spec["mips_addr"],
            "class_method": base["class_method"],
            "proposed_name": spec["proposed_name"],
            "subsystem": base["subsystem"],
            "match": {"confidence": spec["confidence"], "anchors": spec["anchors"]},
            "class": cls,
            "direction": "n/a" if cls == "SAME" else "unknown",
            "evidence_refs": base["evidence_refs"] + [
                ref if ref.startswith(".agent_work/") else ".agent_work/a320/sdt/" + ref
                for ref in spec["refs"]
            ],
            "portable_impact": "version-delta",
            "actions_applied": [],
            "status": "proposed",
            "owner": "A2",
            "notes": f"source={base['id']}; {spec['notes']}",
        })
    return rows


def validate(rows):
    keys = ["id", "arm_addr", "mips_addr", "class_method", "proposed_name", "subsystem", "match",
            "class", "direction", "evidence_refs", "portable_impact", "actions_applied", "status",
            "owner", "notes"]
    assert len(rows) == 11
    assert [r["id"] for r in rows] == [f"A2-SDT-{i:03d}" for i in range(1, 12)]
    assert len({r["arm_addr"] for r in rows}) == 11
    address = re.compile(r"^0x[0-9a-f]{8}$")
    for row in rows:
        assert list(row) == keys
        assert address.match(row["arm_addr"])
        assert row["mips_addr"] is None or address.match(row["mips_addr"])
        assert row["match"]["anchors"] and row["evidence_refs"]
        assert row["owner"] == "A2" and row["status"] == "proposed" and row["actions_applied"] == []
        assert row["portable_impact"] == "version-delta"
        assert row["class"] in {"SAME", "DELTA", "REWRITE", "UNRESOLVED"}
        assert row["direction"] == ("n/a" if row["class"] == "SAME" else "unknown")
        if row["class"] == "UNRESOLVED":
            assert row["match"]["confidence"] == "SPECULATIVE"
            assert "NEXT STEP:" in row["notes"]
        else:
            assert row["match"]["confidence"] in {"CONFIRMED", "PROBABLE"}
            assert row["mips_addr"] is not None
        for ref in row["evidence_refs"]:
            assert (ROOT / ref).is_file(), (row["id"], ref)


def emit(rows):
    validate(rows)
    OUT.mkdir(parents=True, exist_ok=True)
    (OUT / "mips_sdt_matches.jsonl").write_text(
        "".join(json.dumps(row, separators=(",", ":"), ensure_ascii=False) + "\n" for row in rows))
    classes = Counter(row["class"] for row in rows)
    confidence = Counter(row["match"]["confidence"] for row in rows)
    resolved = len(rows) - classes["UNRESOLVED"]
    lines = [
        "# A320 `str.sdt` mapping proposals", "",
        "All 11 rows correspond to XBB-352..362 and carry temporary IDs A2-SDT-001..011. "
        "They are read-only A2 proposals with `owner=A2`, `status=proposed`, and `actions_applied=[]`. "
        "Classes remain triage pending A0/A3; directions are `unknown` except `n/a` for SAME. "
        "No native, ledger, documentation, earlier-proposal, or portable-source edits were made.", "",
        "## Coverage", "",
        f"- **{resolved}/11 resolved correspondences**, **{classes['UNRESOLVED']} unresolved**; all 11 targets triaged.",
        f"- Confidence: {dict(sorted(confidence.items()))}.",
        f"- Classes: {dict(sorted(classes.items()))}.",
        "- Portable impact is `version-delta`; compact parsing or zero sounds were not enabled by this analysis.", "",
        "## Parser comparison", "",
        "| Element | ARM 0x000f50a0 | A320 0x80a634c0 / inline 0x80a63590 |",
        "|---|---|---|",
        "| Texture count | LE32 at input+0 | LE32 at input+0, loaded at 0x80a63590 |",
        "| Reserved word / first record | Reserved word skipped; records at input+8 | No reserved read; records at input+4 at 0x80a63598 |",
        "| Record stride | 0x18 | 0x18: +2 at 0x80a635d4 and +0x16 at 0x80a6362c |",
        "| Name length | u16be | u16be at 0x80a635c4..0x80a635d0 |",
        "| Temporary name storage | `length*2+2`, ASCII-to-wide conversion | `length+1`, narrow copy and NUL termination |",
        "| Texture interning | Convert/intern all | Same loop through 0x80a64b9c |",
        "| Sound trailer | LE32 soundCount and 24-byte records, `soundCount<<7` allocation at +0x2c | No post-texture count read, allocation, or +0x2c store |",
        "| End/status | Void, no bounds/status/trailing checks | Void, no bounds/status/trailing checks |",
        "", "The 3,076-byte A320 payload is 4+128*24 with no reserved/sound trailer, while the Symbian "
        "payload is 3,348 bytes with 136 textures and three sounds. Those content facts support the "
        "compact-layout match but do not supply sound semantics. The standalone-file parser 0x80a636ac "
        "repeats the compact grammar; state-SDT +0x2c accesses are ordinary state fields.", "",
        "## Sound-name findings", "",
        "- The A320 parser does not read a sound count and does not explicitly store `soundCount=0`. "
        "There is no DialogManager sound-table initialization in the loader/parser body.",
        "- DialogManager constructors 0x80a62148 and duplicate 0x80a62070 store the dimension structure "
        "at +0x28/+0x2c/+0x30. The startup +0x2c value is the screen height (240), not a sound pointer.",
        "- AudioManager starts with a null table at 0x80a4b0f0. GameEngine then calls 0x80a7d3a0 and "
        "inlines the setter at 0x80a9efbc..0x80a9efc0, installing GameState+0x3d20 at manager+0.",
        "- GameState names use 0x40 narrow slots: reserved slot 0, e_wind01 at slot 1, ui_select at "
        "slot 2, and the remaining UI/game names. This separate table replaces ordinary indexed UI "
        "sound playback; it does not prove an SDT `soundCount` value.",
        "- The DialogManager-table wrapper in XBB-357 remains unresolved. The complete direct-call "
        "scan to 0x80a4b694 and the DialogManager +0x2c access scan found no such consumer. The "
        "GameState wrapper 0x80a4b5c0 is mapped only to XBB-362.", "",
        "## Row inventory", "",
        "| Temporary ID | Source | ARM | A320 | Class | Confidence |",
        "|---|---|---:|---:|---|---|",
    ]
    for row in rows:
        source = row["notes"].split(";", 1)[0].removeprefix("source=")
        lines.append(f"| {row['id']} | {source} | `{row['arm_addr']}` | `{row['mips_addr'] or '—'}` | "
                     f"{row['class']} | {row['match']['confidence']} |")
    lines += [
        "", "## Unresolved next step", "",
        "### A2-SDT-006 / XBB-357 — DialogManager-table PlaySoundByIndex", "",
        rows[5]["notes"], "",
        "Evidence: " + ", ".join(f"`{ref}`" for ref in rows[5]["evidence_refs"]), "",
        "## MIPS review and artifacts", "",
        "All 12 MIPS pitfalls were applied: delay slots (including the +0x16 stride slot), correct "
        "decompiler lifting, PC-anchor/bal recognition, sign-extended immediates and `lui` compensation, "
        "merged unaligned accesses before field inference, `mult/div` HI/LO and signedness, `slt/sltu` "
        "conditions, `$zero` and pseudo-ops, MIPS32 little-endian/no-FPU boundaries, inlining/thunks/"
        "moved-body searches, ignoring save/frame differences as deltas, and little-endian byte decoding. "
        "Offsets were re-derived from MIPS accesses rather than ARM layouts.", "",
        "- `.agent_work/outbox/A2/mips_sdt_matches.jsonl`: exact shared-schema rows.",
        "- `.agent_work/outbox/A2/mips_sdt_matches.md`: this report.",
        "- `.agent_work/a320/sdt/`: decompilation, disassembly, call/field searches, and generator.",
        "", "Validation checks sequential IDs, all 11 XBB sources, exact schema keys, ARM/A320 address "
        "forms, evidence-file existence, class/direction rules, and unresolved NEXT STEP text.", "",
    ]
    (OUT / "mips_sdt_matches.md").write_text("\n".join(lines))
    print(json.dumps({"rows": len(rows), "resolved": resolved, "classes": classes,
                      "confidence": confidence}, default=dict, indent=2))


if __name__ == "__main__":
    emit(load_rows())
