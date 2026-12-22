using SimpleScriptDecompiler.Script.Mobile;
using System;
using System.Collections.Generic;
using System.Globalization;

namespace SimpleScriptDecompiler.Compiler
{
    internal sealed class MobileParser
    {
        private readonly List<MobileToken> tokens;
        private int position;

        public MobileParser(string source)
        {
            tokens = new MobileLexer(source).Tokenize();
        }

        public SourceScript Parse()
        {
            SourceScript script = new SourceScript();
            while (Current.Kind != MobileTokenKind.End)
            {
                if (CheckIdentifier("VarName"))
                {
                    ParseVariables(script.Globals, null, false);
                }
                else if (CheckIdentifier("ConstVarName"))
                {
                    ParseVariables(null, script.Constants, true);
                }
                else if (Check("@"))
                {
                    ParseInitializerFlag(script);
                }
                else
                {
                    script.Functions.Add(ParseFunction());
                }
            }
            return script;
        }

        private void ParseInitializerFlag(SourceScript script)
        {
            Expect("@");
            ExpectIdentifier("initializer");
            Expect("(");
            script.InitializerFlag = ReadUInt16();
            Expect(")");
            Expect(";");
        }

        private void ParseVariables(List<SourceVariable> variables,
            Dictionary<string, SourceExpression> constants, bool constant)
        {
            Advance();
            Expect("{");
            while (!Check("}"))
            {
                Expect("(");
                string typeName = ExpectKind(MobileTokenKind.Identifier).Text;
                Expect(")");
                MobileToken name = ExpectKind(MobileTokenKind.Identifier);
                SourceExpression initializer = null;
                if (Match("="))
                    initializer = ParseExpression();
                Expect(";");
                if (constant)
                {
                    if (initializer == null)
                        throw Error(name, "A constant requires an initializer.");
                    MobileProtocol.ParseType(typeName);
                    constants.Add(name.Text, new SourceExpression
                    {
                        Kind = SourceExpressionKind.Cast,
                        Token = name,
                        Text = typeName,
                        Left = initializer
                    });
                }
                else
                {
                    if (initializer != null)
                        throw Error(name, "Global initializers are not stored in SST files.");
                    variables.Add(new SourceVariable
                    {
                        Name = name.Text,
                        Type = MobileProtocol.ParseType(typeName)
                    });
                }
            }
            Expect("}");
        }

        private SourceFunction ParseFunction()
        {
            MobileToken name = ExpectKind(MobileTokenKind.Identifier);
            SourceFunction function = new SourceFunction { Name = name.Text, Token = name };
            Expect("(");
            Expect(")");
            Expect(":");
            Expect("(");
            if (!Check(")"))
            {
                do
                {
                    function.Entry.Add(ParseExpression());
                } while (Match(","));
            }
            Expect(")");
            Expect("{");
            bool localsDeclared = false;
            while (!Check("}"))
            {
                if (CheckIdentifier("locals"))
                {
                    if (localsDeclared)
                        throw Error(Current, "Duplicate locals declaration.");
                    localsDeclared = true;
                    ParseLocals(function.Locals);
                    continue;
                }
                if (Check("@") && CheckIdentifier(1, "entry"))
                {
                    Advance();
                    Advance();
                    function.RawEntry.AddRange(ParseBlock(0));
                    continue;
                }
                function.Commands.AddRange(ParseCommandList(0, true));
            }
            Expect("}");
            return function;
        }

        private void ParseLocals(List<ScriptValueType> locals)
        {
            Advance();
            Expect("(");
            if (!Check(")"))
            {
                do
                {
                    locals.Add(MobileProtocol.ParseType(ExpectKind(MobileTokenKind.Identifier).Text));
                } while (Match(","));
            }
            Expect(")");
            Expect(";");
        }

        private List<SourceCommand> ParseBlock(ushort cadence)
        {
            Expect("{");
            List<SourceCommand> commands = ParseCommandList(cadence, false);
            Expect("}");
            return commands;
        }

        private List<SourceCommand> ParseCommandList(ushort cadence, bool stopAtFunctionEnd)
        {
            List<SourceCommand> commands = new List<SourceCommand>();
            while (!Check("}") && Current.Kind != MobileTokenKind.End)
            {
                if (CheckIdentifier("serial"))
                {
                    Advance();
                    commands.AddRange(ParseBlock(1));
                    continue;
                }
                if (stopAtFunctionEnd && (CheckIdentifier("locals") ||
                    Check("@") && CheckIdentifier(1, "entry")))
                    break;
                commands.Add(ParseCommand(cadence));
            }
            return commands;
        }

        private SourceCommand ParseCommand(ushort cadence)
        {
            if (Check("@") && CheckIdentifier(1, "record"))
                return ParseRecord();
            if (CheckIdentifier("if") || CheckIdentifier("switch") || CheckIdentifier("while"))
            {
                MobileToken token = Advance();
                SourceCommand command = NewCommand(token.Text, token, cadence);
                command.Value = ParseParenthesizedExpression();
                command.Body = ParseBlock(0);
                return command;
            }
            if (CheckIdentifier("wait"))
            {
                MobileToken token = Advance();
                SourceCommand command = NewCommand("wait", token, cadence);
                command.Value = ParseParenthesizedExpression();
                Expect(";");
                return command;
            }
            if (CheckIdentifier("else"))
            {
                MobileToken token = Advance();
                SourceCommand command = NewCommand("else", token, cadence);
                command.Body = ParseBlock(0);
                return command;
            }
            if (CheckIdentifier("case"))
            {
                MobileToken token = Advance();
                SourceCommand command = NewCommand("case", token, cadence);
                command.Value = ParseExpression();
                Expect(":");
                command.Body = ParseBlock(0);
                return command;
            }
            if (CheckIdentifier("return") || CheckIdentifier("end"))
            {
                MobileToken token = Advance();
                SourceCommand command = NewCommand(token.Text, token, cadence);
                Expect("(");
                Expect(")");
                Expect(";");
                return command;
            }
            if (Current.Kind == MobileTokenKind.Identifier && IsAssignment(Peek(1).Text))
            {
                MobileToken target = Advance();
                string assignment = Advance().Text;
                SourceCommand command = NewCommand("assign", target, cadence);
                command.Target = new SourceExpression
                {
                    Kind = SourceExpressionKind.Variable,
                    Token = target,
                    Text = target.Text
                };
                command.Operator = assignment;
                command.Value = ParseExpression();
                Expect(";");
                return command;
            }
            SourceCommand expression = NewCommand("expression", Current, cadence);
            expression.Value = ParseExpression();
            Expect(";");
            return expression;
        }

        private SourceCommand ParseRecord()
        {
            MobileToken token = Advance();
            ExpectIdentifier("record");
            Expect("(");
            SourceCommand command = NewCommand("record", token, 0);
            command.RecordFields = new ushort[6];
            for (int i = 0; i < command.RecordFields.Length; ++i)
            {
                command.RecordFields[i] = ReadUInt16();
                if (i + 1 < command.RecordFields.Length)
                    Expect(",");
            }
            while (Match(","))
                command.Arguments.Add(ParseExpression());
            Expect(")");
            Expect(";");
            if (Check("@") && CheckIdentifier(1, "body"))
            {
                Advance();
                Advance();
                command.Body = ParseBlock(0);
            }
            if (Check("@") && CheckIdentifier(1, "conditions"))
            {
                Advance();
                Advance();
                command.Conditions = ParseBlock(0);
            }
            return command;
        }

        private SourceExpression ParseParenthesizedExpression()
        {
            Expect("(");
            SourceExpression expression = ParseExpression();
            Expect(")");
            return expression;
        }

        private SourceExpression ParseExpression()
        {
            return ParseBinary(1);
        }

        private SourceExpression ParseBinary(int minimumPrecedence)
        {
            SourceExpression left = ParseUnary();
            while (true)
            {
                int precedence = Precedence(Current.Text);
                if (precedence < minimumPrecedence)
                    return left;
                MobileToken operation = Advance();
                SourceExpression right = ParseBinary(precedence + 1);
                left = new SourceExpression
                {
                    Kind = SourceExpressionKind.Binary,
                    Token = operation,
                    Text = operation.Text,
                    Left = left,
                    Right = right
                };
            }
        }

        private SourceExpression ParseUnary()
        {
            if (Check("!") || Check("-") || Check("+"))
            {
                MobileToken token = Advance();
                return new SourceExpression
                {
                    Kind = SourceExpressionKind.Unary,
                    Token = token,
                    Text = token.Text,
                    Left = ParseUnary()
                };
            }
            if (Check("(") && Peek(1).Kind == MobileTokenKind.Identifier &&
                Check(2, ")") && IsTypeName(Peek(1).Text))
            {
                MobileToken token = Advance();
                string type = Advance().Text;
                Expect(")");
                return new SourceExpression
                {
                    Kind = SourceExpressionKind.Cast,
                    Token = token,
                    Text = type,
                    Left = ParseUnary()
                };
            }
            return ParsePrimary();
        }

        private SourceExpression ParsePrimary()
        {
            if (Match("("))
            {
                SourceExpression expression = ParseExpression();
                Expect(")");
                return expression;
            }
            if (Check("@") && CheckIdentifier(1, "string"))
            {
                MobileToken rawToken = Advance();
                Advance();
                Expect("(");
                MobileToken digits = ExpectKind(MobileTokenKind.Number);
                Expect(")");
                return new SourceExpression
                {
                    Kind = SourceExpressionKind.RawString,
                    Token = rawToken,
                    Text = digits.Text
                };
            }
            if (Check("@") && CheckIdentifier(1, "argument"))
            {
                MobileToken rawToken = Advance();
                Advance();
                Expect("(");
                string typeName = ExpectKind(MobileTokenKind.Identifier).Text;
                Expect(",");
                MobileToken digits = ExpectKind(MobileTokenKind.Number);
                Expect(")");
                return new SourceExpression
                {
                    Kind = SourceExpressionKind.RawValue,
                    Token = rawToken,
                    Text = digits.Text,
                    ValueType = MobileProtocol.ParseType(typeName)
                };
            }
            MobileToken token = Advance();
            if (token.Kind == MobileTokenKind.Number)
                return new SourceExpression { Kind = SourceExpressionKind.Number, Token = token, Text = token.Text };
            if (token.Kind == MobileTokenKind.String)
                return new SourceExpression { Kind = SourceExpressionKind.String, Token = token, Text = token.Text };
            if (token.Kind != MobileTokenKind.Identifier)
                throw Error(token, "Expected an expression.");
            if (token.Text == "Command" && Check("["))
            {
                Advance();
                MobileToken id = ExpectKind(MobileTokenKind.Number);
                Expect("]");
                return ParseCall(token, "Command[" + id.Text + "]");
            }
            if (Check("("))
                return ParseCall(token, token.Text);
            return new SourceExpression
            {
                Kind = SourceExpressionKind.Variable,
                Token = token,
                Text = token.Text
            };
        }

        private SourceExpression ParseCall(MobileToken token, string name)
        {
            SourceExpression call = new SourceExpression
            {
                Kind = SourceExpressionKind.Call,
                Token = token,
                Text = name
            };
            Expect("(");
            if (!Check(")"))
            {
                do
                {
                    call.Arguments.Add(ParseExpression());
                } while (Match(","));
            }
            Expect(")");
            return call;
        }

        private ushort ReadUInt16()
        {
            MobileToken token = ExpectKind(MobileTokenKind.Number);
            string text = token.Text;
            if (text.StartsWith("0x", StringComparison.OrdinalIgnoreCase))
                return ushort.Parse(text.Substring(2), NumberStyles.HexNumber);
            return ushort.Parse(text, CultureInfo.InvariantCulture);
        }

        private static int Precedence(string operation)
        {
            switch (operation)
            {
                case "||": return 1;
                case "&&": return 2;
                case "==":
                case "!=": return 3;
                case "<":
                case ">":
                case "<=":
                case ">=": return 4;
                case "+":
                case "-": return 5;
                case "*":
                case "/":
                case "%": return 6;
                default: return 0;
            }
        }

        private static bool IsAssignment(string operation)
        {
            return operation == "=" || operation == "+=" || operation == "-=" ||
                operation == "*=" || operation == "/=" || operation == "%=";
        }

        private static bool IsTypeName(string name)
        {
            switch (name.ToLowerInvariant())
            {
                case "byte":
                case "short":
                case "int":
                case "string":
                case "bool":
                case "float":
                case "fixed":
                    return true;
                default:
                    return false;
            }
        }

        private static SourceCommand NewCommand(string kind, MobileToken token, ushort cadence)
        {
            return new SourceCommand { Kind = kind, Token = token, Cadence = cadence };
        }

        private bool Check(string text)
        {
            return Current.Text == text;
        }

        private bool Check(int offset, string text)
        {
            return Peek(offset).Text == text;
        }

        private bool CheckIdentifier(string text)
        {
            return Current.Kind == MobileTokenKind.Identifier && Current.Text == text;
        }

        private bool CheckIdentifier(int offset, string text)
        {
            return Peek(offset).Kind == MobileTokenKind.Identifier && Peek(offset).Text == text;
        }

        private bool Match(string text)
        {
            if (!Check(text))
                return false;
            Advance();
            return true;
        }

        private void Expect(string text)
        {
            if (!Check(text))
                throw Error(Current, "Expected '" + text + "'.");
            Advance();
        }

        private void ExpectIdentifier(string text)
        {
            if (!CheckIdentifier(text))
                throw Error(Current, "Expected '" + text + "'.");
            Advance();
        }

        private MobileToken ExpectKind(MobileTokenKind kind)
        {
            if (Current.Kind != kind)
                throw Error(Current, "Expected " + kind + ".");
            return Advance();
        }

        private MobileToken Advance()
        {
            if (position >= tokens.Count)
                return tokens[tokens.Count - 1];
            return tokens[position++];
        }

        private MobileToken Peek(int offset)
        {
            int index = Math.Min(position + offset, tokens.Count - 1);
            return tokens[index];
        }

        private MobileToken Current
        {
            get { return Peek(0); }
        }

        private static FormatException Error(MobileToken token, string message)
        {
            return new FormatException(message + " Line " + token.Line + ", column " + token.Column +
                ", near '" + token.Text + "'.");
        }
    }
}
