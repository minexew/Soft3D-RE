#!/usr/bin/env python3
import json
import re
from collections import Counter
from pathlib import Path

ROOT = Path(__file__).resolve().parents[4]
OUT = ROOT / ".agent_work/outbox/A2"
GAPS = ".agent_work/a320/geometry/gaps"
SUPP = ".agent_work/arm/geometry/supplement"

rows = [
    {
        "id": "A2-GAP-001",
        "arm_addr": "0x000ec4a4",
        "mips_addr": "0x80a6c9b0",
        "class_method": "Matrix4::AxesMatrix",
        "proposed_name": "Matrix4_BuildFromAxes_Inlined",
        "subsystem": "matrix",
        "match": {
            "confidence": "CONFIRMED",
            "anchors": [
                "Object_UpdateTransform stores X/Y/Z at +0x30/+0x3c/+0x24 into m0/m4/m8, m1/m5/m9, m2/m6/m10 at 0x80a6c9b0..0x80a6c9f4",
                "Six zero stores and m15=0x10000 precede one in-place full transpose at 0x80a6ca18",
                "ObjectGroup_UpdateTransforms repeats the same stack stores at 0x80a687d4..0x80a68838 and transposes once at 0x80a68840",
            ],
        },
        "class": "SAME",
        "direction": "n/a",
        "evidence_refs": [
            f"{SUPP}/000ec4a4.c", f"{SUPP}/000ec4a4.asm",
            f"{SUPP}/000ea96c.c", f"{SUPP}/000ea96c.asm",
            f"{SUPP}/000ee190.c", f"{SUPP}/000ee190.asm",
            f"{SUPP}/axes_store_pattern.json", f"{SUPP}/axes_call_context.json",
            f"{GAPS}/disasm_80a6c8cc.json", f"{GAPS}/disasm_80a68794.json",
            f"{GAPS}/object_transform_candidates.json",
        ],
        "portable_impact": "none",
        "actions_applied": [],
        "status": "proposed",
        "owner": "A2",
        "notes": "source=XBB-368; Inline correspondence at the normal Object_UpdateTransform path beginning 0x80a6c9b0, with an independent duplicate in ObjectGroup_UpdateTransforms beginning 0x80a687d4. Both use X=object+0x30, Y=object+0x3c, Z=object+0x24, then transpose once before translating position +0x18/+0x1c/+0x20. Any future writeback must be comment-only at the inline site, not a standalone rename.",
    },
    {
        "id": "A2-GAP-002",
        "arm_addr": "0x00121a08",
        "mips_addr": "0x80a381ac",
        "class_method": "Matrix4::SetOrthoNegativeDepth",
        "proposed_name": "OrthographicMatrixNegativeDepth",
        "subsystem": "projection",
        "match": {
            "confidence": "CONFIRMED",
            "anchors": [
                "subu s0,a3,s0 at 0x80a381e4 forms near-far and the reciprocal is stored at m10 by 0x80a38320",
                "The translation product at 0x80a38330..0x80a3839c is near*depth stored at m14; m15=0x10000",
                "Adjacent positive body 0x80a37f80 instead computes far-near and -near*depth",
            ],
        },
        "class": "SAME",
        "direction": "n/a",
        "evidence_refs": [
            ".agent_work/arm/geometry/00121a08.c", ".agent_work/arm/geometry/00121a08.asm",
            ".agent_work/arm/geometry/00121738.c", ".agent_work/arm/geometry/00121738.asm",
            f"{GAPS}/disasm_80a381ac.json", ".agent_work/a320/geometry/lookat_projection_candidates.json",
        ],
        "portable_impact": "none",
        "actions_applied": [],
        "status": "proposed",
        "owner": "A2",
        "notes": "source=XBB-344; Matches the negative-depth ARM contract 1/(near-far), near*depth, with the same XY scaling as ordinary OrthographicMatrix. Division-helper differences are normalized before classing.",
    },
    {
        "id": "A2-GAP-003",
        "arm_addr": "0x00122674",
        "mips_addr": "0x80a38dd0",
        "class_method": "Matrix4::SetPerspectiveTanNegativeDepth",
        "proposed_name": "PerspectiveTanMatrix",
        "subsystem": "projection",
        "match": {
            "confidence": "CONFIRMED",
            "anchors": [
                "subu s2,s0,s4 at 0x80a38ec8 forms near-far and its reciprocal is stored at m10 by 0x80a38f4c",
                "m11 is stored as 0xffff0000 at 0x80a38f50..0x80a38f54",
                "The m14 product at 0x80a38f60..0x80a38fd8 is near*depth; adjacent positive body 0x80a38b98 uses far-near, m11=+1, and -near*depth",
            ],
        },
        "class": "SAME",
        "direction": "n/a",
        "evidence_refs": [
            ".agent_work/arm/geometry/00122674.c", ".agent_work/arm/geometry/00122674.asm",
            ".agent_work/arm/geometry/001223ac.c", ".agent_work/arm/geometry/001223ac.asm",
            f"{GAPS}/disasm_80a38dd0.json",
            ".agent_work/a320/geometry/perspective_tan_positive_80a38b98.asm.json",
            ".agent_work/a320/geometry/lookat_projection_candidates.json",
        ],
        "portable_impact": "none",
        "actions_applied": [],
        "status": "proposed",
        "owner": "A2",
        "notes": "source=XBB-346; Matches scaleY=1/tan(angle/2), scaleX=scaleY/aspect, far/(near-far), m11=-1, and near*depth. The direct tangent-table call is the inlined FixedTanDuplicate wrapper.",
    },
]

KEYS = ["id", "arm_addr", "mips_addr", "class_method", "proposed_name", "subsystem", "match",
        "class", "direction", "evidence_refs", "portable_impact", "actions_applied", "status",
        "owner", "notes"]
SOURCES = ["XBB-368", "XBB-344", "XBB-346"]


def validate():
    assert len(rows) == 3
    assert [row["id"] for row in rows] == [f"A2-GAP-{i:03d}" for i in range(1, 4)]
    assert len({row["arm_addr"] for row in rows}) == 3
    address = re.compile(r"^0x[0-9a-f]{8}$")
    for index, row in enumerate(rows):
        assert list(row) == KEYS
        assert row["notes"].startswith(f"source={SOURCES[index]};")
        assert address.match(row["arm_addr"]) and address.match(row["mips_addr"])
        assert row["match"]["confidence"] in {"CONFIRMED", "PROBABLE"}
        assert row["match"]["anchors"] and row["evidence_refs"]
        assert row["class"] == "SAME" and row["direction"] == "n/a"
        assert row["portable_impact"] == "none"
        assert row["actions_applied"] == [] and row["status"] == "proposed" and row["owner"] == "A2"
        for ref in row["evidence_refs"]:
            assert (ROOT / ref).is_file(), (row["id"], ref)


def emit():
    validate()
    OUT.mkdir(parents=True, exist_ok=True)
    (OUT / "mips_geometry_gap_matches.jsonl").write_text(
        "".join(json.dumps(row, separators=(",", ":"), ensure_ascii=False) + "\n" for row in rows))
    classes = Counter(row["class"] for row in rows)
    confidence = Counter(row["match"]["confidence"] for row in rows)
    lines = [
        "# Geometry gap mapping proposals", "",
        "These three rows close XBB-368, XBB-344, and XBB-346 with temporary IDs A2-GAP-001..003. "
        "All are read-only A2 proposals with `status=proposed` and `actions_applied=[]`. No native, "
        "ledger, documentation, earlier-proposal, or portable-source edits were made.", "",
        f"- Resolved: **3/3**. Confidence: {dict(sorted(confidence.items()))}. Classes: {dict(sorted(classes.items()))}.",
        "- Directions are `n/a` for SAME. Inline addresses are comment-only candidates, not standalone rename targets.", "",
        "## AxesMatrix / XBB-368", "",
        "`Object_UpdateTransform` at 0x80a6c8cc contains the ARM build at inline start 0x80a6c9b0:",
        "",
        "```text",
        "destination: m0 m4 m8 m1 m5 m9 m2 m6 m10",
        "source:      X  X  X  Y  Y  Y  Z  Z  Z   (component order x,y,z within each axis)",
        "object:      +0x30/+0x34/+0x38, +0x3c/+0x40/+0x44, +0x24/+0x28/+0x2c",
        "```", "",
        "It then stores m3/m7/m11/m12/m13/m14=0 and m15=0x10000, calls full transpose at 0x80a6ca18, "
        "and adds position +0x18/+0x1c/+0x20. `ObjectGroup_UpdateTransforms` repeats the same stores "
        "at 0x80a687d4..0x80a68838 on stack storage, transposes at 0x80a68840, and copies the result to "
        "every object. Both paths match ARM's build-plus-one-transpose sequence.", "",
        "## Negative-depth projections", "",
        "| Source / temporary ID | A320 | Exact convention |",
        "|---|---:|---|",
        "| XBB-344 / A2-GAP-002 | `0x80a381ac` | `1/(near-far)` at m10, `near*depth` at m14, m15=0x10000 |",
        "| XBB-346 / A2-GAP-003 | `0x80a38dd0` | `far/(near-far)` at m10, m11=0xffff0000, `near*depth` at m14 |",
        "", "The adjacent positive bodies provide independent sign checks: 0x80a37f80 computes far-near "
        "and -near*depth; 0x80a38b98 additionally uses m11=0x10000. Division and wrapper differences "
        "were normalized before assigning SAME.", "",
        "## Row inventory", "",
        "| Temporary ID | Source | ARM | A320 | Class | Confidence |",
        "|---|---|---:|---:|---|---|",
    ]
    for row in rows:
        source = row["notes"].split(";", 1)[0].removeprefix("source=")
        lines.append(f"| {row['id']} | {source} | `{row['arm_addr']}` | `{row['mips_addr']}` | "
                     f"{row['class']} | {row['match']['confidence']} |")
    lines += [
        "", "## MIPS review and validation", "",
        "All 12 MIPS pitfalls were applied: delay slots were assigned to their branch sites; Ghidra's "
        "lifting was checked against disassembly; PC-anchor/bal idioms were not turned into phantom "
        "functions; sign-extended immediates and `lui` compensation were normalized; unaligned pairs "
        "would be merged before deriving offsets; `mult/div` HI/LO and signedness were checked; `slt/sltu` "
        "plus branches were used instead of ARM flag intuition; `$zero` and pseudo-ops were normalized; "
        "MIPS32 little-endian/no-FPU boundaries were preserved; expected callers, inlining, thunks, and "
        "moved bodies were searched without ONLY claims; frame/save patterns were ignored as deltas; and "
        "instruction/data bytes were treated as little-endian. Axis and matrix offsets were re-derived "
        "from MIPS loads/stores.", "",
        "- `.agent_work/outbox/A2/mips_geometry_gap_matches.jsonl`: exact shared-schema proposals.",
        "- `.agent_work/outbox/A2/mips_geometry_gap_matches.md`: this report.",
        "- `.agent_work/a320/geometry/gaps/`: fresh object/projection disassembly and generator.",
        "", "Validation checks sequential IDs, source order XBB-368/344/346, exact schema keys, address "
        "forms, evidence-file existence, SAME/direction rules, and all 3 resolved correspondences.", "",
    ]
    (OUT / "mips_geometry_gap_matches.md").write_text("\n".join(lines))
    print(json.dumps({"rows": len(rows), "resolved": len(rows), "classes": classes,
                      "confidence": confidence}, default=dict, indent=2))


if __name__ == "__main__":
    emit()
