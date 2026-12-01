# AGENTS.md

## Project overview

Soft3D-RE is a reverse-engineering and preservation project for the **Soft3D** C++ engine, best
known from **7 Days: Salvation**. The engine was also used by 天地道 (Hellstriker II) and 斗地主 on the
Gemei A330. Original targets include Dingoo A320, Gemei A330, Symbian S60, and Win32.

This is a research collection, not one repository-wide application. It contains original releases,
binary-analysis notes, standalone tools, leaked reference material, and a portable reconstruction.

Upstream: `git@github.com:minexew/Soft3D-RE.git`.

## Repository map

| Path | Purpose |
|---|---|
| `README.md` | Project introduction and canonical file-format status table. |
| `Reversed_Game/` | C++17/CMake reconstruction, SDL3 application, and CTest suite. Read its `AGENTS.md` and `README.md` before working there. |
| `Reverse_Docs/` | Current technical knowledge base; see its `README.md` for the topic index. |
| `Reverse_Docs/Archive/` | Historical plans, audits, and session logs only. Do not use it as a source of current behavior or project status. |
| `Tools/` | Standalone Python 3 and C# analysis/conversion tools. |
| `Releases/` | Original archived builds; read-only reference material. |
| `Raw_Binaries/` | Original binary and analysis input files. |
| `Leaked_Source/` | Original script sources and command reference. Chinese text uses GBK/GB2312 and CRLF; do not re-encode it. |
| `Leaked_Docs/`, `Leaked_Tools/` | Preserved proprietary documents and Windows tools. |
| `Walkthrough/` | Chinese walkthrough and AI translations. |
| `Other/S2DSDK/` | Vendored Soft2D predecessor SDK and sample; read-only reference. |
| `Tools_Other/` | Third-party legacy Windows executables. |
| `Ghidra_Project/` | Shared Git LFS Ghidra archive, not necessarily the active or latest analysis database. |
| `Extractor/` | Legacy Qt Widgets SPK extractor, when present, including committed generated/build files. |

When changing the project layout, update the relevant `AGENTS.md`, documentation index, and
references.

## Documentation workflow

- Start with `Reverse_Docs/README.md` and open only documents relevant to the task.
- Treat ARM disassembly as the behavioral authority. Ghidra decompilation, shipped assets,
  walkthroughs, and leaked sources are supporting evidence with different limitations.
- Correct active documents when research changes a technical fact. Keep them focused on current
  formats, layouts, behavior, ownership, tests, and open issues.
- Do not append session narratives, old test counts, completed-stage recaps, or resolved bug reports
  to active documents. Historical material belongs in `Reverse_Docs/Archive/` and must not be needed
  to understand current behavior.
- Keep prose paragraphs reasonably wrapped. Avoid growing tables or lists into exhaustive
  inventories already available from source or tests.
- Keep the root README's format table synchronized with parser and format knowledge. Its legend is:
  ✔️ well-understood, 🔧 mostly understood, ❌ unknown.

## Build and test

There is no repository-wide build or CI.

For the reconstruction, follow `Reversed_Game/AGENTS.md`. The default workflow from the repository
root is:

```sh
cmake -S Reversed_Game -B Reversed_Game/build
cmake --build Reversed_Game/build --parallel
ctest --test-dir Reversed_Game/build --output-on-failure
```

Run the existing Python suites from the repository root:

```sh
python3 Tools/test_sojconv.py -v
python3 Tools/test_s3dtex.py -v
```

Other tools are independent:

- Python scripts run as `python3 Tools/<script>.py ...`; only `s3dtex.py` and `stx.py` require
  Pillow. There is no `requirements.txt`.
- C# tools target .NET Framework 4.5 and are intended for Visual Studio on Windows. See their
  project files and READMEs.
- The Qt extractor uses qmake/Qt Widgets when that legacy directory is present.

For a research tool without automated tests, run it on sample assets and compare against known-good
output or original behavior.

## Code conventions

- Write documentation and code comments in English. Preserve leaked Chinese source encodings and
  line endings.
- Match the subsystem's existing naming and structure rather than introducing new frameworks or
  conventions.
- Python tools generally use `argparse`, `pathlib.Path`, `struct` little-endian formats, plain
  functions, and direct `print` output.
- Handle platform variants explicitly, as with SBN encodings and English/Chinese SPK path layouts.
- Binary formats are little-endian unless a document says otherwise. SBP derives from Quake 2 BSP.
  The usual 3D convention is -Z forward and Y up.
- Extend existing test suites where present; do not add test scaffolding to tools that have none
  unless requested.

## Preservation and generated files

- `Releases/`, `Leaked_*`, `Other/S2DSDK/`, and original binaries are preservation material. Do not
  delete, clean up, re-encode, or redistribute modified copies.
- Do not execute preserved Windows executables on sensitive systems.
- Do not commit large extracted assets, decoded audio, logs, saves, or build output. Check `git
  status` after running tools and tests.
- Existing `.gitignore` rules cover common generated paths, including `__pycache__/` and
  `Reversed_Game/build/`; they do not replace checking the final diff.

## Ghidra MCP

- The current `out.bin` program reports image base `0x8000`, but its corrected memory block and
  symbols resolve at native offsets. For example, `Scene_LoadSave` is `0x0002f864`. Do not add
  another `0x8000` or rebase it; recheck symbol resolution when using a different import.
- Inline scripting may be disabled. For bulk changes, prefer Python scripts that call the MCP
  server's REST API directly.
- If repeated MCP calls unexpectedly select the wrong tool, switch to direct REST API calls instead
  of continuing to retry.
