using System;
using System.Collections.Generic;
using System.Globalization;
using System.Text;

namespace SimpleScriptDecompiler.Compiler
{
    internal enum MobileTokenKind
    {
        End,
        Identifier,
        Number,
        String,
        Symbol
    }

    internal sealed class MobileToken
    {
        public MobileTokenKind Kind;
        public string Text;
        public int Line;
        public int Column;

        public MobileToken(MobileTokenKind kind, string text, int line, int column)
        {
            Kind = kind;
            Text = text;
            Line = line;
            Column = column;
        }

        public override string ToString()
        {
            return Kind + " '" + Text + "' at " + Line + ":" + Column;
        }
    }

    internal sealed class MobileLexer
    {
        private readonly string source;
        private int position;
        private int line = 1;
        private int column = 1;

        public MobileLexer(string source)
        {
            this.source = source ?? "";
        }

        public List<MobileToken> Tokenize()
        {
            List<MobileToken> tokens = new List<MobileToken>();
            while (true)
            {
                SkipTrivia();
                if (position >= source.Length)
                {
                    tokens.Add(new MobileToken(MobileTokenKind.End, "", line, column));
                    return tokens;
                }
                int startLine = line;
                int startColumn = column;
                char character = Current;
                if (char.IsLetter(character) || character == '_' || character >= 128)
                {
                    int start = position;
                    while (position < source.Length &&
                        (char.IsLetterOrDigit(Current) || Current == '_' || Current >= 128))
                        Advance();
                    tokens.Add(new MobileToken(MobileTokenKind.Identifier,
                        source.Substring(start, position - start), startLine, startColumn));
                    continue;
                }
                if (char.IsDigit(character) || character == '.' && position + 1 < source.Length &&
                    char.IsDigit(source[position + 1]))
                {
                    tokens.Add(ReadNumber(startLine, startColumn));
                    continue;
                }
                if (character == '"')
                {
                    tokens.Add(new MobileToken(MobileTokenKind.String,
                        ReadString(), startLine, startColumn));
                    continue;
                }
                string symbol = ReadSymbol();
                if (symbol == null)
                    throw Error("Unexpected character '" + character + "'.", startLine, startColumn);
                tokens.Add(new MobileToken(MobileTokenKind.Symbol, symbol, startLine, startColumn));
            }
        }

        private MobileToken ReadNumber(int startLine, int startColumn)
        {
            int start = position;
            if (Current == '0' && position + 1 < source.Length &&
                (source[position + 1] == 'x' || source[position + 1] == 'X'))
            {
                Advance();
                Advance();
                while (position < source.Length && Uri.IsHexDigit(Current))
                    Advance();
                return new MobileToken(MobileTokenKind.Number,
                    source.Substring(start, position - start), startLine, startColumn);
            }
            bool exponent = false;
            while (position < source.Length)
            {
                char character = Current;
                if (char.IsDigit(character) || character == '.')
                {
                    Advance();
                    continue;
                }
                if (!exponent && (character == 'e' || character == 'E'))
                {
                    exponent = true;
                    Advance();
                    if (position < source.Length && (Current == '+' || Current == '-'))
                        Advance();
                    continue;
                }
                break;
            }
            return new MobileToken(MobileTokenKind.Number,
                source.Substring(start, position - start), startLine, startColumn);
        }

        private string ReadString()
        {
            Advance();
            StringBuilder value = new StringBuilder();
            while (position < source.Length && Current != '"')
            {
                if (Current == '\r' || Current == '\n')
                    throw Error("Unterminated string literal.", line, column);
                if (Current != '\\')
                {
                    value.Append(Current);
                    Advance();
                    continue;
                }
                Advance();
                if (position >= source.Length)
                    break;
                char escaped = Current;
                Advance();
                switch (escaped)
                {
                    case '\\': value.Append('\\'); break;
                    case '"': value.Append('"'); break;
                    case 'n': value.Append('\n'); break;
                    case 'r': value.Append('\r'); break;
                    case 't': value.Append('\t'); break;
                    case '0': value.Append('\0'); break;
                    case 'x': value.Append((char)ReadHex(2, false)); break;
                    case 'u': value.Append((char)ReadHex(4, true)); break;
                    default: value.Append(escaped); break;
                }
            }
            if (position >= source.Length)
                throw Error("Unterminated string literal.", line, column);
            Advance();
            return value.ToString();
        }

        private int ReadHex(int maximumDigits, bool exact)
        {
            int start = position;
            int value = 0;
            while (position < source.Length && position - start < maximumDigits && Uri.IsHexDigit(Current))
            {
                value = value * 16 + int.Parse(Current.ToString(), NumberStyles.HexNumber);
                Advance();
            }
            if (position == start || exact && position - start != maximumDigits)
                throw Error("Invalid hexadecimal escape.", line, column);
            return value;
        }

        private string ReadSymbol()
        {
            if (position + 1 < source.Length)
            {
                string pair = source.Substring(position, 2);
                if (pair == "==" || pair == "!=" || pair == "<=" || pair == ">=" ||
                    pair == "&&" || pair == "||" || pair == "+=" || pair == "-=" ||
                    pair == "*=" || pair == "/=" || pair == "%=")
                {
                    Advance();
                    Advance();
                    return pair;
                }
            }
            if ("{}():;,[]=<>+-*/%!@".IndexOf(Current) >= 0)
            {
                char value = Current;
                Advance();
                return value.ToString();
            }
            return null;
        }

        private void SkipTrivia()
        {
            while (position < source.Length)
            {
                if (char.IsWhiteSpace(Current))
                {
                    Advance();
                    continue;
                }
                if (Current == '/' && position + 1 < source.Length && source[position + 1] == '/')
                {
                    while (position < source.Length && Current != '\n' && Current != '\r')
                        Advance();
                    continue;
                }
                if (Current == '/' && position + 1 < source.Length && source[position + 1] == '*')
                {
                    Advance();
                    Advance();
                    while (position + 1 < source.Length && (Current != '*' || source[position + 1] != '/'))
                        Advance();
                    if (position + 1 >= source.Length)
                        throw Error("Unterminated block comment.", line, column);
                    Advance();
                    Advance();
                    continue;
                }
                break;
            }
        }

        private char Current
        {
            get { return source[position]; }
        }

        private void Advance()
        {
            char character = source[position++];
            if (character == '\n')
            {
                ++line;
                column = 1;
            }
            else
            {
                ++column;
            }
        }

        private static FormatException Error(string message, int line, int column)
        {
            return new FormatException(message + " Line " + line + ", column " + column + ".");
        }
    }
}
