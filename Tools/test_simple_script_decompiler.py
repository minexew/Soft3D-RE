import argparse
import os
from pathlib import Path
import re
import shutil
import struct
import subprocess
import sys
import tempfile
import unittest

ROOT = Path(__file__).resolve().parents[1]
TOOL = ROOT / "Tools" / "SimpleScriptDecompiler"
PROTOCOL = TOOL / "bin" / "Debug" / "names" / "commands_mobile.txt"
LEGACY_PROTOCOL = TOOL / "bin" / "Debug" / "names" / "commands_mobileold.txt"
ARCHIVE = ROOT / "Reversed_Game" / "src" / "resources" / "res.spk"
MATRIX = ROOT / "Reverse_Docs" / "game" / "gamesi_matrix.md"
LEGACY_SCRIPTS = TOOL / "bin" / "Debug" / "mobile_scripts"


def run(command, **kwargs):
    result = subprocess.run(
        [str(value) for value in command],
        cwd=ROOT,
        stdout=subprocess.PIPE,
        stderr=subprocess.STDOUT,
        text=True,
        **kwargs,
    )
    if result.returncode:
        raise AssertionError(
            f"Command failed with exit code {result.returncode}: {command}\n{result.stdout}"
        )
    return result.stdout


def first_archive_script():
    data = ARCHIVE.read_bytes()
    count = struct.unpack_from("<H", data)[0]
    position = 2
    entries = []
    for _ in range(count):
        position += 1
        end = data.index(0, position)
        name = data[position:end].decode("ascii")
        position = end + 1 + 62 - len(name)
        offset = struct.unpack_from("<i", data, position)[0]
        position += 4
        entries.append((name, offset))
    for index, (name, offset) in enumerate(entries):
        if not name.lower().endswith(".sst"):
            continue
        end = entries[index + 1][1] if index + 1 < len(entries) else len(data)
        return data[offset:end]
    raise AssertionError("No SST script found in the resource archive")


def matrix_signatures():
    signatures = {}
    for line in MATRIX.read_text(encoding="utf-8").splitlines():
        match = re.match(r"\| (\d+) \| `[^`]+` \| `([^`]+)`", line)
        if match is None:
            continue
        command_id = int(match.group(1))
        parts = match.group(2).split(";")[0].strip().split("->")
        arguments = []
        if parts[0].strip() != "void":
            for item in parts[0].split(","):
                expanded = re.fullmatch(
                    r"(byte|short|int|string|bool|fixed)(?:×(\d+))?", item.strip()
                )
                if expanded is None:
                    raise AssertionError((command_id, item))
                arguments += [expanded.group(1)] * int(expanded.group(2) or 1)
        signatures[command_id] = (arguments, parts[1].strip() if len(parts) > 1 else None)
    return signatures


def protocol_signatures():
    signatures = {}
    for line in PROTOCOL.read_text(encoding="utf-8").splitlines():
        match = re.match(r"(\d+):([^(]+)\(([^)]*)\)(?:->(\w+))?;", line.strip())
        if match is None:
            continue
        arguments = [
            {"float": "fixed"}.get(item, item)
            for item in match.group(3).split(",")
            if item
        ]
        signatures[int(match.group(1))] = (arguments, match.group(4))
    return signatures


class SimpleScriptDecompilerTest(unittest.TestCase):
    def test_protocol_matches_recovered_matrix(self):
        matrix = matrix_signatures()
        protocol = protocol_signatures()
        for command_id in range(43, 261):
            self.assertIn(command_id, matrix)
            self.assertEqual(matrix[command_id], protocol.get(command_id), f"ID {command_id}")
        for command_id in range(36, 43):
            self.assertIn(command_id, protocol)

    def test_protocol_compiler_and_roundtrips(self):
        build_tool = shutil.which("msbuild") or shutil.which("xbuild")
        if build_tool is None:
            raise AssertionError("MSBuild or xbuild is required for the C# test project")
        mono = None if os.name == "nt" else shutil.which("mono")
        if os.name != "nt" and mono is None:
            raise AssertionError("Mono is required to run the .NET Framework tests on this platform")

        with tempfile.TemporaryDirectory(prefix="ssd-tests-", dir=TOOL / "Tests") as temporary:
            build = Path(temporary)
            output = build / "out"
            output.mkdir()
            run(
                [
                    build_tool,
                    TOOL / "Tests" / "SimpleScriptDecompiler.Tests.csproj",
                    "/p:Configuration=Debug",
                    f"/p:OutputPath={output}{os.sep}",
                    f"/p:IntermediateOutputPath={build / 'obj'}{os.sep}",
                    "/verbosity:minimal",
                ]
            )
            names = output / "names"
            names.mkdir(exist_ok=True)
            shutil.copy2(PROTOCOL, names / PROTOCOL.name)
            shutil.copy2(LEGACY_PROTOCOL, names / LEGACY_PROTOCOL.name)
            prefix = [] if mono is None else [mono]
            test_output = run(
                [
                    *prefix,
                    output / "SimpleScriptDecompiler.Tests.exe",
                    "--protocol",
                    PROTOCOL,
                    "--legacy-protocol",
                    LEGACY_PROTOCOL,
                    "--archive",
                    ARCHIVE,
                    "--legacy-scripts",
                    LEGACY_SCRIPTS,
                ]
            )
            print(test_output.strip())
            cli = output / "SimpleScriptDecompiler.exe"
            current = build / "current.sst"
            current.write_bytes(first_archive_script())
            self.cli_roundtrip(prefix, cli, "mobile", current, build, True)
            self.cli_roundtrip(
                prefix, cli, "mobileold", LEGACY_SCRIPTS / "ep0.sst", build, False
            )

            source = build / "gbk.txt"
            source.write_bytes(
                "init():() { enableTask(\"任务\"); }\n"
                "任务():() { // 注释\n SetPlayerDir(0, 0, -1); }\n".encode("gbk")
            )
            compiled = build / "gbk.sst"
            run(
                [
                    *prefix,
                    cli,
                    "compile",
                    "mobile",
                    source,
                    compiled,
                    "--encoding",
                    "gbk",
                ]
            )
            self.assertGreater(compiled.stat().st_size, 0)

            win32_text = build / "win32.txt"
            run([*prefix, cli, "decompile", "win32", TOOL / "bin" / "Debug" /
                 "win32_scripts" / "ep0.sst", win32_text])
            self.assertIn("LoadMap", win32_text.read_text(encoding="utf-8-sig"))

    def cli_roundtrip(self, prefix, cli, platform, original, build, explicit):
        text = build / f"{platform}-first.txt"
        compiled = build / f"{platform}-roundtrip.sst"
        second = build / f"{platform}-second.txt"
        if explicit:
            run([*prefix, cli, "decompile", platform, original, text])
            run([*prefix, cli, "compile", platform, text, compiled])
        else:
            run([*prefix, cli, platform, original, text])
            run([*prefix, cli, platform, text, compiled])
        self.assertEqual(original.read_bytes(), compiled.read_bytes())
        run([*prefix, cli, "decompile", platform, compiled, second])
        self.assertEqual(text.read_text(encoding="utf-8"), second.read_text(encoding="utf-8"))


if __name__ == "__main__":
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("-v", "--verbose", action="store_true")
    args = parser.parse_args()
    unittest.main(argv=[sys.argv[0]], verbosity=2 if args.verbose else 1)
