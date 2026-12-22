using SimpleScriptDecompiler.Compiler;
using SimpleScriptDecompiler.Decompiler;
using SimpleScriptDecompiler.Script;
using SimpleScriptDecompiler.Script.Mobile;
using System;
using System.Collections.Generic;
using System.Globalization;
using System.IO;
using System.Text;
using System.Threading;

namespace SimpleScriptDecompiler
{
    internal static class Program
    {
        private enum TargetPlatform
        {
            None,
            Win32,
            Mobile,
            MobileOld
        }

        private enum Operation
        {
            Auto,
            Decompile,
            Compile
        }

        private static int Main(string[] args)
        {
            try
            {
                Thread.CurrentThread.CurrentCulture = CultureInfo.InvariantCulture;
                return Run(args);
            }
            catch (Exception error)
            {
                Console.Error.WriteLine("SimpleScriptDecompiler: " + error.Message);
                return 1;
            }
        }

        private static int Run(string[] args)
        {
            if (args == null || args.Length == 0 || Array.IndexOf(args, "--help") >= 0)
            {
                PrintUsage();
                return args == null || args.Length == 0 ? 2 : 0;
            }
            List<string> arguments = new List<string>(args);
            string encodingName = "utf-8";
            for (int i = 0; i < arguments.Count; ++i)
            {
                if (arguments[i] != "--encoding")
                    continue;
                if (i + 1 >= arguments.Count)
                    throw new ArgumentException("--encoding requires an encoding name.");
                encodingName = arguments[i + 1];
                arguments.RemoveRange(i, 2);
                --i;
            }
            Operation operation = Operation.Auto;
            if (arguments.Count != 0 && arguments[0].Equals("compile", StringComparison.OrdinalIgnoreCase))
            {
                operation = Operation.Compile;
                arguments.RemoveAt(0);
            }
            else if (arguments.Count != 0 && arguments[0].Equals("decompile", StringComparison.OrdinalIgnoreCase))
            {
                operation = Operation.Decompile;
                arguments.RemoveAt(0);
            }
            if (arguments.Count < 1 || arguments.Count > 3)
            {
                PrintUsage();
                return 2;
            }
            TargetPlatform platform = ParsePlatform(arguments[0]);
            if (platform == TargetPlatform.None)
            {
                PrintUsage();
                return 2;
            }
            string input = arguments[1];
            if (!File.Exists(input))
                throw new FileNotFoundException("Input file was not found.", input);
            if (operation == Operation.Auto)
                operation = string.Equals(Path.GetExtension(input), ".sst",
                    StringComparison.OrdinalIgnoreCase) ? Operation.Decompile : Operation.Compile;
            if (operation == Operation.Compile && platform == TargetPlatform.Win32)
                throw new NotSupportedException("Win32 script re-compilation is not supported.");
            string output = arguments.Count == 3 ? arguments[2] :
                operation == Operation.Compile ? "out.sst" : "out.txt";

            if (operation == Operation.Decompile)
            {
                IScriptInterface script;
                IDecompilerInterface decompiler;
                if (platform == TargetPlatform.Win32)
                {
                    script = new Script.Win32.SimpleScript();
                    decompiler = new Win32Decompiler();
                }
                else
                {
                    MobileProtocol protocol = LoadProtocol(platform);
                    script = new Script.Mobile.SimpleScript();
                    decompiler = new MobileDecompiler(protocol);
                }
                script.LoadFromFile(input);
                decompiler.Decompile(script, output);
            }
            else
            {
                MobileProtocol protocol = LoadProtocol(platform);
                Encoding encoding = Encoding.GetEncoding(encodingName);
                new MobileCompiler(protocol).CompileFile(input, output, encoding);
            }
            Console.WriteLine("Done.");
            return 0;
        }

        private static TargetPlatform ParsePlatform(string value)
        {
            if (value.Equals("mobileold", StringComparison.OrdinalIgnoreCase))
                return TargetPlatform.MobileOld;
            if (value.StartsWith("win", StringComparison.OrdinalIgnoreCase))
                return TargetPlatform.Win32;
            if (value.StartsWith("mobile", StringComparison.OrdinalIgnoreCase))
                return TargetPlatform.Mobile;
            return TargetPlatform.None;
        }

        private static MobileProtocol LoadProtocol(TargetPlatform platform)
        {
            MobileProtocol protocol = MobileProtocol.LoadDefault(platform == TargetPlatform.MobileOld
                ? "commands_mobileold.txt" : "commands_mobile.txt");
            protocol.ValidateArgumentCounts = platform != TargetPlatform.MobileOld;
            return protocol;
        }

        private static void PrintUsage()
        {
            Console.WriteLine("Usage:");
            Console.WriteLine("  SimpleScriptDecompiler [decompile] <win32|mobile|mobileold> <input.sst> [output.txt]");
            Console.WriteLine("  SimpleScriptDecompiler compile <mobile|mobileold> <input.txt> [output.sst] [--encoding NAME]");
            Console.WriteLine("Without an operation, .sst inputs are decompiled and other inputs are compiled.");
        }
    }
}
