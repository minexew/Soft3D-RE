# B03 ARM/A320 geometry/math first-pass proposals

This package contains 75 A2 proposals for `/7days_a320.bin`. All rows are `status=proposed`, `owner=A2`, and `actions_applied=[]`. No native writeback, ledger merge, documentation edit, or portable-source edit was performed. Proposed classes are triage pending A0 merge and A3 semantic validation; directions remain `unknown` except `n/a` for SAME.

## Coverage

- Denominator: **75 targets**; **70 resolved correspondences** and **5 unresolved** (93.33% resolved, 100% triaged).
- Composition: 58 primary non-runtime roots, seven projection/geometry follow-ups, AxesMatrix/MatrixFromValues, five reciprocal helpers, QuaternionToMatrix, and Project/Unproject.
- Confidence: {'CONFIRMED': 38, 'PROBABLE': 32, 'SPECULATIVE': 5}.
- Proposed classes: {'REWRITE': 10, 'SAME': 60, 'UNRESOLVED': 5}.
- Fixed64, soft-float, CRT, and compiler helpers are excluded as RUNTIME. The ARM Fixed64 divide siblings at 0x0009c608 and 0x0009b908 are therefore not denominator rows.
- Inline rows identify instruction-level correspondences. They are comment-only candidates and do not assert standalone helper bodies or rename their containing functions.

## Verified table anchors

| Table | ARM | A320 | Entries / bytes | SHA-256 |
|---|---:|---:|---:|---|
| Sine | `0x001a0080` | `0x80b2b850` | 2049 / 8196 | `0baa3c2552e8890f9bb369790d13b06b070da5e50e035dbe31b37413e05dc14a` |
| Tangent | `0x001a2084` | `0x80b2d854` | 2049 / 8196 | `57b70bc252ea593be08d5538a7d3314c53bd2e723bded9cc127b41cf2f00d3c3` |
| Reciprocal | `0x00160080` | `0x80aeb850` | 65536 / 262144 | `fa2fc3c28cd4b018701f321a7d3ae83f09352eb69da1805648818424e77861e3` |

All three tables are exact byte matches across ARM, A320, and the portable includes. Canonical binary hashes and scan details are in `.agent_work/a320/geometry/anchor_scan.json`; table references are in `table_xrefs.json` and `table_anchors.tsv`.

Additional anchors include Random's `0x343fd/0x269ec3`, Slide's `0x1028f`, Inverse3x3/Distance thresholds `0x28f`, bounds sentinels `0x270f0000/0xd8f10000`, and the exact projection/matrix store layouts. Three undefined MIPS bodies were inspected with `disassemble_bytes dry_run=true`: Transpose3x3 `0x80a2a790`, ScaleMatrix `0x80a3094c`, and TranslationMatrix `0x80a309c4`.

## MIPS review checklist

The mapping pass applied all mandatory pitfalls: delay slots were assigned to their branch sites; Ghidra delay-slot lifting was checked against disassembly; no PC-anchor/bal phantom functions were introduced; sign-extended immediates and `lui` compensation were normalized; any unaligned `lwl/lwr` pairs would be merged before deriving offsets; `mult/div` HI/LO and signedness were checked with complete, non-truncated scans (2075 `mult`, 2074 `mflo`, 107 `mfhi`, 41 `div`, 22 `divu`); `slt/sltu` plus branches were used instead of ARM flag intuition; `$zero` and pseudo-ops were normalized; MIPS32 little-endian/no-FPU and soft-float RUNTIME boundaries were preserved; inlining/outlining/thunks/moved bodies were considered without making ONLY claims; save/frame patterns were not treated as deltas; and table/instruction bytes were decoded little-endian. Struct offsets come from MIPS loads/stores, not RTTI or ARM padding assumptions.

## Row inventory

Detailed anchors, notes, and evidence paths are in the JSONL. `inline` in the MIPS column marks an instruction-level site; `—` marks an unresolved address.

| ID | Method | ARM | MIPS | Class | Confidence |
|---|---|---:|---:|---|---|
| A2-G-001 | Fixed::Multiply | `0x00011158` | `0x80a443c4 inline` | REWRITE | PROBABLE |
| A2-G-002 | Fixed::Add | `0x000111e4` | `0x80a433fc inline` | SAME | PROBABLE |
| A2-G-003 | Fixed::Subtract | `0x00011608` | `0x80a4465c inline` | SAME | PROBABLE |
| A2-G-004 | Fixed::Negate | `0x000116c8` | `0x80a241b4 inline` | SAME | PROBABLE |
| A2-G-005 | Fixed::AbsValue | `0x000115d0` | `0x80a42434 inline` | SAME | PROBABLE |
| A2-G-006 | Fixed::Equal | `0x000114dc` | `—` | UNRESOLVED | SPECULATIVE |
| A2-G-007 | Fixed::Greater | `0x0001151c` | `0x80a234d8 inline` | SAME | PROBABLE |
| A2-G-008 | Fixed::LessEqual | `0x00011654` | `0x80a41f10 inline` | SAME | PROBABLE |
| A2-G-009 | Fixed::GreaterEqual | `0x00013ab4` | `0x80a4271c inline` | SAME | PROBABLE |
| A2-G-010 | Fixed::Less | `0x0001de6c` | `0x80a42440 inline` | SAME | PROBABLE |
| A2-G-011 | Fixed::Divide | `0x0001deac` | `0x80a43634 inline` | REWRITE | PROBABLE |
| A2-G-012 | Fixed::ShiftLeft | `0x000e7a88` | `0x80a43d18 inline` | REWRITE | PROBABLE |
| A2-G-013 | Fixed::ShiftRight | `0x00011230` | `0x80a43c0c inline` | REWRITE | PROBABLE |
| A2-G-014 | Fixed::Sqrt | `0x00124244` | `0x80a23c74` | SAME | CONFIRMED |
| A2-G-015 | Fixed::InverseSqrt | `0x00124870` | `0x80a23ee4` | SAME | CONFIRMED |
| A2-G-016 | Fixed::Sin | `0x00061b38` | `0x80a311ec inline` | SAME | PROBABLE |
| A2-G-017 | Fixed::Cos | `0x00061ac4` | `0x80a31204 inline` | SAME | PROBABLE |
| A2-G-018 | Fixed::CosLookup | `0x00061af4` | `0x80a31204 inline` | SAME | PROBABLE |
| A2-G-019 | Fixed::SinLookup | `0x00124e78` | `0x80a24174` | SAME | CONFIRMED |
| A2-G-020 | Fixed::Tan | `0x00124fb0` | `0x80a24220` | SAME | CONFIRMED |
| A2-G-021 | Fixed::TanDuplicate | `0x001240e8` | `0x80a38bd8 inline` | SAME | PROBABLE |
| A2-G-022 | GetPow2 | `0x0012a0e4` | `0x80a4266c` | SAME | CONFIRMED |
| A2-G-023 | ConvPow2 | `0x0012a17c` | `0x80a426ac` | SAME | CONFIRMED |
| A2-G-024 | RandomGenerator::SetSeed | `0x0009a270` | `0x80a03e10` | SAME | CONFIRMED |
| A2-G-025 | RandomGenerator::Next | `0x0009a29c` | `0x80a03e18` | SAME | CONFIRMED |
| A2-G-026 | PackRgb565 | `0x0001dda4` | `0x80a0cf98 inline` | SAME | PROBABLE |
| A2-G-027 | PackRgb565Void | `0x00061d0c` | `0x80a0cf98 inline` | SAME | PROBABLE |
| A2-G-028 | TwistShader::ExpandRgb565 | `0x000e4990` | `—` | UNRESOLVED | SPECULATIVE |
| A2-G-029 | Fixed::ReciprocalQuarter | `0x000afce8` | `0x80a21d48 inline` | REWRITE | PROBABLE |
| A2-G-030 | Fixed::ReciprocalUnsigned16 | `0x001069f8` | `0x80ae2f3c` | SAME | PROBABLE |
| A2-G-031 | Fixed::ReciprocalSigned16 | `0x001069a8` | `0x80a57188 inline` | SAME | PROBABLE |
| A2-G-032 | Fixed::ReciprocalUnsigned17 | `0x00106b90` | `0x80ae2e7c` | SAME | PROBABLE |
| A2-G-033 | Fixed::ReciprocalSigned17 | `0x00106d64` | `0x80a5b7b0 inline` | SAME | PROBABLE |
| A2-G-034 | FixedVec2::Length | `0x00061bf8` | `—` | UNRESOLVED | SPECULATIVE |
| A2-G-035 | FixedVec2::Dot | `0x00061ca0` | `—` | UNRESOLVED | SPECULATIVE |
| A2-G-036 | FixedVec2::SquaredLength | `0x0012968c` | `0x80a43140 inline` | SAME | PROBABLE |
| A2-G-037 | FixedVec2::Normalize | `0x00129200` | `0x80a43140` | SAME | CONFIRMED |
| A2-G-038 | FixedVec2::TransformMatrix | `0x001292a0` | `0x80a43304` | SAME | CONFIRMED |
| A2-G-039 | FixedVec2::TransformPerspective | `0x001293c0` | `0x80a43510` | SAME | CONFIRMED |
| A2-G-040 | FixedVec2::TransformDirection | `0x0012959c` | `0x80a43984` | SAME | CONFIRMED |
| A2-G-041 | FixedVec3::Dot | `0x00127e84` | `0x80a44204` | REWRITE | CONFIRMED |
| A2-G-042 | FixedVec3::Cross | `0x00127ec0` | `0x80a4438c` | SAME | CONFIRMED |
| A2-G-043 | FixedVec3::Length | `0x00127a04` | `0x80a43b80` | SAME | CONFIRMED |
| A2-G-044 | FixedVec3::Normalize | `0x00127b90` | `0x80a43d38` | SAME | CONFIRMED |
| A2-G-045 | FixedVec3::TransformPerspective | `0x00128a1c` | `0x80a46168` | SAME | CONFIRMED |
| A2-G-046 | FixedVec3::TransformDirection | `0x00128d5c` | `0x80a46940` | SAME | CONFIRMED |
| A2-G-047 | FixedVec3::TransformMatrix | `0x00128944` | `0x80a45ce8` | REWRITE | CONFIRMED |
| A2-G-048 | Matrix4::Multiply | `0x0011ac98` | `0x80a27348` | REWRITE | CONFIRMED |
| A2-G-049 | Matrix4::Identity | `0x0011b110` | `0x80a29338` | SAME | CONFIRMED |
| A2-G-050 | Matrix2x2::Determinant | `0x0011b804` | `0x80a293ec inline` | SAME | PROBABLE |
| A2-G-051 | Matrix3x3::Determinant | `0x0011b708` | `0x80a29384 inline` | SAME | PROBABLE |
| A2-G-052 | Matrix4::Determinant | `0x0011b370` | `0x80a29384` | SAME | CONFIRMED |
| A2-G-053 | Matrix4::Transpose | `0x0011b874` | `0x80a2a69c` | SAME | CONFIRMED |
| A2-G-054 | Matrix4::Transpose3x3 | `0x0011bbac` | `0x80a2a790` | SAME | CONFIRMED |
| A2-G-055 | Matrix4::Inverse | `0x0011be64` | `0x80a2a864` | SAME | CONFIRMED |
| A2-G-056 | Matrix4::InvertInto | `0x001291c8` | `0x80a46fe8 inline` | SAME | PROBABLE |
| A2-G-057 | Matrix4::Inverse3x3 | `0x0011cc90` | `0x80a2f45c` | SAME | CONFIRMED |
| A2-G-058 | Matrix4::SetTranslation | `0x0011d698` | `0x80a309c4` | SAME | CONFIRMED |
| A2-G-059 | Matrix4::SetScale | `0x0011d3f0` | `0x80a3094c` | SAME | CONFIRMED |
| A2-G-060 | Matrix4::LookAt | `0x0012116c` | `0x80a37bf0` | SAME | CONFIRMED |
| A2-G-061 | Matrix4::LookAtNegativeZ | `0x001214b8` | `0x80a37dec` | SAME | CONFIRMED |
| A2-G-062 | TransformVec4 | `0x00127678` | `0x80a4886c` | SAME | CONFIRMED |
| A2-G-063 | TransformInverse | `0x00130414` | `0x80a3afec` | SAME | CONFIRMED |
| A2-G-064 | Matrix4::AxesMatrix | `0x000ec4a4` | `—` | UNRESOLVED | SPECULATIVE |
| A2-G-065 | Matrix4::SetValues | `0x00123f80` | `0x80ae285c` | SAME | CONFIRMED |
| A2-G-066 | QuaternionToMatrix | `0x0012c47c` | `0x80a4118c` | SAME | PROBABLE |
| A2-G-067 | OrthographicMatrix | `0x00121738` | `0x80a37f80` | SAME | CONFIRMED |
| A2-G-068 | PerspectiveTanMatrixPositiveDepth | `0x001223ac` | `0x80a38b98` | SAME | CONFIRMED |
| A2-G-069 | ViewportMatrix | `0x00123564` | `0x80a39e50` | SAME | CONFIRMED |
| A2-G-070 | Plane::FromPointNormal | `0x0012ac38` | `0x80a42170 inline` | REWRITE | PROBABLE |
| A2-G-071 | Plane::Distance | `0x00081298` | `0x80a41ef4 inline` | REWRITE | PROBABLE |
| A2-G-072 | FixedVec3::Slide | `0x0012ab14` | `0x80a42f2c` | SAME | CONFIRMED |
| A2-G-073 | ResetBounds | `0x00126968` | `0x80a22cf0` | SAME | CONFIRMED |
| A2-G-074 | FixedVec3::Project | `0x00128f50` | `0x80a46da8` | SAME | PROBABLE |
| A2-G-075 | FixedVec3::Unproject | `0x0012907c` | `0x80a46fe8` | SAME | PROBABLE |

## Unresolved targets and next steps

### A2-G-006 — Fixed::Equal (0x000114dc)

No standalone or single inlined equality correspondence is proven. NEXT STEP: inspect the exact ARM ClipPositive FixedEqual call, then trace the equivalent value through the MIPS sign tests and search the other expected callers, thunks, and moved bodies before assigning an address.

Evidence: `.agent_work/arm/geometry/000114dc.c`, `.agent_work/arm/geometry/000114dc.asm`, `.agent_work/a320/geometry/clip_positive_80a3d2c0.asm.json`, `.agent_work/a320/geometry/comparison_inline_candidates.json`

### A2-G-028 — TwistShader::ExpandRgb565 (0x000e4990)

No exact standalone or inlined expansion was proven. NEXT STEP: trace the ARM TwistShader_Render call site and search its MIPS counterpart plus raw little-endian store patterns, thunks, and moved bodies for the <<8/<<5/<<3 sequence.

Evidence: `.agent_work/arm/geometry/000e4990.c`, `.agent_work/arm/geometry/000e4990.asm`, `.agent_work/a320/geometry/rgb_f800.json`, `.agent_work/a320/geometry/rgb_07e0_short.json`, `.agent_work/a320/geometry/rgb_001f_short.json`, `.agent_work/a320/geometry/fixed_candidates_a.json`, `.agent_work/a320/geometry/rgb_f800_remaining_a.json`, `.agent_work/a320/geometry/rgb_f800_remaining_b.json`

### A2-G-034 — FixedVec2::Length (0x00061bf8)

NEXT STEP: trace the ARM GameUIDlg_RenderMap caller to its MIPS counterpart and inspect the expected inline length calculation, outlined thunks, and moved uncalled bodies before proposing an address.

Evidence: `.agent_work/arm/geometry/00061bf8.c`, `.agent_work/arm/geometry/00061bf8.asm`, `.agent_work/a320/geometry/scalar_candidates_a.json`, `.agent_work/a320/geometry/mult_full.json`, `.agent_work/a320/geometry/mflo_full.json`, `.agent_work/a320/geometry/mfhi_candidates.json`, `.agent_work/a320/geometry/functions_80a45_49.json`

### A2-G-035 — FixedVec2::Dot (0x00061ca0)

NEXT STEP: trace the shared ARM GameUIDlg_RenderMap call site and inspect inlined Vec2 dot arithmetic and any moved/thunked body; do not reuse Vec3/Vec4 dot functions.

Evidence: `.agent_work/arm/geometry/00061ca0.c`, `.agent_work/arm/geometry/00061ca0.asm`, `.agent_work/a320/geometry/mult_full.json`, `.agent_work/a320/geometry/mflo_full.json`, `.agent_work/a320/geometry/mfhi_candidates.json`, `.agent_work/a320/geometry/vector_late_candidates.json`

### A2-G-064 — Matrix4::AxesMatrix (0x000ec4a4)

NEXT STEP: A1 should curate 0x000ec4a4 and its callers; A2 can then trace the expected caller and search inlined interleaved stores, undefined gaps, thunks, and moved bodies before assigning a MIPS address.

Evidence: `Reverse_Docs/engine/soft3d_geometry.md`, `Reverse_Docs/engine/soft3d_sdk_inventory.md`, `.agent_work/a320/geometry/lookat_projection_candidates.json`, `.agent_work/a320/geometry/function_mid_neighborhoods.txt`, `.agent_work/a320/geometry/function_low_neighborhoods.txt`

## Artifacts and validation

- `.agent_work/outbox/A2/mips_geometry_matches.checkpoint-025.jsonl`: rows 1–25.
- `.agent_work/outbox/A2/mips_geometry_matches.checkpoint-050.jsonl`: rows 1–50.
- `.agent_work/outbox/A2/mips_geometry_matches.jsonl`: all 75 rows.
- `.agent_work/outbox/A2/mips_geometry_matches.md`: this summary.
- `.agent_work/a320/geometry/build_proposals.py`: deterministic generator and validator.

Validation checks sequential IDs, exact shared keys, address forms, non-null evidence arrays and existing evidence files, unresolved NEXT STEP text, SAME/direction rules, checkpoint prefixes, duplicate ARM roots, and cached current-name conflicts. No conflicts were found, so `geometry_conflicts.jsonl` was not created. The negative-depth orthographic/perspective-tangent variants were bounded by the 75-row cap; both have cached candidates but no rows in this denominator. Project and Unproject are included as rows 074–075.
