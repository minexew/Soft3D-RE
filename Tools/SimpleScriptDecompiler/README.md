# SimpleScriptDecompiler

A .NET Framework 4.5 decompiler and compiler for Soft3D simple scripts. Mobile/Symbian SST supports
lossless SST → text → SST and text → SST → text round-trips. Comments and formatting are not stored
in SST. Win32 SST remains supported by its separate decompiler.

## Protocols

- `mobile` uses `bin/Debug/names/commands_mobile.txt`: the complete current Mobile/Symbian protocol,
  with generic commands 36–42 and all 218 game commands 43–260. IDs, argument types, and result types
  follow `Reverse_Docs/game/gamesi_matrix.md`. `@alias` entries also accept recovered `GameSI` names.
- `mobileold` uses `bin/Debug/names/commands_mobileold.txt`: the original incomplete early-build table.
  Its names remain available for old samples, but its known-wrong argument counts are not enforced.
  Unlisted commands use `Command[ID](...)`.
- `win32` uses the independent Win32 reader and `commands_win32.txt`; Mobile records and protocol IDs
  must not be applied to Win32 files.

The binary layouts and VM behavior are specified in `Reverse_Docs/formats/sst_format.md`. The protocol
files use `ID:Name(type,...)->result;`; omit the arrow for no result. `float` and `fixed` both mean
signed 16.16 fixed point.

## Build and run

Open `SimpleScriptDecompiler.csproj` in Visual Studio, or build with MSBuild/xbuild. On Mono:

```sh
xbuild Tools/SimpleScriptDecompiler/SimpleScriptDecompiler.csproj
```

Run from a directory containing `names/`, or place `names/` beside the executable. The bundled files
are already under `Tools/SimpleScriptDecompiler/bin/Debug/names`.

```text
SimpleScriptDecompiler [decompile] <win32|mobile|mobileold> <input.sst> [output.txt]
SimpleScriptDecompiler compile <mobile|mobileold> <input.txt> [output.sst] [--encoding NAME]
```

Without an explicit operation, `.sst` inputs are decompiled and other extensions are compiled. Default
outputs are `out.txt` and `out.sst`. Source defaults to UTF-8; use `--encoding gbk` for leaked Chinese
sources. Successful operations return zero and print `Done.`; diagnostics go to standard error.

## Source language

The compiler accepts the original leaked-source forms:

```text
VarName
{
    (int) var_1;
    (bool) enabled;
}

ConstVarName
{
    (int) Answer = 42;
    (float) Half = 0.5;
}

init():(IsMapLoadOK())
{
    LoadMap(1001);
    enableTask("func_0");
}

func_0():(GetActTrigValue(1) == 1)
{
    serial
    {
        var_1 += 1;
        SetPlayerDir(0, 0, -1);
    }
    wait(FadeIn(0, 0, 0, 8));
}
```

`init` is the optional initializer. Other functions are zero-based tasks in declaration order; task
names are not serialized. `enableTask`, `disableTask`, `runTask`, and `intermitTask` accept either a
quoted task name or a numeric argument. Entry expressions after `:` become type-1 `wait` records.
`//` and `/* ... */` comments are ignored.

Global declarations use `VarName`; constant declarations use `ConstVarName` and literal initializers.
Variable references have explicit scopes:

- `var_N`: script global index `N-1`, scope 1;
- `local_N`: function local index `N-1`, scope 2;
- `scope0_N`: scope-0 index `N-1`.

User-declared global names and constant names are also accepted. `True`/`False` and lowercase variants
are Boolean literals.

### Commands and expressions

The structured keywords are `if`, `switch`, `case`, `while`, `wait`, `else`, `return();`, and `end();`.
Bodies use braces, including case bodies. Conditions support host calls, variable references, literals,
`!`, `==`, `!=`, `<`, `<=`, `>`, `>=`, `&&`, `||`, `+`, `-`, `*`, `/`, and `%`, with normal precedence
and parentheses. Statements support assignment and `+= -= *= /= %=`. Assigning a host call stores its
result directly, for example `local_1 = GetTime(0);`.

The opcode mapping is:

| IDs | Source operation |
|---|---|
| 7–14 | `if`, `switch`, `wait`, `return`, `else`, `case`, `while`, `end` |
| 16–21 | `== <= >= < > !=` |
| 22–24 | `&&`, `||`, `!` |
| 25 | assignment |
| 26–30 | `+= -= *= /= %=` |
| 31–35 | `+ - * / %` |
| 36–260 | Named generic/game commands from the selected protocol |
| Other IDs | `Command[ID](...)`; IDs 0–6 and 15 have no recovered VM dispatch |

Commands default to cadence 0. A `serial` block gives its direct commands cadence 1. Each structured
body starts again at cadence 0 and can contain its own `serial` blocks. Entry and expression-condition
commands use cadence 1.

### Local temporaries

```text
func_0():(GetTime(0) >= 16)
{
    locals(int, int);
    wait(IsDialogClose());
}
```

`locals(...)` preserves the exact local type array. Expressions allocate local results consecutively
from index zero in post-order, first in entry expressions and then in body order. Missing entries are
added as `int`. Explicit local declarations let decompiled expressions reproduce the original hidden
temporary slots. Records that reuse accumulators or otherwise do not follow this pattern remain fully
representable with `@record`.

### Literal encodings

Non-reference, non-string arguments contain a four-byte payload. Decimal integers default to `int`,
including literals passed to logical `byte`, `short`, and `bool` parameters. Decimal-point or exponent
numbers default to `float`. An integer passed to a `float` parameter is also encoded as `float`.
Fixed-point conversion multiplies by 65536 and truncates toward zero.

Use casts when the serialized type must differ from these defaults:

```text
var_1 = (byte)-1;
var_2 = (short)-2;
var_5 = (bool)2;
SetThingShin(1, 0.0, 1.0, (int)20);
```

Strings are narrow ASCII with a terminating zero and zero padding to an even byte size. Escapes include
`\\`, `\"`, `\n`, `\r`, `\t`, `\0`, `\xHH`, and `\uHHHH`. `@string(0x...)` supplies an exact even-sized
string payload, including embedded zeros. `@argument(type,0xXXXXXXXX)` supplies an exact four-byte
numeric payload for noncanonical byte/short records or other raw numeric values.

## Lossless low-level records

High-level syntax covers ordinary source and shipped scripts. `@record` preserves any command shape
accepted by the reader without imposing high-level assumptions:

```text
@record(id, cadence, resultType, resultSize, resultScope, resultIndex, arguments...);
@body
{
    // Nested commands
}
@conditions
{
    // Nested commands
}
```

The six metadata fields are mandatory. Use zero for result size/scope/index when no result is present.
Arguments are literals or references. `@body` and `@conditions` are optional and preserve their
respective recursive lists. `@entry { ... }` inside a function stores raw entry commands instead of
using header entry expressions. `@initializer(N);` preserves a nonstandard nonzero initializer flag.

A result type of 6 uses the scope/index fields and normally has size 4. Other result types have no
serialized reference fields; 36 is the usual unused marker. Raw records can also carry unusual command
cadences, result sizes, unknown opcodes, and argument payloads.

## Tests

From the repository root:

```sh
python3 Tools/test_simple_script_decompiler.py -v
```

The suite builds the C# test project and checks protocol completeness, every host command, every
implemented internal opcode, typed/raw values, malformed inputs, CLI compilation, GBK input, and exact
binary/text round-trips for every shipped current-protocol SST and every bundled legacy sample.
