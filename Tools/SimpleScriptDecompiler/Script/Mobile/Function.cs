namespace SimpleScriptDecompiler.Script.Mobile
{
    public sealed class Function
    {
        public ushort varsCount;
        public ScriptValueType[] vars = new ScriptValueType[0];
        public ushort externalCommandCount;
        public Command[] exCommands = new Command[0];
        public ushort commandCount;
        public Command[] commands = new Command[0];
    }
}
