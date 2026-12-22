using System;
using System.IO;

namespace SimpleScriptDecompiler.Script.Mobile
{
    public sealed class SimpleScript : IScriptInterface
    {
        public ushort varsCount;
        public ScriptValueType[] vars = new ScriptValueType[0];
        public ushort initializerPresent;
        public Function constructorFunction;
        public ushort functionCount;
        public Function[] functions = new Function[0];

        public bool constructorExist
        {
            get { return initializerPresent != 0; }
            set { initializerPresent = value ? (ushort)1 : (ushort)0; }
        }

        private BinaryReader reader;
        private int commandTotal;
        private int variableTotal;

        public void LoadFromFile(string path)
        {
            LoadFromBytes(File.ReadAllBytes(path));
        }

        public void LoadFromBytes(byte[] bytes)
        {
            commandTotal = 0;
            variableTotal = 0;
            using (reader = new BinaryReader(new MemoryStream(bytes, false)))
            {
                varsCount = reader.ReadUInt16();
                vars = new ScriptValueType[varsCount];
                for (int i = 0; i < vars.Length; ++i)
                    vars[i] = ReadVariableType();
                variableTotal += vars.Length;
                if (variableTotal > 3000)
                    throw new InvalidDataException("Too many Mobile script values.");
                initializerPresent = reader.ReadUInt16();
                constructorFunction = constructorExist ? ReadFunction() : null;
                functionCount = reader.ReadUInt16();
                if (functionCount > 256)
                    throw new InvalidDataException("Too many Mobile script functions: " + functionCount);
                functions = new Function[functionCount];
                for (int i = 0; i < functions.Length; ++i)
                    functions[i] = ReadFunction();
                if (reader.BaseStream.Position != reader.BaseStream.Length)
                    throw new InvalidDataException("Trailing data after simple script.");
            }
            reader = null;
        }

        public void SaveToFile(string path)
        {
            File.WriteAllBytes(path, ToBytes());
        }

        public byte[] ToBytes()
        {
            using (MemoryStream stream = new MemoryStream())
            using (BinaryWriter writer = new BinaryWriter(stream))
            {
                WriteTypes(writer, vars);
                writer.Write(initializerPresent);
                if (constructorExist)
                {
                    if (constructorFunction == null)
                        throw new InvalidDataException("The initializer flag is set without an initializer.");
                    WriteFunction(writer, constructorFunction);
                }
                WriteCount(writer, functions.Length, "function");
                foreach (Function function in functions)
                    WriteFunction(writer, function);
                writer.Flush();
                return stream.ToArray();
            }
        }

        private ScriptValueType ReadVariableType()
        {
            ushort value = reader.ReadUInt16();
            if (value > (ushort)ScriptValueType.Fixed)
                throw new InvalidDataException("Illegal variable type: " + value);
            return (ScriptValueType)value;
        }

        private Function ReadFunction()
        {
            Function function = new Function();
            function.varsCount = reader.ReadUInt16();
            function.vars = new ScriptValueType[function.varsCount];
            for (int i = 0; i < function.vars.Length; ++i)
                function.vars[i] = ReadVariableType();
            variableTotal += function.vars.Length;
            if (variableTotal > 3000)
                throw new InvalidDataException("Too many Mobile script values.");
            function.exCommands = ReadCommandList();
            function.externalCommandCount = (ushort)function.exCommands.Length;
            function.commands = ReadCommandList();
            function.commandCount = (ushort)function.commands.Length;
            return function;
        }

        private Command[] ReadCommandList()
        {
            ushort count = reader.ReadUInt16();
            Command[] commands = new Command[count];
            for (int i = 0; i < count; ++i)
                commands[i] = ReadCommand();
            return commands;
        }

        private Command ReadCommand()
        {
            if (++commandTotal > 1600)
                throw new InvalidDataException("Too many Mobile script commands.");
            Command command = new Command();
            command.id = reader.ReadUInt16();
            command.type = reader.ReadUInt16();
            command.argsCount = reader.ReadUInt16();
            if (command.argsCount > 32)
                throw new InvalidDataException("Illegal command argument count: " + command.argsCount);
            command.args = new ScriptArgument[command.argsCount];
            for (int i = 0; i < command.args.Length; ++i)
                command.args[i] = ReadCommandArg();
            command.resultType = reader.ReadUInt16();
            if (command.resultType == (ushort)ScriptValueType.Reference)
            {
                command.resultSize = reader.ReadUInt16();
                ushort index = reader.ReadUInt16();
                ushort scope = reader.ReadUInt16();
                if (scope > 2)
                    throw new InvalidDataException("Illegal result reference scope: " + scope);
                command.result = new ScriptReference(scope, index);
            }
            command.body = ReadCommandList();
            command.bodyCount = (ushort)command.body.Length;
            command.conditions = ReadCommandList();
            command.conditionCount = (ushort)command.conditions.Length;
            return command;
        }

        private ScriptArgument ReadCommandArg()
        {
            short rawType = reader.ReadInt16();
            short size = reader.ReadInt16();
            if (rawType < 0 || rawType > (short)ScriptValueType.Reference || size < 0)
                throw new InvalidDataException("Illegal command argument header.");
            ScriptValueType type = (ScriptValueType)rawType;
            if (type != ScriptValueType.String && size != sizeof(int))
                throw new InvalidDataException("Illegal non-string argument size: " + size);
            if (type == ScriptValueType.String && (size & 1) != 0)
                throw new InvalidDataException("Mobile string sizes must be even.");
            byte[] data = reader.ReadBytes(size);
            if (data.Length != size)
                throw new EndOfStreamException();
            if (type == ScriptValueType.Reference)
            {
                ScriptArgument argument = new ScriptArgument(type, data);
                if (argument.AsReference().Scope > 2)
                    throw new InvalidDataException("Illegal argument reference scope.");
                return argument;
            }
            return new ScriptArgument(type, data);
        }

        private static void WriteFunction(BinaryWriter writer, Function function)
        {
            WriteTypes(writer, function.vars);
            WriteCommandList(writer, function.exCommands);
            WriteCommandList(writer, function.commands);
        }

        private static void WriteTypes(BinaryWriter writer, ScriptValueType[] types)
        {
            WriteCount(writer, types.Length, "variable");
            foreach (ScriptValueType type in types)
            {
                if (type < ScriptValueType.Byte || type > ScriptValueType.Fixed)
                    throw new InvalidDataException("Illegal variable type: " + type);
                writer.Write((ushort)type);
            }
        }

        private static void WriteCommandList(BinaryWriter writer, Command[] commands)
        {
            WriteCount(writer, commands.Length, "command");
            foreach (Command command in commands)
                WriteCommand(writer, command);
        }

        private static void WriteCommand(BinaryWriter writer, Command command)
        {
            writer.Write(command.id);
            writer.Write(command.type);
            WriteCount(writer, command.args.Length, "argument");
            if (command.args.Length > 32)
                throw new InvalidDataException("Illegal command argument count: " + command.args.Length);
            foreach (ScriptArgument argument in command.args)
            {
                if (argument.Data == null || argument.Data.Length > short.MaxValue)
                    throw new InvalidDataException("Illegal argument payload.");
                if (argument.Type != ScriptValueType.String && argument.Data.Length != sizeof(int))
                    throw new InvalidDataException("Non-string arguments must contain four bytes.");
                if (argument.Type == ScriptValueType.String && (argument.Data.Length & 1) != 0)
                    throw new InvalidDataException("Mobile string sizes must be even.");
                writer.Write((short)argument.Type);
                writer.Write((short)argument.Data.Length);
                writer.Write(argument.Data);
            }
            writer.Write(command.resultType);
            if (command.resultType == (ushort)ScriptValueType.Reference)
            {
                if (!command.result.HasValue)
                    throw new InvalidDataException("A type-6 result requires a reference.");
                writer.Write(command.resultSize);
                writer.Write(command.result.Value.Index);
                writer.Write(command.result.Value.Scope);
            }
            WriteCommandList(writer, command.body);
            WriteCommandList(writer, command.conditions);
        }

        private static void WriteCount(BinaryWriter writer, int count, string kind)
        {
            if (count < 0 || count > ushort.MaxValue)
                throw new InvalidDataException("Too many " + kind + " records: " + count);
            writer.Write((ushort)count);
        }
    }
}
