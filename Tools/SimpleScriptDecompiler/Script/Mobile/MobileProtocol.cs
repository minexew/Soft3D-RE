using System;
using System.Collections.Generic;
using System.IO;
using System.Linq;

namespace SimpleScriptDecompiler.Script.Mobile
{
    public enum ScriptValueType : short
    {
        Byte = 0,
        Short = 1,
        Int = 2,
        String = 3,
        Bool = 4,
        Fixed = 5,
        Reference = 6
    }

    public sealed class MobileCommandDefinition
    {
        public ushort Id { get; private set; }
        public string Name { get; private set; }
        public ScriptValueType[] Arguments { get; private set; }
        public ScriptValueType? Result { get; private set; }

        public MobileCommandDefinition(ushort id, string name, ScriptValueType[] arguments,
            ScriptValueType? result)
        {
            Id = id;
            Name = name;
            Arguments = arguments;
            Result = result;
        }
    }

    public sealed class MobileProtocol
    {
        private readonly Dictionary<ushort, MobileCommandDefinition> byId =
            new Dictionary<ushort, MobileCommandDefinition>();
        private readonly Dictionary<string, MobileCommandDefinition> byName =
            new Dictionary<string, MobileCommandDefinition>(StringComparer.OrdinalIgnoreCase);

        public IEnumerable<MobileCommandDefinition> Definitions
        {
            get { return byId.Values.OrderBy(command => command.Id); }
        }

        public bool ValidateArgumentCounts { get; set; } = true;

        public MobileCommandDefinition GetCommand(ushort id)
        {
            MobileCommandDefinition command;
            return byId.TryGetValue(id, out command) ? command : null;
        }

        public MobileCommandDefinition GetCommand(string name)
        {
            MobileCommandDefinition command;
            return byName.TryGetValue(name, out command) ? command : null;
        }

        public static ScriptValueType ParseType(string name)
        {
            switch (name.Trim().ToLowerInvariant())
            {
                case "byte": return ScriptValueType.Byte;
                case "short": return ScriptValueType.Short;
                case "int": return ScriptValueType.Int;
                case "string": return ScriptValueType.String;
                case "bool": return ScriptValueType.Bool;
                case "float":
                case "fixed": return ScriptValueType.Fixed;
                case "ref":
                case "reference": return ScriptValueType.Reference;
                default: throw new FormatException("Unknown Mobile script type '" + name + "'.");
            }
        }

        public static MobileProtocol LoadDefault(string fileName)
        {
            string[] candidates =
            {
                Path.Combine(Path.Combine(Directory.GetCurrentDirectory(), "names"), fileName),
                Path.Combine(Path.Combine(AppDomain.CurrentDomain.BaseDirectory, "names"), fileName)
            };
            foreach (string candidate in candidates)
            {
                if (File.Exists(candidate))
                    return LoadFromFile(candidate);
            }
            throw new FileNotFoundException("Mobile command protocol was not found.", fileName);
        }

        public static MobileProtocol LoadFromFile(string path)
        {
            MobileProtocol protocol = new MobileProtocol();
            int lineNumber = 0;
            foreach (string rawLine in File.ReadLines(path))
            {
                ++lineNumber;
                string line = rawLine.Trim();
                if (line.Length == 0 || line.StartsWith("#") || line.StartsWith("//"))
                    continue;
                try
                {
                    protocol.ParseLine(line);
                }
                catch (Exception error)
                {
                    throw new FormatException(path + "(" + lineNumber + "): " + error.Message, error);
                }
            }
            return protocol;
        }

        private void ParseLine(string line)
        {
            if (line.StartsWith("@alias:", StringComparison.OrdinalIgnoreCase))
            {
                string alias = line.Substring(7).Trim().TrimEnd(';');
                int equals = alias.IndexOf('=');
                if (equals <= 0)
                    throw new FormatException("Expected @alias:Name=ID.");
                string name = alias.Substring(0, equals).Trim();
                ushort id = ushort.Parse(alias.Substring(equals + 1).Trim());
                MobileCommandDefinition target = GetCommand(id);
                if (target == null)
                    throw new FormatException("Alias references unknown command " + id + ".");
                AddName(name, target);
                return;
            }

            int colon = line.IndexOf(':');
            if (colon <= 0)
                throw new FormatException("Expected ID:Name(arguments).");
            ushort commandId = ushort.Parse(line.Substring(0, colon).Trim());
            string signature = line.Substring(colon + 1).Trim().TrimEnd(';').Trim();
            string resultName = null;
            int arrow = signature.IndexOf("->", StringComparison.Ordinal);
            if (arrow >= 0)
            {
                resultName = signature.Substring(arrow + 2).Trim();
                signature = signature.Substring(0, arrow).Trim();
            }
            int open = signature.IndexOf('(');
            int close = signature.LastIndexOf(')');
            if (open <= 0 || close != signature.Length - 1)
                throw new FormatException("Expected Name(arguments).");
            string commandName = signature.Substring(0, open).Trim();
            string argumentsText = signature.Substring(open + 1, close - open - 1).Trim();
            ScriptValueType[] arguments = argumentsText.Length == 0 || argumentsText == "void"
                ? new ScriptValueType[0]
                : argumentsText.Split(',').Select(ParseType).ToArray();
            ScriptValueType? result = null;
            if (!string.IsNullOrEmpty(resultName) && resultName != "void")
                result = ParseType(resultName);
            MobileCommandDefinition command = new MobileCommandDefinition(
                commandId, commandName, arguments, result);
            byId.Add(commandId, command);
            AddName(commandName, command);
        }

        private void AddName(string name, MobileCommandDefinition command)
        {
            if (byName.ContainsKey(name))
                throw new FormatException("Duplicate command name or alias '" + name + "'.");
            byName.Add(name, command);
        }
    }
}
