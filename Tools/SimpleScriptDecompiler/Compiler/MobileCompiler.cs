using SimpleScriptDecompiler.Script.Mobile;
using System;
using System.Collections.Generic;
using System.Globalization;
using System.IO;
using System.Linq;
using System.Text;

namespace SimpleScriptDecompiler.Compiler
{
    public sealed class MobileCompiler
    {
        private readonly MobileProtocol protocol;
        private readonly Dictionary<string, ScriptReference> globals =
            new Dictionary<string, ScriptReference>(StringComparer.Ordinal);
        private readonly Dictionary<string, int> tasks =
            new Dictionary<string, int>(StringComparer.Ordinal);
        private SourceScript source;
        private SimpleScript script;

        public MobileCompiler()
            : this(MobileProtocol.LoadDefault("commands_mobile.txt"))
        {
        }

        public MobileCompiler(MobileProtocol protocol)
        {
            this.protocol = protocol;
        }

        public SimpleScript CompileFile(string input, Encoding encoding)
        {
            return Compile(File.ReadAllText(input, encoding));
        }

        public void CompileFile(string input, string output, Encoding encoding)
        {
            CompileFile(input, encoding).SaveToFile(output);
        }

        public SimpleScript Compile(string text)
        {
            source = new MobileParser(text).Parse();
            script = new SimpleScript();
            globals.Clear();
            tasks.Clear();
            script.vars = source.Globals.Select(variable => variable.Type).ToArray();
            script.varsCount = (ushort)script.vars.Length;
            for (int i = 0; i < source.Globals.Count; ++i)
            {
                SourceVariable variable = source.Globals[i];
                if (globals.ContainsKey(variable.Name))
                    throw new FormatException("Duplicate global variable '" + variable.Name + "'.");
                globals.Add(variable.Name, new ScriptReference(1, (ushort)i));
            }

            SourceFunction initializer = null;
            List<SourceFunction> functions = new List<SourceFunction>();
            HashSet<string> names = new HashSet<string>(StringComparer.Ordinal);
            foreach (SourceFunction function in source.Functions)
            {
                if (!names.Add(function.Name))
                    throw Error(function.Token, "Duplicate function '" + function.Name + "'.");
                if (function.Name == "init")
                {
                    if (initializer != null)
                        throw Error(function.Token, "Duplicate initializer.");
                    initializer = function;
                }
                else
                {
                    tasks.Add(function.Name, functions.Count);
                    functions.Add(function);
                }
            }
            if (functions.Count > 256)
                throw new FormatException("Mobile SST supports at most 256 task functions.");
            script.initializerPresent = source.InitializerFlag ??
                (initializer == null ? (ushort)0 : (ushort)1);
            if (initializer != null && !script.constructorExist)
                throw new FormatException("An init function requires a nonzero @initializer flag.");
            if (initializer != null)
                script.constructorFunction = BuildFunction(initializer);
            else if (script.constructorExist)
                throw new FormatException("@initializer requires an init function.");
            script.functions = functions.Select(BuildFunction).ToArray();
            script.functionCount = (ushort)script.functions.Length;
            return script;
        }

        private Function BuildFunction(SourceFunction sourceFunction)
        {
            BuildContext context = new BuildContext(sourceFunction);
            Function function = new Function();
            List<Command> entry = new List<Command>();
            foreach (SourceExpression expression in sourceFunction.Entry)
            {
                CompiledExpression condition = CompileExpression(expression, context, null, false, null);
                entry.Add(MakeCommand(9, 1, condition.Value, condition.Commands.ToArray()));
            }
            entry.AddRange(BuildList(sourceFunction.RawEntry, context));
            function.exCommands = entry.ToArray();
            function.externalCommandCount = (ushort)entry.Count;
            function.commands = BuildList(sourceFunction.Commands, context).ToArray();
            function.commandCount = (ushort)function.commands.Length;
            function.vars = context.Locals.ToArray();
            function.varsCount = (ushort)function.vars.Length;
            return function;
        }

        private List<Command> BuildList(List<SourceCommand> sourceCommands, BuildContext context)
        {
            List<Command> commands = new List<Command>();
            foreach (SourceCommand command in sourceCommands)
                commands.AddRange(BuildCommand(command, context));
            return commands;
        }

        private List<Command> BuildCommand(SourceCommand sourceCommand, BuildContext context)
        {
            List<Command> result = new List<Command>();
            switch (sourceCommand.Kind)
            {
                case "expression":
                {
                    bool discard = sourceCommand.Value.Kind == SourceExpressionKind.Call;
                    CompiledExpression value = CompileExpression(sourceCommand.Value, context,
                        null, discard, null);
                    if (value.Commands.Count == 0)
                        throw Error(sourceCommand.Token, "An expression statement has no command to emit.");
                    SetCadence(value.Commands, sourceCommand.Cadence);
                    result.AddRange(value.Commands);
                    return result;
                }
                case "assign":
                {
                    ScriptReference target = ResolveReference(sourceCommand.Target, context);
                    if (sourceCommand.Operator == "=")
                    {
                        CompiledExpression value = CompileExpression(sourceCommand.Value, context,
                            target, false, null);
                        SetCadence(value.Commands, sourceCommand.Cadence);
                        result.AddRange(value.Commands);
                        return result;
                    }
                    CompiledExpression right = CompileExpression(sourceCommand.Value, context,
                        null, false, null);
                    result.AddRange(right.Commands);
                    ushort operation;
                    switch (sourceCommand.Operator)
                    {
                        case "+=": operation = 26; break;
                        case "-=": operation = 27; break;
                        case "*=": operation = 28; break;
                        case "/=": operation = 29; break;
                        case "%=": operation = 30; break;
                        default: throw Error(sourceCommand.Token, "Unknown assignment operator.");
                    }
                    Command command = MakeCommand(operation, sourceCommand.Cadence,
                        new[] { right.Value }, new Command[0]);
                    SetOutput(command, target);
                    result.Add(command);
                    return result;
                }
                case "if":
                case "switch":
                case "wait":
                case "while":
                {
                    CompiledExpression condition = CompileExpression(sourceCommand.Value, context,
                        null, false, null);
                    ushort id = sourceCommand.Kind == "if" ? (ushort)7 :
                        sourceCommand.Kind == "switch" ? (ushort)8 :
                        sourceCommand.Kind == "wait" ? (ushort)9 : (ushort)13;
                    Command command = MakeCommand(id, sourceCommand.Cadence,
                        condition.Value, condition.Commands.ToArray());
                    if (id != 9)
                        command.body = BuildList(sourceCommand.Body, context).ToArray();
                    command.bodyCount = (ushort)command.body.Length;
                    result.Add(command);
                    return result;
                }
                case "else":
                {
                    Command command = MakeCommand(11, sourceCommand.Cadence, (ScriptArgument)null, new Command[0]);
                    command.body = BuildList(sourceCommand.Body, context).ToArray();
                    command.bodyCount = (ushort)command.body.Length;
                    result.Add(command);
                    return result;
                }
                case "case":
                {
                    CompiledExpression value = CompileExpression(sourceCommand.Value, context,
                        null, false, null);
                    if (value.Commands.Count != 0)
                        throw Error(sourceCommand.Token, "A case label must be a literal or variable reference.");
                    Command command = MakeCommand(12, sourceCommand.Cadence, value.Value, new Command[0]);
                    command.body = BuildList(sourceCommand.Body, context).ToArray();
                    command.bodyCount = (ushort)command.body.Length;
                    result.Add(command);
                    return result;
                }
                case "return":
                    result.Add(MakeCommand(10, sourceCommand.Cadence, (ScriptArgument)null, new Command[0]));
                    return result;
                case "end":
                    result.Add(MakeCommand(14, sourceCommand.Cadence, (ScriptArgument)null, new Command[0]));
                    return result;
                case "record":
                    result.Add(BuildRecord(sourceCommand, context));
                    return result;
                default:
                    throw Error(sourceCommand.Token, "Unknown source command '" + sourceCommand.Kind + "'.");
            }
        }

        private Command BuildRecord(SourceCommand sourceCommand, BuildContext context)
        {
            ushort[] fields = sourceCommand.RecordFields;
            List<ScriptArgument> arguments = new List<ScriptArgument>();
            foreach (SourceExpression expression in sourceCommand.Arguments)
            {
                CompiledExpression argument = CompileExpression(expression, context, null, false, null);
                if (argument.Commands.Count != 0)
                    throw Error(expression.Token, "@record arguments must be literals or references.");
                arguments.Add(argument.Value);
            }
            Command command = MakeCommand(fields[0], fields[1], arguments.ToArray(), new Command[0]);
            command.resultType = fields[2];
            command.resultSize = fields[3];
            if (command.resultType == 6)
            {
                if (fields[4] > 2)
                    throw Error(sourceCommand.Token, "Invalid result reference scope.");
                command.result = new ScriptReference(fields[4], fields[5]);
            }
            command.body = BuildList(sourceCommand.Body, context).ToArray();
            command.bodyCount = (ushort)command.body.Length;
            command.conditions = BuildList(sourceCommand.Conditions, context).ToArray();
            command.conditionCount = (ushort)command.conditions.Length;
            return command;
        }

        private CompiledExpression CompileExpression(SourceExpression expression, BuildContext context,
            ScriptReference? desiredOutput, bool discard, ScriptValueType? expectedLiteral)
        {
            if (expression.Kind == SourceExpressionKind.Call)
                return CompileCall(expression, context, desiredOutput, discard);
            if (expression.Kind == SourceExpressionKind.Binary)
            {
                CompiledExpression left = CompileExpression(expression.Left, context, null, false, null);
                CompiledExpression right = CompileExpression(expression.Right, context, null, false, null);
                List<Command> commands = new List<Command>();
                commands.AddRange(left.Commands);
                commands.AddRange(right.Commands);
                ScriptReference output = desiredOutput ?? AllocateTemporary(context);
                Command command = MakeCommand(BinaryOpcode(expression.Text), 1,
                    new[] { left.Value, right.Value }, new Command[0]);
                SetOutput(command, output);
                commands.Add(command);
                return new CompiledExpression(Reference(output), commands);
            }
            if (expression.Kind == SourceExpressionKind.Unary && expression.Text == "!")
            {
                CompiledExpression operand = CompileExpression(expression.Left, context, null, false, null);
                ScriptReference output = desiredOutput ?? AllocateTemporary(context);
                Command command = MakeCommand(24, 1, new[] { operand.Value }, new Command[0]);
                SetOutput(command, output);
                operand.Commands.Add(command);
                return new CompiledExpression(Reference(output), operand.Commands);
            }

            ScriptArgument literal = CompileLiteral(expression, context, expectedLiteral);
            if (!desiredOutput.HasValue)
            {
                if (discard)
                    return new CompiledExpression(null, new List<Command>());
                return new CompiledExpression(literal, new List<Command>());
            }
            Command assignment = MakeCommand(25, 1, new[] { literal }, new Command[0]);
            SetOutput(assignment, desiredOutput.Value);
            return new CompiledExpression(Reference(desiredOutput.Value),
                new List<Command> { assignment });
        }

        private CompiledExpression CompileCall(SourceExpression expression, BuildContext context,
            ScriptReference? desiredOutput, bool discard)
        {
            ushort id;
            MobileCommandDefinition definition;
            if (expression.Text.StartsWith("Command[", StringComparison.Ordinal))
            {
                id = ParseCommandId(expression.Token, expression.Text);
                definition = protocol.GetCommand(id);
            }
            else
            {
                definition = protocol.GetCommand(expression.Text);
                if (definition == null)
                    throw Error(expression.Token, "Unknown Mobile command '" + expression.Text + "'.");
                id = definition.Id;
            }
            if (protocol.ValidateArgumentCounts && definition != null &&
                definition.Arguments.Length != expression.Arguments.Count)
            {
                throw Error(expression.Token, definition.Name + " expects " +
                    definition.Arguments.Length + " arguments, got " + expression.Arguments.Count + ".");
            }
            if (expression.Arguments.Count > 32)
                throw Error(expression.Token, "Mobile commands support at most 32 arguments.");
            List<Command> commands = new List<Command>();
            ScriptArgument[] arguments = new ScriptArgument[expression.Arguments.Count];
            for (int i = 0; i < arguments.Length; ++i)
            {
                SourceExpression argumentExpression = expression.Arguments[i];
                if (id >= 37 && id <= 40 && i == 0 &&
                    argumentExpression.Kind == SourceExpressionKind.String)
                {
                    int task;
                    if (!tasks.TryGetValue(argumentExpression.Text, out task))
                        throw Error(argumentExpression.Token, "Unknown task '" + argumentExpression.Text + "'.");
                    arguments[i] = ScriptArgument.FromInt32(ScriptValueType.Int, task);
                    continue;
                }
                ScriptValueType? expected = definition != null &&
                    definition.Arguments.Length == expression.Arguments.Count && i < definition.Arguments.Length
                    ? (ScriptValueType?)definition.Arguments[i] : null;
                CompiledExpression argument = CompileExpression(argumentExpression, context,
                    null, false, expected);
                commands.AddRange(argument.Commands);
                arguments[i] = argument.Value;
            }
            Command command = MakeCommand(id, 1, arguments, new Command[0]);
            ScriptReference? output = desiredOutput;
            if (!discard && !output.HasValue)
                output = AllocateTemporary(context);
            if (output.HasValue)
                SetOutput(command, output.Value);
            commands.Add(command);
            return new CompiledExpression(output.HasValue ? Reference(output.Value) : null, commands);
        }

        private ScriptArgument CompileLiteral(SourceExpression expression, BuildContext context,
            ScriptValueType? expected)
        {
            if (expression.Kind == SourceExpressionKind.Cast)
            {
                ScriptValueType castType = MobileProtocol.ParseType(expression.Text);
                if (expression.Left.Kind == SourceExpressionKind.Number ||
                    expression.Left.Kind == SourceExpressionKind.Unary &&
                    (expression.Left.Text == "-" || expression.Left.Text == "+"))
                    return CompileNumber(expression.Left, castType, true);
                return CompileLiteral(expression.Left, context, castType);
            }
            if (expression.Kind == SourceExpressionKind.Number ||
                expression.Kind == SourceExpressionKind.Unary &&
                (expression.Text == "-" || expression.Text == "+"))
                return CompileNumber(expression, expected, false);
            if (expression.Kind == SourceExpressionKind.String)
            {
                foreach (char character in expression.Text)
                {
                    if (character > 127)
                        throw Error(expression.Token, "Mobile strings are narrow ASCII; use @string for raw bytes.");
                }
                return ScriptArgument.FromString(expression.Text);
            }
            if (expression.Kind == SourceExpressionKind.RawString)
                return RawString(expression);
            if (expression.Kind == SourceExpressionKind.RawValue)
            {
                if (expression.ValueType == ScriptValueType.String ||
                    expression.ValueType == ScriptValueType.Reference)
                    throw Error(expression.Token, "@argument supports numeric value types only.");
                return new ScriptArgument(expression.ValueType,
                    BitConverter.GetBytes(ParseInt32(expression.Text, false)));
            }
            if (expression.Kind == SourceExpressionKind.Variable)
            {
                if (expression.Text == "true" || expression.Text == "True" || expression.Text == "false" ||
                    expression.Text == "False" || expression.Text == "TRUE" || expression.Text == "FALSE")
                    return ScriptArgument.FromInt32(ScriptValueType.Bool,
                        expression.Text.Equals("true", StringComparison.OrdinalIgnoreCase) ? 1 : 0);
                SourceExpression constant;
                if (source.Constants.TryGetValue(expression.Text, out constant))
                    return CompileLiteral(constant, context, expected);
                return Reference(ResolveReference(expression, context));
            }
            throw Error(expression.Token, "Expected a literal or variable reference.");
        }

        private ScriptArgument CompileNumber(SourceExpression expression, ScriptValueType? expected,
            bool explicitType)
        {
            bool negate = false;
            SourceExpression current = expression;
            while (current.Kind == SourceExpressionKind.Unary &&
                (current.Text == "-" || current.Text == "+"))
            {
                if (current.Text == "-")
                    negate = !negate;
                current = current.Left;
            }
            if (current.Kind == SourceExpressionKind.Cast)
            {
                expected = MobileProtocol.ParseType(current.Text);
                explicitType = true;
                current = current.Left;
                while (current.Kind == SourceExpressionKind.Unary)
                {
                    if (current.Text == "-")
                        negate = !negate;
                    else if (current.Text != "+")
                        throw Error(current.Token, "Expected a numeric literal.");
                    current = current.Left;
                }
            }
            if (current.Kind == SourceExpressionKind.Variable &&
                source.Constants.ContainsKey(current.Text))
            {
                if (negate)
                {
                    SourceExpression wrapped = new SourceExpression
                    {
                        Kind = SourceExpressionKind.Unary,
                        Token = current.Token,
                        Text = "-",
                        Left = source.Constants[current.Text]
                    };
                    return CompileNumber(wrapped, expected, explicitType);
                }
                return CompileNumber(source.Constants[current.Text], expected, explicitType);
            }
            if (current.Kind != SourceExpressionKind.Number)
                throw Error(current.Token, "Unary minus requires a numeric literal.");
            string text = current.Text;
            bool hexadecimal = text.StartsWith("0x", StringComparison.OrdinalIgnoreCase);
            bool floating = !hexadecimal && (text.IndexOf('.') >= 0 || text.IndexOf('e') >= 0 ||
                text.IndexOf('E') >= 0);
            ScriptValueType type = expected ?? (floating ? ScriptValueType.Fixed : ScriptValueType.Int);
            if (!explicitType && type != ScriptValueType.Fixed)
                type = floating ? ScriptValueType.Fixed : ScriptValueType.Int;
            if (type == ScriptValueType.Fixed)
            {
                if (hexadecimal)
                {
                    int raw = ParseInt32(text, negate);
                    return ScriptArgument.FromInt32(ScriptValueType.Fixed, raw);
                }
                double number = double.Parse(text, NumberStyles.Float, CultureInfo.InvariantCulture);
                if (negate)
                    number = -number;
                double scaled = number * 65536.0;
                if (double.IsNaN(scaled) || scaled > int.MaxValue || scaled < int.MinValue)
                    throw Error(current.Token, "Fixed-point literal is outside the signed 16.16 range.");
                return ScriptArgument.FromInt32(ScriptValueType.Fixed, (int)scaled);
            }
            int value = ParseInt32(text, negate);
            switch (type)
            {
                case ScriptValueType.Byte:
                    if (value < -128 || value > 255)
                        throw Error(current.Token, "Byte literal is outside -128..255.");
                    return ScriptArgument.FromInt32(ScriptValueType.Byte, value);
                case ScriptValueType.Short:
                    if (value < short.MinValue || value > short.MaxValue)
                        throw Error(current.Token, "Short literal is outside the signed 16-bit range.");
                    return ScriptArgument.FromInt32(ScriptValueType.Short, value);
                case ScriptValueType.Int:
                case ScriptValueType.Bool:
                    return ScriptArgument.FromInt32(type, value);
                default:
                    throw Error(current.Token, "A numeric literal cannot have type " + type + ".");
            }
        }

        private int ParseInt32(string text, bool negate)
        {
            if (text.StartsWith("0x", StringComparison.OrdinalIgnoreCase))
            {
                uint value = uint.Parse(text.Substring(2), NumberStyles.HexNumber);
                int signed = unchecked((int)value);
                return negate ? unchecked(-signed) : signed;
            }
            long value64 = long.Parse(text, NumberStyles.Integer, CultureInfo.InvariantCulture);
            if (negate)
                value64 = -value64;
            if (value64 < int.MinValue || value64 > int.MaxValue)
                throw new FormatException("Integer literal is outside the signed 32-bit range: " + text + ".");
            return (int)value64;
        }

        private ScriptArgument RawString(SourceExpression expression)
        {
            string text = expression.Text;
            if (!text.StartsWith("0x", StringComparison.OrdinalIgnoreCase))
                throw Error(expression.Token, "@string requires a 0x-prefixed byte sequence.");
            text = text.Substring(2);
            if ((text.Length & 1) != 0)
                throw Error(expression.Token, "@string requires complete hexadecimal bytes.");
            byte[] data = new byte[text.Length / 2];
            for (int i = 0; i < data.Length; ++i)
                data[i] = byte.Parse(text.Substring(i * 2, 2), NumberStyles.HexNumber);
            if ((data.Length & 1) != 0)
                throw Error(expression.Token, "Mobile string payloads must have an even size.");
            return new ScriptArgument(ScriptValueType.String, data);
        }

        private ScriptReference ResolveReference(SourceExpression expression, BuildContext context)
        {
            string name = expression.Text;
            ScriptReference global;
            if (globals.TryGetValue(name, out global))
                return global;
            ushort index;
            if (TryIndexedName(name, "local_", out index))
            {
                while (context.Locals.Count <= index)
                    context.Locals.Add(ScriptValueType.Int);
                return new ScriptReference(2, index);
            }
            if (TryIndexedName(name, "scope0_", out index))
                return new ScriptReference(0, index);
            if (TryIndexedName(name, "var_", out index) && index < script.vars.Length)
                return new ScriptReference(1, index);
            throw Error(expression.Token, "Unknown variable '" + name + "'.");
        }

        private static bool TryIndexedName(string name, string prefix, out ushort index)
        {
            index = 0;
            if (!name.StartsWith(prefix, StringComparison.Ordinal))
                return false;
            uint value;
            if (!uint.TryParse(name.Substring(prefix.Length), out value) || value == 0 || value > 65536)
                return false;
            index = (ushort)(value - 1);
            return true;
        }

        private static ScriptReference AllocateTemporary(BuildContext context)
        {
            int index = context.NextTemporary++;
            if (index > ushort.MaxValue)
                throw new FormatException("Too many function-local temporary values.");
            while (context.Locals.Count <= index)
                context.Locals.Add(ScriptValueType.Int);
            return new ScriptReference(2, (ushort)index);
        }

        private static ushort ParseCommandId(MobileToken token, string name)
        {
            string text = name.Substring(8, name.Length - 9);
            try
            {
                return text.StartsWith("0x", StringComparison.OrdinalIgnoreCase)
                    ? ushort.Parse(text.Substring(2), NumberStyles.HexNumber)
                    : ushort.Parse(text, CultureInfo.InvariantCulture);
            }
            catch (Exception error)
            {
                throw Error(token, "Invalid generic command ID: " + error.Message);
            }
        }

        private static ushort BinaryOpcode(string operation)
        {
            switch (operation)
            {
                case "==": return 16;
                case "<=": return 17;
                case ">=": return 18;
                case "<": return 19;
                case ">": return 20;
                case "!=": return 21;
                case "&&": return 22;
                case "||": return 23;
                case "+": return 31;
                case "-": return 32;
                case "*": return 33;
                case "/": return 34;
                case "%": return 35;
                default: throw new FormatException("Unknown binary operator '" + operation + "'.");
            }
        }

        private static Command MakeCommand(ushort id, ushort type, ScriptArgument argument,
            Command[] conditions)
        {
            return MakeCommand(id, type, argument == null ? new ScriptArgument[0] :
                new[] { argument }, conditions);
        }

        private static Command MakeCommand(ushort id, ushort type, ScriptArgument[] arguments,
            Command[] conditions)
        {
            Command command = new Command
            {
                id = id,
                type = type,
                args = arguments ?? new ScriptArgument[0],
                conditions = conditions ?? new Command[0]
            };
            command.argsCount = (ushort)command.args.Length;
            command.conditionCount = (ushort)command.conditions.Length;
            return command;
        }

        private static void SetOutput(Command command, ScriptReference output)
        {
            command.resultType = 6;
            command.resultSize = 4;
            command.result = output;
        }

        private static ScriptArgument Reference(ScriptReference reference)
        {
            return ScriptArgument.FromReference(reference);
        }

        private static void SetCadence(List<Command> commands, ushort cadence)
        {
            commands[commands.Count - 1].type = cadence;
        }

        private static FormatException Error(MobileToken token, string message)
        {
            return new FormatException(message + " Line " + token.Line + ", column " + token.Column + ".");
        }

        private sealed class BuildContext
        {
            public readonly List<ScriptValueType> Locals;
            public int NextTemporary;

            public BuildContext(SourceFunction function)
            {
                Locals = new List<ScriptValueType>(function.Locals);
            }
        }

        private sealed class CompiledExpression
        {
            public readonly ScriptArgument Value;
            public readonly List<Command> Commands;

            public CompiledExpression(ScriptArgument value, List<Command> commands)
            {
                Value = value;
                Commands = commands;
            }
        }
    }
}
