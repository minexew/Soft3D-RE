#!/usr/bin/env python3
import json
import shutil
import urllib.parse
import urllib.request
from collections import Counter
from pathlib import Path

ROOT = Path(__file__).resolve().parents[3]
CACHE = ROOT / ".agent_work/a320/presentation"
OUT = ROOT / ".agent_work/outbox/A2"
PROGRAM = "/7days_a320.bin"


def R(arm, mips, method, proposed, subsystem, anchors, notes, cls="SAME", direction="n/a", impact="none", function_addr=None, raw_len=0, raw_source=None, extra_refs=None):
    return {
        "arm_addr": arm, "mips_addr": mips, "class_method": method, "proposed_name": proposed,
        "subsystem": subsystem, "class": cls, "direction": direction, "portable_impact": impact,
        "anchors": anchors, "notes": notes, "function_addr": function_addr or mips,
        "raw_len": raw_len, "raw_source": raw_source, "extra_refs": extra_refs or [],
    }


ROWS = [
R("0x000f2ec4", "0x80a661c8", "Engine::RunFrame", "Engine_RunFrame", "frame", ["A320_GameMain calls 0x80a661c8 once per frame", "back-buffer bind precedes halfword hook gates, UpdateFrame/RenderFrame, audio/video/input and limiter"], "Matches native frame order with no null-back-buffer or video-status early exit; A4 retains the platform video bodies."),
R("0x000f30e8", "0x80a662d8", "Engine::UpdateFrame", "Engine_UpdateFrame", "frame", ["seven queue-count stores are cleared before virtual +0x2c", "sole direct caller is Engine_RunFrame at 0x80a661c8"], "Nonvirtual UpdateFrame helper with the same clear-then-update sequence."),
R("0x000f3138", "0x80a66338", "Engine::RenderFrame", "Engine_RenderFrame", "frame", ["sort calls 0,1,3,4,5,6 precede scene/overlay rendering and PostRender +0x38", "conditional Present is followed by virtual DrawFPS +0x3c, whose GameEngine target 0x80a9fa8c is `jr ra; nop`"], "MIPS adds a post-present DrawFPS dispatch, but the concrete GameEngine override is empty, so there is no rendered output or frame-state delta.", extra_refs=[".agent_work/a320/presentation/raw_gameengine_drawfps.json"]),
R("0x000f3794", "0x80a663dc", "Renderer::Present", "Renderer_Present_Inlined", "present", ["RenderFrame loads the embedded Raster at renderer+0x68374", "direct 0x80a10a1c call is guarded only by presentation enable at +0x28"], "Inline Renderer_Present forwarding at 0x80a663dc; comment-only candidate with no standalone absence claim.", function_addr="0x80a66338"),
R("0x000ca118", "0x80a10a1c", "Raster::Present", "Raster_Present", "present", ["active shader at +0x327c is invoked through vtable+0x08", "source pixels come from current texture +0x3268/+0x4c and destination from +0x3260 without null guards"], "Matches current-texture-to-active-shader presentation; platform Update/copy is excluded."),
R("0x00031dc4", "0x80a71120", "Raster::SelectShader", "Raster_SelectShader_Inlined", "present", ["Fade_StartFade has custom-versus fog/default selection into active +0x327c", "delay slot loads persistent orientation at +0x3288 before BasicShader_SetEnabled"], "Inline selector at 0x80a71120. Selection matches, but the callee ignores the supplied orientation and stores zero. Direction unknown; comment-only candidate.", cls="DELTA", direction="unknown", impact="version-delta", function_addr="0x80a710ec", extra_refs=[".agent_work/a320/presentation/search_orientation_3288.json"]),
R("0x0003193c", "0x80aa3c9c", "Raster::SetFogEnabled", "Raster_SetFogEnabled_Inlined", "present", ["zero branch stores fogEnabled=0 at +0x364f and BasicShader at +0x327c; nonzero branch stores 1 and FogShader", "both branches apply +0x3288 through a setter that ignores its argument"], "Inline fog-enable behavior at 0x80aa3c9c and the nonzero branch at 0x80aa3d64. Selection matches; orientation application differs. Direction unknown; comment-only candidate.", cls="DELTA", direction="unknown", impact="version-delta", function_addr="0x80aa3c58", extra_refs=[".agent_work/a320/presentation/search_orientation_3288.json"]),
R("0x00071c14", "0x80aa0228", "Raster::SetShaderEnabled", "Raster_SetShaderEnabled_Inlined", "present", ["supplied orientation is stored at +0x3288 before the active-shader setter call", "the called setter at 0x80a21840 ignores that value and stores enabled=0"], "Inline orientation setter at 0x80aa0228. Persistent store matches ARM, but effective enabled state is always zero. Direction unknown; comment-only candidate.", cls="DELTA", direction="unknown", impact="version-delta", function_addr="0x80aa01fc", extra_refs=[".agent_work/a320/presentation/search_orientation_3288.json"]),
R("0x000f2ce0", "0x80a66030", "Engine::Start", "Engine_Start", "lifecycle", ["running==0 gate precedes video start/back-buffer/blitter binding", "running=1 and Input_ClearKey follow the binding sequence"], "Matches Start's running-zero condition and core binding order; platform timer/video calls remain A4 scope."),
R("0x000f2dac", "0x80a660ec", "Engine::Suspend", "Engine_Suspend", "lifecycle", ["running!=0 gate precedes video stop and conditional audio pause", "running word at +0x08 clears last; vtable slot is +0x1c"], "Matches running-nonzero suspension and state order."),
R("0x000f2e20", "0x80a66140", "Engine::Resume", "Engine_Resume", "lifecycle", ["entry has no running!=0 branch and starts video unconditionally", "back-buffer/blitter are rebound before running=1 and audio resume"], "DELTA: ARM requires running!=0; MIPS performs the complete rebind unconditionally. Direction unknown.", cls="DELTA", direction="unknown", impact="version-delta"),
R("0x000f2c8c", "0x80a65fd4", "Engine::StartGameEngineTimer", "StartGameEngineTimer", "timing", ["target FPS is stored at +0x14 and unsigned 1000000/fps at +0x1c", "17 FPS yields 58823 microseconds"], "Nonzero-FPS behavior matches. ARM zero-divisor outcome remains UNVERIFIED; the local MIPS trap is not evidence for it."),
R("0x000f31bc", "0x80a66414", "Engine::LimitFrameRate", "Engine_LimitFrameRate", "timing", ["wrapped 32-bit elapsed uses +0x10 minus +0x0c", "signed-negative skips sleep, unsigned interval comparison sleeps only the remainder, then +0x0c refreshes"], "Matches native 32-bit elapsed/remainder logic; OS tick conversion remains A4 scope."),
R("0x000aeb30", "0x80a217e0", "BasicShader::Constructor", "BasicShader_Ctor", "basic-shader", ["vtable 0x80ae2770 plus descriptor width/height/aspect stores", "enabled at +0x10 is zero, with independent duplicate at 0x80a21810"], "DELTA: MIPS initializes enabled=0; ARM initializes enabled=1. Other base initialization matches. Direction unknown.", cls="DELTA", direction="unknown", impact="version-delta"),
R("0x000aec50", "0x80a21840", "BasicShader::SetEnabled", "BasicShader_SetEnabled", "basic-shader", ["single `sw zero,0x10(a0)` body ignores the supplied argument", "ARM writes the argument then normalizes zero to one"], "DELTA: MIPS always stores zero; ARM stores the supplied nonzero value and maps zero to one. Direction unknown.", cls="DELTA", direction="unknown", impact="version-delta"),
R("0x000aec98", "0x80a21848", "BasicShader::Render", "BasicShader_Render", "basic-shader", ["raw loop computes width*height then loads 32-bit source and stores 16-bit destination linearly", "no enabled/orientation test and no RGB expansion"], "REWRITE: MIPS is a linear RGB565 copy with 32-bit loads and 16-bit stores, replacing ARM's oriented 0x00RRGGBB expansion. Raw vtable target; instruction-comment candidate only.", cls="REWRITE", direction="unknown", impact="version-delta", raw_len=52, raw_source="raw_basic_render.json"),
R("0x000aeff4", "0x80a218e8", "FogShader::Constructor", "FogShader_Ctor", "fog-shader", ["base constructor is followed by Fog vtable and range initialization", "0x20000 color allocation precedes ordered attenuation/color builders; duplicate at 0x80a2187c"], "DELTA: inherited enabled=0 differs from ARM; allocation/table construction otherwise corresponds. Direction unknown.", cls="DELTA", direction="unknown", impact="version-delta"),
R("0x000af658", "0x80a21bd4", "FogShader::BuildAttenuationTable", "FogShader_BuildAttenuationTable", "fog-shader", ["0xf000/0x1000 range factors derive full/start reciprocal depths and clamp full depth to 0xffff", "positive count frees/reallocates and stores clamped attenuation bytes"], "Nonzero arithmetic and allocation behavior match. Reciprocal zero-divisor outcomes remain UNVERIFIED."),
R("0x000af940", "0x80a21eb4", "FogShader::BuildColorTable", "FogShader_BuildColorTable", "fog-shader", ["four nested 0..15 loops generate 16^4 entries", "packed intensity/r/g/b index and two-byte stores match the color-table layout"], "Matches table generation and RGB565 packing; runtime table bytes are not used as identity evidence."),
R("0x000af3e4", "0x80a21b10", "FogShader::Render", "FogShader_Render", "fog-shader", ["raw loop applies full/start depth tests and attenuation/color-table lookup", "destination is a linear 16-bit store with no orientation or XRGB expansion"], "REWRITE: depth/table behavior corresponds, but output representation/traversal changes to linear RGB565. Raw vtable target; instruction-comment candidate only.", cls="REWRITE", direction="unknown", impact="version-delta", raw_len=196, raw_source="raw_fog_render.json"),
R("0x000e2710", "0x80a70dc8", "MotionBlurShader::Constructor", "MotionBlurShader_Ctor", "motion-blur", ["base constructor, MotionBlur vtable 0x80ae55d8, and width*height*4 history allocation", "no reset/history initialization; duplicate at 0x80a70d80"], "DELTA: inherited enabled=0 differs from ARM; uninitialised reset/history behavior otherwise corresponds. Direction unknown.", cls="DELTA", direction="unknown", impact="version-delta"),
R("0x000e2680", "0x80a70d80", "MotionBlurShader::ConstructorDuplicate", "MotionBlurShader_CtorDuplicate", "motion-blur", ["independent body repeats base/vtable/history allocation stores", "no direct callers and no reset/history initialization"], "DELTA: duplicate has the same inherited enabled=0 state and otherwise matches the ARM duplicate. Direction unknown.", cls="DELTA", direction="unknown", impact="version-delta"),
R("0x000e2928", "0x80a70ed8", "MotionBlurShader::ResetHistory", "MotionBlurShader_ResetHistory", "motion-blur", ["single `sw 1,0x18` store", "direct GameSI presentation-selection caller"], "The reset request store matches ARM; the separate MIPS render body does not consume it, which is classified in Render."),
R("0x000e2950", "0x80a70ee4", "MotionBlurShader::Render", "MotionBlurShader_Render", "motion-blur", ["raw per-channel current/4 plus previous*7/8 arithmetic clamps at 255 and updates 32-bit history", "destination is packed RGB565 with a 16-bit linear store; reset flag +0x18 is not read"], "REWRITE: history blend remains, but oriented XRGB output/reset-copy behavior is replaced by linear RGB565 output and no reset consumption. Raw vtable target; instruction-comment candidate only.", cls="REWRITE", direction="unknown", impact="version-delta", raw_len=268, raw_source="raw_motion_render.json"),
R("0x00030fdc", "0x80acc344", "GrayShader::Constructor", "GrayShader_Ctor_Inlined", "gray-shader", ["Scene_Ctor installs Gray vtable 0x80ae55c0 at 0x80acc344", "base construction leaves enabled=0 rather than ARM's one"], "DELTA: inline constructor with inherited enabled=0; no additional fields. Comment-only candidate with no standalone absence claim.", cls="DELTA", direction="unknown", impact="version-delta", function_addr="0x80acc180"),
R("0x000e3064", "0x80a70ff0", "GrayShader::Render", "GrayShader_Render", "gray-shader", ["raw depth comparisons cover 0x6fff0000 and 0x7fff0000 before bypass copy", "non-bypass uses blue-derived (b<<11)|(b<<3)|b and linear 16-bit stores"], "REWRITE: linear RGB565 output and a narrower blue-gray formula replace ARM's oriented (b<<19)|(b<<11)|(b<<3) XRGB result. Raw vtable target; instruction-comment candidate only.", cls="REWRITE", direction="unknown", impact="version-delta", raw_len=116, raw_source="raw_gray_render.json"),
R("0x000e32f0", "0x80a710a8", "FadeShader::Constructor", "FadeShader_Ctor", "fade-shader", ["base constructor and Fade vtable 0x80ae55a8 with zeroed frame/fade state", "independent duplicate at 0x80a71064"], "DELTA: inherited enabled=0 differs from ARM; other constructor stores match. Direction unknown.", cls="DELTA", direction="unknown", impact="version-delta"),
R("0x000e3270", "0x80a71064", "FadeShader::ConstructorDuplicate", "FadeShader_CtorDuplicate", "fade-shader", ["independent body repeats base/vtable/state initialization", "no direct callers"], "DELTA: duplicate has the same inherited enabled=0 state and otherwise matches. Direction unknown.", cls="DELTA", direction="unknown", impact="version-delta"),
R("0x0003173c", "0x80accea8", "FadeShader::SetRenderer", "FadeShader_SetRenderer_Inlined", "fade-shader", ["Scene_BindEngineServices loads Fade at scene+0x918 and stores renderer at Fade+0x14", "store immediately follows virtual scene initialization"], "Inline late binding at 0x80accea8; comment-only candidate with no standalone absence claim.", function_addr="0x80acce04"),
R("0x000e3370", "0x80a710ec", "FadeShader::StartFade", "FadeShader_StartFade", "fade-shader", ["frameCount/fadeOut/color/mode stores precede frame=0/completed=0/active=1", "renderer selection is inlined at 0x80a71120 and sets the custom Fade active"], "Matches StartFade state setup and custom selection; orientation-only behavior is assigned to the selector/setter rows."),
R("0x000e3414", "0x80a71174", "FadeShader::IsCompleted", "FadeShader_IsCompleted", "fade-shader", ["returns completed at +0x24 as a Boolean", "12-byte direct accessor"], "Matches completed-state query."),
R("0x000e3448", "0x80a71180", "FadeShader::IsActive", "FadeShader_IsActive", "fade-shader", ["returns active at +0x20 as a Boolean", "12-byte direct accessor"], "Matches active-state query."),
R("0x000e347c", "0x80a7118c", "FadeShader::Complete", "FadeShader_Complete", "fade-shader", ["sets completed=1 and active=0", "fade-in branch restores fog-dependent default and reapplies +0x3288"], "Matches completion state and default-shader restoration; the orientation-only setter delta is assigned separately."),
R("0x000e34d0", "0x80a711f0", "FadeShader::Render", "FadeShader_Render", "fade-shader", ["frame/frameCount transitions and 31-scaled alpha are followed by packed interpolation for 2..30", "alpha<=1 preserves source, alpha>=31 selects target; output is linear 16-bit"], "REWRITE: endpoint handling and linear RGB565 output replace ARM's full packed-blend/oriented XRGB path. Local zero-divisor behavior is not used to infer ARM's external outcome.", cls="REWRITE", direction="unknown", impact="version-delta"),
R("0x000e3908", "0x80a713e0", "InkShader::Constructor", "InkShader_Ctor", "ink-shader", ["base/secondary vtables 0x80ae5578 and 0x80ae5590 with timer base", "state fields are cleared; duplicate at 0x80a7138c"], "DELTA: inherited enabled=0 differs from ARM; secondary base and state initialization otherwise correspond. Direction unknown.", cls="DELTA", direction="unknown", impact="version-delta"),
R("0x000e3830", "0x80a7138c", "InkShader::ConstructorDuplicate", "InkShader_CtorDuplicate", "ink-shader", ["independent body repeats base/secondary/timer/state initialization", "no direct callers"], "DELTA: duplicate has the same inherited enabled=0 state and otherwise matches. Direction unknown.", cls="DELTA", direction="unknown", impact="version-delta"),
R("0x000e39ac", "0x80a71434", "InkShader::Reset", "InkShader_Reset", "ink-shader", ["clears active at +0x1c and completed at +0x20", "12-byte direct body"], "Matches Reset's two state clears."),
R("0x000e39e0", "0x80a71440", "InkShader::StartInk", "InkShader_StartInk", "ink-shader", ["nonnull engine and inactive gate disable submit/prepare and set active=1", "engine/mode are stored at +0x24/+0x28 but initial history is not stored at +0x38"], "DELTA: hook/state activation matches, but ARM also stores initial history at +0x38; this body does not. Direction unknown.", cls="DELTA", direction="unknown", impact="version-delta"),
R("0x000e3a80", "0x80a714a0", "InkShader::StopInk", "InkShader_StopInk", "ink-shader", ["submit/prepare are reenabled before completed=1 and active=0", "uses engine at +0x24"], "Matches StopInk's hook restoration and state transition."),
R("0x000e3ae4", "0x80a714e4", "InkShader::Render", "InkShader_Render", "ink-shader", ["RGB565 channel thresholds control completed and four-neighbor SubtractInk calls", "uses current destination instead of swapping prior-buffer history and writes 16-bit neighbors"], "REWRITE: current-buffer RGB565 processing replaces ARM's previous-buffer expanded-color/orientation-independent history behavior. Direction unknown.", cls="REWRITE", direction="unknown", impact="version-delta"),
R("0x000e3e58", "0x80a716e0", "InkShader::IsCompleted", "InkShader_IsCompleted", "ink-shader", ["returns completed at +0x20 as a Boolean", "called directly by Scene_PostUpdate at 0x80acf264"], "Matches completed-state query."),
R("0x000e3e8c", "0x80a716ec", "InkShader::IsActive", "InkShader_IsActive", "ink-shader", ["returns active at +0x1c as a Boolean", "called directly by Scene_PostUpdate at 0x80acf200 and 0x80acf290"], "Matches active-state query."),
R("0x000e3ec0", "0x80a716f8", "InkShader::SetEngine", "InkShader_SetEngine", "ink-shader", ["stores the engine at timer base +0x30 and secondary base +0x18", "secondary-vtable thunk 0x80ae576c separately subtracts 0x14 and tail-calls this body"], "Matches both ARM S3dBase_SetEngine calls, inlined on MIPS. This is the actual InkShader_SetEngine, distinct from the secondary-vtable thunk."),
R("0x000e4824", "0x80ae2010", "InkShader::SubtractInk", "InkShader_SubtractInk", "ink-shader", ["RGB565 blue/green/red channel subtraction clamps underflow to zero and stores a halfword", "called four times for neighbors by InkShader_Render at 0x80a714e4"], "REWRITE: direct packed-RGB565 channel arithmetic replaces ARM's expanded 0x00RRGGBB subtraction/repacking path. Direction unknown.", cls="REWRITE", direction="unknown", impact="version-delta"),
R("0x00030f98", "0x80acc36c", "BlindShader::Constructor", "BlindShader_Ctor_Inlined", "blind-shader", ["Scene_Ctor installs Blind vtable 0x80ae5560 at 0x80acc36c", "base construction leaves enabled=0 rather than ARM's one"], "DELTA: inline constructor with inherited enabled=0 and no extra fields. Comment-only candidate with no standalone absence claim.", cls="DELTA", direction="unknown", impact="version-delta", function_addr="0x80acc180"),
R("0x000e3f00", "0x80a71704", "BlindShader::Render", "BlindShader_Render", "blind-shader", ["scale uses (height-1) and coordinate Y only, with fixed-point channel attenuation", "destination is a linear 16-bit store with no enabled/alternate-X path"], "REWRITE: Y-only linear attenuation replaces ARM's orientation-dependent coordinate/traversal. Height-one ARM zero-divisor behavior remains UNVERIFIED and is not inferred from local soft-float results.", cls="REWRITE", direction="unknown", impact="version-delta"),
R("0x00030f30", "0x80acc394", "TwistShader::Constructor", "TwistShader_Ctor_Inlined", "twist-shader", ["Scene_Ctor installs Twist vtable 0x80ae5548 at 0x80acc394", "base construction leaves enabled=0 rather than ARM's one"], "DELTA: inline constructor with inherited enabled=0; amplitude/offset/velocity behavior is assessed in Render. Comment-only candidate with no standalone absence claim.", cls="DELTA", direction="unknown", impact="version-delta", function_addr="0x80acc180"),
R("0x000e43f0", "0x80a719ac", "TwistShader::Render", "TwistShader_Render", "twist-shader", ["local row step starts +1 and clamps sampleX while persistent offset/velocity bounce at amplitude boundaries", "source samples are stored as linear RGB565 halfwords with no orientation or XRGB expansion"], "REWRITE: row-bounce structure corresponds, but output representation/traversal changes to linear RGB565. Raw vtable target; instruction-comment candidate only.", cls="REWRITE", direction="unknown", impact="version-delta", raw_len=244, raw_source="raw_twist_render.json"),
R("0x000e4990", "0x80a71a18", "TwistShader::ExpandRgb565", "TwistShader_ExpandRgb565_Inlined", "twist-shader", ["sample load at 0x80a71a18 is followed directly by a 16-bit store", "ARM calls the expansion helper twice per unrolled iteration; MIPS has one inlined low-halfword copy per iteration"], "REWRITE: direct RGB565 load/store replaces the expansion helper and collapses the two ARM call sites into one inlined operation. Comment-only candidate with no standalone absence claim.", cls="REWRITE", direction="unknown", impact="version-delta", raw_len=8, extra_refs=[".agent_work/a320/presentation/raw_twist_render.json"]),
R("0x000d4568", "0x80a0ccec", "ScreenBlitter::Constructor", "ScreenBlitter_Ctor", "blitter", ["0x134-byte object initializes target/secondary state and transparent marker 0x7fff0000", "26 function-descriptor pointer pairs are installed at object+0x5c with dimensions from the descriptor"], "Matches constructor layout, descriptor count, and initial state. Later mode-selection and blit loops are follow-up scope.", extra_refs=[".agent_work/arm/presentation/blitter_dispatch.json"]),
]

assert len(ROWS) == 50
EXPECTED_CLASSES = {"SAME": 23, "DELTA": 17, "REWRITE": 10}


def native_call(endpoint, params):
    opener = urllib.request.build_opener(urllib.request.ProxyHandler({}))
    url = "http://127.0.0.1:8089/" + endpoint + "?" + urllib.parse.urlencode({"program": PROGRAM, **params})
    with opener.open(url, timeout=120) as response:
        return json.loads(response.read())


def write_json(path, data):
    path.parent.mkdir(parents=True, exist_ok=True)
    path.write_text(json.dumps(data, indent=2, ensure_ascii=False) + "\n")


def cache_disassembly(index, row):
    path = CACHE / f"A2-V-{index:03d}_disasm.json"
    if path.exists():
        return path
    if row["raw_source"]:
        shutil.copyfile(CACHE / row["raw_source"], path)
        return path
    if row["raw_len"]:
        data = native_call("disassemble_bytes", {"start_address": row["mips_addr"], "length": row["raw_len"], "include_instructions": "true", "dry_run": "true"})
        if not data.get("success") or not data.get("dry_run") or data.get("truncated"):
            raise RuntimeError(f"raw disassembly failed for A2-V-{index:03d}: {data}")
    else:
        prior = CACHE / f"disasm_{row['function_addr']}.json"
        if prior.exists():
            shutil.copyfile(prior, path)
            return path
        data = native_call("disassemble_function", {"address": row["mips_addr"]})
        if not data.get("instructions") or not data.get("resolved_function"):
            raise RuntimeError(f"disassembly failed for A2-V-{index:03d}: {data}")
    write_json(path, data)
    return path


def function_cache_index():
    found = {}
    priorities = ["functions_ink_status.json", "functions_binding_status.json", "functions_scene_bindings.json", "functions_state_selectors.json", "functions_fog_small_methods.json", "functions_core_068_080.json", "functions_core_067.json", "functions_core_055_067.json", "functions_core_035_054.json", "functions_core_021_034.json", "functions_core_001_020.json", "functions_selector_forwarders.json", "functions_frame_roots.json"]
    for name in priorities:
        path = CACHE / name
        if not path.exists():
            continue
        data = json.loads(path.read_text())
        for address, function in data.get("functions", {}).items():
            if "error" not in function:
                found.setdefault(address.lower(), (function, path))
    return found


def build_rows(start, stop):
    functions = function_cache_index()
    output = []
    cache_index = []
    for index in range(start, stop + 1):
        row = ROWS[index - 1]
        disasm = cache_disassembly(index, row)
        evidence = [f".agent_work/arm/presentation/{row['arm_addr'][2:]}.c", f".agent_work/arm/presentation/{row['arm_addr'][2:]}.asm", str(disasm.relative_to(ROOT))]
        function_path = None
        if not row["raw_len"]:
            key = row["function_addr"].lower()
            if key not in functions:
                raise RuntimeError(f"missing function bundle for A2-V-{index:03d} at {key}")
            function, source = functions[key]
            function_path = CACHE / f"A2-V-{index:03d}_function.json"
            write_json(function_path, {"source_cache": str(source.relative_to(ROOT)), "requested_address": row["mips_addr"], "function": function})
            evidence.append(str(function_path.relative_to(ROOT)))
        evidence.extend(row["extra_refs"])
        item = {
            "id": f"A2-V-{index:03d}", "arm_addr": row["arm_addr"], "mips_addr": row["mips_addr"],
            "class_method": row["class_method"], "proposed_name": row["proposed_name"],
            "subsystem": row["subsystem"], "match": {"confidence": "CONFIRMED", "anchors": row["anchors"]},
            "class": row["class"], "direction": row["direction"], "evidence_refs": evidence,
            "portable_impact": row["portable_impact"], "actions_applied": [], "status": "proposed",
            "owner": "A2", "notes": row["notes"],
        }
        output.append(item)
        cache_index.append({"id": item["id"], "arm_addr": item["arm_addr"], "mips_addr": item["mips_addr"], "disassembly": evidence[2], "function": str(function_path.relative_to(ROOT)) if function_path else None, "raw_instruction_site": bool(row["raw_len"]), "inline_site": "Inlined" in row["proposed_name"]})
    return output, cache_index


def write_jsonl(path, rows):
    path.write_text("".join(json.dumps(row, separators=(",", ":"), ensure_ascii=False) + "\n" for row in rows))


def report(rows, checkpoint):
    classes = Counter(row["class"] for row in rows)
    confidence = Counter(row["match"]["confidence"] for row in rows)
    subsystems = Counter(row["subsystem"] for row in rows)
    inline = sum("Inlined" in row["proposed_name"] for row in rows)
    raw = sum(row["mips_addr"] in {"0x80a21848", "0x80a21b10", "0x80a70ee4", "0x80a70ff0", "0x80a719ac"} for row in rows)
    lines = [
        f"# A2 B06 core video/presentation mapping — checkpoint {checkpoint:03d}", "",
        "Program: `/7days_a320.bin` (MIPS:LE:32:default, little-endian). Read-only analysis; `actions_applied=[]`, `status=proposed`, and `owner=A2` on every row. Proposed classes are A3 triage, not merged dispositions.", "",
        f"- Denominator: {len(rows)}/{checkpoint} targets in this checkpoint; full-pass denominator is 50.",
        f"- Confidence: CONFIRMED={confidence.get('CONFIRMED', 0)}, PROBABLE=0, SPECULATIVE=0, UNRESOLVED=0.",
        f"- Classes: SAME={classes.get('SAME', 0)}, DELTA={classes.get('DELTA', 0)}, REWRITE={classes.get('REWRITE', 0)}, UNRESOLVED=0.",
        f"- Inline comment-only sites: {inline}; raw instruction-comment sites: {raw}; native edits/function creations: 0.",
        f"- Coverage: frame={subsystems.get('frame', 0)}, present={subsystems.get('present', 0)}, lifecycle={subsystems.get('lifecycle', 0)}, timing={subsystems.get('timing', 0)}, Basic={subsystems.get('basic-shader', 0)}, Fog={subsystems.get('fog-shader', 0)}, MotionBlur={subsystems.get('motion-blur', 0)}, Gray={subsystems.get('gray-shader', 0)}, Fade={subsystems.get('fade-shader', 0)}, Ink={subsystems.get('ink-shader', 0)}, Blind={subsystems.get('blind-shader', 0)}, Twist={subsystems.get('twist-shader', 0)}, blitter={subsystems.get('blitter', 0)}.",
        "- The first 50 end at ScreenBlitter_Ctor. BlitUnscaled/BlitScaled/SelectMode/Clear and representative descriptor-selected loops are follow-up scope.", "",
        "## Confirmed native deltas and rewrites", "",
        "- Engine_Resume has no ARM running guard. BasicShader constructors use enabled=0 instead of 1, and BasicShader_SetEnabled ignores its argument and stores zero even when +0x3288 supplies the persistent orientation.",
        "- Basic/Fog/MotionBlur/Gray/Fade/Ink/Blind/Twist presenters use linear RGB565 16-bit output rather than ARM's oriented 0x00RRGGBB expansion. This is native render behavior, separate from A4's 16-bit LCD copy.",
        "- MotionBlur retains 1/4+7/8 history blending but not reset-copy behavior; Fade adds alpha-endpoint branches; Ink uses current rather than previous-buffer history; Blind uses Y-only attenuation; Twist retains local +1 row stepping and persistent bounce.",
        "- Engine_RenderFrame dispatches DrawFPS at +0x3c after presentation. Its GameEngine override at 0x80a9fa8c is an empty `jr ra; nop`, so no output results.",
        "- InkShader_SetEngine at 0x80a716f8 writes timer base +0x30 and secondary base +0x18. The secondary-vtable thunk at 0x80ae576c is separate and tail-calls it.", "",
        "## Verification limits and next steps", "",
        "- ARM zero-divisor behavior remains UNVERIFIED for timer setup, fog attenuation, Fade, and Blind. Local MIPS traps or soft-float results are not used to infer it.",
        "- No row is ARM-ONLY, MIPS-ONLY, or UNRESOLVED. Inline sites have no absence claim and are instruction-comment candidates only.",
        "- A4 retains LCD/VID/OS/input/timing mappings. Those platform bodies were not duplicated or reclassified as core deltas.",
        "- Portable bounds/capacity guards and SDL behavior were not used as native semantic evidence.", "",
        "## Targets", "",
        "| ID | ARM | MIPS | Method | Confidence | Class |",
        "|---|---:|---:|---|---|---|",
    ]
    for row in rows:
        lines.append(f"| {row['id']} | `{row['arm_addr']}` | `{row['mips_addr']}` | {row['class_method']} | {row['match']['confidence']} | {row['class']} |")
    lines.extend(["", "Per-target native disassembly and function bundles are under `.agent_work/a320/presentation/`. `target_cache_index.json` maps every row to its evidence. No `presentation_conflicts.jsonl` was needed.", ""])
    return "\n".join(lines)


def main():
    actual_classes = Counter(row["class"] for row in ROWS)
    if actual_classes != EXPECTED_CLASSES:
        raise RuntimeError(f"class totals {actual_classes} != {EXPECTED_CLASSES}")
    first, first_cache = build_rows(1, 25)
    write_jsonl(OUT / "mips_presentation_matches.checkpoint-025.jsonl", first)
    (OUT / "mips_presentation_matches.checkpoint-025.md").write_text(report(first, 25))
    write_json(CACHE / "target_cache_index.checkpoint-025.json", first_cache)
    all_rows, all_cache = build_rows(1, 50)
    write_jsonl(OUT / "mips_presentation_matches.jsonl", all_rows)
    (OUT / "mips_presentation_matches.md").write_text(report(all_rows, 50))
    write_jsonl(OUT / "mips_presentation_matches.checkpoint-050.jsonl", all_rows)
    (OUT / "mips_presentation_matches.checkpoint-050.md").write_text(report(all_rows, 50))
    write_json(CACHE / "target_cache_index.json", all_cache)
    print(json.dumps({"targets": len(all_rows), "classes": actual_classes, "confidence": Counter(row["match"]["confidence"] for row in all_rows), "inline": sum("Inlined" in row["proposed_name"] for row in all_rows), "raw_sites": 5}, default=dict, indent=2))


if __name__ == "__main__":
    main()
