#!/usr/bin/env python3
import json
import sys
from collections import Counter
from pathlib import Path

ROOT = Path(__file__).resolve().parent
OUT = ROOT.parent.parent / "outbox" / "A1"

INFO = {
    "000f2ec4": ("Engine::RunFrame", "frame", "Acquires the back buffer and binds it to the renderer, then runs conditional PreUpdate, UpdateFrame, conditional SubmitRenderables, conditional PrepareRender, RenderFrame, conditional PostUpdate, nonnull-audio Update, video Update, input Update, and LimitFrameRate in that order. The native void body has no null-back-buffer early return and does not test a video-update status; the portable bool early exits are not native behavior.", "direct call sequence at 0x000f2edc..0x000f2ff0 and halfword hook gates +0x20/+0x24/+0x26/+0x22"),
    "000f30e8": ("Engine::UpdateFrame", "frame", "Clears the seven render queues, calls Engine_SuspendEmpty, and dispatches virtual Update at vtable+0x2c. It is a nonvirtual helper called directly by RunFrame, not a vtable slot.", "RenderQueues_Clear then Engine_SuspendEmpty then virtual +0x2c; sole direct caller Engine_RunFrame"),
    "000f3138": ("Engine::RenderFrame", "frame", "Calls Engine_ResumeEmpty, sorts frame queues, renders scene queues and then the overlay queue, dispatches PostRender at +0x38, and calls Renderer_Present only when native +0x28 is nonzero. There is no FPS-draw call. It is nonvirtual.", "sort/scene/overlay/PostRender call order at 0x000f3154..0x000f3194 and conditional Present at 0x000f3198..0x000f31b0"),
    "000f3794": ("Renderer::Present", "present", "Loads the embedded Raster pointer at renderer+0x1a374 and tail-calls Raster_Present with no additional state or guard.", "single +0x1a374 load and direct Raster_Present call; sole direct caller Engine_RenderFrame"),
    "000ca118": ("Raster::Present", "present", "Gets pixels from currentTexture +0x1a68, then invokes activeShader +0x1a7c through vtable+0x08 with source pixels and backBuffer +0x1a60. The native body performs no active-shader, texture, pixel, or back-buffer null guard.", "GetTexturePixels at 0x000ca13c and indirect vtable+0x08 BLX at 0x000ca188"),
    "00031dc4": ("Raster::SelectShader", "present", "A nonnull custom shader becomes active directly. Null selects FogShader when fog byte +0x1e4f is nonzero and BasicShader otherwise, then always applies nShaderEnabled +0x1a88 through BasicShader_SetEnabled.", "null/custom branches and fog-dependent default selection followed unconditionally by SetEnabled"),
    "0003193c": ("Raster::SetFogEnabled", "present", "Stores fogEnabled at +0x1e4f, selects BasicShader for zero and FogShader for nonzero directly into activeShader +0x1a7c, then reapplies +0x1a88 to the newly selected shader.", "byte store +0x1e4f and two default-pointer selections before SetEnabled; direct Renderer_SetFogEnabled caller"),
    "00071c14": ("Raster::SetShaderEnabled", "present", "Stores the supplied orientation word at +0x1a88 and passes it to BasicShader_SetEnabled on activeShader +0x1a7c. Zero-to-one normalization occurs in the callee; other values are retained.", "word store +0x1a88 followed by active-shader SetEnabled call; direct Renderer_SetShaderEnabled caller"),
    "000f2ce0": ("Engine::Start", "lifecycle", "Acts only when running==0: starts video, acquires and binds the back buffer, binds ScreenBlitter to the renderer's current texture, sets running=1, clears input, and emits the platform timer event. Platform lifecycle internals remain in A4's scope.", "running-zero branch and Start/GetBackBuffer/SetBackBuffer/GetCurrentTexture/SetTexture/Input_ClearKey sequence"),
    "000f2dac": ("Engine::Suspend", "lifecycle", "Acts only when running!=0: stops video, pauses audio only when its pointer is nonnull, clears running, and emits the platform timer event. Engine and GameEngine both place this body at vtable+0x1c.", "running-nonzero branch and Stop/conditional Pause/running=0 order; raw vtable slot +0x1c"),
    "000f2e20": ("Engine::Resume", "lifecycle", "Acts when running!=0: starts video, reacquires and rebinds the back buffer, rebinds ScreenBlitter to the current texture, sets running=1, resumes audio without a null check, and emits the platform timer event. Engine and GameEngine both use vtable+0x20.", "running-nonzero branch and rebind sequence before AudioManager_Resume; raw vtable slot +0x20"),
    "000f2c8c": ("Engine::StartGameEngineTimer", "timing", "Logs the requested rate, stores targetFps at +0x14, and stores unsigned 1000000/targetFps at +0x1c. Target 17 yields 58823 microseconds. Target zero reaches imported __aeabi_uidivmod; its external-runtime outcome is UNVERIFIED.", "MOV/ADD numerator 0xf4240 at 0x000f2cc0..0x000f2cc4 and unsigned division call at 0x000f2ccc"),
    "000f31bc": ("Engine::LimitFrameRate", "timing", "Stores the current tick at +0x10, computes wrapped 32-bit elapsed=(+0x10)-(+0x0c), skips sleep for signed-negative elapsed, compares elapsed with interval +0x1c unsigned, sleeps only the remainder, then refreshes +0x0c with a new tick.", "RSB elapsed at 0x000f31f4, BLT at 0x000f3204, BCS at 0x000f3218, and remainder Sleep at 0x000f322c"),
    "000aeb30": ("BasicShader::Constructor", "basic-shader", "Installs vtable 0x0015b438, zeros then fills aspect ratio +0x0c, obtains width +0x04 and height +0x08 from the descriptor, and sets enabled +0x10 to one. The 0x14-byte base therefore carries aspect ratio in addition to the portable fields.", "vtable install plus width/height/aspect/enabled stores and eleven derived-constructor callers"),
    "000aec50": ("BasicShader::SetEnabled", "basic-shader", "Writes the supplied word to enabled +0x10, then replaces zero with one and retains every nonzero value.", "two native stores at +0x10 with zero test; three direct Raster callers"),
    "000aec98": ("BasicShader::Render", "basic-shader", "Reads the low RGB565 halfword from each four-byte source pixel and writes 0x00RRGGBB as (pixel&0xf800)<<8 | (pixel&0x07e0)<<5 | (pixel&0x001f)<<3, without low-bit replication. Enabled one maps (x,y) to h*(w-1-x)+y; every other value maps to h*x+(h-1-y). The inner body is four-pixel unrolled; malformed widths outside that native assumption remain UNVERIFIED.", "LDRH post-increment 4 and masks/shifts at 0x000aed30..0x000aed4c plus destination strides +/-height; vtable 0x0015b438+0x08"),
    "000aeff4": ("FogShader::Constructor", "fog-shader", "Runs BasicShader_Ctor, installs vtable 0x0015b420, clears attenuation/color pointers +0x1c/+0x20, sets range start=0x10000 and end=0x8c0000, allocates 0x20000 bytes for the color table, then builds attenuation followed by colors. Allocation failure behavior is external and UNVERIFIED.", "0x20000 AllocateMemory and ordered BuildAttenuationTable/BuildColorTable calls; two Raster-constructor callers"),
    "000af658": ("FogShader::BuildAttenuationTable", "fog-shader", "Derives full-fog and fog-start reciprocal depths from end-start, clamps full depth to 0xffff, and only for a positive count frees old attenuation, allocates round-up-four bytes, and stores clamped 0x10000..0xf0000 attenuation bytes. A nonpositive count leaves prior storage untouched. Reciprocal zero-divisor outcomes belong to the external runtime and remain UNVERIFIED.", "0xf000/0x1000 range factors, positive-count allocation branch, and byte stores; constructor and SetFog callers"),
    "000af940": ("FogShader::BuildColorTable", "fog-shader", "Generates all 16*16*16*16 RGB565 entries with four nested 0..15 loops. It packs each weighted color and memcpy-writes two bytes at ((intensity<<12)|(r<<8)|(g<<4)|b)*2 into the 0x20000-byte allocation. Claims use generation instructions, not a runtime table-content hash.", "four nested 0x10 bounds, packed index shifts 12/8/4, and memcpy length two"),
    "000af3e4": ("FogShader::Render", "fog-shader", "For depth zero or depth>=fullFogDepth it retains the source color; depth<=fogStartDepth uses the stored fog color; intermediate depth indexes attenuation and the generated color table. It then applies the BasicShader RGB expansion and the same two orientation traversals. Runtime table bytes are not used as an identity anchor.", "LDRH color/depth pairs, depth branches at 0x000af4b0..0x000af4c4, table-index shifts at 0x000af4cc..0x000af4ec, and vtable 0x0015b420+0x08"),
    "000e2710": ("MotionBlurShader::Constructor", "motion-blur", "Runs BasicShader_Ctor, installs vtable 0x0015c540, and allocates width*height*4 bytes into history +0x14. It does not initialize resetHistory +0x18 or the allocated history, so their initial values are indeterminate.", "vtable install and width*height*4 AllocateMemory with no +0x18 store; two Scene-constructor callers"),
    "000e2680": ("MotionBlurShader::ConstructorDuplicate", "motion-blur", "Independent duplicate constructor with the same base call, vtable 0x0015c540, history allocation +0x14, and lack of reset/history initialization as the primary. It has no registered direct callers and is retained as a separate native body.", "matching 35-instruction constructor body and identical callee/vtable anchors, with independent entry/literal pool"),
    "000e2928": ("MotionBlurShader::ResetHistory", "motion-blur", "Sets resetHistory +0x18 to one so the next active render first copies destination into history. It does not access the history pointer directly.", "single +0x18 one store and direct GameSI_SelectPresentationShader caller"),
    "000e2950": ("MotionBlurShader::Render", "motion-blur", "When reset is requested, first copies destination into history using the active orientation and clears resetHistory. Each channel then computes current/4 + previous*7/8, clamps at 255, and stores the expanded 0x00RRGGBB result to both history and destination. Source depth is ignored. Constructor-indeterminate first-frame values remain UNVERIFIED until reset behavior is established.", "destination-to-history copy at 0x000e2a44..0x000e2a48, multiply-by-7/shift-by-3 network at 0x000e2ba4..0x000e2bac, and dual stores at 0x000e2c80/0x000e2c90; vtable 0x0015c540+0x08"),
    "00030fdc": ("GrayShader::Constructor", "gray-shader", "Runs BasicShader_Ctor, replaces the vtable with 0x0015c528, and adds no fields or other initialization.", "single base-constructor call and Gray vtable store; two Scene-constructor callers"),
    "000e3064": ("GrayShader::Render", "gray-shader", "Depth 0x6fff and 0x7fff bypass through the ordinary RGB565 expansion. Every other pixel uses b=pixel&0x1f and writes (b<<19)|(b<<11)|(b<<3), replicating the blue bits into all channels. Both orientation traversals match BasicShader; source depth otherwise does not participate.", "two marker comparisons at 0x000e3120..0x000e312c and blue replication at 0x000e3130..0x000e313c; vtable 0x0015c528+0x08"),
    "000e32f0": ("FadeShader::Constructor", "fade-shader", "Runs BasicShader_Ctor, installs vtable 0x0015c510, clears active +0x20, completed +0x24, frame +0x18, and frameCount +0x1c, and constructs the color at +0x2c. Renderer +0x14, fadeOut +0x28, and mode +0x30 are not initialized by this native body.", "four zero stores and Color565_Ctor at +0x2c with no +0x14/+0x28/+0x30 stores; two Scene-constructor callers"),
    "000e3270": ("FadeShader::ConstructorDuplicate", "fade-shader", "Independent 31-instruction duplicate with the same vtable, zeroed active/completed/frame/frameCount, color construction, and uninitialized renderer/fadeOut/mode as the primary. It has no registered direct callers and remains a separate native entry.", "matching normal-path stores and callees plus independent entry/literal pool and the same raw Render slot"),
    "0003173c": ("FadeShader::SetRenderer", "fade-shader", "Stores the supplied renderer at +0x14 and performs no other access. Scene_BindEngineServices is the direct caller that establishes the pointer left indeterminate by construction.", "single STR at 0x0003175c to +0x14 and resolved Scene_BindEngineServices caller"),
    "000e3370": ("FadeShader::StartFade", "fade-shader", "Stores frameCount +0x1c, fadeOut +0x28, color +0x2c, and mode +0x30; sets active=1, completed=0, frame=0; then selects this shader through renderer +0x14. There is no renderer-null guard or zero-frameCount guard.", "ordered stores at 0x000e3394..0x000e33f8 and unconditional Renderer_SelectShader at 0x000e3408; eleven direct callers"),
    "000e3414": ("FadeShader::IsCompleted", "fade-shader", "Returns a normalized boolean for completed +0x24: zero becomes false and every nonzero value becomes true. It does not inspect active or alter the fade state.", "LDR +0x24 followed by MOVEQ/MOVNE at 0x000e3430..0x000e3438; three direct callers"),
    "000e3448": ("FadeShader::IsActive", "fade-shader", "Returns a normalized boolean for active +0x20 without changing state. Mode-zero terminal renders can therefore report active and completed together.", "LDR +0x20 followed by MOVEQ/MOVNE at 0x000e3464..0x000e346c; four direct callers"),
    "000e347c": ("FadeShader::Complete", "fade-shader", "Sets completed=1 and active=0. Only fade-in (fadeOut==0) calls Renderer_SelectShader(renderer,null) to restore the default Basic/Fog shader; fade-out leaves the selected custom shader in place, although later Render calls return inactive.", "completed/active stores at 0x000e3494..0x000e34a4 and fadeOut-zero conditional null selection at 0x000e34b8..0x000e34c4"),
    "000e34d0": ("FadeShader::Render", "fade-shader", "Inactive returns without drawing. Active rendering increments frame only when frame!=frameCount; if already equal, mode zero sets completed but remains active and nonzero mode calls Complete. The current call still divides and draws after either terminal action. Alpha=frame*31/frameCount, replaced by 32-alpha for fade-in, so normal terminal factors are 31 and 1 rather than 32 and 0. Only depth 0x6fff bypasses; 0x7fff is blended. Packed interpolation uses wrapping 32-bit arithmetic and alpha&0xff. Zero frameCount reaches imported __aeabi_idivmod with no local guard and remains UNVERIFIED.", "frame equality/mode branches at 0x000e3520..0x000e3564, signed division at 0x000e3584, lone 0x6fff compare at 0x000e3654, and packed arithmetic at 0x000e368c..0x000e36b4; vtable 0x0015c510+0x08"),
    "000e3908": ("InkShader::Constructor", "ink-shader", "Constructs the BasicShader and secondary s3dBase, installs primary vtable 0x0015c4e0 and secondary vtable 0x0015c4f8, clears active +0x1c, completed +0x20, engine +0x24, and previousDestination +0x38, and constructs timer +0x2c. Mode +0x28 is not initialized.", "primary/secondary vtable stores and exact field initialization through +0x38, with no +0x28 store; two Scene-constructor callers"),
    "000e3830": ("InkShader::ConstructorDuplicate", "ink-shader", "Independent duplicate with the same normal initialization and uninitialized mode as the primary, plus an additional cleanup path at 0x000e38c0..0x000e38ec containing calls to 0x0000efb8, 0x000afb3c, and 0x00139d7c. External unwind outcomes remain UNVERIFIED. It has no registered direct callers and is retained separately.", "matching normal field stores and distinct 52-instruction body with cleanup branches; identical primary/secondary vtable targets"),
    "000e39ac": ("InkShader::Reset", "ink-shader", "Clears active +0x1c and completed +0x20 only. It does not reenable engine hooks, clear mode, or reset previousDestination.", "two zero stores at 0x000e39c8 and 0x000e39d4 with no callees; two Scene callers"),
    "000e39e0": ("InkShader::StartInk", "ink-shader", "Acts only for nonnull engine while inactive. It clears completed, stores engine +0x24, mode +0x28, and initialHistory +0x38, disables submit and prepare, then sets active=1. The reserved third argument is ignored; pre-update and post-update are not disabled here.", "nonnull/inactive guards, stack fifth-argument mode store at 0x000e3a38..0x000e3a3c, two disable calls, then active store"),
    "000e3a80": ("InkShader::StopInk", "ink-shader", "When engine is nonnull, reenables submit and prepare in that order, then sets completed=1 and active=0. It does not alter pre-update/post-update or previousDestination.", "conditional Submit/Prepare enable calls at 0x000e3ab0/0x000e3ac0 followed by completed/active stores"),
    "000e3ae4": ("InkShader::Render", "ink-shader", "Inactive returns; every active render starts completed=1. Default thresholds are 32; modes 1/2/3 set red/blue/green threshold bytes to 255 and select ink colors (0,16,16),(16,16,0),(16,0,16), with default (16,16,16). Source and orientation are ignored. Null history becomes current destination; the stored pointer then swaps to current. Traversal starts at height+1 with outer 1..width-2 and inner 1..height-2. Any channel above threshold clears completed and suppresses that center's four writes; qualifying centers write linear neighbors +1,-1,+height,-height in that instruction order. Centers and borders are not directly written. Only if completed remains set does it reenable pre-update, post-update, submit, and prepare; active remains set.", "threshold stacks/comparisons at 0x000e3b20..0x000e3bc8 and 0x000e3c98..0x000e3ce4, pointer swap +0x38, four SubtractInk calls at 0x000e3cf8..0x000e3d84, and completion hook sequence; vtable 0x0015c4e0+0x08"),
    "000e3e58": ("InkShader::IsCompleted", "ink-shader", "Returns a normalized boolean for completed +0x20 and performs no state transition or hook update.", "LDR +0x20 and MOVEQ/MOVNE at 0x000e3e74..0x000e3e7c; direct Scene_PostUpdate caller"),
    "000e3e8c": ("InkShader::IsActive", "ink-shader", "Returns a normalized boolean for active +0x1c without altering the effect or engine hooks.", "LDR +0x1c and MOVEQ/MOVNE at 0x000e3ea8..0x000e3eb0; direct Scene_PostUpdate caller"),
    "000e3ec0": ("InkShader::SetEngine", "ink-shader", "Calls S3dBase_SetEngine first on timer base +0x2c and then on secondaryBase +0x14. It does not directly store engine into render field +0x24; StartInk establishes that field separately.", "two S3dBase_SetEngine calls at 0x000e3ee4 and 0x000e3ef4 with +0x2c/+0x14 arguments; secondary-thunk caller"),
    "000e4824": ("InkShader::SubtractInk", "ink-shader", "Subtracts packed ink from 0x00RRGGBB independently per channel and clamps negative results to zero: blue-=(ink&0x1f)*8, green-=(ink&0x07e0)>>3, red-=(ink&0xf800)>>8. It returns only 0x00RRGGBB and is called for each qualifying neighbor.", "mask/shift/subtract networks at 0x000e4898..0x000e4948 and three signed BGE clamps; sole InkShader_Render caller"),
    "00030f98": ("BlindShader::Constructor", "blind-shader", "Runs BasicShader_Ctor, installs vtable 0x0015c4c8, and adds no fields or other initialization.", "base call at 0x00030fb8 and vtable store at 0x00030fc4; two Scene-constructor callers"),
    "000e3f00": ("BlindShader::Render", "blind-shader", "Computes scale=FixedDivide(0x10000,(height-1)*0x10000) for both orientations. Orientation one attenuates by outer Y; every other value uses inner X, retaining the height-1 denominator. Each expanded channel undergoes fixed multiplication, integer truncation, and an explicit eight-bit mask before RGB565 packing, so values above 255 wrap. It writes only two destination bytes per pixel and ignores source depth; other destination bytes are unchanged. Height one reaches fixed division with a zero denominator, whose external outcome is UNVERIFIED.", "FixedDivide at 0x000e3f94/0x000e41ec, channel masks at 0x000e40e0..0x000e40f4, and two byte stores at 0x000e4114/0x000e412c; vtable 0x0015c4c8+0x08"),
    "00030f30": ("TwistShader::Constructor", "twist-shader", "Runs BasicShader_Ctor, installs vtable 0x0015c4b0, and sets amplitude +0x14=2, offset +0x18=0, and velocity +0x1c=1.", "three constant stores at 0x00030f68,0x00030f74,0x00030f80 and two Scene-constructor callers"),
    "000e43f0": ("TwistShader::Render", "twist-shader", "Each render initializes local rowOffset from persistent offset and local step to +1 once, regardless of velocity sign. Each source row adds the current step, flips that step at either amplitude boundary, clamps sample X to 0..width-1, and expands the selected low RGB565 halfword. Destination traversal follows the active orientation; depth is ignored. After traversal, persistent offset advances by velocity and velocity negates at either amplitude boundary.", "local step one at 0x000e4450/0x000e45f8, row add/boundary flip at 0x000e4474..0x000e44bc, signed clamps at 0x000e44ec..0x000e4524, and persistent update at 0x000e4778..0x000e47dc; vtable 0x0015c4b0+0x08"),
    "000e4990": ("TwistShader::ExpandRgb565", "twist-shader", "Writes one 0x00RRGGBB destination word as (pixel&0xf800)<<8 | (pixel&0x07e0)<<5 | (pixel&0x001f)<<3, without bit replication. Its coherent scope includes the two TwistShader_Render call sites at 0x000e4554 and 0x000e46fc, one for each orientation.", "mask/shift sequence at 0x000e49b4..0x000e49cc and exactly two direct BL sites in the resolved TwistShader_Render caller"),
    "000d4568": ("ScreenBlitter::Constructor", "blitter", "Sets width +0x00 and height +0x04 from the descriptor, clears target pixels +0x08, source +0x10, secondary +0x14, transparent flag +0x18, and mode +0x1c; zeros scales +0x4c/+0x50; constructs color +0x54; sets pixelHigh +0x58=0x7fff0000; then copies all 26 two-word descriptors from 0x0015b9d8 into +0x5c..+0x12b. Active target +0x12c and auxiliary +0x130 are not initialized here and are populated by SelectMode before dispatch.", "26 descriptor copies with first LDMIA/STMIA at 0x000d4620/0x000d4624 and last at 0x000d4878/0x000d487c, plus exact constant/field stores; raw 208-byte table SHA-256 b52a223551734f178d9906579f3d788c901548e50b5bfa7de76ab7bdb4324de9"),
}

EXTRA = {
    "000f2ec4": ["rtti_vtable_memory.json", "native_struct_layouts.json"],
    "000f30e8": ["rtti_vtable_memory.json"],
    "000f3138": ["rtti_vtable_memory.json"],
    "000ca118": ["shader_vtable_slots.json", "native_struct_layouts.json"],
    "000f2ce0": ["native_struct_layouts.json"],
    "000f2dac": ["rtti_vtable_memory.json", "native_struct_layouts.json"],
    "000f2e20": ["rtti_vtable_memory.json", "native_struct_layouts.json"],
    "000f2c8c": ["native_struct_layouts.json", "symbol_resolutions.json"],
    "000f31bc": ["native_struct_layouts.json"],
    "0003193c": ["symbol_resolutions.json", "native_struct_layouts.json"],
    "00071c14": ["symbol_resolutions.json", "native_struct_layouts.json"],
    "000aeb30": ["shader_vtable_slots.json"],
    "000aec98": ["shader_vtable_slots.json"],
    "000aeff4": ["shader_vtable_slots.json"],
    "000af3e4": ["shader_vtable_slots.json", "symbol_resolutions.json"],
    "000e2710": ["shader_vtable_slots.json"],
    "000e2680": ["shader_vtable_slots.json"],
    "000e2950": ["shader_vtable_slots.json"],
    "00030fdc": ["shader_vtable_slots.json"],
    "000e3064": ["shader_vtable_slots.json"],
    "000e32f0": ["shader_vtable_slots.json"],
    "000e3270": ["shader_vtable_slots.json"],
    "000e34d0": ["shader_vtable_slots.json"],
    "000e3908": ["shader_vtable_slots.json"],
    "000e3830": ["shader_vtable_slots.json"],
    "000e3ae4": ["shader_vtable_slots.json"],
    "00030f98": ["shader_vtable_slots.json"],
    "000e3f00": ["shader_vtable_slots.json"],
    "00030f30": ["shader_vtable_slots.json"],
    "000e43f0": ["shader_vtable_slots.json"],
    "000e4990": ["shader_vtable_slots.json"],
    "000d4568": [
        "descriptor_table_0x0015b9d8.json", "descriptor_table_0x0015b9d8.bin",
        "descriptor_table_xrefs.json", "blitter_dispatch.json", "support_collection_summary.json",
    ],
}

TITLES = {
    "frame": "Frame sequencing",
    "present": "Renderer and Raster presentation",
    "lifecycle": "Engine lifecycle",
    "timing": "Frame timing",
    "basic-shader": "BasicShader",
    "fog-shader": "FogShader",
    "motion-blur": "MotionBlurShader",
    "gray-shader": "GrayShader",
    "fade-shader": "FadeShader",
    "ink-shader": "InkShader",
    "blind-shader": "BlindShader",
    "twist-shader": "TwistShader",
    "blitter": "ScreenBlitter construction and descriptor ownership",
}


def load_natives(count):
    suffix = f".checkpoint-{count:03d}" if count < 50 else ""
    return json.loads((ROOT / f"collection_summary{suffix}.json").read_text(encoding="utf-8"))


def make_record(native, number):
    address = native["address"]
    class_method, subsystem, behavior, anchor = INFO[address]
    callers = ", ".join(f"{item['name']}(0x{item['address']})" for item in native["callers"]) or "none direct"
    callees = ", ".join(f"{item['name']}(0x{item['address']})" for item in native["callees"]) or "none"
    refs = [
        f".agent_work/arm/presentation/{address}.c",
        f".agent_work/arm/presentation/{address}.asm",
        ".agent_work/arm/presentation/xrefs_to.json",
    ] + [f".agent_work/arm/presentation/{name}" for name in EXTRA.get(address, [])]
    anchors = [anchor, f"exact native entry/signature and resolved call neighborhood ({len(native['callers'])} callers/{len(native['callees'])} callees)"]
    notes = (
        f"native_signature={native['signature']}; body_start=0x{native['body_start']}; "
        f"body_end=0x{native['body_end']}; instructions={native['instruction_count']}; "
        f"callers={callers}; callees={callees}. {behavior} Anchor: {anchor}."
    )
    return {
        "id": f"A1-V-{number:03d}",
        "arm_addr": f"0x{address}",
        "mips_addr": None,
        "class_method": class_method,
        "proposed_name": native["name"],
        "subsystem": subsystem,
        "match": {"confidence": "CONFIRMED", "anchors": anchors},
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
    }


def public(record):
    return {key: value for key, value in record.items() if not key.startswith("_")}


def global_notes(count):
    lines = [
        "## Native anchors and boundaries",
        "",
        "- Program `/7days.bin` (display `out.bin`), ARM:LE:32:v5t little-endian, corrected native offsets. All 50 planned core bodies are independently cached as C and complete ARM disassembly. `UpdateFrame` and `RenderFrame` are direct nonvirtual helpers; Engine/GameEngine raw vtables confirm Suspend +0x1c and Resume +0x20.",
        "- The ARM presentation buffer is 32-bit `0x00RRGGBB`. RGB565 expansion uses masks/shifts 8/5/3 without bit replication. It is kept separate from A320 RGB565 presentation and from A4's LCD/DSAccess/OS lifecycle scope.",
        "- Engine and GameEngine raw tables place DrawFPS at +0x3c, whereas `Reverse_Docs/engine/gameengine_api.md` currently lists +0x44. No frame-path call to that slot appears in the curated bodies. Evidence: `rtti_vtable_memory.json` and `000f3138.asm`.",
        "- External allocation, imported division, invalid memory, and malformed-dimension outcomes remain UNVERIFIED. Portable null guards, initialized storage, exact loop bounds, and status returns are scenario behavior, not evidence for those native edge cases.",
    ]
    if count == 25:
        lines.append("- Checkpoint 025 follows the source plan's exact order and ends at GrayShader_Ctor. GrayShader_Render is row 26 in the final package; the source plan prescribes checkpoint counts, not a different row ordering.")
    else:
        lines.extend([
            "- All eight shader vtables place Render at +0x08; exact raw targets are cached in `shader_vtable_slots.json`. Fog claims use table-generation and indexing instructions rather than undumped runtime table contents.",
            "- Support-only evidence covers BlitUnscaled, BlitScaled, SelectMode, Clear, descriptors 0..5 and 24..25, and BlendSecondaryAlpha. These bodies verify clipping, dispatch, and blending without consuming additional core IDs.",
        ])
    lines.append("")
    return lines


def support_notes():
    return [
        "## Support-only ScreenBlitter verification",
        "",
        "Thirteen support bodies are cached in `support_collection_summary.json`; they do not receive core IDs. The 26-entry descriptor table at `0x0015b9d8` is 208 bytes with SHA-256 `b52a223551734f178d9906579f3d788c901548e50b5bfa7de76ab7bdb4324de9`. Every auxiliary word is zero. Descriptor `+0xc0` targets `ScreenBlitter_UnscaledSecondary` at `0x000d32c8` with auxiliary zero.",
        "",
        "- `ScreenBlitter_BlitUnscaled` supports a null source rectangle as the full texture, advances source left/top for negative destination X/Y, trims right/bottom overflow, and stores source rectangle fields +0x2c/+0x30/+0x34/+0x38. Primary source is +0x28, secondary +0x24, and target +0x20 is currentPixels+(clippedY*width+clippedX)*4. `SelectMode(this,0)` is called at `0x000d4c30`; the selected target +0x12c and auxiliary +0x130 feed the indirect BLX at `0x000d4ca4`. See `blitter_dispatch.json`.",
        "- `ScreenBlitter_BlitScaled` computes 16.16 source/destination ratios, clips right, left, bottom, and top in that order with source adjustment, and uses nearest sampling. Destination/source zero divisors and malformed rectangles reach native helpers without a portable precondition proof, so those outcomes remain UNVERIFIED.",
        "- `ScreenBlitter_SelectMode` uses transparent byte +0x18 to add six to the mode index, chooses unscaled or scaled table halves, and gives nonnull secondary +0x14 precedence through descriptors 24/25. Native dispatch uses only the blitter's cached state; no additional texture-validity proof is introduced here.",
        "- Descriptors 0..5 resolve to UnscaledCopy, UnscaledAdd, UnscaledSubtract, UnscaledBlend75Dst25Src, UnscaledBlend50, and UnscaledBlend25Dst75Src. Their loop bodies establish the palette/target traversal and calls to the corresponding native arithmetic helpers. Those helpers are not promoted to extra core rows.",
        "- UnscaledSecondary skips the blend for alpha<=1 and ORs pixelHigh only after that gate. ScaledSecondary compares fixed-X integer offset +0x00 with transparent byte +0x19 instead of comparing the sampled palette index, preserving the native transparent-key bug; it ORs pixelHigh before calling the helper even for alpha 0/1. `ScreenBlitter_BlendSecondaryAlpha` leaves alpha 0/1 unchanged, copies source for alpha>=31, and otherwise computes oldColor*32+(newColor-oldColor)*alpha with wrapping 32-bit arithmetic.",
        "- `ScreenBlitter_Clear` writes a zero-extended RGB565 color from the final pixel through index 1 for positive width*height, leaving pixel 0 unchanged. Zero/negative dimensions and invalid memory remain UNVERIFIED rather than acquiring portable guard semantics.",
        "",
        "## Documentation and portable cross-checks",
        "",
        "- **DOC-WRONG-001:** `Reverse_Docs/engine/gameengine_api.md:62` lists GameEngine DrawFPS at vtable +0x44. Raw Engine table `0x0015d7b0+0x3c` contains `0x000f2c30` (`Engine_DrawFPS`), and raw GameEngine table `0x00141888+0x3c` contains `0x00070ab0` (`GameEngine_DrawFPS`); +0x40 already begins following string data. The Engine table SHA-256 is `6b0308dd1dfa2733b84cc947eb411011ba736249c3aba9b58e513dceb1152ad3`; GameEngine is `9c0a7f74cfbe6a72e0b3528c600717cff7c3577cfc014f07af54feea71157669`.",
        "- Portable `Engine.cpp` adds null-back-buffer and video-status early returns, while native RunFrame is void and has neither branch. Portable `Raster.cpp` guards presentation pointers, while native Raster_Present dispatches directly. These are portable scenario policies, not native edge-case authority.",
        "- Native BasicShader includes aspect +0x0c and a four-pixel-unrolled render loop. Native constructors leave MotionBlur reset/history, Fade renderer/fadeOut/mode, and Ink mode indeterminate as described in their rows. Portable initialized defaults do not resolve those native first-use boundaries.",
        "- Native Fog attenuation rebuild leaves old storage intact for a nonpositive count. Blind emits RGB565 halfwords rather than 32-bit XRGB. Twist initializes local step +1 once per render. These details are anchored in the corresponding complete ARM bodies.",
        "- Portable references reviewed: `Reversed_Game/src/soft3d/Engine.cpp`, `GameEngine.cpp`, `BasicShader.cpp`, `PresentationShaders.cpp`, `Renderer.cpp`, `Raster.cpp`, `ScreenBlitter.cpp`, `VID_impl.cpp`, and tests `test_engine.cpp`, `test_shaders.cpp`, `test_sdlvideo.cpp`, `test_raster.cpp`, plus blitter cases in `test_ui.cpp`. They are semantic cross-checks only.",
        "",
        "## Unresolved native boundaries",
        "",
        "Target FPS zero, fade frameCount zero, Blind height one, fog reciprocal zero divisors, allocation failure, malformed dimensions/rectangles/pointers, and external runtime behavior remain UNVERIFIED. The package does not infer those outcomes from host C++, A320, or portable guards. A4 retains LCD, DSAccess, VID, input, timer-platform, and OS lifecycle mapping; this package records only the core call order needed to interpret presentation.",
        "",
    ]


def write_requests(records):
    descriptor = json.loads((ROOT / "descriptor_table_0x0015b9d8.json").read_text(encoding="utf-8"))
    vtables = json.loads((ROOT / "rtti_vtable_memory.json").read_text(encoding="utf-8"))
    support = json.loads((ROOT / "support_collection_summary.json").read_text(encoding="utf-8"))
    lines = [
        "# B06 presentation mapping and follow-up requests",
        "",
        "## Handoff status",
        "",
        "- A1 curated 50 core rows `A1-V-001..050` and 13 support-only native bodies from corrected `/7days.bin` offsets. All mapping identities are CONFIRMED from at least one instruction/data anchor plus an independent entry, call, or vtable anchor and a semantic body check.",
        "- Keep `mips_addr=null`, `class=UNRESOLVED`, `direction=n/a`, `portable_impact=none`, and `actions_applied=[]` through A0 merge. A2 should independently derive MIPS fields, widths, arithmetic, and call order instead of carrying over ARM offsets or portable guards.",
        "- A3 can validate signatures, extents, evidence paths, descriptor/vtable bytes, and checkpoint prefixes from the cached package. A1 made no Ghidra edits; the final revision token and `unsaved_changes` state are in `.agent_work/arm/presentation/validation.json`.",
        "- A4 retains LCD, DSAccess, VID, input, platform timer, and OS lifecycle work. No A320 classification or host-presentation delta is requested from these rows.",
        "",
        "## A2 core mapping anchors",
        "",
    ]
    current = None
    for record in records:
        if record["subsystem"] != current:
            current = record["subsystem"]
            lines.extend([f"### {TITLES[current]}", ""])
        lines.append(f"- **{record['id']} · {record['arm_addr']} · `{record['proposed_name']}`** — {record['match']['anchors'][0]}.")
        lines.append("")
    lines.extend([
        "## Support-only native anchors",
        "",
        f"Descriptor table `0x0015b9d8`: 26 two-word entries, 208 bytes, SHA-256 `{descriptor['sha256']}`. All auxiliary words are zero; `+0xc0` is `0x000d32c8`/zero. Raw bytes and decoded targets are in `descriptor_table_0x0015b9d8.bin` and `.json`.",
        "",
    ])
    for native in support:
        descriptor_note = f" descriptor {native['descriptor']}" if native.get("descriptor") is not None else ""
        lines.append(f"- `0x{native['address']}` `{native['name']}`{descriptor_note}: {native['instruction_count']} instructions, body `0x{native['body_start']}..0x{native['body_end']}`; C/ARM caches share the address basename.")
        lines.append("")
    lines.extend([
        "Dispatch request: preserve `ScreenBlitter_SelectMode(this,0)` at `0x000d4c30`, target +0x12c, auxiliary +0x130, and indirect BLX at `0x000d4ca4`. Verify the scaled-secondary fixed-X transparent comparison against the sampled palette index independently; ARM compares the fixed-X offset.",
        "",
        "## DOC-WRONG candidates",
        "",
        "### DOC-WRONG-001 — DrawFPS vtable offset",
        "",
        "- Location: `Reverse_Docs/engine/gameengine_api.md:62`, currently GameEngine DrawFPS `+0x44`.",
        "- Native evidence: Engine `0x0015d7b0+0x3c` = `0x000f2c30` (`Engine_DrawFPS`); GameEngine `0x00141888+0x3c` = `0x00070ab0` (`GameEngine_DrawFPS`). The next words at +0x40 are following string data, and neither UpdateFrame nor RenderFrame occurs in either table.",
        f"- Raw-table hashes: Engine `{vtables['Engine']['sha256']}`; GameEngine `{vtables['GameEngine']['sha256']}`. Evidence paths: `.agent_work/arm/presentation/rtti_vtable_memory.json`, `vtable_Engine.bin`, `vtable_GameEngine.bin`, and `000f3138.asm`.",
        "- Requested correction: describe DrawFPS as slot +0x3c for both tables. The existing statement that native RenderFrame does not call DrawFPS is supported by `000f3138.asm`.",
        "",
        "Documentation-enrichment candidates without a demonstrated prose error: BasicShader aspect +0x0c, four-pixel unrolling, uninitialized native constructor fields, and portable-only frame/present guards. Keep these separate from DOC-WRONG-001.",
        "",
        "## Unresolved boundaries requiring external evidence",
        "",
        "- **Division by zero:** target FPS zero reaches `__aeabi_uidivmod` at `0x0013a19c`; fade frameCount zero reaches `__aeabi_idivmod` at `0x00139ffc`; fog reciprocal construction can reach signed division through `Fixed_ReciprocalQuarter`; Blind height one gives FixedDivide a zero denominator. Results/exceptions are UNVERIFIED without the native runtime evidence.",
        "- **Indeterminate first use:** MotionBlur construction leaves resetHistory and history contents indeterminate; Fade construction leaves renderer/fadeOut/mode indeterminate; Ink construction leaves mode indeterminate. Establish native caller initialization before assigning first-frame outcomes. Portable C++ defaults are not native evidence.",
        "- **Allocation/runtime failure:** Fog's 0x20000-byte color allocation, MotionBlur history allocation, and attenuation allocations have no locally verified failure result. External stack/unwind behavior, including Ink duplicate cleanup, remains outside confirmed normal-path claims.",
        "- **Malformed dimensions and memory:** BasicShader widths outside its four-pixel-unrolled assumption, zero/negative Clear counts, zero-size scaled destinations, malformed rectangles, out-of-range source samples, and invalid pointers have no verified safe outcome. Do not substitute portable bounds checks or initialized storage.",
        "- **Runtime fog tables:** claims use allocation, generation, and indexing instructions. No runtime-generated attenuation/color table-content hash is claimed or required by these anchors; the SHA-256 values in this package apply to static descriptor/vtable bytes.",
        "",
        "## Checkpoint and validation requests",
        "",
        "- Preserve checkpoint 025 as the exact first 25 JSONL rows, ending at `A1-V-025` / `GrayShader_Ctor` / `0x00030fdc`; row 26 is GrayShader_Render. Checkpoint 050 must be an exact copy of the final JSONL, Markdown, and TSV artifacts.",
        "- Validate all 50 native names/signatures/body extents/instruction counts against `collection_summary.json`, all evidence paths, all eight shader Render slots +0x08, fixed vtable words, and the descriptor hash. Confirm the native revision is unchanged and `unsaved_changes=false`.",
        "",
    ])
    (OUT / "presentation_requests.md").write_text("\n".join(lines), encoding="utf-8")


def write_package(records, count):
    suffix = f".checkpoint-{count:03d}" if count < 50 else ""
    (OUT / f"arm_presentation_claims{suffix}.jsonl").write_text(
        "".join(json.dumps(public(record), separators=(",", ":")) + "\n" for record in records), encoding="utf-8")
    index_lines = ["address\tname\tsignature\tkind/anchors\tcache_path"]
    for record in records:
        address = record["arm_addr"][2:]
        index_lines.append("\t".join([
            record["arm_addr"], record["proposed_name"], record["_signature"],
            "; ".join(record["match"]["anchors"]),
            f".agent_work/arm/presentation/{address}.c;.agent_work/arm/presentation/{address}.asm",
        ]))
    (OUT / f"arm_presentation_index{suffix}.tsv").write_text("\n".join(index_lines) + "\n", encoding="utf-8")
    counts = Counter(record["match"]["confidence"] for record in records)
    md = [
        "# A1 B06 ARM video/presentation claim package",
        "",
        f"Scope: {len(records)} ARM bodies. Confidence: " + ", ".join(f"{key}={value}" for key, value in sorted(counts.items())) + ".",
        "",
        "Every row retains `mips_addr=null`, `class=UNRESOLVED`, `direction=n/a`, `status=arm-curated`, `owner=A1`, `portable_impact=none`, and `actions_applied=[]`. Exact signatures, body extents, instruction counts, callers, and callees are in JSONL notes. No native edit or pair classification was made.",
        "",
    ] + global_notes(count) + ["## Body claims", ""]
    current = None
    for record in records:
        if record["subsystem"] != current:
            current = record["subsystem"]
            md.extend([f"### {TITLES[current]}", ""])
        md.append(f"- **{record['id']} · {record['arm_addr']} · CONFIRMED — {record['class_method']}**  ")
        md.append(f"  Existing `{record['proposed_name']}`; native `{record['_signature']}`.  ")
        md.append(f"  {record['_behavior']}  ")
        md.append(f"  Anchors: {'; '.join(record['match']['anchors'])}. Evidence: `{record['evidence_refs'][0]}`, `{record['evidence_refs'][1]}`.")
        md.append("")
    if count == 50:
        md.extend(support_notes())
    (OUT / f"arm_presentation_claims{suffix}.md").write_text("\n".join(md), encoding="utf-8")
    if count == 50:
        for extension in ("jsonl", "md"):
            (OUT / f"arm_presentation_claims.checkpoint-050.{extension}").write_bytes(
                (OUT / f"arm_presentation_claims.{extension}").read_bytes())
        (OUT / "arm_presentation_index.checkpoint-050.tsv").write_bytes(
            (OUT / "arm_presentation_index.tsv").read_bytes())
        write_requests(records)


def main():
    count = int(sys.argv[1]) if len(sys.argv) > 1 else 25
    if count not in (25, 50):
        raise SystemExit("usage: build_presentation_package.py [25|50]")
    natives = load_natives(count)
    records = [make_record(native, index) for index, native in enumerate(natives, 1)]
    write_package(records, count)
    print(f"wrote {len(records)} presentation claims; confidence={dict(Counter(record['match']['confidence'] for record in records))}")


if __name__ == "__main__":
    main()
