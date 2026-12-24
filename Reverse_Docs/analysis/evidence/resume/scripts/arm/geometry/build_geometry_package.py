#!/usr/bin/env python3
import json
import re
import sys
from collections import Counter
from pathlib import Path

ROOT = Path(__file__).resolve().parent
OUT = ROOT.parent.parent / "outbox" / "A1"

PHASES = {
    "25": [
        "00011158", "000111e4", "00011608", "000116c8", "000115d0",
        "000114dc", "0001151c", "00011654", "00013ab4", "0001de6c",
        "0001deac", "000e7a88", "00011230", "00124244", "00124870",
        "00061b38", "00061ac4", "00061af4", "00124e78", "00124fb0",
        "001240e8", "0012a0e4", "0012a17c", "0009a270", "0009a29c",
    ],
    "next25": [
        "0001dda4", "00061d0c", "000e4990", "00061bf8", "00061ca0",
        "0012968c", "00129200", "001292a0", "001293c0", "0012959c",
        "00127e84", "00127ec0", "00127a04", "00127b90", "00128a1c",
        "00128d5c", "00128944", "0011ac98", "0011b110", "0011b804",
        "0011b708", "0011b370", "0011b874", "0011bbac", "0011be64",
    ],
    "rest": [
        "001291c8", "0011cc90", "0011d698", "0011d3f0", "0012116c",
        "001214b8", "00127678", "00130414", "00121738", "00121a08",
        "001223ac", "00122674", "00123564", "0012ac38", "00081298",
        "0012ab14", "00126968",
    ],
}

INFO = {
    "00011158": ("Fixed::Multiply", "scalar", "Signed 16.16 multiply returns product bits 16..47 with 32-bit wrapping. Inputs point to fixed storage.", "SMULL at 0x00011180, LSR #16 then ORR high-word LSL #16", "CONFIRMED"),
    "000111e4": ("Fixed::Add", "scalar", "Returns left+right with native 32-bit wrapping; inputs point to fixed storage.", "32-bit ADD in the leaf body and Fixed_Set call", "CONFIRMED"),
    "00011608": ("Fixed::Subtract", "scalar", "Returns left-right with native 32-bit wrapping; operand order is not reversed.", "RSB right,left idiom and Fixed_Set call", "CONFIRMED"),
    "000116c8": ("Fixed::Negate", "scalar", "Returns -value with wrapping; INT32_MIN remains INT32_MIN.", "RSB value,#0 and Fixed_Set call", "CONFIRMED"),
    "000115d0": ("Fixed::AbsValue", "scalar", "Signed absolute value uses sign-mask XOR/subtract when negative; INT32_MIN remains INT32_MIN.", "ASR #31 sign mask, XOR and subtract", "CONFIRMED"),
    "000114dc": ("Fixed::Equal", "scalar", "Returns one exactly when the two pointed-to 32-bit values are equal.", "CMP and signed equality result", "CONFIRMED"),
    "0001151c": ("Fixed::Greater", "scalar", "Signed greater-than comparison (*param_1 > *param_2).", "CMP followed by signed MOVLE/MOVGT, not unsigned conditions", "CONFIRMED"),
    "00011654": ("Fixed::LessEqual", "scalar", "Signed less-than-or-equal comparison (*param_1 <= *param_2).", "CMP followed by signed MOVGT/MOVLE", "CONFIRMED"),
    "00013ab4": ("Fixed::GreaterEqual", "scalar", "Signed greater-than-or-equal comparison (*param_1 >= *param_2).", "CMP followed by signed MOVLT/MOVGE", "CONFIRMED"),
    "0001de6c": ("Fixed::Less", "scalar", "Signed less-than comparison (*param_1 < *param_2).", "CMP followed by signed MOVGE/MOVLT", "CONFIRMED"),
    "0001deac": ("Fixed::Divide", "scalar", "Builds numerator<<16 and divides by denominator through Fixed64 support. Zero denominator yields zero through that helper. Nonzero quotient bit folding is only partially reviewed and remains RUNTIME for deeper analysis.", "Fixed64_SetInt32, Fixed64_ShiftLeft #16, Fixed64_DivideSignedWithRemainder call order and helper zero branch", "PROBABLE"),
    "000e7a88": ("Fixed::ShiftLeft", "scalar", "Left shift uses ARM register-count semantics: low eight count bits, 32..255 return zero, 256 wraps to zero count.", "MOV r3,r2,LSL r3 at 0x000e7ab0", "CONFIRMED"),
    "00011230": ("Fixed::ShiftRight", "scalar", "Arithmetic right shift uses low eight count bits; 32..255 sign-fill and 256 wraps to zero count.", "MOV r3,r2,ASR r3 at 0x00111258", "CONFIRMED"),
    "00124244": ("Fixed::Sqrt", "scalar", "Unrolled signed trial-root computation from 0x40000000 through 1, final root<remainder rounding and LSL 8. Negative inputs take the zero-result path by signed trial comparisons.", "sixteen trial stages, signed <=/< branches, final LSL 8", "CONFIRMED"),
    "00124870": ("Fixed::InverseSqrt", "scalar", "Unrolled inverse-root approximation with fourteen signed 0x4001 thresholds, arithmetic shifts and wrapped sums. Zero/negative inputs return 0x1fffc and one returns 0x10000.", "threshold #0x4001 branches, ASR networks and result additions", "CONFIRMED"),
    "00061b38": ("Fixed::Sin", "scalar", "Signed-short wrapper tail-calls FixedSinLookup; lookup behavior depends on the low 16 bits.", "STRH/LDRSH argument handling and direct call to 0x00124e78", "CONFIRMED"),
    "00061ac4": ("Fixed::Cos", "scalar", "Signed-short wrapper tail-calls FixedCosLookup.", "signed-short storage and direct call to 0x00061af4", "CONFIRMED"),
    "00061af4": ("Fixed::CosLookup", "scalar", "Computes sine of (angle+0x800)&0x1fff through FixedSinLookup.", "LDRH, add #0x800, 13-bit mask and signed-short forwarding", "CONFIRMED"),
    "00124e78": ("Fixed::SinLookup", "scalar", "Quarter-wave sine table lookup at 0x001a0080: bit 0x800 mirrors the low 11-bit index and bit 0x1000 negates with wrapping; other high bits are ignored.", "table base 0x001a0080, index masks and FixedNegate paths; table bytes SHA-256 verified", "CONFIRMED"),
    "00124fb0": ("Fixed::Tan", "scalar", "Quarter-wave tangent lookup at 0x001a2084: bit 0x800 mirrors and negates, bit 0x1000 is ignored. Angle 0x800 selects entry 2048 (0x7fffffff) and negates it to 0x80000001.", "table base 0x001a2084, mirror/negate branches and table bytes SHA-256 verified", "CONFIRMED"),
    "001240e8": ("Fixed::TanDuplicate", "scalar", "Thin duplicate wrapper that forwards the signed-short angle to FixedTan.", "direct call to 0x00124fb0 and matching wrapper signature", "CONFIRMED"),
    "0012a0e4": ("GetPow2", "scalar", "Returns exact exponent for powers of two, 0 for 1 and -1 for ordinary non-powers. Above 0x80000000 the probe wraps to zero; actual nontermination is UNVERIFIED.", "unsigned CMP/BCS loop, LSL #1 probe and equality/-1 exits", "CONFIRMED"),
    "0012a17c": ("ConvPow2", "scalar", "Returns existing powers unchanged, otherwise next higher power; zero returns zero. Above 0x80000000 the probe wraps to zero; actual nontermination is UNVERIFIED.", "power-of-two bit test, unsigned loop and LSL #1", "CONFIRMED"),
    "0009a270": ("RandomGenerator::SetSeed", "scalar", "Stores the supplied 32-bit seed directly at object offset 0.", "single STR seed,[random,#0]", "CONFIRMED"),
    "0009a29c": ("RandomGenerator::Next", "scalar", "Updates state to state*0x343fd+0x269ec3 modulo 2^32 and returns (state>>16)&0x7fff.", "shift/add multiplier network at 0x0009a2c0..0x0009a2e4, additive 0x269ec3 and ASR/LSL/LSR result extraction", "CONFIRMED"),
    "0001dda4": ("Color::PackRgb565", "scalar", "Packs low-byte R/G/B into two little-endian output bytes: R>>3 at bits 11..15, G>>2 at bits 5..10, B>>3 at bits 0..4, and returns the output pointer.", "STRB output[0]/output[1] with LSR 3/2/3 and shifts 11/5", "CONFIRMED"),
    "00061d0c": ("Color::PackRgb565Void", "scalar", "Performs the same two RGB565 output-byte stores but has a void native signature; the packed residual r0 is not an output-pointer return.", "matching STRB sequence and void return without LDR output/MOV r0,output", "CONFIRMED"),
    "000e4990": ("Color::ExpandRgb565", "scalar", "Expands RGB565 into 32-bit channels without bit replication: masks f800/07e0/001f then shifts 8/5/3 and stores one word.", "AND masks and LSL 8/5/3 before STR", "CONFIRMED"),
    "00061bf8": ("Vec2::Length", "vector", "Computes x*x and y*y through separate FixedMultiply calls, adds them with wrapping, then applies FixedSqrt.", "two FixedMultiply calls, FixedAdd and FixedSqrtFromPointer call chain", "CONFIRMED"),
    "00061ca0": ("Vec2::Dot", "vector", "Computes separate fixed products for X and Y, then one wrapped add; no 64-bit accumulator.", "FixedMultiply X then Y and FixedAdd", "CONFIRMED"),
    "0012968c": ("Vec2::SquaredLength", "vector", "Computes x*x+y*y using separate fixed products and one wrapped add.", "FixedMultiply X then Y and FixedAdd", "CONFIRMED"),
    "00129200": ("Vec2::Normalize", "vector", "Computes inverse=FixedInverseSqrt(x*x+y*y), then stores input.x*inverse and input.y*inverse in component order.", "SquaredLength/InverseSqrt callees and X-then-Y FixedMultiply/Fixed_Copy stores", "CONFIRMED"),
    "001292a0": ("Vec2::TransformMatrix", "vector", "Affine transform uses rows (0,4)+12 and (1,5)+13 with separate fixed products/adds, output,input,matrix order.", "matrix loads at entries 0/4/12 and 1/5/13 and FixedAdd translation", "CONFIRMED"),
    "001293c0": ("Vec2::TransformPerspective", "vector", "Computes w from entries 3,7,15 and its reciprocal first, then multiplies affine X/Y by inverse W. Zero W follows FixedDivide.", "reciprocal-before-affine order and matrix entries 3/7/15", "CONFIRMED"),
    "0012959c": ("Vec2::TransformDirection", "vector", "Direction transform uses rows (0,4) and (1,5), with no translation and separate fixed products/adds.", "no +12/+13 loads; entries 0/4 and 1/5", "CONFIRMED"),
    "00127e84": ("Vec3::Dot", "vector", "Forms one signed 64-bit sum of three products and extracts bits 16..47 once, distinct from separately rounded squared length.", "SMULL at 0x00127ea4, SMLAL at 0x00127ea8/0x00127eac, one LSR/ORR extraction", "CONFIRMED"),
    "00127ec0": ("Vec3::Cross", "vector", "Computes minors y*z-z*y, z*x-x*z, x*y-y*x using separate fixed products and wrapped subtraction.", "six FixedMultiply calls and three FixedSubtract calls in X/Y/Z output order", "CONFIRMED"),
    "00127a04": ("Vec3::Length", "vector", "Uses wrapped abs-sum and a signed >0xb50000 loop with shift+=2 before right-scaling, separate square/add and FixedSqrt, then left-scaling. Threshold wraparound termination is UNVERIFIED.", "0xb50000 threshold, LSL threshold and shift+=2 loop, separate FixedMultiply/add and shift calls", "CONFIRMED"),
    "00127b90": ("Vec3::Normalize", "vector", "Uses the Length range reduction. If scaled squared length <0x4000: <<12, inverse sqrt, >>shift, input<<6 then multiply; otherwise inverse sqrt, >>shift and original-input multiply. Threshold wraparound termination is UNVERIFIED.", "0x4000 branch, 0xb50000 loop and separate inverse-root/shift paths", "CONFIRMED"),
    "00128a1c": ("Vec3::TransformPerspective", "vector", "Computes W from entries 3,7,11,15 and its reciprocal first; affine rows then multiply by inverse W.", "reciprocal-before-affine order and matrix entries 3/7/11/15", "CONFIRMED"),
    "00128d5c": ("Vec3::TransformDirection", "vector", "Uses rows (0,4,8), (1,5,9), (2,6,10), with no translation and separate fixed products/adds rather than one 64-bit dot accumulator.", "no +12/+13/+14 loads; native row offsets and FixedMultiply/add sequence", "CONFIRMED"),
    "00128944": ("Vec3::TransformMatrix", "vector", "Affine transform uses native 64-bit dot accumulation for rows (0,4,8)+12, (1,5,9)+13 and (2,6,10)+14.", "three SMULL+two-SMLAL groups with bits-16..47 extraction and translation loads", "CONFIRMED"),
    "0011ac98": ("Matrix4::Multiply", "matrix", "Each of 16 outputs accumulates four signed 64-bit products and extracts bits 16..47 once before Matrix4_SetValues stores native index order.", "four SMULL/SMLAL products per output and one LSR/ORR extraction each", "CONFIRMED"),
    "0011b110": ("Matrix4::Identity", "matrix", "Writes 0x10000 at entries 0,5,10,15 and zeros every other entry.", "Fixed_Set diagonal constants and sequential Fixed_Copy stores", "CONFIRMED"),
    "0011b804": ("Matrix2x2::Determinant", "matrix", "True four-scalar determinant a*d-b*c using FixedMultiply and wrapped subtraction.", "two FixedMultiply calls and FixedSubtract; sole Matrix3x3 caller", "CONFIRMED"),
    "0011b708": ("Matrix3x3::Determinant", "matrix", "Nine-scalar determinant using three calls to the true 2x2 primitive and fixed multiply/add/subtract ordering.", "Matrix2x2_Determinant calls at 0x0011b804 and native minor order", "CONFIRMED"),
    "0011b370": ("Matrix4::Determinant", "matrix", "Full 4x4 determinant expanding four 3x3 minors in native fixed operation order.", "four Matrix3x3_Determinant calls and native multiply/add/subtract order", "CONFIRMED"),
    "0011b874": ("Matrix4::Transpose", "matrix", "Full 4x4 transpose. Separate and in-place calls produce indices [0,4,8,12,1,5,9,13,2,6,10,14,3,7,11,15].", "all 16 Fixed_Copy positions and distinct in-place swap set", "CONFIRMED"),
    "0011bbac": ("Matrix4::Transpose3x3", "matrix", "Separate output transposes only upper-left nine and preserves the other seven. In-place swaps (1,4),(2,8),(6,9) and additionally (7,13), an original alias-path quirk.", "separate-output preserves 3/7/11/12/13/14/15; in-place includes swap 7/13", "CONFIRMED"),
    "0011be64": ("Matrix4::Invert", "matrix", "Computes full determinant and all 16 cofactor/inverse-determinant products in native order. A zero determinant follows FixedDivide zero result, making all outputs zero.", "Matrix4_Determinant first, sixteen cofactor stores and FixedDivide zero propagation", "CONFIRMED"),
    "001291c8": ("Matrix4::InvertInto", "matrix", "Zero-initializes the output matrix before calling the full Matrix4_Invert body and returns output.", "Matrix4_Zero then Matrix4_Invert call order at 0x001291e4/0x001291f0", "CONFIRMED"),
    "0011cc90": ("Matrix4::Invert3x3", "matrix", "If abs(determinant)<0x28f, copies the input. Otherwise writes only the upper-left nine outputs; the other seven native outputs retain caller storage.", "0x28f threshold and copy branch; exactly nine Fixed_Copy result stores", "CONFIRMED"),
    "0011d698": ("Matrix4::SetTranslation", "matrix", "Builds an identity matrix with explicit X/Y/Z in entries 12/13/14.", "identity diagonal stores and translation Fixed_Copy entries 12/13/14", "CONFIRMED"),
    "0011d3f0": ("Matrix4::SetScale", "matrix", "Builds a diagonal scale matrix with X/Y/Z at entries 0/5/10, 0x10000 at 15 and zero elsewhere.", "parameter stores at entries 0/5/10 and 0x10000 at 15", "CONFIRMED"),
    "0012116c": ("Matrix4::LookAt", "projection", "forward=normalize(target-position), right=up cross forward. If each raw signed right component <=0x4000 without abs, shifts all right components left 8 before normalization. Stores right/up/forward and negative position dots.", "three FixedLessEqual(0x4000) calls and three shift-left-8 calls; no prior-direction fallback", "CONFIRMED"),
    "001214b8": ("Matrix4::LookAtNegativeZ", "projection", "forward=normalize(position-target), right=normalize(up cross forward), cameraUp=forward cross right. Has no small-right fallback and is a separate body from LookAt.", "position-target subtraction and absence of the 0x4000/shift-left-8 fallback", "CONFIRMED"),
    "00127678": ("Vec4::TransformMatrix", "matrix", "Computes all four homogeneous outputs with strided native rows row,row+4,row+8,row+12 and separate fixed products/adds.", "four row groups with entries 0..15 and separate FixedMultiply/add sequences", "CONFIRMED"),
    "00130414": ("Vec4::TransformInverseMatrix", "matrix", "First applies full Matrix4_Invert, then uses contiguous inverse entries 0..3 for X, 4..7 for Y, 8..11 for Z and 12..15 for W, unlike strided TransformMatrix.", "Matrix4_Invert call then contiguous 0/4/8/12 row groups and separate FixedMultiply/adds", "CONFIRMED"),
    "00121738": ("Matrix4::SetOrtho", "projection", "Orthographic matrix with 2/width, 2/height, 1/(far-near), translation -near*depth and m15=1.", "FixedSubtract(far,near), two FixedDivide(0x20000,span), FixedNegate(depth)*near", "CONFIRMED"),
    "00121a08": ("Matrix4::SetOrthoNegativeDepth", "projection", "Negative-depth orthographic variant with 1/(near-far) and translation near*depth; XY matches ordinary orthographic.", "FixedSubtract(near,far) and positive near*depth store", "CONFIRMED"),
    "001223ac": ("Matrix4::SetPerspectiveTanPositiveDepth", "projection", "Uses scaleY=1/tan(angle/2), scaleX=scaleY/aspect, depth=far/(far-near), m11=+1 and translation -near*depth.", "FixedTanDuplicate(angle>>1), aspect divide, positive depth and m11=0x10000", "CONFIRMED"),
    "00122674": ("Matrix4::SetPerspectiveTanNegativeDepth", "projection", "Uses the same tangent/aspect setup with depth=far/(near-far), m11=-1 and translation near*depth.", "FixedSubtract(near,far), m11=0xffff0000 and positive near*depth store", "CONFIRMED"),
    "00123564": ("Matrix4::SetViewport", "projection", "Integer half-width/height truncate before fixed conversion. m10=far-near is unscaled, Y scale is negated, and origins add the truncated halves.", "LSR #1 then LSL #16 for both dimensions; raw far-near and origin stores", "CONFIRMED"),
    "0012ac38": ("Plane::FromPointNormal", "geometry", "Copies the supplied normal and stores -dot(point,normal) as plane distance.", "FixedVec3_Copy normal, FixedVec3_Dot then FixedNegate at distance +0x0c", "CONFIRMED"),
    "00081298": ("Plane::DistanceToPoint", "geometry", "Returns dot(normal,point)+distance using the 64-bit Vec3 dot accumulation and a wrapped addition.", "FixedVec3_Dot then FixedAdd distance", "CONFIRMED"),
    "0012ab14": ("Vec3::Slide", "geometry", "Returns value-normal*(dot(value,normal)*0x1028f), preserving the exact factor.", "Fixed_Set 0x1028f at 0x0012ab48..0x0012ab50, dot/multiply/subtract per component", "CONFIRMED"),
    "00126968": ("ObjectBounds::Invalid", "geometry", "Writes +0x270f0000 to every minimum component and -0x270f0000 to every maximum component, without sorting.", "literal builds 0x270f0000 and 0xd8f10000 followed by six direct stores", "CONFIRMED"),
}

SUBSYSTEM_TITLES = {
    "scalar": "Scalar fixed point and lookup utilities",
    "vector": "Vec2/Vec3 arithmetic and transforms",
    "matrix": "Matrix arithmetic and storage",
    "projection": "Projection matrices and homogeneous transforms",
    "geometry": "Plane, slide and bounds geometry",
}


def load_summary(address):
    for phase in ("1", "2", "3"):
        path = ROOT / f"collection_phase{phase}_summary.json"
        if path.exists():
            for record in json.loads(path.read_text()):
                if record["address"] == address:
                    return record
    raise KeyError(f"missing native collection for {address}")


def make_record(address, number):
    class_method, subsystem, behavior, anchor, confidence = INFO[address]
    native = load_summary(address)
    corroboration = f"resolved call neighborhood ({len(native['callers'])} callers/{len(native['callees'])} callees)"
    refs = [f".agent_work/arm/geometry/{address}.c", f".agent_work/arm/geometry/{address}.asm"]
    if address == "00124e78":
        refs += [".agent_work/arm/geometry/tables/table_hashes.json", ".agent_work/arm/geometry/tables/table_special_entries.json", ".agent_work/arm/geometry/tables/table_xrefs.json"]
        corroboration = "2049-entry sine table at 0x001a0080 with independent byte hash"
    elif address == "00124fb0":
        refs += [".agent_work/arm/geometry/tables/table_hashes.json", ".agent_work/arm/geometry/tables/table_special_entries.json", ".agent_work/arm/geometry/tables/table_xrefs.json"]
        corroboration = "2049-entry tangent table at 0x001a2084 with independent byte hash"
    notes = f"native_signature={native['signature']}; body_end=0x{native['body_end']}; {behavior} Anchor: {anchor}."
    return {
        "id": f"A1-G-{number:03d}",
        "arm_addr": f"0x{address}",
        "mips_addr": None,
        "class_method": class_method,
        "proposed_name": native["name"],
        "subsystem": subsystem,
        "match": {"confidence": confidence, "anchors": [anchor, corroboration]},
        "class": "UNRESOLVED",
        "direction": "n/a",
        "evidence_refs": refs,
        "portable_impact": "none",
        "actions_applied": [],
        "status": "arm-curated",
        "owner": "A1",
        "notes": notes,
        "_signature": native["signature"],
        "_behavior": behavior,
        "_confidence": confidence,
    }


def public(record):
    return {key: value for key, value in record.items() if not key.startswith("_")}


def write_package(records, suffix=""):
    suffix = f".checkpoint-{len(records):03d}" if len(records) in (25, 50) else ""
    (OUT / f"arm_geometry_claims{suffix}.jsonl").write_text(
        "".join(json.dumps(public(record), ensure_ascii=False, separators=(",", ":")) + "\n" for record in records),
        encoding="utf-8",
    )
    lines = ["address\tname\tsignature\tkind/anchors\tcache_path"]
    for record in records:
        address = record["arm_addr"][2:]
        lines.append("\t".join([
            record["arm_addr"], record["proposed_name"], record["_signature"],
            "; ".join(record["match"]["anchors"]),
            f".agent_work/arm/geometry/{address}.c;.agent_work/arm/geometry/{address}.asm",
        ]))
    (OUT / f"arm_geometry_index{suffix}.tsv").write_text("\n".join(lines) + "\n", encoding="utf-8")
    counts = Counter(record["_confidence"] for record in records)
    md = [
        "# A1 B03 ARM geometry/math claim package",
        "",
        f"Scope: {len(records)} curated ARM bodies from `/7days.bin` (`out.bin`), ARM:LE:32:v5t LE. Addresses are corrected native offsets without re-biasing. Confidence counts: " + ", ".join(f"{key}={value}" for key, value in sorted(counts.items())) + ".",
        "",
        "All rows have cached decompilation and instruction listings. Exact signatures are repeated in `arm_geometry_index.tsv` and JSONL notes. `mips_addr=null`, `class=UNRESOLVED`, `direction=n/a`, and `status=arm-curated`; no pair classification or native edit was made.",
        "",
        "## Body claims",
        "",
    ]
    current = None
    for record in records:
        if record["subsystem"] != current:
            current = record["subsystem"]
            md.extend([f"### {SUBSYSTEM_TITLES[current]}", ""])
        md.append(f"- **{record['id']} · {record['arm_addr']} · {record['_confidence']} — {record['class_method']}**  ")
        md.append(f"  Existing `{record['proposed_name']}`; native `{record['_signature']}`.  ")
        md.append(f"  {record['_behavior']}  ")
        md.append(f"  Anchors: {'; '.join(record['match']['anchors'])}. Evidence: `{record['evidence_refs'][0]}`, `{record['evidence_refs'][1]}`.")
        md.append("")
    md.extend([
        "## Native storage and boundary notes",
        "",
        "- `Vec2`, `Vec3`, and `Vec4` contain respectively 2/3/4 signed 32-bit fixed-point words. `Matrix4` contains 16 such words. `Plane` contains a three-word normal plus distance. Matrix affine rows use `(0,4,8,12)`, `(1,5,9,13)`, `(2,6,10,14)`; TransformInverse instead consumes contiguous inverse entries 0–3/4–7/8–11/12–15.",
        "- Matrix4_Invert3x3 writes only entries 0,1,2,4,5,6,8,9,10 when determinant magnitude is at least 0x28f. The other seven native outputs retain caller storage; their values are UNVERIFIED rather than assumed zero.",
        "- GetPow2/ConvPow2 probe wraparound above `0x80000000` and Vec3 Length/Normalize threshold wraparound have their loop control confirmed, but actual nontermination is UNVERIFIED. Cached plate comments asserting nontermination were not promoted into results.",
        "- FixedDivide's zero-denominator zero result is supported by its Fixed64 helper path. Other external zero-divisor and NaN/Inf soft-float outcomes remain UNVERIFIED/RUNTIME.",
        "",
        "## Table and exclusion anchors",
        "",
        "- Sine: 2049 signed LE32 entries at `0x001a0080`, 8196 bytes, SHA-256 `0baa3c2552e8890f9bb369790d13b06b070da5e50e035dbe31b37413e05dc14a`.",
        "- Tangent: 2049 signed LE32 entries at `0x001a2084`, 8196 bytes, SHA-256 `57b70bc252ea593be08d5538a7d3314c53bd2e723bded9cc127b41cf2f00d3c3`.",
        "- Reciprocal: 65536 unsigned LE32 entries at `0x00160080`, 262144 bytes, SHA-256 `fa2fc3c28cd4b018701f321a7d3ae83f09352eb69da1805648818424e77861e3`. Full memory dumps and xrefs are under `.agent_work/arm/geometry/tables/`.",
        "- `0x0009c608` `Fixed64_DivideSignedWithRemainder` and `0x0009b908` `Fixed64_DivideSignedDuplicate` are cached for call-chain context but excluded as RUNTIME eight-byte support. They are not core claim rows or alternate FixedDivide methods.",
        "- GetPow2/ConvPow2 termination above `0x80000000`, external soft-float NaN/Inf behavior, and unexecuted external zero-divisor outcomes remain UNVERIFIED. See `geometry_requests.md`.",
        "",
    ])
    (OUT / f"arm_geometry_claims{suffix}.md").write_text("\n".join(md), encoding="utf-8")


def main():
    mode = sys.argv[1] if len(sys.argv) > 1 else "25"
    if mode == "25":
        addresses = PHASES["25"]
    elif mode == "50":
        addresses = PHASES["25"] + PHASES["next25"]
    elif mode == "all":
        addresses = PHASES["25"] + PHASES["next25"] + PHASES["rest"]
    else:
        raise SystemExit("usage: build_geometry_package.py [25|50|all]")
    records = [make_record(address, index) for index, address in enumerate(addresses, 1)]
    write_package(records)
    print(f"wrote {len(records)} geometry claims")


if __name__ == "__main__":
    main()
