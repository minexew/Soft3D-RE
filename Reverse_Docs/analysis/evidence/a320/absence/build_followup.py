#!/usr/bin/env python3
import json
import re
from collections import Counter
from pathlib import Path

ROOT = Path(__file__).resolve().parents[3]
OUT = ROOT / ".agent_work/outbox/A2"
CACHE = ".agent_work/a320/absence"
SCHEMA = ["id", "arm_addr", "mips_addr", "class_method", "proposed_name", "subsystem",
          "match", "class", "direction", "evidence_refs", "portable_impact",
          "actions_applied", "status", "owner", "notes"]
rows = []


def add(source, method, arm, mips, name, subsystem, cls, confidence, anchors, evidence, notes, search, next_step):
    impact = "version-delta" if cls == "DELTA" else "none"
    rows.append({
        "id": f"A2-ABS-{len(rows) + 1:03d}", "arm_addr": arm, "mips_addr": mips,
        "class_method": method, "proposed_name": name, "subsystem": subsystem,
        "match": {"confidence": confidence, "anchors": anchors}, "class": cls,
        "direction": "n/a" if cls == "SAME" else "unknown", "evidence_refs": evidence,
        "portable_impact": impact, "actions_applied": [], "status": "proposed",
        "owner": "A2", "notes": f"source={source}; {notes}", "_search": search,
        "_next": next_step,
    })


def unresolved(source, method, arm, name, subsystem, anchors, evidence, notes, search, next_step):
    add(source, method, arm, None, name, subsystem, "UNRESOLVED", "SPECULATIVE", anchors,
        evidence, notes, search, next_step)


unresolved("XBB-222", "Stream::Stream(size)", "0x00117298", "Stream_CtorSize", "stream",
    ["ARM has no direct callers; A320 default/from-memory bodies do not implement sized allocation plus four-byte clear",
     "No raw Stream-vtable sized constructor was isolated in the stream neighborhood or vtable scans"],
    [".agent_work/arm/00117298.c", ".agent_work/arm/00117298.asm",
     ".agent_work/a320/round2/native/stream_gap_80a5dac4.asm.json",
     ".agent_work/a320/round2/native/stream_methods_a.json",
     f"{CACHE}/stream_vtable_0x3498_scan.json", f"{CACHE}/stream_session_candidates.json"],
    "No correspondence or ARM-ONLY proposal is made. NEXT STEP: search uncalled moved bodies for allocation plus a four-byte clear and inspect any sized-construction callers before revisiting identity.",
    "Expected uncalled body, vtable/xrefs, stream gaps, constructor semantics, moved-body checks.",
    "Find and inspect allocation+four-byte-clear bodies and expected callers; retain unresolved meanwhile.")
unresolved("XBB-223", "Stream::Stream(other)", "0x00117388", "Stream_CtorCopy", "stream",
    ["ARM expects deep copy of size/cursor/owned bytes through OutputStream_CtorCopy",
     "A320 default and from-memory bodies do not copy cursor state and are not copy constructors"],
    [".agent_work/arm/00117388.c", ".agent_work/arm/00117388.asm",
     f"{CACHE}/arm_stream_handle_response.json", f"{CACHE}/stream_session_candidates.json",
     ".agent_work/a320/round2/native/stream_methods_a.json",
     ".agent_work/a320/round2/native/stream_vtable_xrefs.json"],
    "No correspondence or ARM-ONLY proposal is made. NEXT STEP: trace OutputStream_CopyFrom and uncalled moved copy-construction bodies, including folded base copies, before assigning an address.",
    "Expected OutputStream_CopyFrom/OutputStream_CtorCopy path, vtables, constructor bodies, folded/moved-body checks.",
    "Trace the unused copy helper and moved copy constructors; do not relabel default/from-memory bodies.")
add("XBB-224", "Stream::Stream(data,size)", "0x001174b8", "0x80a5dce0", "Stream_CtorFromMemory_Inlined", "stream", "DELTA", "CONFIRMED",
    ["ARM raw constructor stores size and allocates/copies that many bytes, leaving cursor initialization to the derived context",
     "A320 zeroes buffer/cursor, stores size, allocates/copies, then installs InputStream vtable 0x80ae3508 at 0x80a5dcec..0x80a5dcf0"],
    [".agent_work/arm/001174b8.c", ".agent_work/arm/001174b8.asm",
     f"{CACHE}/stream_from_memory_disasm_80a5dcc0.json", f"{CACHE}/stream_session_candidates.json",
     ".agent_work/a320/round2/native/stream_methods_a.json"],
    "The raw base operation is folded into the derived InputStream constructor. The additional A320 buffer/cursor initialization is a semantic delta, not evidence for a separate raw Stream vtable body. Inline correspondence only; any future writeback is comment-only at 0x80a5dce0, not a standalone rename.",
    "ARM InputStream_CtorFromMemory caller, raw field/allocation/copy semantics, derived vtable and inlined base construction.",
    "A3 should validate the folded base identity and extra initialization; no further address search is required for this row.")
unresolved("XBB-228", "InputStream::InputStream()", "0x00117984", "InputStream_CtorDefault", "stream",
    ["ARM default chains Stream_CtorDefault then installs InputStream vtable",
     "A320 InputStream vtable stores occur in from-memory bodies and destructors, not a proven default constructor"],
    [".agent_work/arm/00117984.c", ".agent_work/arm/00117984.asm",
     f"{CACHE}/stream_vtable_0x3508_scan.json", f"{CACHE}/stream_session_candidates.json",
     ".agent_work/a320/round2/native/input_ctor_xrefs.json"],
    "Null/zero calls to the from-memory body do not prove that default construction was folded. NEXT STEP: identify the A320 InputDataStream default-construction caller and prove the exact folded operation before proposing a name.",
    "Expected InputDataStream default caller, vtable stores, zero/null constructor calls, folded/moved-body checks.",
    "Trace the exact default caller; distinguish default construction from from-memory(null,0).")
unresolved("XBB-229", "InputStream::SetData", "0x00117a94", "InputStream_SetData", "stream",
    ["ARM frees old storage, stores bytes+1 and cursor zero, then allocates/copies bytes",
     "No matching standalone replacement was isolated in constructor/call-xref or raw size+1 searches"],
    [".agent_work/arm/00117a94.c", ".agent_work/arm/00117a94.asm",
     f"{CACHE}/arm_stream_handle_response.json", f"{CACHE}/stream_session_candidates.json",
     ".agent_work/a320/round2/native/search_setdata_pattern_a.json",
     ".agent_work/a320/round2/native/search_setdata_pattern_b.json",
     ".agent_work/a320/round2/native/input_ctor_xrefs.json"],
    "NEXT STEP: map MyClientSession_HandleResponse into A320 and inspect its two SetData operations, including inlined replacement, before deciding whether a body exists.",
    "Expected HandleResponse call sites, free/size+1/cursor/allocation/copy semantics, constructor xrefs and raw patterns.",
    "Trace the session response handler and its inlined buffer replacements; no absence classification yet.")
unresolved("XBB-235", "OutputStream::Clear", "0x00118be4", "OutputStream_Clear", "stream",
    ["ARM Clear resets size and cursor while retaining capacity",
     "Raw two-store patterns and the output neighborhood did not reveal a standalone Clear"],
    [".agent_work/arm/00118be4.c", ".agent_work/arm/00118be4.asm",
     f"{CACHE}/arm_stream_session_support.json", f"{CACHE}/stream_session_candidates.json",
     ".agent_work/a320/round2/native/search_clear_byte_pattern.json",
     ".agent_work/a320/round2/native/search_clear_reverse_raw.json",
     ".agent_work/a320/round2/native/output_gap_80a5e874.asm.json"],
    "NEXT STEP: trace BeginRequest and SendEncryptedRequest counterparts and Clear inlined into assignment/copy constructors or moved uncalled bodies.",
    "Expected session clear callers, raw two-store orders, output gap, assignment/copy inlining and moved-body checks.",
    "Trace the two session callers and inlined Clear operations; do not treat the full output constructor as Clear.")
unresolved("XBB-236", "OutputStream::Assign", "0x00118c18", "OutputStream_Assign", "stream",
    ["ARM Clear followed by Write of the other stored size",
     "A320 direct Write callers are save-state families, with no Assign-like caller identified"],
    [".agent_work/arm/00118c18.c", ".agent_work/arm/00118c18.asm",
     ".agent_work/a320/round2/native/output_write_xrefs.json",
     ".agent_work/a320/round2/native/search_output_write_calls_raw.json",
     ".agent_work/a320/round2/native/search_clear_byte_pattern.json",
     f"{CACHE}/stream_session_candidates.json"],
    "NEXT STEP: inspect uncalled/moved bodies and thunks for an inlined Clear+Write sequence and tail calls before considering an absence classification.",
    "Expected Clear+Write sequence, direct Write xrefs, raw call patterns, uncalled/moved/thunk searches.",
    "Review moved uncalled helpers and tail-call targets for Clear+Write; remain unresolved.")
unresolved("XBB-237", "OutputStream::Append", "0x00118ccc", "OutputStream_Append", "stream",
    ["ARM sets cursor=size-1 then writes the other stored size",
     "No size-1 cursor store plus Write helper was found in the expected output region"],
    [".agent_work/arm/00118ccc.c", ".agent_work/arm/00118ccc.asm",
     ".agent_work/a320/round2/native/output_write_xrefs.json",
     ".agent_work/a320/round2/native/search_output_write_calls_raw.json",
     ".agent_work/a320/round2/native/search_clear_byte_pattern.json",
     f"{CACHE}/stream_session_candidates.json"],
    "NEXT STEP: complete uncalled/moved body and tail-thunk review for size-1 cursor stores and append inlining before considering ARM-ONLY.",
    "Expected size-1 cursor store+Write, direct xrefs, raw call patterns, uncalled/moved/thunk searches.",
    "Review moved helpers and append inlining; no correspondence or ONLY proposal is made.")
unresolved("XBB-244", "InputDataStream::InputDataStream()", "0x00117c08", "InputDataStream_CtorDefault", "stream",
    ["ARM default chains InputStream default then installs InputDataStream vtable",
     "A320 InputDataStream vtable stores are confined to from-memory construction/destruction and no default body was proven"],
    [".agent_work/arm/00117c08.c", ".agent_work/arm/00117c08.asm",
     f"{CACHE}/stream_vtable_0x34f8_scan.json", f"{CACHE}/stream_session_candidates.json",
     ".agent_work/a320/round2/native/input_ctor_xrefs.json"],
    "NEXT STEP: identify the A320 MyClientSession constructor and prove whether its default stream construction was folded before assigning an address.",
    "Expected session constructor, vtable stores, zero-argument calls, folded/moved-body checks.",
    "Trace MyClientSession construction; distinguish default construction from from-memory(null,0).")
unresolved("XBB-275", "OutputDataStream::~OutputDataStream", "0x0000edbc", "OutputDataStream_Dtor", "stream",
    ["ARM destructor installs OutputDataStream vtable then destroys the base output stream",
     "A320 OutputDataStream typeinfo exists but no independent vtable/destructor was recovered"],
    [".agent_work/arm/absence/0000edbc.c", ".agent_work/arm/absence/0000edbc.asm",
     ".agent_work/a320/round2/native/stream_typeinfo_xrefs.json",
     ".agent_work/a320/round2/native/stream_dtors.json",
     f"{CACHE}/arm_stream_session_support.json"],
    "NEXT STEP: trace MyClientSession_DtorDuplicate and prove whether ordinary OutputDataStream destruction is folded there; OutputFileStream base cleanup is not sufficient evidence.",
    "Expected session destructor, typeinfo/vtables, derived destructor bodies, folded/moved-body checks.",
    "Trace the session destructor and folded OutputDataStream cleanup; retain unresolved.")
unresolved("XBB-276", "OutputDataStream::DeletingDtor", "0x0000f850", "OutputDataStream_DeletingDtor", "stream",
    ["ARM deleting destructor destroys the base then operator_deletes the object",
     "No independent A320 OutputDataStream deleting-destructor body was recovered"],
    [".agent_work/arm/absence/0000f850.c", ".agent_work/arm/absence/0000f850.asm",
     ".agent_work/a320/round2/native/stream_typeinfo_xrefs.json",
     ".agent_work/a320/round2/native/stream_dtors.json",
     f"{CACHE}/arm_stream_session_support.json"],
    "NEXT STEP: inspect folded OutputFileStream/session deleting-destructor paths and the absent local vtable before assigning an address.",
    "Expected deleting paths, typeinfo/vtables, derived deleting destructors, folded/moved-body checks.",
    "Trace session deleting destruction and vtable use; do not substitute OutputFileStream deletion.")

for source, method, arm, mips, name, anchors in [
    ("XBB-278", "PointerVector::Ctor", "0x000e5868", "0x80ae51d8", "PointerVector_Ctor",
     ["Both clamp negative capacity/growth to zero, initialize count/capacity/growth, and allocate capacity*4 when positive"]),
    ("XBB-279", "PointerVector::Dtor", "0x000e5924", "0x80ae5228", "PointerVector_Dtor",
     ["Both free and null the data array at +0x0c when nonnull"]),
    ("XBB-280", "PointerVector::GetCount", "0x000e5a24", "0x80ae52f0", "PointerVector_GetCount",
     ["Both return the count word at +0x00"]),
    ("XBB-281", "PointerVector::GetOrExpand", "0x000e5a4c", "0x80ae52f8", "PointerVector_GetOrExpand",
     ["Both update count, grow by at least the configured increment, and return data+4*index"]),
    ("XBB-282", "PointerVector::PushBack", "0x000e5cac", "0x80ae53cc", "PointerVector_PushBack",
     ["Both increment count, reserve by growth when needed, store at the new last slot, and return the prior count"]),
    ("XBB-283", "PointerVector::Reserve", "0x000e5d54", "0x80ae5440", "PointerVector_Reserve",
     ["Both allocate capacity*4, preserve the requested prefix, optionally reset/clamp count, free old storage, and handle zero capacity"]),
]:
    stem = arm[2:]
    add(source, method, arm, mips, name, "cache", "SAME", "CONFIRMED", anchors,
        [f".agent_work/arm/absence/{stem}.c", f".agent_work/arm/absence/{stem}.asm",
         f"{CACHE}/pointer_vector_bodies.json", ".agent_work/a320/round2/native/resource_dtors.json"],
        "Exact ARM identity is supplied by the curated absence cache; semantic fields and allocation/copy branches match the A320 body. A3 review remains required before any writeback.",
        "Curated exact ARM identity, ResManager_ClearCache call neighborhood, allocation/count/capacity semantics.",
        "A3 semantic validation; no further absence search is needed.")

unresolved("XBB-284", "Stream::Tell", None, "Stream_Tell", "stream",
    ["The curated support identifies TellIoFile at 0x000ab69c and S3dFilePak_Tell at 0x000a01f0, not an exact Stream::Tell body",
     "Raw cursor-return patterns did not isolate a tiny stream accessor"],
    [".agent_work/arm/absence/000ab69c.c", ".agent_work/arm/absence/000ab69c.asm",
     ".agent_work/arm/absence/000a01f0.c", ".agent_work/arm/absence/000a01f0.asm",
     f"{CACHE}/tell_io_candidate.json", ".agent_work/a320/round2/native/search_tell_byte_pattern.json",
     ".agent_work/a320/round2/native/search_tell_alt_raw.json"],
    "EVIDENCE REQUEST: A1/A0 must identify the exact ARM Stream::Tell body or caller. Do not substitute TellIoFile 0x80a07684 or S3dFilePak_Tell 0x80a00aa0 for an unidentified Stream method. NEXT STEP: after exact ARM identity is supplied, inspect its inlined consumers and moved/outlined forms.",
    "Support-body identity review, raw cursor-return orders, stream gaps, expected inlined consumers and moved forms.",
    "EVIDENCE REQUEST: A1/A0 must identify the exact ARM Stream::Tell body or caller before any pair proposal; TellIoFile and S3dFilePak_Tell are different identified operations.")
add("XBB-290", "Fixed::Equal", "0x000114dc", "0x80a3d720", "FixedEqual_Inlined", "scalar", "SAME", "CONFIRMED",
    ["ARM clip interpolation compares plane components with +1.0 and -1.0 through FixedEqual",
     "A320 performs the same +1.0 comparison using lw/lui/xor/sltiu at 0x80a3d720..0x80a3d72c"],
    [".agent_work/arm/absence/000114dc.c", ".agent_work/arm/absence/000114dc.asm",
     ".agent_work/arm/absence/0012dbd4.c", ".agent_work/arm/absence/0012dbd4.asm",
     f"{CACHE}/fixed_equal_clipper_candidates.json", f"{CACHE}/fixed_equal_disasm_80a3d6e0.json",
     f"{CACHE}/complete_sltiu_scan.json"],
    "Exact inline 32-bit equality: XOR with 0x10000 then unsigned test for less than one. The +1.0 and -1.0 plane special cases match the ARM caller. Inline correspondence only; any future writeback is comment-only, not a standalone-function rename.",
    "Expected clipper call sites, complete sltiu scan, exact inline comparison, alternate clipper/moved bodies.",
    "A3 should validate the clipper identity and inline equality; no Vec3/Vec4 substitution is used.")
add("XBB-312", "TwistShader::ExpandRgb565", "0x000e4990", "0x80a71a18", "TwistShader_CopyRgb565_Inlined", "scalar", "DELTA", "CONFIRMED",
    ["ARM expands RGB565 into a 32-bit destination with red<<8, green<<5, blue<<3 and no bit replication",
     "RTTI-linked A320 TwistShader_Render loads the source word and stores its low 16 bits unchanged at 0x80a71a18..0x80a71a1c"],
    [".agent_work/arm/absence/000e4990.c", ".agent_work/arm/absence/000e4990.asm",
     ".agent_work/arm/absence/000e43f0.c", ".agent_work/arm/absence/000e43f0.asm",
     f"{CACHE}/twist_rtti_strings.json", f"{CACHE}/twist_typeinfo_pointer_scan.json",
     f"{CACHE}/twist_rtti_memory_80ae54e0.json", f"{CACHE}/twist_rtti_memory_80ae5530.json",
     f"{CACHE}/twist_render_dryrun_80a719ac.json", f"{CACHE}/twist_fog_rejections.json"],
    "The actual TwistShader RTTI path is 0x80ae5544 -> render 0x80a719ac. A320 preserves RGB565 instead of producing the ARM 32-bit expanded channels, a destination-width/layout DELTA. The 0x80a21xxx fog/attenuation family is rejected. Inline correspondence only; any future writeback is comment-only.",
    "Expected TwistShader_Render, RTTI/typeinfo raw pointers, render loop, exact lw/sh operation, fog-family and unrelated-expansion rejection.",
    "A3 should validate the RTTI link and RGB565-preserving delta; no ARM-ONLY claim is made.")
add("XBB-313", "FixedVec2::Length", "0x00061bf8", "0x80aad7e4", "FixedVec2_Length_Inlined", "vector", "SAME", "CONFIRMED",
    ["ARM GameUIDlg_RenderMap computes x*x+y*y with separate fixed multiplies, a wrapped add, then FixedSqrt",
     "A320 repeats the two squares at 0x80aad800 and 0x80aad850, adds at 0x80aad888, and calls FixedSqrt at 0x80aad88c"],
    [".agent_work/arm/absence/00061bf8.c", ".agent_work/arm/absence/00061bf8.asm",
     ".agent_work/arm/absence/0005af24.c", ".agent_work/arm/absence/0005af24.asm",
     f"{CACHE}/vec2_map_renderer.json", f"{CACHE}/vec2_disasm_80aad680.json",
     f"{CACHE}/arc_trigonometry_xrefs.json", f"{CACHE}/map_1061_search.json"],
    "The map renderer has both ordinary and map-1061 branches with the same two-component length calculation. No Vec3/Vec4 length routine is substituted. Inline correspondence only; any future writeback is comment-only.",
    "Expected shared map caller, two squares/add/sqrt chain, map-1061 and ordinary branches, HI/LO and signedness checks.",
    "A3 should validate the two-component arithmetic and inline site; no standalone rename is proposed.")
add("XBB-314", "FixedVec2::Dot", "0x00061ca0", "0x80aad6e8", "FixedVec2_Dot_Inlined", "vector", "SAME", "CONFIRMED",
    ["ARM GameUIDlg_RenderMap computes X and Y fixed products separately and adds them with wrapping",
     "A320 multiplies direction X at 0x80aad718 and Y at 0x80aad794, then adds at 0x80aad7d8 before length normalization"],
    [".agent_work/arm/absence/00061ca0.c", ".agent_work/arm/absence/00061ca0.asm",
     ".agent_work/arm/absence/0005af24.c", ".agent_work/arm/absence/0005af24.asm",
     f"{CACHE}/vec2_map_renderer.json", f"{CACHE}/vec2_disasm_80aad680.json",
     f"{CACHE}/arc_trigonometry_xrefs.json", f"{CACHE}/map_1061_search.json"],
    "Two-component products and wrapped addition are explicit before the two length calculations and arc-cosine. No Vec3/Vec4 dot is used. Inline correspondence only; any future writeback is comment-only.",
    "Expected shared map caller, two fixed products/add, map-angle call neighborhood, mult/madd/mflo and sign handling.",
    "A3 should validate the two-product inline dot and wrapped addition; no standalone rename is proposed.")
unresolved("XBB-357", "AudioManager::PlaySoundByIndex (DialogManager table)", "0x000f5460", "AudioManager_PlaySoundByIndex", "sound-names",
    ["ARM requires table load +0x2c, AudioManager load +0x28, and 0x80 slot scaling",
     "All seven direct PlaySoundByName calls lack that sequence; tail-call and pointer-thunk scans are empty, including undefined/orphaned bytes"],
    [".agent_work/arm/sdt/000f5460.c", ".agent_work/arm/sdt/000f5460.asm",
     f"{CACHE}/sound_wrapper_scan.json", f"{CACHE}/scan_sound_wrapper.py",
     f"{CACHE}/sound_other_callers.json", f"{CACHE}/sound_other_caller_disasm_80aa39e4.json",
     f"{CACHE}/sound_jal_byte_scan.json", f"{CACHE}/sound_tail_byte_scan.json",
     f"{CACHE}/sound_pointer_byte_scan.json", f"{CACHE}/sound_sll7_scan.json",
     f"{CACHE}/sound_code_gaps.json"],
    "No correspondence or ARM-ONLY proposal is made. GameState wrapper 0x80a4b5c0 is a different narrow-slot consumer and is excluded. NEXT STEP: independent A3 review of the cached complete call/field scans; if a different DialogManager layout is suspected, document it before checking register-indirect or moved wrappers again.",
    "Expected zero-caller wrapper, complete raw JAL/J/pointer scans, full aligned-word +0x2c/+0x28 scan, 16-instruction call windows, 246 code gaps, alternate caller review.",
    "A3 independent absence review; investigate alternate table layout only with new evidence.")
add("XBB-422", "Texture::PrepareClippedDraw", "0x000ce8a4", "0x80a0d058", "Texture_PrepareClippedDraw_Inlined", "scaled", "SAME", "CONFIRMED",
    ["ARM unscaled setup clips source/destination edges and prepares primary/detail source pointers plus a four-byte target",
     "A320 BlitUnscaled repeats clipping, source-left/top advancement, target at 0x80a0d110, primary at 0x80a0d154, secondary at 0x80a0d16c, then mode dispatch"],
    [".agent_work/arm/absence/000ce8a4.c", ".agent_work/arm/absence/000ce8a4.asm",
     ".agent_work/arm/absence/000d49c8.c", ".agent_work/arm/absence/000d49c8.asm",
     f"{CACHE}/clipped_blit_candidates.json", f"{CACHE}/clipped_blit_disasm_80a0cff8.json",
     f"{CACHE}/clipped_blit_xrefs.json"],
    "The uncalled ARM helper is inlined in ARM ScreenBlitter_BlitUnscaled, and the corresponding A320 blitter contains the same setup. Eliminated candidates 0x80a10a8c and 0x80a12da0 are not used. Inline correspondence only; any future writeback is comment-only.",
    "Expected unscaled blit caller, four clipping paths, computed source/destination pointers, mode dispatch and 14 A320 callers.",
    "A3 should validate the inline setup and field mapping; no absence or standalone rename is proposed.")

assert len(rows) == 24
for row in rows:
    source = row["notes"].split(";", 1)[0].removeprefix("source=")
    assert re.fullmatch(r"XBB-\d{3}", source)
    assert list(row)[:15] == SCHEMA
    assert row["arm_addr"] is None or re.fullmatch(r"0x[0-9a-f]{8}", row["arm_addr"])
    assert row["mips_addr"] is None or re.fullmatch(r"0x[0-9a-f]{8}", row["mips_addr"])
    assert row["match"]["confidence"] in ("CONFIRMED", "PROBABLE", "SPECULATIVE")
    assert (row["direction"] == "n/a") == (row["class"] == "SAME")
    assert row["evidence_refs"] and all((ROOT / ref).is_file() for ref in row["evidence_refs"]), row["id"]
    assert row["status"] == "proposed" and row["owner"] == "A2" and row["actions_applied"] == []
    if row["class"] == "UNRESOLVED":
        assert "NEXT STEP:" in row["notes"], row["id"]
    if "_Inlined" in row["proposed_name"]:
        assert "comment-only" in row["notes"]
assert [row["id"] for row in rows] == [f"A2-ABS-{i:03d}" for i in range(1, 25)]
assert len({row["notes"].split(";", 1)[0].removeprefix("source=") for row in rows}) == 24
assert not any(row["class"] in ("ARM-ONLY", "MIPS-ONLY") for row in rows)

OUT.mkdir(parents=True, exist_ok=True)
final = OUT / "mips_absence_followup.jsonl"
final.write_text("".join(json.dumps({k: v for k, v in row.items() if not k.startswith("_")},
                                   separators=(",", ":")) + "\n" for row in rows))
conf = Counter(row["match"]["confidence"] for row in rows)
classes = Counter(row["class"] for row in rows)
resolved = sum(row["class"] != "UNRESOLVED" for row in rows)
only = sum(row["class"] in ("ARM-ONLY", "MIPS-ONLY") for row in rows)
lines = [
    "# ARM/A320 bounded absence/correspondence followup", "",
    "This package contains 24 read-only A2 proposals for `/7days_a320.bin`. All rows are `status=proposed`, `owner=A2`, and `actions_applied=[]`. Source XBB IDs are retained in notes. No native writeback, ledger merge, documentation edit, portable-source edit, or earlier-proposal edit was performed. Classes remain subject to independent A3 review.", "",
    "## Totals", "",
    f"- Resolved correspondences: **{resolved}**.",
    f"- ARM-ONLY/MIPS-ONLY proposals: **{only}**.",
    f"- Unresolved rows: **{len(rows) - resolved - only}**.",
    f"- Confidence: {dict(conf)}.",
    f"- Classes: {dict(classes)}.",
    "- Six PointerVector bodies, four geometry targets, raw Stream from-memory construction, and Texture_PrepareClippedDraw are resolved. Stream Tell and the DialogManager-table sound wrapper remain unresolved.", "",
    "## Search method", "",
    "The pass used curated ARM callers and exact identities before MIPS matching. It checked expected call sites, inlined operations, tail merges/thunks, outlining, and moved or undefined bodies within the bounded per-target scope. It did not promote any ONLY claim, so no ONLY proposal requires a wider exhaustive-absence proof. Inline rows are comment-only candidates and do not assert standalone helpers.", "",
    "All 12 MIPS pitfalls were applied: delay slots and PC+8 returns; Ghidra lifting checks; no bal phantom functions; sign-extended immediates and LUI compensation; merged unaligned accesses where relevant; mult/div HI/LO and signedness; slt/sltu branch semantics; `$zero` and pseudo-ops; MIPS32 LE/no-FPU with soft-float treated as RUNTIME; inlining before absence claims; frame/save patterns excluded as deltas; and little-endian decoding. Struct offsets come from MIPS accesses.", "",
    "The sound followup used a complete aligned-word scanner (`scan_sound_wrapper.py`) rather than capped instruction results. It found seven direct PlaySoundByName calls, no direct tail jump, and no pointer word. None of the 16-instruction call windows contains the required +0x2c/+0x28/sll-7 sequence. The scan covers all 321,336 aligned words, including undefined and orphaned bytes, and is supplemented by 246 reported code gaps.", "",
    "## Per-target results", "",
]
for row in rows:
    source = row["notes"].split(";", 1)[0].removeprefix("source=")
    lines += [
        f"### {row['id']} — {source} `{row['class_method']}`", "",
        f"- Searches: {row['_search']}",
        f"- Proposal: **{row['class']}**, confidence **{row['match']['confidence']}**, ARM `{row['arm_addr']}`, A320 `{row['mips_addr']}`.",
        f"- {row['_next']}", "",
    ]
lines += [
    "## Artifacts and validation", "",
    "- `.agent_work/outbox/A2/mips_absence_followup.jsonl`: exact shared schema and all 24 rows.",
    "- `.agent_work/outbox/A2/mips_absence_followup.md`: this report.",
    "- `.agent_work/a320/absence/build_followup.py`: deterministic generator and validator.",
    "- `.agent_work/a320/absence/`: cached decompilations, disassemblies, xrefs, raw searches, RTTI records, and the complete sound scanner.", "",
    "Validation checks sequential IDs, exact shared keys, source XBB uniqueness, address forms, evidence existence, SAME/direction rules, unresolved NEXT STEP text, inline comment-only notes, and the zero ONLY count. No conflicts were found, so `absence_conflicts.jsonl` was not created.",
]
(OUT / "mips_absence_followup.md").write_text("\n".join(lines) + "\n")
print(f"rows={len(rows)} resolved={resolved} only={only} unresolved={len(rows) - resolved - only}")
print(f"confidence={dict(conf)} classes={dict(classes)}")
