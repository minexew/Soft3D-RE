# ARM/A320 bounded absence/correspondence followup

This package contains 24 read-only A2 proposals for `/7days_a320.bin`. All rows are `status=proposed`, `owner=A2`, and `actions_applied=[]`. Source XBB IDs are retained in notes. No native writeback, ledger merge, documentation edit, portable-source edit, or earlier-proposal edit was performed. Classes remain subject to independent A3 review.

## Totals

- Resolved correspondences: **12**.
- ARM-ONLY/MIPS-ONLY proposals: **0**.
- Unresolved rows: **12**.
- Confidence: {'SPECULATIVE': 12, 'CONFIRMED': 12}.
- Classes: {'UNRESOLVED': 12, 'DELTA': 2, 'SAME': 10}.
- Six PointerVector bodies, four geometry targets, raw Stream from-memory construction, and Texture_PrepareClippedDraw are resolved. Stream Tell and the DialogManager-table sound wrapper remain unresolved.

## Search method

The pass used curated ARM callers and exact identities before MIPS matching. It checked expected call sites, inlined operations, tail merges/thunks, outlining, and moved or undefined bodies within the bounded per-target scope. It did not promote any ONLY claim, so no ONLY proposal requires a wider exhaustive-absence proof. Inline rows are comment-only candidates and do not assert standalone helpers.

All 12 MIPS pitfalls were applied: delay slots and PC+8 returns; Ghidra lifting checks; no bal phantom functions; sign-extended immediates and LUI compensation; merged unaligned accesses where relevant; mult/div HI/LO and signedness; slt/sltu branch semantics; `$zero` and pseudo-ops; MIPS32 LE/no-FPU with soft-float treated as RUNTIME; inlining before absence claims; frame/save patterns excluded as deltas; and little-endian decoding. Struct offsets come from MIPS accesses.

The sound followup used a complete aligned-word scanner (`scan_sound_wrapper.py`) rather than capped instruction results. It found seven direct PlaySoundByName calls, no direct tail jump, and no pointer word. None of the 16-instruction call windows contains the required +0x2c/+0x28/sll-7 sequence. The scan covers all 321,336 aligned words, including undefined and orphaned bytes, and is supplemented by 246 reported code gaps.

## Per-target results

### A2-ABS-001 — XBB-222 `Stream::Stream(size)`

- Searches: Expected uncalled body, vtable/xrefs, stream gaps, constructor semantics, moved-body checks.
- Proposal: **UNRESOLVED**, confidence **SPECULATIVE**, ARM `0x00117298`, A320 `None`.
- Find and inspect allocation+four-byte-clear bodies and expected callers; retain unresolved meanwhile.

### A2-ABS-002 — XBB-223 `Stream::Stream(other)`

- Searches: Expected OutputStream_CopyFrom/OutputStream_CtorCopy path, vtables, constructor bodies, folded/moved-body checks.
- Proposal: **UNRESOLVED**, confidence **SPECULATIVE**, ARM `0x00117388`, A320 `None`.
- Trace the unused copy helper and moved copy constructors; do not relabel default/from-memory bodies.

### A2-ABS-003 — XBB-224 `Stream::Stream(data,size)`

- Searches: ARM InputStream_CtorFromMemory caller, raw field/allocation/copy semantics, derived vtable and inlined base construction.
- Proposal: **DELTA**, confidence **CONFIRMED**, ARM `0x001174b8`, A320 `0x80a5dce0`.
- A3 should validate the folded base identity and extra initialization; no further address search is required for this row.

### A2-ABS-004 — XBB-228 `InputStream::InputStream()`

- Searches: Expected InputDataStream default caller, vtable stores, zero/null constructor calls, folded/moved-body checks.
- Proposal: **UNRESOLVED**, confidence **SPECULATIVE**, ARM `0x00117984`, A320 `None`.
- Trace the exact default caller; distinguish default construction from from-memory(null,0).

### A2-ABS-005 — XBB-229 `InputStream::SetData`

- Searches: Expected HandleResponse call sites, free/size+1/cursor/allocation/copy semantics, constructor xrefs and raw patterns.
- Proposal: **UNRESOLVED**, confidence **SPECULATIVE**, ARM `0x00117a94`, A320 `None`.
- Trace the session response handler and its inlined buffer replacements; no absence classification yet.

### A2-ABS-006 — XBB-235 `OutputStream::Clear`

- Searches: Expected session clear callers, raw two-store orders, output gap, assignment/copy inlining and moved-body checks.
- Proposal: **UNRESOLVED**, confidence **SPECULATIVE**, ARM `0x00118be4`, A320 `None`.
- Trace the two session callers and inlined Clear operations; do not treat the full output constructor as Clear.

### A2-ABS-007 — XBB-236 `OutputStream::Assign`

- Searches: Expected Clear+Write sequence, direct Write xrefs, raw call patterns, uncalled/moved/thunk searches.
- Proposal: **UNRESOLVED**, confidence **SPECULATIVE**, ARM `0x00118c18`, A320 `None`.
- Review moved uncalled helpers and tail-call targets for Clear+Write; remain unresolved.

### A2-ABS-008 — XBB-237 `OutputStream::Append`

- Searches: Expected size-1 cursor store+Write, direct xrefs, raw call patterns, uncalled/moved/thunk searches.
- Proposal: **UNRESOLVED**, confidence **SPECULATIVE**, ARM `0x00118ccc`, A320 `None`.
- Review moved helpers and append inlining; no correspondence or ONLY proposal is made.

### A2-ABS-009 — XBB-244 `InputDataStream::InputDataStream()`

- Searches: Expected session constructor, vtable stores, zero-argument calls, folded/moved-body checks.
- Proposal: **UNRESOLVED**, confidence **SPECULATIVE**, ARM `0x00117c08`, A320 `None`.
- Trace MyClientSession construction; distinguish default construction from from-memory(null,0).

### A2-ABS-010 — XBB-275 `OutputDataStream::~OutputDataStream`

- Searches: Expected session destructor, typeinfo/vtables, derived destructor bodies, folded/moved-body checks.
- Proposal: **UNRESOLVED**, confidence **SPECULATIVE**, ARM `0x0000edbc`, A320 `None`.
- Trace the session destructor and folded OutputDataStream cleanup; retain unresolved.

### A2-ABS-011 — XBB-276 `OutputDataStream::DeletingDtor`

- Searches: Expected deleting paths, typeinfo/vtables, derived deleting destructors, folded/moved-body checks.
- Proposal: **UNRESOLVED**, confidence **SPECULATIVE**, ARM `0x0000f850`, A320 `None`.
- Trace session deleting destruction and vtable use; do not substitute OutputFileStream deletion.

### A2-ABS-012 — XBB-278 `PointerVector::Ctor`

- Searches: Curated exact ARM identity, ResManager_ClearCache call neighborhood, allocation/count/capacity semantics.
- Proposal: **SAME**, confidence **CONFIRMED**, ARM `0x000e5868`, A320 `0x80ae51d8`.
- A3 semantic validation; no further absence search is needed.

### A2-ABS-013 — XBB-279 `PointerVector::Dtor`

- Searches: Curated exact ARM identity, ResManager_ClearCache call neighborhood, allocation/count/capacity semantics.
- Proposal: **SAME**, confidence **CONFIRMED**, ARM `0x000e5924`, A320 `0x80ae5228`.
- A3 semantic validation; no further absence search is needed.

### A2-ABS-014 — XBB-280 `PointerVector::GetCount`

- Searches: Curated exact ARM identity, ResManager_ClearCache call neighborhood, allocation/count/capacity semantics.
- Proposal: **SAME**, confidence **CONFIRMED**, ARM `0x000e5a24`, A320 `0x80ae52f0`.
- A3 semantic validation; no further absence search is needed.

### A2-ABS-015 — XBB-281 `PointerVector::GetOrExpand`

- Searches: Curated exact ARM identity, ResManager_ClearCache call neighborhood, allocation/count/capacity semantics.
- Proposal: **SAME**, confidence **CONFIRMED**, ARM `0x000e5a4c`, A320 `0x80ae52f8`.
- A3 semantic validation; no further absence search is needed.

### A2-ABS-016 — XBB-282 `PointerVector::PushBack`

- Searches: Curated exact ARM identity, ResManager_ClearCache call neighborhood, allocation/count/capacity semantics.
- Proposal: **SAME**, confidence **CONFIRMED**, ARM `0x000e5cac`, A320 `0x80ae53cc`.
- A3 semantic validation; no further absence search is needed.

### A2-ABS-017 — XBB-283 `PointerVector::Reserve`

- Searches: Curated exact ARM identity, ResManager_ClearCache call neighborhood, allocation/count/capacity semantics.
- Proposal: **SAME**, confidence **CONFIRMED**, ARM `0x000e5d54`, A320 `0x80ae5440`.
- A3 semantic validation; no further absence search is needed.

### A2-ABS-018 — XBB-284 `Stream::Tell`

- Searches: Support-body identity review, raw cursor-return orders, stream gaps, expected inlined consumers and moved forms.
- Proposal: **UNRESOLVED**, confidence **SPECULATIVE**, ARM `None`, A320 `None`.
- EVIDENCE REQUEST: A1/A0 must identify the exact ARM Stream::Tell body or caller before any pair proposal; TellIoFile and S3dFilePak_Tell are different identified operations.

### A2-ABS-019 — XBB-290 `Fixed::Equal`

- Searches: Expected clipper call sites, complete sltiu scan, exact inline comparison, alternate clipper/moved bodies.
- Proposal: **SAME**, confidence **CONFIRMED**, ARM `0x000114dc`, A320 `0x80a3d720`.
- A3 should validate the clipper identity and inline equality; no Vec3/Vec4 substitution is used.

### A2-ABS-020 — XBB-312 `TwistShader::ExpandRgb565`

- Searches: Expected TwistShader_Render, RTTI/typeinfo raw pointers, render loop, exact lw/sh operation, fog-family and unrelated-expansion rejection.
- Proposal: **DELTA**, confidence **CONFIRMED**, ARM `0x000e4990`, A320 `0x80a71a18`.
- A3 should validate the RTTI link and RGB565-preserving delta; no ARM-ONLY claim is made.

### A2-ABS-021 — XBB-313 `FixedVec2::Length`

- Searches: Expected shared map caller, two squares/add/sqrt chain, map-1061 and ordinary branches, HI/LO and signedness checks.
- Proposal: **SAME**, confidence **CONFIRMED**, ARM `0x00061bf8`, A320 `0x80aad7e4`.
- A3 should validate the two-component arithmetic and inline site; no standalone rename is proposed.

### A2-ABS-022 — XBB-314 `FixedVec2::Dot`

- Searches: Expected shared map caller, two fixed products/add, map-angle call neighborhood, mult/madd/mflo and sign handling.
- Proposal: **SAME**, confidence **CONFIRMED**, ARM `0x00061ca0`, A320 `0x80aad6e8`.
- A3 should validate the two-product inline dot and wrapped addition; no standalone rename is proposed.

### A2-ABS-023 — XBB-357 `AudioManager::PlaySoundByIndex (DialogManager table)`

- Searches: Expected zero-caller wrapper, complete raw JAL/J/pointer scans, full aligned-word +0x2c/+0x28 scan, 16-instruction call windows, 246 code gaps, alternate caller review.
- Proposal: **UNRESOLVED**, confidence **SPECULATIVE**, ARM `0x000f5460`, A320 `None`.
- A3 independent absence review; investigate alternate table layout only with new evidence.

### A2-ABS-024 — XBB-422 `Texture::PrepareClippedDraw`

- Searches: Expected unscaled blit caller, four clipping paths, computed source/destination pointers, mode dispatch and 14 A320 callers.
- Proposal: **SAME**, confidence **CONFIRMED**, ARM `0x000ce8a4`, A320 `0x80a0d058`.
- A3 should validate the inline setup and field mapping; no absence or standalone rename is proposed.

## Artifacts and validation

- `.agent_work/outbox/A2/mips_absence_followup.jsonl`: exact shared schema and all 24 rows.
- `.agent_work/outbox/A2/mips_absence_followup.md`: this report.
- `.agent_work/a320/absence/build_followup.py`: deterministic generator and validator.
- `.agent_work/a320/absence/`: cached decompilations, disassemblies, xrefs, raw searches, RTTI records, and the complete sound scanner.

Validation checks sequential IDs, exact shared keys, source XBB uniqueness, address forms, evidence existence, SAME/direction rules, unresolved NEXT STEP text, inline comment-only notes, and the zero ONLY count. No conflicts were found, so `absence_conflicts.jsonl` was not created.
