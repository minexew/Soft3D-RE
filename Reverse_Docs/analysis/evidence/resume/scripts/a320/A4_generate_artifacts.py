import json
from collections import Counter
from pathlib import Path

root = Path(__file__).resolve().parents[2]
cache = root / ".agent_work" / "a320"
outbox = root / ".agent_work" / "outbox" / "A4"
outbox.mkdir(parents=True, exist_ok=True)

imports = []
for line in (cache / "A4_ccdl_import_callers.tsv").read_text().splitlines():
    if not line or line.startswith("#") or line.startswith("index\t"):
        continue
    index, address, name, callers = line.split("\t")
    imports.append({"index": int(index), "address": address.lower(), "name": name,
                    "callers": [] if callers == "-" else callers.split("|")})
assert len(imports) == 72
assert [row["index"] for row in imports] == list(range(72))

raw_decompile = json.loads((cache / "A4_raw_decompile.json").read_text())
bodies = {}
for batch in raw_decompile["batches"]:
    for function in batch["response"]["functions"].values():
        bodies["0x" + function["address"].lower()] = function
assert len(bodies) == 91

VIDEO = "Reverse_Docs/engine/symbian3rd_video.md"
INPUT = "Reverse_Docs/engine/symbian3rd_input.md"
IO = "Reverse_Docs/engine/symbian3rd_io.md"
AUDIO = "Reverse_Docs/engine/symbian3rd_audio.md"
ENTRY = "Reverse_Docs/analysis/a320_entry_point_analysis.md"
RTTI = "Reverse_Docs/analysis/symbian3rd_rtti.md"
S2D = "Reverse_Docs/analysis/s2dsdk_correlation.md"
ENGINE = "Reverse_Docs/engine/gameengine_api.md"

runtime_names = {
    "abort", "printf", "sprintf", "fprintf", "strncasecmp", "malloc", "realloc", "free",
    "fread", "fwrite", "fseek", "strlen",
}
assert len(runtime_names) == 12

import_specs = {}

def assign(names, contract, source, subsystem, impact="none", arm=None, doc=None, note=""):
    for name in names.split():
        import_specs[name] = {
            "contract": contract, "source": source, "subsystem": subsystem,
            "impact": impact, "arm": arm, "doc": doc, "note": note,
        }

none_source = "N/A; no current portable consumer contract"
assign("LcdGetDisMode", "LCD mode acquisition during video start",
       "soft3d::VideoBackend::Start — Reversed_Game/src/soft3d/VID_impl.hpp",
       "video/LCD", "platform", doc=VIDEO,
       note="Unused alternate LCD entry; interface mapping only")
assign("_lcd_get_frame lcd_get_cframe", "Acquire the current LCD frame buffer",
       "soft3d::VideoBackend::BeginUpdate — Reversed_Game/src/soft3d/VID_impl.hpp",
       "video/LCD", "platform", doc=VIDEO,
       note="Dingoo frame pointer stays in the video backend")
import_specs["_lcd_get_frame"].update(arm=("0x000a6de0", "VidImpl_GetBackBufferPtr"))
import_specs["_lcd_get_frame"]["note"] = "Used through local wrapper 0x80a00000"
assign("_lcd_set_frame ap_lcd_set_frame lcd_flip", "Commit/flip the completed LCD frame",
       "soft3d::VideoBackend::EndUpdate — Reversed_Game/src/soft3d/VID_impl.hpp",
       "video/LCD", "platform", doc=VIDEO,
       note="Dingoo frame commit stays in the video backend")
import_specs["_lcd_set_frame"].update(arm=("0x000a6cf4", "VidImpl_Update"))
import_specs["_lcd_set_frame"]["note"] = "Used through local wrapper 0x80a0001c"
assign("vxGoHome StartSwTimer free_irq", "Application/OS scheduling and exit service",
       none_source, "application/OS",
       note="No active caller and no exact portable contract established")
assign("fsys_RefreshCache fsys_flush_cache __icache_invalidate_all __dcache_writeback_all",
       "Filesystem or CPU cache maintenance", none_source, "OS/cache",
       note="No active caller; do not invent a core cache API")
assign("TaskMediaFunStop", "Media task shutdown",
       "soft3d::AudioBackend::Stop — Reversed_Game/src/soft3d/AudioDevice.hpp",
       "audio/tasking", "platform", doc=AUDIO,
       note="Unused alternate media stop; interface mapping only")
assign("OSCPUSaveSR OSCPURestoreSR", "Critical-section status save/restore",
       none_source, "OS/tasking",
       note="No active caller; host synchronization is an implementation detail")
assign("serial_getc serial_putc", "Diagnostic serial character IO", none_source, "OS/serial",
       note="No active caller and no evidence connecting serial IO to StdioLog")
assign("_kbd_get_status _kbd_get_key", "Poll/translate Dingoo keyboard state",
       "soft3d::platform::SdlInput::ProcessEvent — Reversed_Game/src/platform/sdl/SdlInput.cpp",
       "input/keyboard", "platform", ("0x00137fcc", "GameView_OfferKeyEvent"), INPUT,
       "Hardware key identity and masks belong in the host input adapter")
assign("get_game_vol", "Read system game volume", none_source, "audio/host volume",
       note="No active caller; this is not evidence for the engine master-volume setter")
assign("fsys_fopen", "Open a host file through a narrow path",
       "soft3d::platform::File::Open — Reversed_Game/src/platform/File.cpp",
       "file IO", "platform", ("0x000aacdc", "OpenIoFileNarrowWithFlags"), IO,
       "Unused narrow-path import; wide-path fsys_fopenW is the used variant")
assign("fsys_fopenW", "Open a host file through a wide path",
       "soft3d::platform::File::Open — Reversed_Game/src/platform/File.cpp",
       "file IO", "platform", ("0x000aad58", "OpenIoFileWithFlags"), IO,
       "Used by three local open bodies")
assign("fsys_fclose", "Close and release a host file handle",
       "soft3d::platform::File::Close — Reversed_Game/src/platform/File.cpp",
       "file IO", "platform", ("0x000ab4a8", "CloseIoFile"), IO,
       "Used by local close/delete body 0x80a07568")
assign("fsys_fseek", "Seek a host file handle",
       "soft3d::platform::File::Seek — Reversed_Game/src/platform/File.cpp",
       "file IO", "platform", ("0x000ab600", "SeekIoFile"), IO,
       "Four direct local callers")
assign("fsys_ftell", "Tell the host file position",
       "soft3d::platform::File::Tell — Reversed_Game/src/platform/File.cpp",
       "file IO", "platform", ("0x000ab69c", "TellIoFile"), IO,
       "Three direct local callers")
assign("fsys_fread", "Read bytes from a host file",
       "soft3d::platform::File::Read — Reversed_Game/src/platform/File.cpp",
       "file IO", "platform", ("0x000ab864", "ReadIoFile"), IO,
       "Six direct local callers")
assign("fsys_fwrite", "Write bytes to a host file",
       "soft3d::platform::File::Write — Reversed_Game/src/platform/File.cpp",
       "file IO", "platform", ("0x000ab974", "WriteIoFile"), IO,
       "Eight direct local callers")
assign("fsys_remove fsys_rename fsys_ferror fsys_feof fsys_findfirst fsys_findnext fsys_findclose",
       "Host file removal, rename, status, or directory enumeration", none_source, "file IO",
       note="No matching method in the scoped platform::File contract")
assign("USB_Connect udc_attached USB_No_Connect", "USB connection state",
       none_source, "OS/USB",
       note="No active caller and no evidence mapping USB to NetworkSession")
assign("waveout_open", "Open/configures the audio output stream",
       "soft3d::AudioBackend::Start — Reversed_Game/src/soft3d/AudioDevice.hpp",
       "audio/output", "platform", ("0x000a4090", "MixerThread_OpenStream"), AUDIO,
       "Used by duplicate local device initializers")
assign("waveout_close waveout_close_at_once", "Close the audio output stream",
       "soft3d::AudioBackend::Stop — Reversed_Game/src/soft3d/AudioDevice.hpp",
       "audio/output", "platform", doc=AUDIO,
       note="Audio stream teardown stays behind the backend")
import_specs["waveout_close"].update(arm=("0x000a50d0", "AudioDevice_SetCommand"))
assign("waveout_set_volume HP_Mute_sw waveout_can_write pcm_can_write pcm_ioctl",
       "Host audio volume, mute, backpressure, or ioctl", none_source, "audio/output",
       note="No active caller and no exact AudioBackend method for this operation")
assign("waveout_write", "Submit a completed signed-16-bit PCM block",
       "soft3d::AudioBackend::Submit — Reversed_Game/src/soft3d/AudioDevice.hpp",
       "audio/output", "platform", ("0x000a48e4", "HandleStreamBufferCopied"), AUDIO,
       "Used by the 400-sample mixer/output worker")
assign("OSTimeGet", "Read 100 Hz OS ticks and expose microseconds after local scaling",
       "soft3d::EngineClock::NowMicroseconds — Reversed_Game/src/soft3d/EngineClock.hpp",
       "timing", "platform", ("0x000a72ac", "GetCurTime"), VIDEO,
       "The x10000 conversion is in local body 0x80a0a140")
assign("OSTimeDly", "Sleep for OS ticks after local microsecond conversion",
       "soft3d::EngineClock::SleepMicroseconds — Reversed_Game/src/soft3d/EngineClock.hpp",
       "timing", "platform", ("0x000a73a8", "Sleep"), VIDEO,
       "The signed divide-by-10000 conversion is in local body 0x80a0a198")
assign("GetTickCount", "Alternative host tick source",
       "soft3d::EngineClock::NowMicroseconds — Reversed_Game/src/soft3d/EngineClock.hpp",
       "timing", "platform", doc=VIDEO,
       note="Unused alternative; OSTimeGet is the called timer import")
assign("OSSemPend OSSemPost OSSemCreate OSSemDel OSTaskCreate OSTaskDel",
       "Audio worker synchronization and task lifecycle",
       "soft3d::s3dAudioDevice private worker — Reversed_Game/src/soft3d/AudioDevice.cpp; soft3d::AudioBackend — Reversed_Game/src/soft3d/AudioDevice.hpp",
       "audio/tasking", "platform", doc=AUDIO,
       note="OS primitives have no one-to-one ARM counterpart claim; use the worker lifecycle contract")
assign("_sys_judge_event", "Poll host system/application events",
       "app::Application::Run — Reversed_Game/src/app/Application.cpp",
       "application/OS", "platform", doc=ENTRY,
       note="Negative return exits the A320 main loop; exact external status codes are unresolved")
assign("__to_unicode_le __to_locale_ansi", "Host locale/path encoding conversion",
       none_source, "language/locale",
       note="No active caller; do not confuse host locale conversion with shared UTF-16 helpers")
assign("get_current_language", "Obtain host language for game resource selection",
       "soft3d::GameEngine::SetLanguage before Init — Reversed_Game/src/soft3d/GameEngine.cpp",
       "language/locale", "platform", ("0x0006ebc0", "GameEngine_Init"), ENGINE,
       "Used once by A320 game initialization")

for row in imports:
    name = row["name"]
    if name in runtime_names:
        row.update({
            "class": "RUNTIME", "kind": "imported stub (8-byte placeholder)",
            "subsystem": "runtime/libc", "impact": "none", "contract": "Compiler/libc service",
            "source": none_source, "arm": None, "doc": ENTRY, "confidence": "CONFIRMED" if row["callers"] else "PROBABLE",
            "note": "Pure C runtime/libc import; no portable platform API proposed",
        })
    else:
        spec = import_specs.get(name)
        assert spec is not None, name
        row.update({
            "class": "PLATFORM", "kind": "imported stub (8-byte placeholder)",
            "confidence": "CONFIRMED" if row["callers"] else "PROBABLE", **spec,
        })

locals_ = []

def local(address, name, subsystem, contract, source, classification="PLATFORM", impact="platform",
          arm=None, doc=None, confidence="CONFIRMED", kind="local wrapper", note=""):
    address = address.lower()
    assert address in bodies, address
    locals_.append({
        "address": address, "name": name, "subsystem": subsystem, "contract": contract,
        "source": source, "class": classification, "impact": impact, "arm": arm,
        "doc": doc, "confidence": confidence, "kind": kind, "note": note,
    })

video_backend = "soft3d::VideoBackend — Reversed_Game/src/soft3d/VID_impl.hpp"
video_begin = "soft3d::VideoBackend::BeginUpdate — Reversed_Game/src/soft3d/VID_impl.hpp"
video_end = "soft3d::VideoBackend::EndUpdate — Reversed_Game/src/soft3d/VID_impl.hpp"
vid_portable = "soft3d::VID_impl — Reversed_Game/src/soft3d/VID_impl.cpp"
sdl_input = "soft3d::platform::SdlInput::ProcessEvent — Reversed_Game/src/platform/sdl/SdlInput.cpp"
app_run = "app::Application::Run — Reversed_Game/src/app/Application.cpp"
audio_device = "soft3d::s3dAudioDevice — Reversed_Game/src/soft3d/AudioDevice.cpp"
audio_backend = "soft3d::AudioBackend — Reversed_Game/src/soft3d/AudioDevice.hpp"
file_portable = "soft3d::platform::File — Reversed_Game/src/platform/File.cpp"
s3dio = "soft3d::s3dIO — Reversed_Game/src/soft3d/s3dIO.cpp"

local("0x80a00000", "A320_LcdGetFrameWrapper", "video/LCD", "Acquire LCD frame pointer",
      video_begin, arm=("0x000a6de0", "VidImpl_GetBackBufferPtr"), doc=VIDEO,
      note="28-byte local wrapper; jal _lcd_get_frame at 0x80a00008; v0 is preserved")
local("0x80a0001c", "A320_LcdSetFrameWrapper", "video/LCD", "Commit LCD frame pointer",
      video_end, arm=("0x000a6cf4", "VidImpl_Update"), doc=VIDEO,
      note="28-byte local wrapper; jal _lcd_set_frame at 0x80a00024; v0 is preserved")
local("0x80a00038", "A320_DebugKeyboardGetWrapper", "input/keyboard", "Uncalled diagnostic key acquisition",
      none_source, impact="none", arm=("0x00137fcc", "GameView_OfferKeyEvent"), doc=INPUT,
      note="40-byte local wrapper prints the _kbd_get_key label then calls the import; no callers")
local("0x80a00060", "A320_KeyboardStatusWrapper", "input/keyboard", "Poll raw Dingoo key status",
      sdl_input, arm=("0x00137fcc", "GameView_OfferKeyEvent"), doc=INPUT,
      note="28-byte local wrapper called by key-transition adapter 0x80a000fc")
local("0x80a0007c", "A320_SystemEventWrapper", "application/OS", "Poll host system events",
      app_run, doc=ENTRY,
      note="28-byte local wrapper; A320_GameMain tests the returned signed value for negative")
local("0x80a000fc", "A320_KeyMaskTransitionAdapter", "input/keyboard",
      "Translate raw key-mask edges into shared Input key events", sdl_input,
      arm=("0x00137fcc", "GameView_OfferKeyEvent"), doc=INPUT, kind="local implementation",
      note="748-byte adapter maps masks to keys 2, 8, 11–18 and calls shared key down/up bodies")
local("0x80a003e8", "A320_GameMain", "application/startup", "Construct engine and run host frame loop",
      app_run, arm=("0x00137704", "GameView_ConstructL"), doc=ENTRY, kind="local implementation",
      note="320x240 descriptor, virtual Init, event poll, one frame per iteration, virtual shutdown/delete")
local("0x80a06400", "A320_AudioMixOutputWorker", "audio/output",
      "Shared 16-voice mix followed by backend PCM submission",
      audio_device + "; " + audio_backend, arm=("0x000a349c", "MixerThread_Entry"), doc=AUDIO,
      kind="local implementation",
      note="528-byte worker; 16 voices, 400 accumulators/output samples, saturation, waveout_write, semaphores")
for address, name in [("0x80a06610", "A320_AudioDeviceInit"), ("0x80a06720", "A320_AudioDeviceInitDuplicate")]:
    local(address, name, "audio/output", "Initialize 16 kHz mono output and worker",
          audio_device + "; " + audio_backend, arm=("0x000a3758", "MixerThread_ConstructL"), doc=AUDIO,
          kind="local implementation",
          note="272-byte initializer; 16 voices, two semaphores, 400-sample buffers, waveout_open, OSTaskCreate")
for address, name in [("0x80a06838", "A320_AudioDeviceShutdown"), ("0x80a068d4", "A320_AudioDeviceShutdownDuplicate")]:
    local(address, name, "audio/output", "Stop worker and close audio output",
          audio_device + "; " + audio_backend, arm=("0x000a50d0", "AudioDevice_SetCommand"), doc=AUDIO,
          kind="local implementation",
          note="156-byte teardown; clears running flag, uses semaphores, waveout_close, frees two buffers")
local("0x80a06980", "A320_AudioDeviceDeleteWrapper", "audio/lifecycle", "Delete optional audio device",
      audio_device, arm=("0x000a4f68", "AudioDevice_Dtor"), doc=AUDIO, kind="local implementation",
      note="68-byte wrapper calls shutdown, frees device, clears owner pointer")
local("0x80a069c4", "A320_AudioDeviceDeleteWrapperDuplicate", "audio/lifecycle", "Delete optional audio device",
      audio_device, arm=("0x000a4f68", "AudioDevice_Dtor"), doc=AUDIO, kind="local implementation",
      note="Duplicate 68-byte delete/clear wrapper")
local("0x80a06a08", "A320_AudioDeviceCreateWrapper", "audio/lifecycle", "Allocate and initialize audio device",
      audio_device, arm=("0x000a5364", "AudioPlayer_Init"), doc=AUDIO, kind="local implementation",
      note="68-byte wrapper allocates 0x1ac bytes, calls initializer, stores pointer, returns 1")
local("0x80a06a4c", "A320_StartAudioVoice", "audio/voice control", "Start one PCM voice",
      "soft3d::s3dAudioDevice::StartVoice — Reversed_Game/src/soft3d/AudioDevice.cpp",
      arm=("0x000a5c04", "StartAudioVoice"), doc=AUDIO, kind="local implementation",
      note="156-byte body updates source/count/position/loop/volume/finished under semaphore")
local("0x80a06ae8", "A320_StopAudioVoice", "audio/voice control", "Stop one PCM voice",
      "soft3d::s3dAudioDevice::StopVoice — Reversed_Game/src/soft3d/AudioDevice.cpp",
      arm=("0x000a5da0", "StopAudioVoice"), doc=AUDIO, kind="local implementation",
      note="100-byte body clears source/count/position and marks finished under semaphore")
local("0x80a06b4c", "A320_StopAllAudioVoices", "audio/voice control", "Stop all 16 voices",
      "soft3d::s3dAudioDevice::StopAllVoices — Reversed_Game/src/soft3d/AudioDevice.cpp",
      arm=("0x000a548c", "StopAllAudioVoices"), doc=AUDIO, kind="local implementation",
      note="140-byte loop applies per-voice stop state for indices 0–15")
local("0x80a06be0", "A320_EmptyResumeLifecycleCallee", "audio/lifecycle",
      "Possible platform/audio resume hook", none_source, classification="UNRESOLVED",
      confidence="SPECULATIVE", kind="local empty body",
      note="Eight-byte empty body called by 0x80a66140 after video start; exact identity and portable mapping are unresolved. Next: resolve S2D symbol order and inspect its vtable/caller context")
local("0x80a06c0c", "A320_SetAudioVoiceLooping", "audio/voice control", "Set one voice loop flag",
      "soft3d::s3dAudioDevice::SetVoiceLooping — Reversed_Game/src/soft3d/AudioDevice.cpp",
      arm=("0x000a5eb8", "SetAudioVoiceLooping"), doc=AUDIO, kind="local implementation",
      note="96-byte body writes the selected voice loop field under semaphore; no direct callers")
local("0x80a06c90", "A320_SetAudioVoiceVolume", "audio/voice control", "Set one voice volume",
      "soft3d::s3dAudioDevice::SetVoiceVolume — Reversed_Game/src/soft3d/AudioDevice.cpp",
      arm=("0x000a5f54", "SetAudioVoiceVolume"), doc=AUDIO, kind="local implementation",
      note="96-byte body writes selected voice volume field under semaphore")
local("0x80a06d1c", "A320_SetAudioMasterVolume", "audio/voice control", "Create/free device as needed and clamp master level",
      "soft3d::s3dAudioDevice::SetMasterVolume — Reversed_Game/src/soft3d/AudioDevice.cpp",
      arm=("0x000a60dc", "SetAudioMasterVolume"), doc=AUDIO, kind="local implementation",
      note="188-byte body frees on level<1, creates on demand, clamps to 0..255, writes under semaphore")
local("0x80a06e30", "A320_GetCurrentLanguageWrapper", "language/locale", "Read host language for resource selection",
      "soft3d::GameEngine::SetLanguage — Reversed_Game/src/soft3d/GameEngine.cpp",
      arm=("0x0006ebc0", "GameEngine_Init"), doc=ENGINE,
      note="28-byte wrapper; caller 0x80a9eed4 stores the result and selects ui versus uien")

file_roles = [
    ("0x80a073ec", "A320_FileRemoveUnused", "Remove file; no current portable consumer", none_source, None, "none", "32-byte direct fsys_remove wrapper; no callers"),
    ("0x80a0740c", "A320_FileRenameUnused", "Rename file; no current portable consumer", none_source, None, "none", "32-byte direct fsys_rename wrapper; no callers"),
    ("0x80a07434", "A320_OpenIoFileNarrow", "Open file with path/mode conversion and base-path prefix", s3dio + "; " + file_portable, ("0x000aacdc", "OpenIoFileNarrowWithFlags"), "platform", "232-byte implementation allocates handle, converts path/mode, prefixes base path, opens and returns 1/0"),
    ("0x80a07568", "A320_CloseIoFile", "Close file, delete handle object, clear pointer", s3dio + "; " + file_portable, ("0x000ab4a8", "CloseIoFile"), "platform", "68-byte implementation calls fsys_fclose, deletes handle, clears object field"),
    ("0x80a075ac", "A320_FileRewindAndTell", "Seek/tell helper; exact public role not renamed", file_portable, None, "platform", "56-byte body performs fsys_fseek(handle,0) followed by fsys_ftell; interface-level mapping only; exact ARM counterpart remains open"),
    ("0x80a075e4", "A320_FileSeekFromPointer", "Seek file using pointed-to offset", file_portable, ("0x000ab600", "SeekIoFile"), "platform", "40-byte direct seek wrapper"),
    ("0x80a0760c", "A320_FileTellToPointer", "Tell file and store result through pointer", file_portable, ("0x000ab69c", "TellIoFile"), "platform", "48-byte tell wrapper stores returned position"),
    ("0x80a0763c", "A320_FileSeek", "Seek file", file_portable, ("0x000ab600", "SeekIoFile"), "platform", "32-byte seek wrapper with 14 callers"),
    ("0x80a0765c", "A320_FileSeekStartUnused", "Seek file to start; no callers", file_portable, ("0x000ab600", "SeekIoFile"), "platform", "40-byte fsys_fseek(handle,0) wrapper; no callers"),
    ("0x80a07684", "A320_FileTell", "Return current file position", file_portable, ("0x000ab69c", "TellIoFile"), "platform", "32-byte direct tell wrapper with 13 callers"),
    ("0x80a076a4", "A320_FileEof", "EOF query; no current portable File method", none_source, None, "none", "36-byte body returns fsys_feof()!=0"),
    ("0x80a076d0", "A320_ReadIoFileBytes", "Read a byte count", s3dio + "; " + file_portable, ("0x000ab864", "ReadIoFile"), "platform", "44-byte raw read wrapper"),
    ("0x80a076fc", "A320_ReadIoFileElements", "Read size/count elements", s3dio + "; " + file_portable, ("0x000ab7d0", "ReadIoFileElements"), "platform", "44-byte element read wrapper with 14 callers"),
    ("0x80a07728", "A320_WriteIoFileBytes", "Write a raw byte count", s3dio + "; " + file_portable, ("0x000ab974", "WriteIoFile"), "platform", "44-byte raw write wrapper; no callers"),
    ("0x80a07754", "A320_WriteIoFileElements", "Write size/count elements", s3dio + "; " + file_portable, ("0x000ab8e4", "S3dIO_Write"), "platform", "44-byte element write wrapper with four callers"),
    ("0x80a07780", "A320_NarrowGetChar", "Narrow character input; no current public consumer", none_source, None, "none", "64-byte helper reads one byte and propagates -1"),
    ("0x80a077c0", "A320_NarrowPutChar", "Narrow character output; no current public consumer", none_source, None, "none", "48-byte helper writes one byte; no callers"),
    ("0x80a077f0", "A320_NarrowGetString", "Narrow string input; no current public consumer", none_source, None, "none", "144-byte byte-at-a-time string reader; no callers; do not infer detailed edge semantics from generic import prototypes"),
    ("0x80a07880", "A320_NarrowPutString", "Narrow string output; no current public consumer", none_source, None, "none", "76-byte helper writes computed narrow-string length; no callers"),
    ("0x80a07bd8", "A320_NarrowFormattedWrite", "Narrow formatted write; no exact current public counterpart", none_source, None, "none", "72-byte helper formats into 256 bytes and writes a positive result"),
    ("0x80a07f18", "A320_WidePathRemoveUnused", "Wide-path removal; no current portable consumer", none_source, None, "none", "132-byte wide-to-narrow allocation/copy then fsys_remove; no callers"),
    ("0x80a07f9c", "A320_WidePathRenameUnused", "Wide-path rename; no current portable consumer", none_source, None, "none", "240-byte two-path conversion then fsys_rename; no callers"),
    ("0x80a0808c", "A320_OpenIoFileWide", "Open wide-path file and allocate handle", s3dio + "; " + file_portable, ("0x000aad58", "OpenIoFileWithFlags"), "platform", "148-byte implementation opens wide path and returns 1/0"),
    ("0x80a08120", "A320_OpenIoFileWideDuplicate", "Open wide-path file and allocate handle", s3dio + "; " + file_portable, ("0x000aad58", "OpenIoFileWithFlags"), "platform", "Duplicate 148-byte wide-open implementation; no callers"),
    ("0x80a081b4", "A320_WideGetChar", "Wide character input; no current public consumer", none_source, None, "none", "48-byte helper reads one 16-bit unit"),
    ("0x80a081e4", "A320_WidePutChar", "Wide character output; no current public consumer", none_source, None, "none", "48-byte helper writes one 16-bit unit; no callers"),
    ("0x80a08214", "A320_WideGetString", "Wide string input; no current public consumer", none_source, None, "none", "148-byte 16-bit-unit string reader; no callers; detailed edge semantics remain unclaimed"),
    ("0x80a082a8", "A320_WidePutString", "Wide string output; no current public consumer", none_source, None, "none", "76-byte helper writes wide length times two; no callers"),
    ("0x80a085f4", "A320_WideFormattedWrite", "Wide formatted write", "soft3d::s3dIO::VPrintf — Reversed_Game/src/soft3d/s3dIO.cpp", ("0x000acee8", "S3dIO_VPrintf"), "platform", "80-byte helper formats into 256 UTF-16 units and writes length times two"),
]
for address, name, contract, source, arm, impact, note in file_roles:
    local(address, name, "file IO", contract, source, impact=impact, arm=arm, doc=IO,
          confidence="PROBABLE" if address in {"0x80a07434", "0x80a075ac", "0x80a076d0", "0x80a076fc", "0x80a07728", "0x80a07754", "0x80a077f0", "0x80a08214"} else "CONFIRMED",
          kind="local implementation" if address in {"0x80a07434", "0x80a07568", "0x80a07f18", "0x80a07f9c", "0x80a0808c", "0x80a08120"} else "local wrapper",
          note=note)

local("0x80a09fc0", "A320_MallocWrapper", "runtime/allocation", "Malloc forwarding wrapper",
      none_source, classification="RUNTIME", impact="none", doc=ENTRY,
      note="28-byte local malloc wrapper; imported stub remains distinct")
local("0x80a09fdc", "A320_ZeroedAllocationWrapper", "runtime/allocation", "Allocate and clear memory",
      none_source, classification="RUNTIME", impact="none", kind="local implementation",
      note="72-byte local body calls malloc then memset-like 0x80a0a094")
local("0x80a0a024", "A320_ReallocWrapper", "runtime/allocation", "Realloc forwarding wrapper",
      none_source, classification="RUNTIME", impact="none",
      note="28-byte local realloc wrapper")
local("0x80a0a040", "A320_FreeWrapper", "runtime/allocation", "Free forwarding wrapper",
      none_source, classification="RUNTIME", impact="none",
      note="28-byte local free wrapper with 224 xrefs")
local("0x80a0a140", "A320_GetCurrentTimeMicroseconds", "timing", "Convert OSTimeGet ticks to microseconds",
      "soft3d::EngineClock::NowMicroseconds — Reversed_Game/src/soft3d/EngineClock.hpp; soft3d::platform::SystemClock::NowMicroseconds — Reversed_Game/src/platform/SystemClock.cpp",
      arm=("0x000a72ac", "GetCurTime"), doc=VIDEO, kind="local implementation",
      note="60-byte body; disassembly computes x10000 with shifts/adds after OSTimeGet, preserving low 32 bits")
local("0x80a0a198", "A320_SleepMicroseconds", "timing", "Convert microseconds to OSTimeDly ticks",
      "soft3d::EngineClock::SleepMicroseconds — Reversed_Game/src/soft3d/EngineClock.hpp; soft3d::platform::SystemClock::SleepMicroseconds — Reversed_Game/src/platform/SystemClock.cpp",
      arm=("0x000a73a8", "Sleep"), doc=VIDEO, kind="local implementation",
      note="56-byte body; signed magic division by 10000; quotient is passed in the jal delay slot")
local("0x80a0a1d0", "A320_VidImpl_Ctor", "video/VID_impl", "Construct 24-byte 16-bit-back-buffer video object",
      vid_portable + "; " + video_backend, arm=("0x000a65b4", "VidImpl_Ctor"), doc=RTTI + "; " + VIDEO,
      kind="local implementation",
      note="136-byte constructor installs vtable 0x80ae1ee0, allocates width*height*2, stores dimensions at +0x10/+0x14")
local("0x80a0a258", "A320_VidImpl_CtorDuplicate", "video/VID_impl", "Duplicate 16-bit-back-buffer constructor",
      vid_portable + "; " + video_backend, arm=("0x000a6378", "VidImpl_CtorDuplicate"), doc=RTTI + "; " + VIDEO,
      kind="local implementation", note="Duplicate 136-byte constructor with same vtable, allocation, and dimensions")
local("0x80a0a2e0", "A320_VidImpl_DtorDuplicate", "video/VID_impl", "Release owned back buffer",
      vid_portable, arm=("0x000a6904", "VidImpl_Dtor"), doc=VIDEO,
      kind="local implementation", note="68-byte destructor installs vtable, frees back buffer, clears +0x0c")
local("0x80a0a324", "A320_VidImpl_Dtor", "video/VID_impl", "Release owned back buffer",
      vid_portable, arm=("0x000a6904", "VidImpl_Dtor"), doc=VIDEO,
      kind="local implementation", note="68-byte vtable destructor entry; frees back buffer and clears +0x0c")
local("0x80a0a368", "A320_VidImpl_DeletingDtor", "video/VID_impl", "Destroy and delete video object",
      vid_portable, arm=("0x000a6a1c", "VidImpl_DeletingDtor"), doc=VIDEO,
      kind="local implementation", note="76-byte deleting destructor; frees buffer then object")
local("0x80a0a3d4", "A320_VidImpl_CopyAndPresent", "video/VID_impl", "Copy 16-bit back buffer to LCD and commit",
      video_end, arm=("0x000a6cf4", "VidImpl_Update"), doc=VIDEO,
      kind="local implementation",
      note="136-byte body gates on +8, acquires LCD pointer, copies width*height 16-bit pixels, calls set-frame, restores +8")
local("0x80a0a494", "A320_CreateVideoDevice", "video/VID_impl", "Allocate/construct VID_impl and store at s3dVideo+8",
      vid_portable + "; EngineConfig::videoBackend — Reversed_Game/src/soft3d/Engine.hpp",
      arm=("0x000a6eb8", "CreateSymbianVideoDevice"), doc=VIDEO, kind="local implementation",
      note="192-byte factory called by both engine constructors; creates 0x18-byte VID_impl")
local("0x80a0a554", "A320_S3dVideo_Start", "video/s3dVideo", "Start presentation through implementation object",
      vid_portable, arm=("0x000a6f68", "S3dVideo_Start"), doc=VIDEO,
      note="28-byte forwarder sets implementation byte +8 to 1 when clear")
local("0x80a0a570", "A320_S3dVideo_StopEmpty", "video/s3dVideo", "A320 stop is an empty platform body",
      vid_portable, impact="platform", arm=("0x000a6f98", "S3dVideo_Stop"), doc=VIDEO,
      confidence="PROBABLE", kind="local empty body",
      note="Eight-byte empty body at the s3dVideo stop position; do not export this no-op into shared core")
local("0x80a0a578", "A320_S3dVideo_Dtor", "video/s3dVideo", "Delete implementation through vtable",
      vid_portable, arm=("0x000a6fc8", "S3dVideo_Dtor"), doc=VIDEO,
      kind="local implementation", note="48-byte wrapper invokes deleting destructor through implementation vtable +4")
local("0x80a0a5a8", "A320_S3dVideo_GetBackBufferPtr", "video/s3dVideo", "Return implementation back-buffer pointer",
      vid_portable, arm=("0x000a702c", "S3dVideo_GetBackBufferPtr"), doc=VIDEO,
      note="12-byte accessor returns implementation word +4")
local("0x80a0a5b4", "A320_S3dVideo_Update", "video/s3dVideo", "Forward frame update to VID_impl",
      vid_portable, arm=("0x000a705c", "S3dVideo_Update"), doc=VIDEO,
      note="28-byte forwarder calls local copy/present body 0x80a0a3d4")
local("0x80a0a5d0", "A320_S3dVideo_SetTextColorEmpty", "video/s3dVideo", "Empty A320 text-color hook",
      none_source, impact="none", arm=("0x000a70d4", "S3dVideo_SetTextColor"), doc=S2D + "; " + VIDEO,
      confidence="PROBABLE", kind="local empty body",
      note="Eight-byte empty body at the S2D text-color position; no new portable consumer API is proposed")
local("0x80ad6a20", "A320_RuntimeEntry", "runtime/startup", "CCDL runtime BSS and allocation initialization/finalization",
      none_source, classification="RUNTIME", impact="none", doc=ENTRY, kind="local implementation",
      note="180-byte runtime body clears BSS, allocates/clears 0x25800 bytes for selector 0, frees for selector 1")
local("0x80ad6b1c", "A320_AppMain", "application/startup", "CCDL application export dispatcher",
      app_run, doc=ENTRY, kind="local implementation",
      note="120-byte export retries preliminary loader up to ten times, then calls A320_GameMain")
local("0x80ad6efc", "A320_PrelaunchModuleLoader", "application/loader", "Prelaunch dynamic-module setup and callback dispatch",
      none_source, impact="none", doc=ENTRY, confidence="PROBABLE", kind="local implementation",
      note="864-byte loader allocates module state, resolves named callbacks, dispatches, and releases state; HK patch replaces this body")
local("0x80ad8920", "A320_OperatorDelete", "runtime/allocation", "Null-checked scalar operator delete",
      none_source, classification="RUNTIME", impact="none", kind="local implementation",
      note="36-byte body tests for null then calls imported free")
local("0x80ad8950", "A320_OperatorDeleteArray", "runtime/allocation", "Array operator delete forwarding wrapper",
      none_source, classification="RUNTIME", impact="none",
      note="32-byte body forwards to scalar delete at 0x80ad8920")
local("0x80ad8970", "A320_OperatorNew", "runtime/allocation", "Scalar operator new with new-handler/failure path",
      none_source, classification="RUNTIME", impact="none", kind="local implementation",
      note="180-byte body converts zero size to one, retries malloc through the new handler, and enters the C++ allocation-failure path")
local("0x80ad8a30", "A320_OperatorNewArray", "runtime/allocation", "Array operator new forwarding wrapper",
      none_source, classification="RUNTIME", impact="none",
      note="32-byte body forwards size and register state to scalar operator new at 0x80ad8970")

assert len(locals_) == 78, len(locals_)
assert len({row["address"] for row in locals_}) == 78
required_callers = set()
used_non_runtime = 0
for row in imports:
    if row["class"] != "RUNTIME" and row["callers"]:
        used_non_runtime += 1
        for caller in row["callers"]:
            if caller.startswith("FUN_"):
                required_callers.add("0x" + caller[4:].lower())
            elif caller == "A320_RuntimeEntry":
                required_callers.add("0x80ad6a20")
            else:
                raise AssertionError(caller)
assert len(required_callers) == 48, len(required_callers)
local_addresses = {row["address"] for row in locals_}
assert required_callers <= local_addresses, sorted(required_callers - local_addresses)
assert used_non_runtime == 26
assert sum(bool(row["callers"]) for row in imports) == 32
assert sum(not row["callers"] for row in imports) == 40
assert sum(len(row["callers"]) for row in imports) == 115
assert len({caller for row in imports for caller in row["callers"]}) == 90

locals_.sort(key=lambda row: int(row["address"], 16))
rows = []
for row in imports:
    caller_note = (f"Direct callers ({len(row['callers'])}): " + ", ".join(row["callers"]) if row["callers"]
                   else "No direct callers in the current Ghidra reference model; external implementation and exact signature are unavailable")
    notes = f"{row['note']}. {caller_note}. Contract: {row['contract']} ({row['source']})."
    if row["arm"] is None:
        notes += " ARM offset is null because no direct ARM counterpart is established; this is not an absence claim."
    anchors = [f"CCDL import index {row['index']} at {row['address']}",
               "Eight-byte placeholder verified in A4_import_stub_memory.txt",
               caller_note]
    if row["arm"] is not None:
        anchors.append(f"ARM interface anchor {row['arm'][0]} {row['arm'][1]}")
    evidence = [
        ".agent_work/a320/A4_ccdl_import_callers.tsv",
        ".agent_work/a320/A4_raw_import_callers.json",
        ".agent_work/a320/A4_import_stub_memory.txt",
        "Reverse_Docs/analysis/a320_imports.tsv",
        ENTRY,
    ]
    if row["doc"] is not None and row["doc"] not in evidence:
        evidence.append(row["doc"])
    rows.append({
        "id": "", "arm_addr": row["arm"][0] if row["arm"] else None, "mips_addr": row["address"],
        "class_method": row["kind"], "proposed_name": row["name"], "subsystem": row["subsystem"],
        "match": {"confidence": row["confidence"], "anchors": anchors}, "class": row["class"],
        "direction": "n/a", "evidence_refs": evidence, "portable_impact": row["impact"],
        "actions_applied": [], "status": "platform-audited", "owner": "A4", "notes": notes,
        "_contract": row["contract"], "_source": row["source"], "_kind": row["kind"],
        "_arm_label": row["arm"][1] if row["arm"] else "N/A", "_evidence": anchors[0] + "; " + anchors[1],
    })

for row in locals_:
    body = bodies[row["address"]]
    callees = ", ".join(callee["name"] for callee in body.get("callees", [])) or "none"
    anchor = f"{body['size']}-byte {row['kind']} at {row['address']}; callees: {callees}"
    notes = f"{row['note']}. Contract: {row['contract']} ({row['source']}). Native anchor: {anchor}."
    if row["arm"] is None:
        notes += " ARM offset is null because no direct ARM counterpart is established; this is not an absence claim."
    anchors = [anchor, row["note"]]
    if row["address"] in {"0x80a0a1d0", "0x80a0a258", "0x80a0a2e0", "0x80a0a324", "0x80a0a368", "0x80a0a494"}:
        anchors.append("RTTI 8VID_impl at 0x80ae1ef0 and old-GNU vtable address point 0x80ae1ee0")
    if row["arm"] is not None:
        anchors.append(f"ARM interface anchor {row['arm'][0]} {row['arm'][1]}")
    evidence = [
        ".agent_work/a320/A4_raw_decompile.json",
        ".agent_work/a320/A4_ccdl_import_callers.tsv",
        ".agent_work/a320/A4_raw_import_callers.json",
    ]
    if row["address"] in {"0x80a00000", "0x80a0001c", "0x80a0a140", "0x80a0a198"}:
        evidence.append(".agent_work/a320/A4_raw_disassembly.json")
    if row["address"].startswith("0x80a0a"):
        evidence.append(".agent_work/a320/A4_raw_queries.json")
    if row["doc"] is not None:
        evidence.extend(part.strip() for part in row["doc"].split(";"))
    rows.append({
        "id": "", "arm_addr": row["arm"][0] if row["arm"] else None, "mips_addr": row["address"],
        "class_method": row["kind"], "proposed_name": row["name"], "subsystem": row["subsystem"],
        "match": {"confidence": row["confidence"], "anchors": anchors}, "class": row["class"],
        "direction": "n/a", "evidence_refs": evidence, "portable_impact": row["impact"],
        "actions_applied": [], "status": "platform-audited", "owner": "A4", "notes": notes,
        "_contract": row["contract"], "_source": row["source"], "_kind": row["kind"],
        "_arm_label": row["arm"][1] if row["arm"] else "N/A", "_evidence": anchor,
    })

assert len(rows) == 150
counts = Counter(row["class"] for row in rows)
assert counts == {"PLATFORM": 128, "RUNTIME": 21, "UNRESOLVED": 1}, counts
for index, row in enumerate(rows, 1):
    row["id"] = f"A4-P-{index:03d}"

def cell(value):
    return str(value).replace("|", "\\|").replace("\n", " ")

map_lines = [
    "# A4 A320 platform contract map",
    "",
    "Scope: interface-level P4 audit of the Dingoo A320 CCDL imports and reachable platform bodies.",
    "MIPS32 LE `default` decoding was used; branch delay slots were checked where semantics depended on them.",
    "The eight-byte imports are loader placeholders, not implementations. Local wrappers and local implementations",
    "are identified separately below. ARM addresses are interface anchors only; no platform line-differentiation",
    "or core ARM-ONLY/MIPS-ONLY claim is made.",
    "",
    "## Coverage and classification",
    "",
    "- **72/72 CCDL imports** enumerated. 32 have direct callers and 40 have none in the current Ghidra",
    "  reference model. There are 115 direct caller edges across 90 unique functions, including CRT callers.",
    "- **48/48 distinct direct caller bodies for non-RUNTIME imports** inspected, covering all 26 used",
    "  non-RUNTIME imports. The other six used imports are libc/runtime services.",
    "- **78 scoped local-body rows**: the 48 required direct bodies plus 30 startup, allocation, input,",
    "  VID_impl, and audio-lifecycle bodies needed to identify the boundary. Raw decompilation is cached for",
    "  91 bodies, including 13 additional call-graph support bodies that are not promoted to proposal rows.",
    "- Proposal totals: **128 PLATFORM, 21 RUNTIME, 1 UNRESOLVED** (150 rows including imports).",
    "- This denominator is the explicit import/caller scope, not exhaustive all-program platform coverage.",
    "  Indirect calls missed by the current reference model and external import implementations remain outside",
    "  the verified denominator.",
    "",
    "Native caches: `.agent_work/a320/A4_raw_decompile.json`, `A4_raw_import_callers.json`,",
    "`A4_raw_disassembly.json`, and `A4_raw_queries.json`. Exact caller names are repeated in the import",
    "table so the 72-import audit is readable without expanding the raw JSON.",
    "",
    "## CCDL imports (72/72)",
    "",
    "| A320 address / import | Evidence anchor | Portable contract + exact source symbol/file | ARM counterpart or N/A | Classification | Notes |",
    "|---|---|---|---|---|---|",
]
for row in rows[:72]:
    arm = f"{row['arm_addr']} {row['_arm_label']}" if row["arm_addr"] else "N/A"
    note = row["notes"].replace(" Contract: ", " Contract: ")
    map_lines.append("| `{}` `{}` | {} | {} — `{}` | {} | {} / {} | {} |".format(
        row["mips_addr"], row["proposed_name"], cell(row["_evidence"]),
        cell(row["_contract"]), cell(row["_source"]), cell(arm), row["class"], row["_kind"], cell(note)))
map_lines += [
    "",
    "## Scoped local wrappers and implementations (78 rows)",
    "",
    "| A320 address / proposed body name | Evidence anchor | Portable contract + exact source symbol/file | ARM counterpart or N/A | Classification | Notes |",
    "|---|---|---|---|---|---|",
]
for row in rows[72:]:
    arm = f"{row['arm_addr']} {row['_arm_label']}" if row["arm_addr"] else "N/A"
    map_lines.append("| `{}` `{}` | {} | {} — `{}` | {} | {} / {} | {} |".format(
        row["mips_addr"], row["proposed_name"], cell(row["_evidence"]),
        cell(row["_contract"]), cell(row["_source"]), cell(arm), row["class"], row["_kind"], cell(row["notes"])))
map_lines += [
    "",
    "## Boundary assessment",
    "",
    "No suspected portable core-boundary leak was found in the scoped source. `EngineConfig` injects",
    "clock/video/audio backends, `SdlInput` contains host key translation, `platform::File` owns host",
    "handles, and `GameEngine::SetLanguage` is the language-selection seam. The native A320 bodies do",
    "couple LCD copying with `VID_impl` and OS tasking/waveout with the audio worker; those couplings are",
    "platform implementation details and must not be copied into shared renderer, resource, or game code.",
    "The portable 32-bit `VideoBufferInfo` is ARM-derived and is not evidence that A320 uses the same pixel",
    "width. A320 proves a 16-bit back buffer; its exact channel encoding remains an open item.",
    "",
]
(outbox / "platform_contract_map.md").write_text("\n".join(map_lines) + "\n")

with (outbox / "platform_rows.jsonl").open("w") as stream:
    for row in rows:
        public = {key: value for key, value in row.items() if not key.startswith("_")}
        stream.write(json.dumps(public, separators=(",", ":")) + "\n")

boundary_text = """# A4 do-not-port-into-core boundary

These are concrete A320 platform semantics. The source symbol named in each item is the dependency
boundary to retain; native addresses and caches identify the evidence. No item calls for a new shared
engine API.

## CCDL loader placeholders and startup

- **Do not interpret an import stub as an implementation.** Every import at `0x80ad67e0..0x80ad6a18`
  contains `lw zero,1(zero); nop`. The Dingoo loader supplies behavior. The placeholders must not become
  portable no-ops. Evidence: `A4_import_stub_memory.txt` and `Reverse_Docs/analysis/a320_entry_point_analysis.md`.
- **Keep CCDL BSS/arena initialization and module loading in runtime/host startup.** `A320_RuntimeEntry`
  (`0x80ad6a20`) and the preliminary loader (`0x80ad6efc`) have no consumer contract in `soft3d`.
  `AppMain`/`A320_GameMain` correspond only to application orchestration in `app::Application::Run`
  (`Reversed_Game/src/app/Application.cpp`). Do not reproduce loader callbacks in `GameEngine::Init`.
- **Keep the C++ allocation family distinct from platform ownership.** `0x80ad8970` implements operator-new
  size normalization, malloc retry/new-handler and failure behavior; `0x80ad8a30` forwards array-new.
  `0x80ad8920` performs null-checked free and `0x80ad8950` forwards array-delete. These RUNTIME bodies are
  not portable service APIs. VID/audio code may own objects through normal C++ lifecycles without exposing
  the Dingoo allocator or new-handler globals.

## LCD and presentation

- **Keep `_lcd_get_frame`/`_lcd_set_frame` and their local wrappers behind `VideoBackend`.** Wrappers
  `0x80a00000`/`0x80a0001c` call imports `0x80ad6870`/`0x80ad6868`; the portable acquisition/commit
  boundary is `VideoBackend::BeginUpdate`/`EndUpdate` in `Reversed_Game/src/soft3d/VID_impl.hpp`, reached
  through `VID_impl::GetBackBufferPtr`/`Update` in `VID_impl.cpp`.
- **Keep the Dingoo 16-bit framebuffer copy out of the shared presenter.** `0x80a0a3d4` acquires the LCD
  pointer, copies `width*height` two-byte pixels from the VID_impl buffer at `+4`, then commits it. This is
  backend behavior. It must not change the ARM-derived shared shader traversal or the portable
  `VideoBufferInfo` contract merely to make the implementations look alike.
- **Keep VID_impl storage and empty platform hooks out of reusable renderer logic.** Constructors
  `0x80a0a1d0`/`0x80a0a258` allocate a 24-byte object and a 16-bit back buffer. `0x80a0a570` and
  `0x80a0a5d0` are empty stop/text-color bodies. The lifecycle boundary is `VID_impl` plus
  `EngineConfig::videoBackend` (`Reversed_Game/src/soft3d/Engine.hpp`), not `Raster`, `Renderer`, or a new
  text-color consumer API.
- **Do not treat alternative LCD imports as evidence of active features.** `LcdGetDisMode`,
  `lcd_get_cframe`, `ap_lcd_set_frame`, and `lcd_flip` have no direct callers. Any future backend may use
  the existing `VideoBackend` seam; their exact external signatures need independent SDK evidence.

## Input and host events

- **Keep Dingoo key masks and transitions in a host input adapter.** `0x80a000fc` polls through
  `0x80a00060`/`_kbd_get_status` and maps raw masks to engine keys 2, 8, and 11–18 before calling shared
  key down/up methods. The corresponding portable boundary is `platform::SdlInput::ProcessEvent`
  (`Reversed_Game/src/platform/sdl/SdlInput.cpp`). Do not add Dingoo masks to the shared Symbian
  `TranslateKey` table or change the 49-byte `Input` state machine.
- **Keep `_sys_judge_event`, `vxGoHome`, `StartSwTimer`, and application quitting in the application
  shell.** `_sys_judge_event` is reached through `0x80a0007c`; `A320_GameMain` exits on a negative result.
  Map this only to `app::Application::Run` event handling. `vxGoHome` and `StartSwTimer` have no callers
  and do not justify new engine services.
- **Keep the uncalled diagnostic `_kbd_get_key` wrapper out of shared input.** `0x80a00038` prints a label
  and calls the import but has no callers. It is not a second input state machine.

## Timing

- **Keep 100 Hz OS-tick conversion behind `EngineClock`.** `0x80a0a140` multiplies `OSTimeGet` by 10,000;
  `0x80a0a198` divides a signed microsecond input by 10,000 before `OSTimeDly`. The portable boundary is
  `EngineClock::NowMicroseconds`/`SleepMicroseconds` (`Reversed_Game/src/soft3d/EngineClock.hpp`) with a
  host implementation such as `platform::SystemClock`. Do not move OS tick calls into
  `Engine::LimitFrameRate`; the shared 32-bit elapsed/remainder logic and 17 FPS interval remain core.

## Audio and tasking

- **Keep waveout handles and PCM submission behind `AudioBackend`.** `0x80a06400` submits 800 bytes after
  mixing 400 signed 16-bit samples. `waveout_open`/`close` map to `AudioBackend::Start`/`Stop`, and
  `waveout_write` maps to `AudioBackend::Submit` (`Reversed_Game/src/soft3d/AudioDevice.hpp`). SDL receives
  completed PCM in `SdlAudioBackend`; it does not own Soft3D voice mixing.
- **Keep OSSem*/OSTask* primitives in worker/backend implementation details.** Device initialization at
  `0x80a06610`/`0x80a06720` creates two semaphores and a worker; teardown at `0x80a06838`/`0x80a068d4`
  synchronizes and closes output. The portable worker boundary is `s3dAudioDevice::Start`/`Stop`/`Run`
  (`Reversed_Game/src/soft3d/AudioDevice.cpp`) plus `AudioBackend`. Do not expose Dingoo semaphore handles
  through `AudioManager` or game code.
- **Preserve shared voice logic independently of host output.** `0x80a06a4c`, `0x80a06ae8`,
  `0x80a06b4c`, `0x80a06c0c`, `0x80a06c90`, and `0x80a06d1c` map to the named voice methods on
  `s3dAudioDevice`. The semaphore operations surrounding those writes are platform synchronization, not
  new voice semantics.
- **Do not invent portable mappings for unused host audio controls.** `get_game_vol`,
  `waveout_set_volume`, `HP_Mute_sw`, `waveout_can_write`, `pcm_can_write`, and `pcm_ioctl` have no direct
  callers and no exact scoped backend method. They are not evidence for new master-volume, mute, or
  backpressure APIs.

## File IO, paths, and locale

- **Keep `fsys_*` handles and path rules behind `platform::File`.** Used open/close/seek/tell/read/write
  imports map to `Reversed_Game/src/platform/File.cpp`; engine-facing status conventions remain in
  `soft3d::s3dIO` (`Reversed_Game/src/soft3d/s3dIO.cpp`). Resource parsers and FilePak must not call
  `fsys_*` directly.
- **Keep base-directory and narrow/wide path conversion in the file/application boundary.** Open bodies
  `0x80a07434`, `0x80a0808c`, and `0x80a08120` allocate handle objects and normalize paths before
  `fsys_fopenW`. Do not push the A320 base-path prefix or fixed 256-unit local buffers into resource-name
  logic. `__to_unicode_le` and `__to_locale_ansi` are unused host-locale imports, not substitutes for the
  shared `ConvertAsciiToWide` behavior.
- **Do not add unused file facilities to the portable contract speculatively.** Remove/rename helpers,
  EOF/error queries, directory enumeration, cache flushing, narrow/wide character strings, and narrow
  formatted output are inventoried, but the scoped `platform::File` has no matching consumer methods.
  The wide formatted writer `0x80a085f4` does map to `s3dIO::VPrintf`.
- **Inject OS language selection before shared resource initialization.** `0x80a06e30` forwards
  `get_current_language`; caller `0x80a9eed4` stores it and chooses `ui`/`uien`. The portable seam is
  `GameEngine::SetLanguage` before `GameEngine::Init` (`Reversed_Game/src/soft3d/GameEngine.cpp`), not an
  OS query embedded in `Font`, `UiManager`, or resource loaders.

## Services with no evidenced portable consumer

USB operations, serial character IO, IRQ/cache maintenance, and OSCPU status-register operations remain
host facilities. The scoped `PlatformServices.hpp` contains device identity, network, SMS, and vibration
contracts; no inspected A320 import/caller evidence connects those contracts to USB, serial, or the other
unused services. Do not create identity/network/SMS/vibration implementations from name similarity.
"""
(outbox / "do_not_port_into_core.md").write_text(boundary_text)

open_text = """# A4 platform open questions

## Coverage limits

The audited denominator is 72/72 CCDL imports and 48/48 unique direct caller bodies for non-RUNTIME
imports, plus 30 additional boundary-identification bodies. This is not an exhaustive all-program
platform census. Ghidra currently reports 40 imports with no direct callers; indirect calls through
unresolved pointers could add call sites. Next step: after any prototype/symbol writeback by A2, rerun
the bounded caller query and compare it with `A4_ccdl_import_callers.tsv` before expanding the denominator.

## UNRESOLVED proposal row

- **`0x80a06be0` — empty resume-lifecycle callee.** The eight-byte body is called by `0x80a66140` after
  video start, but local evidence does not establish whether it is an audio resume, phone-service hook,
  or another lifecycle stub. It is the sole UNRESOLVED row and has no assigned portable implementation.
  Next step: correlate the adjacent S2D SDK symbol order and inspect the containing vtable/caller chain;
  use ARM `Engine_Resume` only as an interface anchor, not as proof of identity.

## External signatures and behavior

- **Forty unused imports lack local semantic call evidence.** Names and stub bytes establish platform
  ownership, but exact parameters, return values, and side effects reside outside the image. Next step:
  obtain matching Dingoo CCDL SDK declarations or a second binary with active call sites; then verify O32
  arguments and delay slots before writing any backend.
- **Generic Ghidra prototypes on `fsys_*`, LCD, waveout, and OS imports are not authoritative.** Several
  decompilations consequently show only two formal import parameters. This audit deliberately stops at
  interface level. Next step: apply SDK prototypes in a separate A2 writeback pass, then recheck open,
  seek/tell, formatted IO, waveout, and semaphore call sites against disassembly.
- **`_sys_judge_event` status codes are external.** `A320_GameMain` treats a negative result as termination,
  but individual codes and event flags are not in the image. Next step: recover the Dingoo event enum and
  compare it with `app::Application::Run` quit/focus handling before proposing richer host behavior.
- **Timer width and exact OS tick API require external confirmation.** Local instructions prove x10000 and
  signed divide-by-10000 conversions, consistent with 100 Hz ticks and the microsecond `EngineClock`
  boundary. They do not document a wider `OSTimeGet` return or external rollover behavior. Next step:
  confirm `OSTimeGet`/`OSTimeDly` declarations and tick frequency in the matching CCDL SDK; retain the
  observed low-32-bit MIPS arithmetic meanwhile.
- **Waveout descriptor fields beyond the observed format are incomplete.** Local initialization proves
  16,000 samples/second, 16-bit samples, one channel, 400-sample blocks, and two allocated mix/output
  buffers. Exact `waveout_open` descriptor layout, task-priority arguments, and backpressure semantics
  need SDK declarations. Next step: type that descriptor before changing submission or recovery logic.

## Pixel and ARM-anchor limits

- **A320 pixel width is proven; channel encoding is not.** VID_impl allocation and presentation prove a
  two-byte back buffer and a two-byte-per-pixel LCD copy. They do not independently prove RGB565 channel
  layout. S2D lineage is supporting evidence only. Next step: inspect an A320 shader with color masks or a
  matching SDK surface descriptor before naming the encoding. Do not infer it from the portable 32-bit
  `VideoBufferInfo`.
- **Null ARM offsets mean no direct counterpart was established.** Many CCDL-only imports have no reason
  to receive a one-to-one ARM symbol. Their rows are PLATFORM or RUNTIME ownership records, never
  ARM-ONLY/MIPS-ONLY claims. Next step: add an ARM offset only when a concrete RTTI, vtable, string, or
  call-graph anchor supports the interface correspondence.

## Portable follow-up

No scoped source change is requested by this audit. If an A320 backend is later implemented, first add
host-side tests for LCD acquisition/commit, key-mask edge translation, tick conversion, and PCM submission.
Those tests must derive expectations from the native caches, while existing `test_vidimpl.cpp`,
`test_input.cpp`, `test_sdlinput.cpp`, `test_s3dio.cpp`, and `test_audio.cpp` continue to protect the
current ARM-derived contracts.
"""
(outbox / "platform_open_questions.md").write_text(open_text)

manifest = {
    "imports": len(imports),
    "imports_with_callers": 32,
    "imports_without_callers": 40,
    "direct_caller_edges": 115,
    "unique_direct_callers": 90,
    "used_non_runtime_imports": used_non_runtime,
    "required_direct_non_runtime_bodies": len(required_callers),
    "local_rows": len(locals_),
    "raw_decompiled_bodies": len(bodies),
    "support_bodies_not_rows": len(bodies) - len(locals_),
    "classes": dict(sorted(counts.items())),
    "rows": len(rows),
}
(cache / "A4_artifact_manifest.json").write_text(json.dumps(manifest, indent=2) + "\n")
print(json.dumps(manifest, indent=2))
