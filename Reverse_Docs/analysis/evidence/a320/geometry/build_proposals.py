#!/usr/bin/env python3
import json
import re
from collections import Counter
from pathlib import Path

ROOT = Path(__file__).resolve().parents[3]
OUT = ROOT / ".agent_work/outbox/A2"
GEO = ".agent_work/a320/geometry"
ARM = ".agent_work/arm/geometry"
DOCS = ["Reverse_Docs/engine/soft3d_geometry.md", "Reverse_Docs/engine/soft3d_sdk_inventory.md"]
rows = []


def native_arm(address):
    stem = address[2:]
    return [f"{ARM}/{stem}.c", f"{ARM}/{stem}.asm"]


def add(method, arm_addr, mips_addr, name, subsystem, confidence, cls, anchors,
        mips_refs, notes, arm_refs=None):
    if arm_refs is None:
        arm_refs = native_arm(arm_addr)
    evidence = list(arm_refs) + [f"{GEO}/{ref}" if not ref.startswith((".agent_work/", "Reverse_Docs/")) else ref
                                for ref in mips_refs]
    for ref in DOCS:
        if ref not in evidence and (arm_refs == DOCS or ref in arm_refs):
            evidence.append(ref)
    row = {
        "id": f"A2-G-{len(rows) + 1:03d}",
        "arm_addr": arm_addr,
        "mips_addr": mips_addr,
        "class_method": method,
        "proposed_name": name,
        "subsystem": subsystem,
        "match": {"confidence": confidence, "anchors": anchors},
        "class": cls,
        "direction": "n/a" if cls == "SAME" else "unknown",
        "evidence_refs": evidence,
        "portable_impact": "none",
        "actions_applied": [],
        "status": "proposed",
        "owner": "A2",
        "notes": notes,
    }
    rows.append(row)


def inline_notes(text):
    return text + " Inline correspondence only; any future writeback is comment-only at the stated site, not a standalone-function rename."


# Scalar arithmetic and comparison roots. Inline sites are selected from ARM-matched callers.
add("Fixed::Multiply", "0x00011158", "0x80a443c4", "FixedMultiply_Inlined", "scalar", "PROBABLE", "REWRITE",
    ["ARM Cross calls FixedMultiply; MIPS Cross starts its first inline product at 0x80a443c4",
     "ARM SMULL extraction is replaced by absolute-value 16-bit-limb products and sign restoration"],
    ["cross3_80a4438c.asm.json", "mult_full.json", "mflo_full.json", "mfhi_candidates.json"],
    inline_notes("The complete scans contain 2075 mult, 2074 mflo, and 107 mfhi instructions; no standalone helper is asserted."))
add("Fixed::Add", "0x000111e4", "0x80a433fc", "FixedAdd_Inlined", "scalar", "PROBABLE", "SAME",
    ["ARM Vec2 Transform calls FixedAdd after the first two products",
     "MIPS addu at 0x80a433fc combines those products with 32-bit wrapping"],
    ["transform2_80a43304.asm.json"], inline_notes("The following addu at 0x80a43404 adds matrix entry 12."))
add("Fixed::Subtract", "0x00011608", "0x80a4465c", "FixedSubtract_Inlined", "scalar", "PROBABLE", "SAME",
    ["ARM Cross subtracts the first two fixed products",
     "MIPS subu at 0x80a4465c forms output X before its store"],
    ["cross3_80a4438c.asm.json"], inline_notes("Operand order is left product minus right product."))
add("Fixed::Negate", "0x000116c8", "0x80a241b4", "FixedNegate_Inlined", "scalar", "PROBABLE", "SAME",
    ["ARM SinLookup calls FixedNegate on the mirrored negative half-wave",
     "MIPS subu v0,zero,v0 at 0x80a241b4 is the same wrapping negation in a branch delay slot"],
    ["sin_80a24174.asm.json"], inline_notes("The delay-slot instruction belongs to the preceding branch site."))
add("Fixed::AbsValue", "0x000115d0", "0x80a42434", "FixedAbsValue_Inlined", "scalar", "PROBABLE", "SAME",
    ["ARM uses ASR #31, XOR, and subtract for signed absolute value",
     "PlaneIntersectRay repeats that idiom at 0x80a42434..0x80a4243c before the 0x28f test"],
    ["plane_intersect_80a423f4.asm.json"],
    inline_notes("INT32_MIN retains the native wrapped sign-mask behavior."))
add("Fixed::Equal", "0x000114dc", None, "FixedEqual", "scalar", "SPECULATIVE", "UNRESOLVED",
    ["ARM ClipPositive routines call FixedEqual",
     "MIPS ClipPositiveInPlace uses two-sided sign tests without an isolated equality helper"],
    ["clip_positive_80a3d2c0.asm.json", "comparison_inline_candidates.json"],
    "No standalone or single inlined equality correspondence is proven. NEXT STEP: inspect the exact ARM ClipPositive FixedEqual call, then trace the equivalent value through the MIPS sign tests and search the other expected callers, thunks, and moved bodies before assigning an address.")
add("Fixed::Greater", "0x0001151c", "0x80a234d8", "FixedGreater_Inlined", "scalar", "PROBABLE", "SAME",
    ["ARM Color4Clamp calls signed FixedGreater against 0x10000",
     "MIPS slt v0,v1,v0 at 0x80a234d8 computes 0x10000 < component"],
    ["clamp_80a234d0.asm.json"], inline_notes("This is signed slt, not unsigned sltu."))
add("Fixed::LessEqual", "0x00011654", "0x80a41f10", "FixedLessEqual_Inlined", "scalar", "PROBABLE", "SAME",
    ["ARM PlaneDistanceAndProject tests distance <= 0x28f",
     "MIPS slti distance,0x290 at 0x80a41f10 implements the identical signed <= 0x28f test"],
    ["plane_project_80a41ec4.asm.json"], inline_notes("Negative distances take the copy path as on ARM."))
add("Fixed::GreaterEqual", "0x00013ab4", "0x80a4271c", "FixedGreaterEqual_Inlined", "scalar", "PROBABLE", "SAME",
    ["ARM Vec3AngleXZ is a FixedGreaterEqual caller",
     "MIPS slt z,x followed by beq at 0x80a4271c implements the z >= x selection"],
    ["anglexz_80a426e4.asm.json"], inline_notes("Branch semantics were read from slt plus branch, not ARM-style flags."))
add("Fixed::Less", "0x0001de6c", "0x80a42440", "FixedLess_Inlined", "scalar", "PROBABLE", "SAME",
    ["ARM PlaneIntersectRay rejects abs(dot(normal,direction)) < 0x28f as parallel",
     "MIPS slti at 0x80a42440 performs that exact signed threshold after the absolute-value idiom"],
    ["plane_intersect_80a423f4.asm.json"], inline_notes("The strict threshold is 0x28f, matching the ARM root."))
add("Fixed::Divide", "0x0001deac", "0x80a43634", "FixedDivide_Inlined", "scalar", "PROBABLE", "REWRITE",
    ["ARM Vec2 TransformPerspective calls FixedDivide for reciprocal w",
     "MIPS starts the equivalent conversion/division/conversion sequence at 0x80a43634 and converts back at 0x80a43684"],
    ["perspective2_80a43510.asm.json", "vector_candidates_a.json"],
    inline_notes("The MIPS helper chain replaces ARM Fixed64 division. Zero-divisor behavior remains UNVERIFIED; Fixed64 helpers themselves are RUNTIME and excluded."))
add("Fixed::ShiftLeft", "0x000e7a88", "0x80a43d18", "FixedShiftLeft_Inlined", "scalar", "PROBABLE", "REWRITE",
    ["ARM Vec3 Length calls ShiftLeft after FixedSqrt",
     "MIPS sllv at 0x80a43d18 applies the computed normalization shift after jal FixedSqrt"],
    ["length3_80a43b80.asm.json"], inline_notes("MIPS register shifts mask the count to five bits, unlike the ARM helper's low-eight-bit semantics."))
add("Fixed::ShiftRight", "0x00011230", "0x80a43c0c", "FixedShiftRight_Inlined", "scalar", "PROBABLE", "REWRITE",
    ["ARM Vec3 Length calls arithmetic ShiftRight before its products",
     "MIPS srav at 0x80a43c0c shifts X by the computed amount; Y and Z repeat at 0x80a43c60 and 0x80a43cb4"],
    ["length3_80a43b80.asm.json"], inline_notes("MIPS register-count masking differs outside the ordinary 0..31 range."))
add("Fixed::Sqrt", "0x00124244", "0x80a23c74", "FixedSqrt", "scalar", "CONFIRMED", "SAME",
    ["Sixteen trial stages and final root/remainder rounding match the ARM structure",
     "Final left shift by eight and signed branches match; 13 MIPS callers include Vec3/Vec4 length"],
    ["scalar_candidates_a.json"], "Native MIPS body is 0x80a23c74..0x80a23ee3.")
add("Fixed::InverseSqrt", "0x00124870", "0x80a23ee4", "FixedInverseSqrt", "scalar", "CONFIRMED", "SAME",
    ["Repeated signed 0x4001 thresholds and arithmetic-shift approximation match ARM",
     "Zero/one boundary constants and six normalization callers corroborate the identity"],
    ["scalar_candidates_a.json"], "Native MIPS body is 0x80a23ee4..0x80a24173.")
add("Fixed::Sin", "0x00061b38", "0x80a311ec", "FixedSin_Inlined", "scalar", "PROBABLE", "SAME",
    ["ARM signed-short wrapper forwards to SinLookup",
     "MIPS RotateX factory sign-extends at 0x80a311ec..0x80a311f0 then calls SinLookup at 0x80a311f8"],
    ["rotatex_factory_80a311d4.asm.json"], inline_notes("The wrapper is folded into the rotation factory."))
add("Fixed::Cos", "0x00061ac4", "0x80a31204", "FixedCos_Inlined", "scalar", "PROBABLE", "SAME",
    ["ARM cosine wrapper forwards the signed-short angle to CosLookup",
     "The same MIPS RotateX factory reuses the sign-extended angle and enters the cosine lookup sequence at 0x80a31204"],
    ["rotatex_factory_80a311d4.asm.json"], inline_notes("This shares the inlined cosine-lookup site below."))
add("Fixed::CosLookup", "0x00061af4", "0x80a31204", "FixedCosLookup_Inlined", "scalar", "PROBABLE", "SAME",
    ["ARM computes sine of (angle+0x800)&0x1fff",
     "MIPS addiu/andi at 0x80a31204..0x80a31208 precede jal FixedSinLookup at 0x80a31210"],
    ["rotatex_factory_80a311d4.asm.json"], inline_notes("The angle mask is exact."))
add("Fixed::SinLookup", "0x00124e78", "0x80a24174", "FixedSinLookup", "scalar", "CONFIRMED", "SAME",
    ["Sine table base 0x80b2b850 is byte-identical to ARM 0x001a0080 and portable data",
     "Quarter-wave mirror/negate branches and 2049-entry indexing match the ARM body"],
    ["scalar_candidates_a.json", "sin_80a24174.asm.json", "anchor_scan.json", "table_xrefs.json", "table_anchors.tsv"],
    "Sine table SHA-256 is 0baa3c2552e8890f9bb369790d13b06b070da5e50e035dbe31b37413e05dc14a on both binaries.")
add("Fixed::Tan", "0x00124fb0", "0x80a24220", "FixedTan", "scalar", "CONFIRMED", "SAME",
    ["Tangent table base 0x80b2d854 is byte-identical to ARM 0x001a2084 and portable data",
     "Mirror/negate behavior and entry-1024 sentinel 0x80000001 match"],
    ["scalar_candidates_a.json", "anchor_scan.json", "table_xrefs.json", "table_anchors.tsv"],
    "Tangent table SHA-256 is 57b70bc252ea593be08d5538a7d3314c53bd2e723bded9cc127b41cf2f00d3c3.")
add("Fixed::TanDuplicate", "0x001240e8", "0x80a38bd8", "FixedTanDuplicate_Inlined", "scalar", "PROBABLE", "SAME",
    ["Both ARM perspective-tangent bodies call the duplicate wrapper",
     "MIPS PerspectiveTanPositive calls FixedTan directly at 0x80a38bd8 after the half-angle setup"],
    ["perspective_tan_positive_80a38b98.asm.json", "lookat_projection_candidates.json"],
    inline_notes("The negative-depth body shares the same direct-call pattern and is outside this 75-row denominator."))
add("GetPow2", "0x0012a0e4", "0x80a4266c", "GetPow2", "scalar", "CONFIRMED", "SAME",
    ["Unsigned probe loop, exact-power equality exit, and -1 non-power exit match",
     "MIPS body has the same zero/one handling and no callees"],
    ["scalar_candidates_a.json", "getpow2_80a4266c.asm.json"], "Extreme wrapped-probe nontermination remains UNVERIFIED.")
add("ConvPow2", "0x0012a17c", "0x80a426ac", "ConvPow2", "scalar", "CONFIRMED", "SAME",
    ["Power-of-two bit test and next-power unsigned loop match",
     "Zero and existing-power exits match the ARM body"],
    ["scalar_candidates_a.json"], "Extreme wrapped-probe nontermination remains UNVERIFIED.")
add("RandomGenerator::SetSeed", "0x0009a270", "0x80a03e10", "Random_SetSeed", "scalar", "CONFIRMED", "SAME",
    ["Eight-byte MIPS body stores a1 at object offset zero",
     "jr ra at 0x80a03e10 has sw a1,0(a0) in its delay slot at 0x80a03e14"],
    ["random_setseed_80a03e10.asm.json", "random_neighbors.json"], "No frame or save-pattern inference is involved.")
add("RandomGenerator::Next", "0x0009a29c", "0x80a03e18", "Random_Next", "scalar", "CONFIRMED", "SAME",
    ["State update is state*0x343fd+0x269ec3 modulo 2^32",
     "Result is (state>>16)&0x7fff; 29 decompiler callers corroborate the shared generator"],
    ["vector_candidates_a.json", "random_neighbors.json", "const_343fd.json", "const_269ec3.json"],
    "The MIPS body directly encodes both rare LCG constants.")
add("PackRgb565", "0x0001dda4", "0x80a0cf98", "PackRgb565_Inlined", "scalar", "PROBABLE", "SAME",
    ["ARM ScreenBlitter_Clear is a PackRgb565 caller",
     "MIPS clear routine packs (red&f8)<<8 | (green&fc)<<3 | (blue&ff)>>3 at 0x80a0cf98..0x80a0cfb4"],
    ["rgb_pack_inline_80a0cf98.asm.json", "fn_80a0cf98.json", "rgb_f800.json"],
    inline_notes("The containing clear loop stores the packed word; the proposal covers the inlined packing operation."))
add("PackRgb565Void", "0x00061d0c", "0x80a0cf98", "PackRgb565Void_Inlined", "scalar", "PROBABLE", "SAME",
    ["ARM duplicate performs the same RGB565 bit packing without an output-pointer return",
     "The same MIPS inline expression produces the packed value without a standalone return contract"],
    ["rgb_pack_inline_80a0cf98.asm.json", "fn_80a0cf98.json"], inline_notes("Shares the representative inline packing site with A2-G-026."))
add("TwistShader::ExpandRgb565", "0x000e4990", None, "ExpandRgb565", "scalar", "SPECULATIVE", "UNRESOLVED",
    ["ARM expansion is (pixel&f800)<<8 | (pixel&07e0)<<5 | (pixel&001f)<<3",
     "Complete f800 search found raster blends with <<10/no blue shift, not this exact expansion"],
    ["rgb_f800.json", "rgb_07e0_short.json", "rgb_001f_short.json", "fixed_candidates_a.json", "rgb_f800_remaining_a.json", "rgb_f800_remaining_b.json"],
    "No exact standalone or inlined expansion was proven. NEXT STEP: trace the ARM TwistShader_Render call site and search its MIPS counterpart plus raw little-endian store patterns, thunks, and moved bodies for the <<8/<<5/<<3 sequence.")

# Reciprocal helpers. ARM Fixed64 support is excluded; these are table-driven geometry utilities.
recip_docs = DOCS
add("Fixed::ReciprocalQuarter", "0x000afce8", "0x80a21d48", "FixedReciprocalQuarter_Inlined", "scalar", "PROBABLE", "REWRITE",
    ["ARM contract computes 0x40000000/(value>>2) for nonzero denominators",
     "MIPS has that exact signed div at 0x80a21d48 in the attenuation-table builder"],
    ["fn_80a21bd4.json", "div_full.json"], inline_notes("Only the nonzero arithmetic correspondence is proposed; zero-divisor behavior remains UNVERIFIED."), recip_docs)
add("Fixed::ReciprocalUnsigned16", "0x001069f8", "0x80ae2f3c", "FixedReciprocalUnsigned16", "scalar", "PROBABLE", "SAME",
    ["Threshold ladder 10000/40000/100000/400000/1000000/4000000 matches the documented ARM family",
     "Index shifts 0,2,4,6,8,10,12 and result shifts +2,0,-2,-4,-6,-8,-10 match"],
    ["reciprocal_callers.json", "anchor_scan.json", "table_anchors.tsv"], "Uses the byte-identical 65536-entry reciprocal table through 0x80a23c5c.", recip_docs)
add("Fixed::ReciprocalSigned16", "0x001069a8", "0x80a57188", "FixedReciprocalSigned16_Inlined", "scalar", "PROBABLE", "SAME",
    ["Documented signed wrapper negates reciprocal(-value) when value < 1",
     "MIPS consumer implements both branches around unsigned16 calls at 0x80a57188 and 0x80a57198"],
    ["signed_reciprocal_inline.json", "reciprocal_call_sites.json"], inline_notes("The signed wrapper is folded into the consumer; the unsigned ladder remains outlined."), recip_docs)
add("Fixed::ReciprocalUnsigned17", "0x00106b90", "0x80ae2e7c", "FixedReciprocalUnsigned17", "scalar", "PROBABLE", "SAME",
    ["Threshold ladder 20000/80000/200000/800000 matches the documented ARM family",
     "Index shifts 1,3,5,7,9 and result shifts +1,-1,-3,-5,-7 match"],
    ["reciprocal_callers.json", "anchor_scan.json", "table_anchors.tsv"], "Uses the byte-identical reciprocal table; 0x80ae2d94 has an extra range and is a different sibling.", recip_docs)
add("Fixed::ReciprocalSigned17", "0x00106d64", "0x80a5b7b0", "FixedReciprocalSigned17_Inlined", "scalar", "PROBABLE", "SAME",
    ["Documented signed wrapper negates reciprocal(-value) when value < 1",
     "MIPS BSP consumer has the exact negative/positive branches around calls at 0x80a5b7b0 and 0x80a5b7c0"],
    ["signed_reciprocal_inline.json", "reciprocal_call_sites.json"], inline_notes("Equivalent folded signed wrappers also occur in nearby BSP routines."), recip_docs)

# Vec2 and Vec3.
add("FixedVec2::Length", "0x00061bf8", None, "LengthVec2", "vector", "SPECULATIVE", "UNRESOLVED",
    ["ARM computes x*x+y*y with separate FixedMultiply calls and then FixedSqrt",
     "FixedSqrt caller and complete multiply scans did not isolate a two-component standalone body"],
    ["scalar_candidates_a.json", "mult_full.json", "mflo_full.json", "mfhi_candidates.json", "functions_80a45_49.json"],
    "NEXT STEP: trace the ARM GameUIDlg_RenderMap caller to its MIPS counterpart and inspect the expected inline length calculation, outlined thunks, and moved uncalled bodies before proposing an address.")
add("FixedVec2::Dot", "0x00061ca0", None, "DotVec2", "vector", "SPECULATIVE", "UNRESOLVED",
    ["ARM computes two separate fixed products and one wrapped add",
     "No two-component body was distinguishable from larger dot/transform routines in the complete scans"],
    ["mult_full.json", "mflo_full.json", "mfhi_candidates.json", "vector_late_candidates.json"],
    "NEXT STEP: trace the shared ARM GameUIDlg_RenderMap call site and inspect inlined Vec2 dot arithmetic and any moved/thunked body; do not reuse Vec3/Vec4 dot functions.")
add("FixedVec2::SquaredLength", "0x0012968c", "0x80a43140", "SquaredLengthVec2_Inlined", "vector", "PROBABLE", "SAME",
    ["ARM NormalizeVec2 calls SquaredLength before InverseSqrt",
     "MIPS NormalizeVec2 begins with inline x*x+y*y before jal FixedInverseSqrt"],
    ["normalize2_80a43140.asm.json", "vector_candidates_a.json"], inline_notes("The two squares are folded into normalization."))
add("FixedVec2::Normalize", "0x00129200", "0x80a43140", "NormalizeVec2", "vector", "CONFIRMED", "SAME",
    ["Computes inverse sqrt of x*x+y*y and scales X then Y",
     "Two-component loads/stores and FixedInverseSqrt call match the ARM call sequence"],
    ["normalize2_80a43140.asm.json", "vector_candidates_a.json"], "MIPS body is 0x80a43140..0x80a43303.")
add("FixedVec2::TransformMatrix", "0x001292a0", "0x80a43304", "TransformVec2", "vector", "CONFIRMED", "SAME",
    ["Rows (0,4)+12 and (1,5)+13 match native matrix storage",
     "Separate fixed multiplies/adds and two output stores match ARM"],
    ["transform2_80a43304.asm.json", "vector_candidates_a.json"], "Offsets were re-derived from MIPS lw/sw instructions.")
add("FixedVec2::TransformPerspective", "0x001293c0", "0x80a43510", "TransformPerspectiveVec2", "vector", "CONFIRMED", "SAME",
    ["W uses entries 3,7,15 and is computed before affine rows",
     "Reciprocal-w scaling and X/Y output order match after normalizing division helpers"],
    ["perspective2_80a43510.asm.json", "vector_candidates_a.json"], "Division-helper implementation is covered separately by A2-G-011.")
add("FixedVec2::TransformDirection", "0x0012959c", "0x80a43984", "TransformDirectionVec2", "vector", "CONFIRMED", "SAME",
    ["Rows (0,4) and (1,5) have no translation term",
     "Separate products and wrapped adds match the ARM body"],
    ["vector_candidates_a.json"], "No matrix translation offsets are read.")
add("FixedVec3::Dot", "0x00127e84", "0x80a44204", "DotVec3", "vector", "CONFIRMED", "REWRITE",
    ["Three XYZ component pairs and output offset zero match",
     "ARM uses one signed 64-bit accumulation; MIPS truncates each limb-based fixed product before addition"],
    ["scalar_candidates_a.json", "dot3_80a44204.asm.json"], "The arithmetic-order difference is explicit; direction is unknown pending independent chronology.")
add("FixedVec3::Cross", "0x00127ec0", "0x80a4438c", "CrossVec3", "vector", "CONFIRMED", "SAME",
    ["Minors y*z-z*y, z*x-x*z, x*y-y*x match",
     "Separate fixed products and wrapped subtraction stores at 0x80a4465c/68/74 match ARM"],
    ["cross3_80a4438c.asm.json", "vector_candidates_a.json"], "Fifteen callers include LookAt, PointCloud, and SegmentIntersection neighborhoods.")
add("FixedVec3::Length", "0x00127a04", "0x80a43b80", "LengthVec3Robust", "vector", "CONFIRMED", "SAME",
    ["Robust magnitude scaling, variable arithmetic shifts, FixedSqrt, and final left shift match",
     "Three component accesses and the same overflow-avoidance structure corroborate the identity"],
    ["length3_80a43b80.asm.json", "scalar_candidates_a.json"], "Variable-shift count differences are recorded separately at the primitive rows.")
add("FixedVec3::Normalize", "0x00127b90", "0x80a43d38", "NormalizeVec3Robust", "vector", "CONFIRMED", "SAME",
    ["Robust norm/InverseSqrt structure and three scaled outputs match",
     "MIPS offsets 0,4,8 and 48 callers corroborate the identity"],
    ["scalar_candidates_a.json"], "No RTTI or class-name inference was used.")
add("FixedVec3::TransformPerspective", "0x00128a1c", "0x80a46168", "TransformPerspectiveVec3", "vector", "CONFIRMED", "SAME",
    ["W uses entries 3,7,11,15 and is evaluated before the affine rows",
     "Reciprocal-w scaling of X/Y/Z and translation entries 12/13/14 match"],
    ["transform3_gap_candidates.json"], "Division helpers are normalized before classing the high-level formula.")
add("FixedVec3::TransformDirection", "0x00128d5c", "0x80a46940", "TransformDirectionVec3", "vector", "CONFIRMED", "SAME",
    ["Rows (0,4,8), (1,5,9), (2,6,10) have no translation",
     "Separate fixed products and additions match ARM"],
    ["vector_late_candidates.json", "transform3_gap_candidates.json"], "Nine products and three output stores were checked.")
add("FixedVec3::TransformMatrix", "0x00128944", "0x80a45ce8", "TransformVec3", "vector", "CONFIRMED", "REWRITE",
    ["Affine rows and translation entries 12/13/14 match",
     "ARM accumulates each row in signed 64-bit before extraction; MIPS performs separate fixed products before addition"],
    ["scalar_candidates_b.json"], "The row-level truncation-order difference is explicit; direction is unknown.")

# Matrix operations.
add("Matrix4::Multiply", "0x0011ac98", "0x80a27348", "Matrix4_Multiply", "matrix", "CONFIRMED", "REWRITE",
    ["Three-argument output/left/right signature and 64 products match",
     "MIPS calls the 16-scalar store helper at 0x80a292fc, where ARM calls Matrix4_SetValues",
     "ARM 64-bit per-output accumulation is replaced by per-product fixed truncation before addition"],
    ["unproject_and_small_matrix.json", "multiply_candidates.json", "matrix_store_helper.json", "reciprocal_call_sites.json"],
    "Use 0x80a27348, not the two-argument in-place 0x80a25370 body. Arithmetic-order delta is proposed with unknown direction.")
add("Matrix4::Identity", "0x0011b110", "0x80a29338", "Matrix4_Identity", "matrix", "CONFIRMED", "SAME",
    ["Diagonal entries 0,5,10,15 are 0x10000 and all others zero",
     "Sixteen stores and return-output behavior match"],
    ["unproject_and_small_matrix.json", "multiply_candidates.json"], "Native body is 0x80a29338..0x80a29383.")
add("Matrix2x2::Determinant", "0x0011b804", "0x80a293ec", "Determinant2x2_Inlined", "matrix", "PROBABLE", "SAME",
    ["ARM full determinant reaches 2x2 minors through 3x3 expansion",
     "MIPS first minor computes m10*m15-m14*m11 at 0x80a293ec..0x80a294ac"],
    ["determinant_80a29384.asm.json", "multiply_candidates.json"], inline_notes("The two products and subtraction are visible in the first cofactor tree."))
add("Matrix3x3::Determinant", "0x0011b708", "0x80a29384", "Determinant3x3_Inlined", "matrix", "PROBABLE", "SAME",
    ["ARM full determinant calls the nine-scalar 3x3 primitive",
     "MIPS expands the same three 2x2 minors, coefficient products, subtraction, and addition inline starting at 0x80a29384"],
    ["determinant_80a29384.asm.json", "multiply_candidates.json"], inline_notes("The first cofactor tree precedes multiplication by matrix entry zero."))
add("Matrix4::Determinant", "0x0011b370", "0x80a29384", "Matrix4_Determinant", "matrix", "CONFIRMED", "SAME",
    ["Four cofactor expansions use the same native matrix indices and signs",
     "Separate fixed minor/product arithmetic and final wrapped sum match after inlining"],
    ["determinant_80a29384.asm.json", "multiply_candidates.json"], "No standalone-minor callees remain in the MIPS body.")
add("Matrix4::Transpose", "0x0011b874", "0x80a2a69c", "Matrix4_Transpose", "matrix", "CONFIRMED", "SAME",
    ["Separate-output order is [0,4,8,12,1,5,9,13,2,6,10,14,3,7,11,15]",
     "In-place branch performs all six full-4x4 swaps, distinguishing it from Transpose3x3"],
    ["unproject_and_small_matrix.json", "matrix_scale_candidates.json"], "Corrects the initial candidate label: this is the full transpose.")
add("Matrix4::Transpose3x3", "0x0011bbac", "0x80a2a790", "Matrix4_Transpose3x3", "matrix", "CONFIRMED", "SAME",
    ["Dry-run body transposes only upper-left indices in separate-output mode and preserves the other seven",
     "In-place swaps include the intentional extra entries 7 and 13 at 0x80a2a7c8..0x80a2a7d8"],
    ["gap_80a2a790.dryrun.json"], "Undefined body recovered with disassemble_bytes dry_run=true; no native edit was made.")
add("Matrix4::Inverse", "0x0011be64", "0x80a2a864", "Matrix4_Inverse", "matrix", "CONFIRMED", "SAME",
    ["Full cofactor expansion calls the same determinant body 0x80a29384",
     "All 16 cofactor/inverse-determinant outputs are written in native order after division-helper normalization"],
    ["multiply_candidates.json", "matrix_scale_candidates.json"], "External zero-divisor outcomes remain UNVERIFIED.")
add("Matrix4::InvertInto", "0x001291c8", "0x80a46fe8", "Matrix4_InvertInto_Inlined", "matrix", "PROBABLE", "SAME",
    ["ARM Unproject zero-initializes output then calls full Inverse",
     "MIPS Unproject repeats Matrix4_Zero at 0x80ae217c followed by 0x80a2a864 before each affine transform"],
    ["unproject_and_small_matrix.json", "matrix_store_helper.json", "reciprocal_call_sites.json"],
    inline_notes("The wrapper is folded into each of four inverse/transform stages."))
add("Matrix4::Inverse3x3", "0x0011cc90", "0x80a2f45c", "Matrix4_Inverse3x3", "matrix", "CONFIRMED", "SAME",
    ["Abs determinant threshold 0x28f selects the copy-input path",
     "Only the upper-left nine inverse outputs are computed on the non-fallback path"],
    ["matrix_scale_candidates.json", "projection_candidates.json"], "Portable zero-initialization of the other seven entries is not used as native evidence.")
add("Matrix4::SetTranslation", "0x0011d698", "0x80a309c4", "TranslationMatrix", "matrix", "CONFIRMED", "SAME",
    ["Dry-run stores identity diagonal and X/Y/Z at offsets 0x30/0x34/0x38",
     "Entry 15 is 0x10000 in the jr delay slot"],
    ["gap_80a309c4.dryrun.json"], "Undefined 76-byte factory recovered with dry_run=true; no native edit was made.")
add("Matrix4::SetScale", "0x0011d3f0", "0x80a3094c", "ScaleMatrix", "matrix", "CONFIRMED", "SAME",
    ["Dry-run stores X/Y/Z at entries 0/5/10 and zero elsewhere except entry 15",
     "Entry 15 is 0x10000 in the jr delay slot"],
    ["gap_80a3094c.dryrun.json"], "Undefined 76-byte factory recovered with dry_run=true; no native edit was made.")
add("Matrix4::LookAt", "0x0012116c", "0x80a37bf0", "LookAt", "matrix", "CONFIRMED", "SAME",
    ["Forward is normalize(target-position), right=up cross forward",
     "Raw signed <=0x4000 fallback, shift-left-8, second normalize, and negative dot translations match"],
    ["lookat_projection_candidates.json"], "Matrix offsets and vector layouts were re-derived from MIPS accesses.")
add("Matrix4::LookAtNegativeZ", "0x001214b8", "0x80a37dec", "LookAtNegativeZ", "matrix", "CONFIRMED", "SAME",
    ["Forward is normalize(position-target), opposite the positive-Z body",
     "No right-vector fallback occurs; dot/cross/normalize call neighborhood matches"],
    ["lookat_projection_candidates.json"], "Distinct body at 0x80a37dec..0x80a37f7f.")
add("TransformVec4", "0x00127678", "0x80a4886c", "TransformVec4", "matrix", "CONFIRMED", "SAME",
    ["Sixteen products compute four homogeneous outputs",
     "Strided rows (0,4,8,12), (1,5,9,13), (2,6,10,14), (3,7,11,15) match"],
    ["vector_late_candidates.json", "transform3_gap_candidates.json"], "This corrects the initial ambiguous 0x80a35ff0 candidate, which is RotateQuaternion.")
add("TransformInverse", "0x00130414", "0x80a3afec", "TransformInverse", "matrix", "CONFIRMED", "SAME",
    ["Calls full inverse 0x80a2a864 before transformation",
     "Uses contiguous inverse entries 0..3, 4..7, 8..11, 12..15 for X/Y/Z/W rather than TransformVec4"],
    ["lookat_projection_candidates.json"], "The contiguous-row behavior was checked in the MIPS body.")
add("Matrix4::AxesMatrix", "0x000ec4a4", None, "AxesMatrix", "matrix", "SPECULATIVE", "UNRESOLVED",
    ["Documented ARM body interleaves three axis vectors without normalization",
     "LookAt and nearby matrix factories contain their own stores but do not establish this standalone root"],
    ["lookat_projection_candidates.json", "function_mid_neighborhoods.txt", "function_low_neighborhoods.txt"],
    "NEXT STEP: A1 should curate 0x000ec4a4 and its callers; A2 can then trace the expected caller and search inlined interleaved stores, undefined gaps, thunks, and moved bodies before assigning a MIPS address.", DOCS)
add("Matrix4::SetValues", "0x00123f80", "0x80ae285c", "MatrixFromValues", "matrix", "CONFIRMED", "SAME",
    ["ARM Matrix4::Multiply calls Matrix4_SetValues after computing 16 scalars",
     "MIPS 0x80a27348 calls 0x80ae285c with output plus 16 scalars at 0x80a292fc",
     "The helper stores all 16 arguments at increasing offsets 0..0x3c"],
    ["matrix_store_helper.json", "unproject_and_small_matrix.json", "reciprocal_call_sites.json", "Reverse_Docs/engine/soft3d_sdk_inventory.md"],
    "This is a core value-store helper, not a CRT/compiler helper.", native_arm("0x0011ac98"))
add("QuaternionToMatrix", "0x0012c47c", "0x80a4118c", "QuaternionToMatrix", "quaternion", "PROBABLE", "SAME",
    ["Doubled quaternion products and 0x10000-minus diagonal terms match the documented unit conversion",
     "Homogeneous entries include m15=0x10000, distinguishing it from general QuaternionRotationMatrix"],
    ["fn_80a4118c.json", "vector_late_candidates.json"], "The general squared-norm factory is 0x80a37548; the in-place quaternion mutation is 0x80a35ff0.", DOCS)

# Projection and geometry follow-up.
add("OrthographicMatrix", "0x00121738", "0x80a37f80", "OrthographicMatrix", "projection", "CONFIRMED", "SAME",
    ["2/width, 2/height, and 1/(far-near) match",
     "Translation is -near*depth and matrix w convention matches after division-helper normalization"],
    ["lookat_projection_candidates.json"], "Negative-depth and off-center variants are cached but outside this denominator.")
add("PerspectiveTanMatrixPositiveDepth", "0x001223ac", "0x80a38b98", "PerspectiveTanMatrixPositiveDepth", "projection", "CONFIRMED", "SAME",
    ["Reciprocal tangent half-angle and aspect division match",
     "m11=0x10000, far/(far-near), and translation -near*depth match"],
    ["perspective_tan_positive_80a38b98.asm.json", "lookat_projection_candidates.json"], "The negative-depth MIPS body is 0x80a38dd0 and is outside this denominator.")
add("ViewportMatrix", "0x00123564", "0x80a39e50", "ViewportMatrix", "projection", "CONFIRMED", "SAME",
    ["Integer half-width/height truncation precedes fixed conversion",
     "m10=far-near is not rescaled and viewport translations match"],
    ["lookat_projection_candidates.json"], "Native matrix stores were checked directly.")
add("Plane::FromPointNormal", "0x0012ac38", "0x80a42170", "PlaneFromPointNormal_Inlined", "geometry", "PROBABLE", "REWRITE",
    ["ARM SegmentIntersection calls PlaneFromPointNormal after constructing its normal",
     "MIPS SegmentIntersection zeroes/copies the plane, calls DotVec3 at 0x80a421b8, negates at 0x80a421c4, and stores distance"],
    ["segment_80a420d8.asm.json", "vector_candidates_a.json"], inline_notes("The plane construction is folded into SegmentIntersection; its dot product inherits the separate-product rewrite."))
add("Plane::Distance", "0x00081298", "0x80a41ef4", "PlaneDistance_Inlined", "geometry", "PROBABLE", "REWRITE",
    ["ARM PlaneDistanceAndProject calls PlaneDistance",
     "MIPS calls DotVec3 at 0x80a41ef4 then adds plane offset 0xc at 0x80a41f04"],
    ["plane_project_80a41ec4.asm.json", "vector_candidates_a.json"], inline_notes("The dot/add helper is inlined and inherits DotVec3's per-product accumulation order."))
add("FixedVec3::Slide", "0x0012ab14", "0x80a42f2c", "Slide", "geometry", "CONFIRMED", "SAME",
    ["Computes value-normal*dot(value,normal)*0x1028f",
     "Exact 0x1028f factor and three output components match"],
    ["scalar_candidates_b.json", "const_1028f.json"], "The rare factor is preserved exactly.")
add("ResetBounds", "0x00126968", "0x80a22cf0", "ResetBounds", "geometry", "CONFIRMED", "SAME",
    ["Minima are +0x270f0000 and maxima are -0x270f0000",
     "Six component stores at native offsets 0..0x14 match"],
    ["vector_candidates_a.json", "lui_270f.json", "lui_d8f1.json"], "Uses native sentinels rather than host INT32 limits.")
add("FixedVec3::Project", "0x00128f50", "0x80a46da8", "Project", "geometry", "PROBABLE", "SAME",
    ["Constructs local Vec4 (x,y,z,0), then applies world/view/projection through 0x80a4886c",
     "Divides XYZ by computed w and finishes with affine viewport transform 0x80a45ce8"],
    ["vector_late_candidates.json", "transform3_gap_candidates.json"], "Identity-matrix zero-w behavior remains UNVERIFIED.", DOCS)
add("FixedVec3::Unproject", "0x0012907c", "0x80a46fe8", "Unproject", "geometry", "PROBABLE", "SAME",
    ["Applies affine inverse viewport/projection/view/world in that order",
     "Each stage zero-initializes a matrix, calls full inverse, then affine TransformVec3; no final homogeneous divide"],
    ["unproject_and_small_matrix.json", "matrix_store_helper.json"], "The four inverse-wrapper stages also support A2-G-056.", DOCS)


def validate():
    expected_keys = ["id", "arm_addr", "mips_addr", "class_method", "proposed_name", "subsystem",
                     "match", "class", "direction", "evidence_refs", "portable_impact",
                     "actions_applied", "status", "owner", "notes"]
    assert len(rows) == 75, len(rows)
    assert len({r["arm_addr"] for r in rows}) == 75
    assert all(list(r) == expected_keys for r in rows)
    assert [r["id"] for r in rows] == [f"A2-G-{i:03d}" for i in range(1, 76)]
    address = re.compile(r"^0x[0-9a-f]{8}$")
    for row in rows:
        assert address.match(row["arm_addr"]), row["id"]
        assert row["mips_addr"] is None or address.match(row["mips_addr"]), row["id"]
        assert row["owner"] == "A2" and row["status"] == "proposed"
        assert row["actions_applied"] == [] and row["portable_impact"] == "none"
        assert row["match"]["confidence"] in {"CONFIRMED", "PROBABLE", "SPECULATIVE"}
        assert row["class"] in {"SAME", "REWRITE", "UNRESOLVED"}
        assert row["direction"] == ("n/a" if row["class"] == "SAME" else "unknown")
        assert row["match"]["anchors"] and row["evidence_refs"]
        if row["class"] == "UNRESOLVED":
            assert row["match"]["confidence"] == "SPECULATIVE"
            assert "NEXT STEP:" in row["notes"], row["id"]
        else:
            assert row["match"]["confidence"] in {"CONFIRMED", "PROBABLE"}
            assert row["mips_addr"] is not None
        for ref in row["evidence_refs"]:
            assert (ROOT / ref).is_file(), (row["id"], ref)
    # All resolved exact-entry cached names are still Ghidra defaults. Inline sites may be inside a body.
    names = {}
    for path in (ROOT / GEO).glob("*.json"):
        try:
            data = json.loads(path.read_text())
        except Exception:
            continue
        values = []
        if isinstance(data, dict) and isinstance(data.get("functions"), dict):
            values.extend(data["functions"].values())
        elif isinstance(data, dict) and data.get("entry_point"):
            values.append(data)
        for value in values:
            if not isinstance(value, dict):
                continue
            entry = value.get("entry_point") or value.get("address")
            name = value.get("name")
            if entry and name:
                names[entry.lower()] = name
    conflicts = []
    for row in rows:
        if row["class"] == "UNRESOLVED" or row["mips_addr"] is None:
            continue
        current = names.get(row["mips_addr"][2:].lower())
        if current and not current.startswith("FUN_") and current != row["proposed_name"]:
            conflicts.append({"id": row["id"], "mips_addr": row["mips_addr"],
                              "current_name": current, "proposed_name": row["proposed_name"]})
    assert not conflicts, conflicts
    assert not any(r["class"] in {"ARM-ONLY", "MIPS-ONLY", "RUNTIME"} for r in rows)


def emit():
    validate()
    OUT.mkdir(parents=True, exist_ok=True)
    for count, name in [(25, "mips_geometry_matches.checkpoint-025.jsonl"),
                        (50, "mips_geometry_matches.checkpoint-050.jsonl"),
                        (75, "mips_geometry_matches.jsonl")]:
        text = "".join(json.dumps(r, separators=(",", ":"), ensure_ascii=False) + "\n" for r in rows[:count])
        (OUT / name).write_text(text)
    confidence = Counter(r["match"]["confidence"] for r in rows)
    classes = Counter(r["class"] for r in rows)
    resolved = len(rows) - classes["UNRESOLVED"]
    lines = [
        "# B03 ARM/A320 geometry/math first-pass proposals", "",
        "This package contains 75 A2 proposals for `/7days_a320.bin`. All rows are `status=proposed`, "
        "`owner=A2`, and `actions_applied=[]`. No native writeback, ledger merge, documentation edit, "
        "or portable-source edit was performed. Proposed classes are triage pending A0 merge and A3 "
        "semantic validation; directions remain `unknown` except `n/a` for SAME.", "",
        "## Coverage", "",
        f"- Denominator: **75 targets**; **{resolved} resolved correspondences** and "
        f"**{classes['UNRESOLVED']} unresolved** ({resolved / len(rows) * 100:.2f}% resolved, 100% triaged).",
        "- Composition: 58 primary non-runtime roots, seven projection/geometry follow-ups, "
        "AxesMatrix/MatrixFromValues, five reciprocal helpers, QuaternionToMatrix, and Project/Unproject.",
        f"- Confidence: {dict(sorted(confidence.items()))}.",
        f"- Proposed classes: {dict(sorted(classes.items()))}.",
        "- Fixed64, soft-float, CRT, and compiler helpers are excluded as RUNTIME. The ARM Fixed64 "
        "divide siblings at 0x0009c608 and 0x0009b908 are therefore not denominator rows.",
        "- Inline rows identify instruction-level correspondences. They are comment-only candidates "
        "and do not assert standalone helper bodies or rename their containing functions.", "",
        "## Verified table anchors", "",
        "| Table | ARM | A320 | Entries / bytes | SHA-256 |",
        "|---|---:|---:|---:|---|",
        "| Sine | `0x001a0080` | `0x80b2b850` | 2049 / 8196 | `0baa3c2552e8890f9bb369790d13b06b070da5e50e035dbe31b37413e05dc14a` |",
        "| Tangent | `0x001a2084` | `0x80b2d854` | 2049 / 8196 | `57b70bc252ea593be08d5538a7d3314c53bd2e723bded9cc127b41cf2f00d3c3` |",
        "| Reciprocal | `0x00160080` | `0x80aeb850` | 65536 / 262144 | `fa2fc3c28cd4b018701f321a7d3ae83f09352eb69da1805648818424e77861e3` |",
        "", "All three tables are exact byte matches across ARM, A320, and the portable includes. "
        "Canonical binary hashes and scan details are in `.agent_work/a320/geometry/anchor_scan.json`; "
        "table references are in `table_xrefs.json` and `table_anchors.tsv`.", "",
        "Additional anchors include Random's `0x343fd/0x269ec3`, Slide's `0x1028f`, "
        "Inverse3x3/Distance thresholds `0x28f`, bounds sentinels `0x270f0000/0xd8f10000`, "
        "and the exact projection/matrix store layouts. Three undefined MIPS bodies were inspected "
        "with `disassemble_bytes dry_run=true`: Transpose3x3 `0x80a2a790`, ScaleMatrix `0x80a3094c`, "
        "and TranslationMatrix `0x80a309c4`.", "",
        "## MIPS review checklist", "",
        "The mapping pass applied all mandatory pitfalls: delay slots were assigned to their branch "
        "sites; Ghidra delay-slot lifting was checked against disassembly; no PC-anchor/bal phantom "
        "functions were introduced; sign-extended immediates and `lui` compensation were normalized; "
        "any unaligned `lwl/lwr` pairs would be merged before deriving offsets; `mult/div` HI/LO and "
        "signedness were checked with complete, non-truncated scans (2075 `mult`, 2074 `mflo`, 107 "
        "`mfhi`, 41 `div`, 22 `divu`); `slt/sltu` plus branches were used instead of ARM flag intuition; "
        "`$zero` and pseudo-ops were normalized; MIPS32 little-endian/no-FPU and soft-float RUNTIME "
        "boundaries were preserved; inlining/outlining/thunks/moved bodies were considered without "
        "making ONLY claims; save/frame patterns were not treated as deltas; and table/instruction "
        "bytes were decoded little-endian. Struct offsets come from MIPS loads/stores, not RTTI or "
        "ARM padding assumptions.", "",
        "## Row inventory", "",
        "Detailed anchors, notes, and evidence paths are in the JSONL. `inline` in the MIPS column "
        "marks an instruction-level site; `—` marks an unresolved address.", "",
        "| ID | Method | ARM | MIPS | Class | Confidence |",
        "|---|---|---:|---:|---|---|",
    ]
    for row in rows:
        mips = row["mips_addr"] or "—"
        if row["proposed_name"].endswith("_Inlined"):
            mips += " inline"
        lines.append(f"| {row['id']} | {row['class_method']} | `{row['arm_addr']}` | "
                     f"`{mips}` | {row['class']} | {row['match']['confidence']} |")
    lines += ["", "## Unresolved targets and next steps", ""]
    for row in rows:
        if row["class"] != "UNRESOLVED":
            continue
        lines.append(f"### {row['id']} — {row['class_method']} ({row['arm_addr']})")
        lines.append("")
        lines.append(row["notes"])
        lines.append("")
        lines.append("Evidence: " + ", ".join(f"`{ref}`" for ref in row["evidence_refs"]))
        lines.append("")
    lines += [
        "## Artifacts and validation", "",
        "- `.agent_work/outbox/A2/mips_geometry_matches.checkpoint-025.jsonl`: rows 1–25.",
        "- `.agent_work/outbox/A2/mips_geometry_matches.checkpoint-050.jsonl`: rows 1–50.",
        "- `.agent_work/outbox/A2/mips_geometry_matches.jsonl`: all 75 rows.",
        "- `.agent_work/outbox/A2/mips_geometry_matches.md`: this summary.",
        "- `.agent_work/a320/geometry/build_proposals.py`: deterministic generator and validator.",
        "", "Validation checks sequential IDs, exact shared keys, address forms, non-null evidence "
        "arrays and existing evidence files, unresolved NEXT STEP text, SAME/direction rules, "
        "checkpoint prefixes, duplicate ARM roots, and cached current-name conflicts. No conflicts "
        "were found, so `geometry_conflicts.jsonl` was not created. The negative-depth "
        "orthographic/perspective-tangent variants were bounded by the 75-row cap; both have cached "
        "candidates but no rows in this denominator. Project and Unproject are included as rows 074–075.", "",
    ]
    (OUT / "mips_geometry_matches.md").write_text("\n".join(lines))
    print(json.dumps({"rows": len(rows), "resolved": resolved, "confidence": confidence,
                      "classes": classes, "checkpoints": [25, 50], "conflicts": 0}, default=dict, indent=2))


if __name__ == "__main__":
    emit()
