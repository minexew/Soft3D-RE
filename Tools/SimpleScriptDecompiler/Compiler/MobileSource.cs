using SimpleScriptDecompiler.Script.Mobile;
using System.Collections.Generic;

namespace SimpleScriptDecompiler.Compiler
{
    internal enum SourceExpressionKind
    {
        Number,
        String,
        RawString,
        RawValue,
        Variable,
        Call,
        Unary,
        Binary,
        Cast
    }

    internal sealed class SourceExpression
    {
        public SourceExpressionKind Kind;
        public MobileToken Token;
        public string Text;
        public ScriptValueType ValueType;
        public SourceExpression Left;
        public SourceExpression Right;
        public List<SourceExpression> Arguments = new List<SourceExpression>();
    }

    internal sealed class SourceCommand
    {
        public string Kind;
        public MobileToken Token;
        public ushort Cadence;
        public string Operator;
        public SourceExpression Target;
        public SourceExpression Value;
        public List<SourceExpression> Arguments = new List<SourceExpression>();
        public List<SourceCommand> Body = new List<SourceCommand>();
        public List<SourceCommand> Conditions = new List<SourceCommand>();
        public ushort[] RecordFields;
    }

    internal sealed class SourceVariable
    {
        public string Name;
        public ScriptValueType Type;
    }

    internal sealed class SourceFunction
    {
        public string Name;
        public MobileToken Token;
        public List<SourceExpression> Entry = new List<SourceExpression>();
        public List<SourceCommand> RawEntry = new List<SourceCommand>();
        public List<ScriptValueType> Locals = new List<ScriptValueType>();
        public List<SourceCommand> Commands = new List<SourceCommand>();
    }

    internal sealed class SourceScript
    {
        public List<SourceVariable> Globals = new List<SourceVariable>();
        public Dictionary<string, SourceExpression> Constants = new Dictionary<string, SourceExpression>();
        public List<SourceFunction> Functions = new List<SourceFunction>();
        public ushort? InitializerFlag;
    }
}
