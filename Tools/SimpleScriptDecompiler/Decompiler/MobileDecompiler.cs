using SimpleScriptDecompiler.Script;
using SimpleScriptDecompiler.Script.Mobile;
using System;
using System.Collections.Generic;
using System.Globalization;
using System.IO;
using System.Linq;
using System.Text;

namespace SimpleScriptDecompiler.Decompiler
{
    public sealed class MobileDecompiler : IDecompilerInterface
    {
        private readonly MobileProtocol protocol;
        private StringBuilder writer;
        private int indentation;
        private int nextTemporary;
        private int functionCount;

        public MobileDecompiler()
            : this(MobileProtocol.LoadDefault("commands_mobile.txt"))
        {
        }

        public MobileDecompiler(MobileProtocol protocol)
        {
            this.protocol = protocol;
        }

        public void Decompile(IScriptInterface script, string name)
        {
            if (script == null)
                throw new ArgumentNullException("script");
            File.WriteAllText(name, DecompileToString((SimpleScript)script), new UTF8Encoding(false));
        }

        public string DecompileToString(SimpleScript script)
        {
            writer = new StringBuilder();
            indentation = 0;
            functionCount = script.functions.Length;
            WriteLine("// Decompiled by SimpleScriptDecompiler v" + Globals.VERSION);
            WriteLine();
            if (script.vars.Length != 0)
            {
                WriteLine("VarName");
                WriteLine("{");
                ++indentation;
                for (int i = 0; i < script.vars.Length; ++i)
                    WriteLine("(" + TypeName(script.vars[i]) + ") var_" + (i + 1) + ";");
                --indentation;
                WriteLine("}");
            }
            if (script.initializerPresent > 1)
                WriteLine("@initializer(" + script.initializerPresent + ");");
            if (script.constructorExist)
            {
                WriteLine();
                WriteFunction(script.constructorFunction, "init");
            }
            for (int i = 0; i < script.functions.Length; ++i)
            {
                WriteLine();
                WriteFunction(script.functions[i], "func_" + i);
            }
            return writer.ToString();
        }

        private void WriteFunction(Function function, string name)
        {
            nextTemporary = 0;
            int savedTemporary = nextTemporary;
            string[] entry;
            bool highLevelEntry = TryEntry(function.exCommands, out entry);
            if (!highLevelEntry)
                nextTemporary = savedTemporary;
            WriteLine(name + "():(" + string.Join(", ", entry) + ")");
            WriteLine("{");
            ++indentation;
            if (function.vars.Length != 0)
                WriteLine("locals(" + string.Join(", ", function.vars.Select(TypeName).ToArray()) + ");");
            if (!highLevelEntry && function.exCommands.Length != 0)
            {
                WriteLine("@entry");
                WriteLine("{");
                ++indentation;
                foreach (Command command in function.exCommands)
                    WriteRawCommand(command);
                --indentation;
                WriteLine("}");
            }
            WriteCommandList(function.commands);
            --indentation;
            WriteLine("}");
        }

        private bool TryEntry(Command[] commands, out string[] expressions)
        {
            expressions = new string[0];
            if (commands.Length == 0)
                return true;
            List<string> result = new List<string>();
            foreach (Command command in commands)
            {
                string expression;
                if (command.id != 9 || command.type != 1 || command.body.Length != 0 ||
                    command.resultType != 36 || !TryExpression(command, out expression))
                    return false;
                result.Add(expression);
            }
            expressions = result.ToArray();
            return true;
        }

        private void WriteCommandList(Command[] commands)
        {
            for (int index = 0; index < commands.Length;)
            {
                if (commands[index].type != 1)
                {
                    WriteCommand(commands[index]);
                    ++index;
                    continue;
                }
                int end = index + 1;
                while (end < commands.Length && commands[end].type == 1)
                    ++end;
                WriteLine("serial");
                WriteLine("{");
                ++indentation;
                for (; index < end; ++index)
                    WriteCommand(commands[index]);
                --indentation;
                WriteLine("}");
            }
        }

        private void WriteCommand(Command command)
        {
            if (!HasStandardResult(command) || command.type > 1)
            {
                WriteRawCommand(command);
                return;
            }
            switch (command.id)
            {
                case 7:
                    WriteConditional(command, "if", true);
                    return;
                case 8:
                    WriteConditional(command, "switch", true);
                    return;
                case 9:
                    WriteConditional(command, "wait", false);
                    return;
                case 10:
                    if (SimpleCommandShape(command, false))
                    {
                        WriteLine("return();");
                        return;
                    }
                    break;
                case 11:
                    if (SimpleCommandShape(command, true))
                    {
                        WriteLine("else");
                        WriteBody(command.body);
                        return;
                    }
                    break;
                case 12:
                    if (command.args.Length == 1 && command.resultType == 36 &&
                        command.conditions.Length == 0)
                    {
                        WriteLine("case " + FormatArgument(command.args[0], null) + ":");
                        WriteBody(command.body);
                        return;
                    }
                    break;
                case 13:
                    WriteConditional(command, "while", true);
                    return;
                case 14:
                    if (SimpleCommandShape(command, false))
                    {
                        WriteLine("end();");
                        return;
                    }
                    break;
                case 16:
                case 17:
                case 18:
                case 19:
                case 20:
                case 21:
                case 22:
                case 23:
                case 31:
                case 32:
                case 33:
                case 34:
                case 35:
                    if (ExpressionStatementShape(command, 2))
                    {
                        WriteLine(Reference(command.result.Value) + " = " +
                            FormatArgument(command.args[0], null) + " " + Operator(command.id) + " " +
                            FormatArgument(command.args[1], null) + ";");
                        return;
                    }
                    break;
                case 24:
                    if (ExpressionStatementShape(command, 1))
                    {
                        WriteLine(Reference(command.result.Value) + " = !" +
                            FormatArgument(command.args[0], null) + ";");
                        return;
                    }
                    break;
                case 25:
                    if (ExpressionStatementShape(command, 1))
                    {
                        WriteLine(Reference(command.result.Value) + " = " +
                            FormatArgument(command.args[0], null) + ";");
                        return;
                    }
                    break;
                case 26:
                case 27:
                case 28:
                case 29:
                case 30:
                    if (ExpressionStatementShape(command, 1))
                    {
                        WriteLine(Reference(command.result.Value) + " " +
                            Operator((ushort)(command.id + 5)) + "= " +
                            FormatArgument(command.args[0], null) + ";");
                        return;
                    }
                    break;
                default:
                    if (command.body.Length == 0 && command.conditions.Length == 0 &&
                        SignatureMatches(command))
                    {
                        string call = FormatCall(command);
                        if (command.result.HasValue)
                            call = Reference(command.result.Value) + " = " + call;
                        WriteLine(call + ";");
                        return;
                    }
                    break;
            }
            WriteRawCommand(command);
        }

        private bool SignatureMatches(Command command)
        {
            MobileCommandDefinition definition = protocol.GetCommand(command.id);
            return !protocol.ValidateArgumentCounts || definition == null ||
                definition.Arguments.Length == command.args.Length;
        }

        private bool HasStandardResult(Command command)
        {
            if (command.resultType == 36)
                return !command.result.HasValue;
            return command.resultType == 6 && command.result.HasValue && command.resultSize == 4;
        }

        private bool SimpleCommandShape(Command command, bool body)
        {
            return command.args.Length == 0 && command.resultType == 36 &&
                command.conditions.Length == 0 && (body || command.body.Length == 0);
        }

        private bool ExpressionStatementShape(Command command, int arguments)
        {
            return command.args.Length == arguments && command.result.HasValue &&
                command.body.Length == 0 && command.conditions.Length == 0;
        }

        private void WriteConditional(Command command, string name, bool body)
        {
            if (command.resultType != 36 || (!body && command.body.Length != 0))
            {
                WriteRawCommand(command);
                return;
            }
            int savedTemporary = nextTemporary;
            string expression;
            if (!TryExpression(command, out expression))
            {
                nextTemporary = savedTemporary;
                WriteRawCommand(command);
                return;
            }
            if (name == "wait")
            {
                WriteLine("wait(" + expression + ");");
                return;
            }
            WriteLine(name + "(" + expression + ")");
            WriteBody(command.body);
        }

        private void WriteBody(Command[] body)
        {
            WriteLine("{");
            ++indentation;
            WriteCommandList(body);
            --indentation;
            WriteLine("}");
        }

        private bool TryExpression(Command owner, out string expression)
        {
            expression = null;
            if (owner.args.Length != 1)
                return false;
            Dictionary<ScriptReference, string> values = new Dictionary<ScriptReference, string>();
            foreach (Command condition in owner.conditions)
            {
                if (condition.type != 1 || condition.body.Length != 0 ||
                    condition.conditions.Length != 0 || !condition.result.HasValue ||
                    condition.resultType != 6 || condition.resultSize != 4 ||
                    condition.result.Value.Scope != 2 || condition.result.Value.Index != nextTemporary)
                    return false;
                string value;
                if (condition.id >= 16 && condition.id <= 23 && condition.args.Length == 2)
                {
                    value = "(" + ConditionArgument(condition.args[0], values, null) + " " +
                        Operator(condition.id) + " " + ConditionArgument(condition.args[1], values, null) + ")";
                }
                else if (condition.id >= 31 && condition.id <= 35 && condition.args.Length == 2)
                {
                    value = "(" + ConditionArgument(condition.args[0], values, null) + " " +
                        Operator(condition.id) + " " + ConditionArgument(condition.args[1], values, null) + ")";
                }
                else if (condition.id == 24 && condition.args.Length == 1)
                {
                    value = "!" + ConditionArgument(condition.args[0], values, null);
                }
                else if ((condition.id < 7 || condition.id == 15 || condition.id >= 36) &&
                    SignatureMatches(condition))
                {
                    value = FormatCall(condition, values);
                }
                else
                {
                    return false;
                }
                values.Add(condition.result.Value, value);
                ++nextTemporary;
            }
            if (owner.conditions.Length != 0)
            {
                Command last = owner.conditions[owner.conditions.Length - 1];
                if (owner.args[0].Type != ScriptValueType.Reference ||
                    !owner.args[0].AsReference().Equals(last.result.Value))
                    return false;
            }
            if (owner.args[0].Type == ScriptValueType.Reference &&
                values.TryGetValue(owner.args[0].AsReference(), out expression))
                return true;
            if (owner.conditions.Length == 0)
            {
                expression = FormatArgument(owner.args[0], null);
                return true;
            }
            return false;
        }

        private string ConditionArgument(ScriptArgument argument,
            Dictionary<ScriptReference, string> values, ScriptValueType? expected)
        {
            string value;
            if (argument.Type == ScriptValueType.Reference &&
                values.TryGetValue(argument.AsReference(), out value))
                return value;
            return FormatArgument(argument, expected);
        }

        private string FormatCall(Command command)
        {
            return FormatCall(command, null);
        }

        private string FormatCall(Command command, Dictionary<ScriptReference, string> values)
        {
            MobileCommandDefinition definition = protocol.GetCommand(command.id);
            string name = definition == null ? "Command[" + command.id + "]" : definition.Name;
            string[] arguments = new string[command.args.Length];
            for (int i = 0; i < arguments.Length; ++i)
            {
                ScriptValueType? expected = definition != null &&
                    definition.Arguments.Length == command.args.Length && i < definition.Arguments.Length
                    ? (ScriptValueType?)definition.Arguments[i] : null;
                if (command.id >= 37 && command.id <= 40 && i == 0 &&
                    command.args[i].Type == ScriptValueType.Int)
                {
                    int task = command.args[i].AsInt32();
                    arguments[i] = task >= 0 && task < functionCount
                        ? "\"func_" + task + "\"" : task.ToString();
                }
                else if (values == null)
                {
                    arguments[i] = FormatArgument(command.args[i], expected);
                }
                else
                {
                    arguments[i] = ConditionArgument(command.args[i], values, expected);
                }
            }
            return name + "(" + string.Join(", ", arguments) + ")";
        }

        private string FormatArgument(ScriptArgument argument, ScriptValueType? expected)
        {
            switch (argument.Type)
            {
                case ScriptValueType.Byte:
                    sbyte byteValue = (sbyte)argument.Data[0];
                    return argument.AsInt32() != byteValue ? RawArgument(argument) :
                        "(byte)" + byteValue.ToString(CultureInfo.InvariantCulture);
                case ScriptValueType.Short:
                    short shortValue = BitConverter.ToInt16(argument.Data, 0);
                    return argument.AsInt32() != shortValue ? RawArgument(argument) :
                        "(short)" + shortValue.ToString(CultureInfo.InvariantCulture);
                case ScriptValueType.Int:
                    int integer = argument.AsInt32();
                    return (expected == ScriptValueType.Fixed ? "(int)" : "") +
                        integer.ToString(CultureInfo.InvariantCulture);
                case ScriptValueType.String:
                    string text;
                    if (TryString(argument.Data, out text))
                        return "\"" + Escape(text) + "\"";
                    return "@string(0x" + string.Concat(argument.Data.Select(value => value.ToString("x2"))) + ")";
                case ScriptValueType.Bool:
                    int boolean = argument.AsInt32();
                    if (boolean == 0) return "false";
                    if (boolean == 1) return "true";
                    return "(bool)" + boolean.ToString(CultureInfo.InvariantCulture);
                case ScriptValueType.Fixed:
                    decimal fixedValue = argument.AsInt32() / 65536m;
                    string number = fixedValue.ToString("0.################", CultureInfo.InvariantCulture);
                    return number.IndexOf('.') < 0 ? number + ".0" : number;
                case ScriptValueType.Reference:
                    return Reference(argument.AsReference());
                default:
                    throw new InvalidDataException("Unknown argument type " + argument.Type + ".");
            }
        }

        private static string RawArgument(ScriptArgument argument)
        {
            return "@argument(" + TypeName(argument.Type) + ",0x" +
                unchecked((uint)argument.AsInt32()).ToString("x8") + ")";
        }

        private static bool TryString(byte[] data, out string value)
        {
            value = null;
            int end = Array.IndexOf(data, (byte)0);
            if (end < 0 || data.Length != ((end + 2) & ~1))
                return false;
            for (int i = 0; i < end; ++i)
            {
                if (data[i] > 127)
                    return false;
            }
            for (int i = end; i < data.Length; ++i)
            {
                if (data[i] != 0)
                    return false;
            }
            value = Encoding.ASCII.GetString(data, 0, end);
            return true;
        }

        private static string Escape(string value)
        {
            StringBuilder result = new StringBuilder();
            foreach (char character in value)
            {
                switch (character)
                {
                    case '\\': result.Append("\\\\"); break;
                    case '"': result.Append("\\\""); break;
                    case '\r': result.Append("\\r"); break;
                    case '\n': result.Append("\\n"); break;
                    case '\t': result.Append("\\t"); break;
                    default:
                        if (character < 32 || character == 127)
                            result.Append("\\x").Append(((int)character).ToString("x2"));
                        else
                            result.Append(character);
                        break;
                }
            }
            return result.ToString();
        }

        private void WriteRawCommand(Command command)
        {
            ScriptReference result = command.result ?? new ScriptReference();
            List<string> fields = new List<string>
            {
                command.id.ToString(), command.type.ToString(), command.resultType.ToString(),
                command.resultSize.ToString(), result.Scope.ToString(), result.Index.ToString()
            };
            fields.AddRange(command.args.Select(argument => FormatArgument(argument, null)));
            WriteLine("@record(" + string.Join(", ", fields.ToArray()) + ");");
            WriteRawList("@body", command.body);
            WriteRawList("@conditions", command.conditions);
        }

        private void WriteRawList(string name, Command[] commands)
        {
            if (commands.Length == 0)
                return;
            WriteLine(name);
            WriteLine("{");
            ++indentation;
            foreach (Command command in commands)
                WriteRawCommand(command);
            --indentation;
            WriteLine("}");
        }

        private static string Reference(ScriptReference reference)
        {
            return reference.ToString();
        }

        private static string TypeName(ScriptValueType type)
        {
            switch (type)
            {
                case ScriptValueType.Byte: return "byte";
                case ScriptValueType.Short: return "short";
                case ScriptValueType.Int: return "int";
                case ScriptValueType.String: return "string";
                case ScriptValueType.Bool: return "bool";
                case ScriptValueType.Fixed: return "float";
                default: throw new InvalidDataException("Illegal variable type " + type + ".");
            }
        }

        private static string Operator(ushort id)
        {
            switch (id)
            {
                case 16: return "==";
                case 17: return "<=";
                case 18: return ">=";
                case 19: return "<";
                case 20: return ">";
                case 21: return "!=";
                case 22: return "&&";
                case 23: return "||";
                case 31: return "+";
                case 32: return "-";
                case 33: return "*";
                case 34: return "/";
                case 35: return "%";
                default: throw new ArgumentException("Illegal operator ID " + id + ".");
            }
        }

        private void WriteLine()
        {
            WriteLine("");
        }

        private void WriteLine(string value)
        {
            writer.Append(' ', indentation * 4).Append(value).Append(Environment.NewLine);
        }
    }
}
