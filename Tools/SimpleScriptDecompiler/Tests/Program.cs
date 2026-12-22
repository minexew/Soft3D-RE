using SimpleScriptDecompiler.Compiler;
using SimpleScriptDecompiler.Decompiler;
using SimpleScriptDecompiler.Script.Mobile;
using System;
using System.Collections.Generic;
using System.IO;
using System.Linq;
using System.Text;
using MobileScript = SimpleScriptDecompiler.Script.Mobile.SimpleScript;

namespace SimpleScriptDecompiler.Tests
{
    internal static class Program
    {
        private static int assertions;

        private static int Main(string[] args)
        {
            try
            {
                Dictionary<string, string> options = Options(args);
                MobileProtocol protocol = MobileProtocol.LoadFromFile(Required(options, "protocol"));
                MobileProtocol legacy = MobileProtocol.LoadFromFile(Required(options, "legacy-protocol"));
                legacy.ValidateArgumentCounts = false;
                TestProtocol(protocol, legacy);
                TestEveryHostCommand(protocol);
                TestInternalOpcodesAndValues(protocol);
                TestRawRecords(protocol);
                TestNamedTasksAndConstants(protocol);
                TestMalformedInputs(protocol);
                int current = TestArchive(Required(options, "archive"), protocol);
                int old = TestLegacyScripts(Required(options, "legacy-scripts"), legacy);
                Console.WriteLine("SimpleScriptDecompiler tests passed: " + assertions + " assertions; " +
                    current + " current and " + old + " legacy SST round-trips.");
                return 0;
            }
            catch (Exception error)
            {
                Console.Error.WriteLine(error);
                return 1;
            }
        }

        private static void TestProtocol(MobileProtocol protocol, MobileProtocol legacy)
        {
            MobileCommandDefinition[] commands = protocol.Definitions.ToArray();
            Equal(225, commands.Length, "protocol command count");
            for (int id = 36; id <= 260; ++id)
            {
                MobileCommandDefinition command = protocol.GetCommand((ushort)id);
                Check(command != null, "missing protocol ID " + id);
                Check(!string.IsNullOrEmpty(command.Name), "empty protocol name " + id);
                Check(command.Arguments.Length <= 32, "too many protocol arguments " + id);
            }
            Equal(0, protocol.GetCommand(70).Arguments.Length, "BindCameraToEnemy signature");
            Equal(ScriptValueType.Int, protocol.GetCommand(54).Arguments[0], "SetLoadMapParams first argument");
            Equal(18, protocol.GetCommand(155).Arguments.Length, "AddDoorTrigger signature");
            Equal(9, protocol.GetCommand(180).Arguments.Length, "AddEnemy signature");
            Equal(8, protocol.GetCommand(209).Arguments.Length, "waypoint signature");
            Equal(17, protocol.GetCommand(221).Arguments.Length, "AddThing signature");
            Equal(222, (int)protocol.GetCommand("SetThingDirection").Id, "semantic alias");
            Check(protocol.GetCommand(258).Result == null && protocol.GetCommand(260).Result == null,
                "terminal no-op signatures");
            Check(legacy.GetCommand(114) != null && legacy.GetCommand(114).Name == "TeleportPlayer",
                "legacy protocol remains available");
        }

        private static void TestEveryHostCommand(MobileProtocol protocol)
        {
            StringBuilder source = new StringBuilder("func_0():()\n{\n");
            foreach (MobileCommandDefinition command in protocol.Definitions)
            {
                string call = CallText(command);
                if (command.Result.HasValue)
                    source.Append("    local_1 = ");
                else
                    source.Append("    ");
                source.Append(call).Append(";\n");
            }
            source.Append("}\n");
            MobileCompiler compiler = new MobileCompiler(protocol);
            MobileScript script = compiler.Compile(source.ToString());
            Equal(225, script.functions[0].commands.Length, "generated host command count");
            for (int id = 36; id <= 260; ++id)
                Equal(id, script.functions[0].commands[id - 36].id, "generated host ID " + id);
            RoundTrip(script, protocol, false);
        }

        private static string CallText(MobileCommandDefinition command)
        {
            string[] arguments = command.Arguments.Select((type, index) =>
            {
                if (command.Id >= 37 && command.Id <= 40 && index == 0)
                    return "\"func_0\"";
                switch (type)
                {
                    case ScriptValueType.String: return "\"x\"";
                    case ScriptValueType.Bool: return "true";
                    case ScriptValueType.Fixed: return "1.5";
                    default: return "1";
                }
            }).ToArray();
            return command.Name + "(" + string.Join(", ", arguments) + ")";
        }

        private static void TestInternalOpcodesAndValues(MobileProtocol protocol)
        {
            const string source = @"
VarName
{
    (byte) var_1;
    (short) var_2;
    (int) var_3;
    (string) var_4;
    (bool) var_5;
    (float) var_6;
}
init():(getVar(0) == 1)
{
    serial
    {
        wait(IsMapLoadOK());
        var_1 = (byte)-1;
        var_2 = (short)-2;
        var_3 = 42;
        var_4 = ""A"";
        var_5 = (bool)2;
        var_6 = 1.25;
    }
    if(IsEventHappen(1) && !IsPlayerDead())
    {
        var_3 = 1;
    }
    else
    {
        var_3 = 2;
    }
    while(var_3 < 3)
    {
        var_3 += 1;
    }
    switch(var_3)
    {
        case 1:
        {
            var_3 = 4;
        }
        case 2:
        {
            end();
        }
    }
    serial
    {
        var_3 += 1;
        var_3 -= 1;
        var_3 *= 2;
        var_3 /= 2;
        var_3 %= 5;
        var_5 = var_3 == 2;
        var_5 = var_3 <= 2;
        var_5 = var_3 >= 2;
        var_5 = var_3 < 2;
        var_5 = var_3 > 2;
        var_5 = var_3 != 2;
        var_5 = var_3 && 1;
        var_5 = var_3 || 0;
        var_5 = !false;
        var_3 = 1 + 2;
        var_3 = 1 - 2;
        var_3 = 2 * 3;
        var_3 = 8 / 2;
        var_3 = 8 % 3;
        Log(@string(0x41004200));
        Command[0](1);
        local_1 = Command[15](2);
    }
    return();
}
func_0():()
{
    runTask(""func_0"");
}
";
            MobileScript script = new MobileCompiler(protocol).Compile(source);
            HashSet<ushort> ids = new HashSet<ushort>();
            if (script.constructorFunction != null)
            {
                CollectIds(script.constructorFunction.exCommands, ids);
                CollectIds(script.constructorFunction.commands, ids);
            }
            foreach (Function function in script.functions)
                CollectIds(function.commands, ids);
            for (ushort id = 7; id <= 35; ++id)
            {
                if (id == 15)
                    continue;
                Check(ids.Contains(id), "internal opcode was not generated: " + id);
            }
            Check(ids.Contains(0) && ids.Contains(15), "generic internal IDs");
            Equal(-1, FindCommand(script, 25).args[0].AsInt32(), "signed byte payload");
            RoundTrip(script, protocol, false);
        }

        private static void TestRawRecords(MobileProtocol protocol)
        {
            MobileScript script = new MobileScript();
            script.initializerPresent = 2;
            script.constructorFunction = new Function { vars = new[] { ScriptValueType.Int } };
            Command raw = new Command
            {
                id = 261,
                type = 2,
                args = new[]
                {
                    new ScriptArgument(ScriptValueType.String, new byte[] { 65, 0, 66, 0 }),
                    new ScriptArgument(ScriptValueType.String, new byte[] { 65, 0, 0, 0 }),
                    new ScriptArgument(ScriptValueType.Byte, new byte[] { 255, 0, 0, 0 }),
                    new ScriptArgument(ScriptValueType.Short, new byte[] { 255, 255, 0, 0 })
                },
                resultType = 6,
                resultSize = 8,
                result = new ScriptReference(2, 0)
            };
            raw.body = new[]
            {
                new Command { id = 0, type = 65535, resultType = 5 }
            };
            raw.conditions = new[]
            {
                new Command
                {
                    id = 15,
                    type = 1,
                    args = new[] { ScriptArgument.FromReference(new ScriptReference(2, 0)) }
                }
            };
            script.constructorFunction.commands = new[]
            {
                raw,
                new Command
                {
                    id = 56,
                    args = new[]
                    {
                        ScriptArgument.FromInt32(ScriptValueType.Int, 1),
                        ScriptArgument.FromInt32(ScriptValueType.Int, 2)
                    }
                }
            };
            string text = RoundTrip(script, protocol, false);
            Check(text.Contains("@initializer(2)") && text.Contains("@record") &&
                text.Contains("@body") && text.Contains("@conditions") && text.Contains("@string") &&
                text.Contains("@argument(byte") && text.Contains("@argument(short"),
                "raw record syntax");
        }

        private static void TestNamedTasksAndConstants(MobileProtocol protocol)
        {
            string source = "// comment\nConstVarName { (int) Answer = 42; (float) Half = 0.5; }\n" +
                "init():()\n{\n enableTask(\"任务\"); SetPlayerDir(266.4, 0, -1); }\n" +
                "任务():()\n{\n setVar(0, Answer); SetPlayerSpeed(Half); /* comment */ }\n";
            MobileScript script = new MobileCompiler(protocol).Compile(source);
            Equal(1, script.functions.Length, "named task count");
            Command setVar = script.functions[0].commands[0];
            Equal(42, setVar.args[1].AsInt32(), "integer constant");
            Equal(17458790, script.constructorFunction.commands[1].args[0].AsInt32(),
                "fixed-point truncation");
            RoundTrip(script, protocol, false);
        }

        private static void TestMalformedInputs(MobileProtocol protocol)
        {
            MobileCompiler compiler = new MobileCompiler(protocol);
            ExpectFailure(() => compiler.Compile("init():(){ UnknownCommand(); }"), "unknown command");
            ExpectFailure(() => compiler.Compile("init():(){ LoadMap(); }"), "wrong argument count");
            ExpectFailure(() => compiler.Compile("init():(){ /*"), "unterminated comment");
            ExpectFailure(() => compiler.Compile("init():(){ enableTask(\"missing\"); }"), "missing task");
            MobileScript script = compiler.Compile("init():(){ LoadMap(1); }");
            byte[] bytes = script.ToBytes();
            ExpectFailure(() => new MobileScript().LoadFromBytes(bytes.Concat(new byte[] { 0 }).ToArray()),
                "trailing data");
            byte[] badType = (byte[])bytes.Clone();
            badType[4] = 7;
            ExpectFailure(() => new MobileScript().LoadFromBytes(badType), "bad variable type");
        }

        private static int TestArchive(string path, MobileProtocol protocol)
        {
            List<byte[]> scripts = ReadArchiveScripts(path);
            Equal(217, scripts.Count, "current archive SST count");
            foreach (byte[] bytes in scripts)
            {
                MobileScript script = new MobileScript();
                script.LoadFromBytes(bytes);
                RoundTrip(script, protocol, true);
            }
            return scripts.Count;
        }

        private static int TestLegacyScripts(string path, MobileProtocol protocol)
        {
            string[] files = Directory.GetFiles(path, "*.sst");
            Equal(20, files.Length, "legacy SST count");
            foreach (string file in files)
            {
                MobileScript script = new MobileScript();
                script.LoadFromFile(file);
                RoundTrip(script, protocol, true);
            }
            return files.Length;
        }

        private static string RoundTrip(MobileScript script, MobileProtocol protocol, bool originalBytes)
        {
            byte[] expected = originalBytes ? null : script.ToBytes();
            MobileDecompiler decompiler = new MobileDecompiler(protocol);
            MobileCompiler compiler = new MobileCompiler(protocol);
            string text = decompiler.DecompileToString(script);
            MobileScript compiled = compiler.Compile(text);
            byte[] actual = compiled.ToBytes();
            if (expected != null)
                Bytes(expected, actual, "binary round-trip");
            else
                Bytes(script.ToBytes(), actual, "binary round-trip");
            string secondText = decompiler.DecompileToString(compiled);
            Equal(text, secondText, "text round-trip");
            MobileScript reloaded = new MobileScript();
            reloaded.LoadFromBytes(actual);
            Bytes(actual, reloaded.ToBytes(), "reader/writer round-trip");
            return text;
        }

        private static List<byte[]> ReadArchiveScripts(string path)
        {
            byte[] archive = File.ReadAllBytes(path);
            List<Tuple<string, int>> entries = new List<Tuple<string, int>>();
            using (BinaryReader reader = new BinaryReader(new MemoryStream(archive, false)))
            {
                int count = reader.ReadUInt16();
                for (int i = 0; i < count; ++i)
                {
                    reader.ReadByte();
                    List<byte> name = new List<byte>();
                    byte value;
                    while ((value = reader.ReadByte()) != 0)
                        name.Add(value);
                    reader.ReadBytes(62 - name.Count);
                    int offset = reader.ReadInt32();
                    entries.Add(Tuple.Create(Encoding.ASCII.GetString(name.ToArray()), offset));
                }
            }
            List<byte[]> result = new List<byte[]>();
            for (int i = 0; i < entries.Count; ++i)
            {
                if (!entries[i].Item1.EndsWith(".sst", StringComparison.OrdinalIgnoreCase))
                    continue;
                int start = entries[i].Item2;
                int end = i + 1 < entries.Count ? entries[i + 1].Item2 : archive.Length;
                byte[] bytes = new byte[end - start];
                Buffer.BlockCopy(archive, start, bytes, 0, bytes.Length);
                result.Add(bytes);
            }
            return result;
        }

        private static void CollectIds(Command[] commands, HashSet<ushort> ids)
        {
            foreach (Command command in commands)
            {
                ids.Add(command.id);
                CollectIds(command.body, ids);
                CollectIds(command.conditions, ids);
            }
        }

        private static Command FindCommand(MobileScript script, ushort id)
        {
            return FindCommand(script.constructorFunction.commands, id);
        }

        private static Command FindCommand(Command[] commands, ushort id)
        {
            foreach (Command command in commands)
            {
                if (command.id == id)
                    return command;
                Command found = FindCommand(command.body, id) ?? FindCommand(command.conditions, id);
                if (found != null)
                    return found;
            }
            return null;
        }

        private static void ExpectFailure(Action action, string name)
        {
            ++assertions;
            try
            {
                action();
            }
            catch (Exception)
            {
                return;
            }
            throw new Exception("Expected failure: " + name);
        }

        private static void Bytes(byte[] expected, byte[] actual, string name)
        {
            ++assertions;
            if (expected.Length != actual.Length)
                throw new Exception(name + ": length " + expected.Length + " != " + actual.Length);
            for (int i = 0; i < expected.Length; ++i)
            {
                if (expected[i] != actual[i])
                    throw new Exception(name + ": byte " + i + " is " + actual[i] +
                        ", expected " + expected[i]);
            }
        }

        private static void Check(bool condition, string name)
        {
            ++assertions;
            if (!condition)
                throw new Exception("Check failed: " + name);
        }

        private static void Equal<T>(T expected, T actual, string name)
        {
            ++assertions;
            if (!EqualityComparer<T>.Default.Equals(expected, actual))
                throw new Exception(name + ": got " + actual + ", expected " + expected);
        }

        private static Dictionary<string, string> Options(string[] args)
        {
            Dictionary<string, string> result = new Dictionary<string, string>();
            for (int i = 0; i < args.Length; i += 2)
            {
                if (i + 1 >= args.Length || !args[i].StartsWith("--"))
                    throw new ArgumentException("Expected --name value options.");
                result.Add(args[i].Substring(2), args[i + 1]);
            }
            return result;
        }

        private static string Required(Dictionary<string, string> options, string name)
        {
            string value;
            if (!options.TryGetValue(name, out value))
                throw new ArgumentException("Missing --" + name + " option.");
            return value;
        }
    }
}
