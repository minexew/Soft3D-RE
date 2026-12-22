using System;
using System.Text;

namespace SimpleScriptDecompiler.Script.Mobile
{
    public struct ScriptReference
    {
        public ushort Scope;
        public ushort Index;

        public ScriptReference(ushort scope, ushort index)
        {
            Scope = scope;
            Index = index;
        }

        public override string ToString()
        {
            string prefix = Scope == 1 ? "var_" : Scope == 2 ? "local_" : "scope0_";
            return prefix + (Index + 1);
        }
    }

    public sealed class ScriptArgument
    {
        public ScriptValueType Type;
        public byte[] Data;

        public ScriptArgument(ScriptValueType type, byte[] data)
        {
            Type = type;
            Data = data;
        }

        public static ScriptArgument FromInt32(ScriptValueType type, int value)
        {
            return new ScriptArgument(type, BitConverter.GetBytes(value));
        }

        public static ScriptArgument FromReference(ScriptReference reference)
        {
            uint packed = reference.Index | (uint)reference.Scope << 16;
            return new ScriptArgument(ScriptValueType.Reference, BitConverter.GetBytes(packed));
        }

        public static ScriptArgument FromString(string value)
        {
            byte[] characters = Encoding.ASCII.GetBytes(value);
            int size = (characters.Length + 2) & ~1;
            byte[] data = new byte[size];
            Array.Copy(characters, data, characters.Length);
            return new ScriptArgument(ScriptValueType.String, data);
        }

        public int AsInt32()
        {
            return BitConverter.ToInt32(Data, 0);
        }

        public ScriptReference AsReference()
        {
            uint packed = BitConverter.ToUInt32(Data, 0);
            return new ScriptReference((ushort)(packed >> 16), (ushort)packed);
        }
    }

    public sealed class Command
    {
        public ushort id;
        public ushort type;
        public ushort argsCount;
        public ScriptArgument[] args = new ScriptArgument[0];
        public ushort resultType = 36;
        public ushort resultSize;
        public ScriptReference? result;
        public ushort bodyCount;
        public Command[] body = new Command[0];
        public ushort conditionCount;
        public Command[] conditions = new Command[0];
    }
}
