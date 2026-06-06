#include "Lexer.h"
#include <cctype>

Lexer::Lexer(const std::string& src)
{
    source = src;
    pos = 0;
    line = 1;
    column = 1;

    keywords =
    {
        "program",
        "class",
        "if",
        "else",
        "while",
        "read",
        "print",
        "return",
        "void",
        "final",
        "new"
    };
}

char Lexer::peek()
{
    if (pos >= source.length())
        return '\0';

    return source[pos];
}

char Lexer::peekNext()
{
    if (pos + 1 >= source.length())
        return '\0';

    return source[pos + 1];
}

char Lexer::advance()
{
    char c = peek();

    pos++;

    if (c == '\n')
    {
        line++;
        column = 1;
    }
    else
    {
        column++;
    }

    return c;
}

void Lexer::skipWhitespace()
{
    while (isspace(peek()))
    {
        advance();
    }
}

void Lexer::skipComment()
{
    while (
        peek() != '\n' &&
        peek() != '\0'
    )
    {
        advance();
    }
}

Token Lexer::identifier()
{
    int startCol = column;

    std::string value;

    while (isalnum(peek()))
    {
        value += advance();
    }

    if (keywords.count(value))
    {
        return
        {
            MyTokenType::KEYWORD,
            value,
            line,
            startCol
        };
    }

    return
    {
        MyTokenType::IDENTIFIER,
        value,
        line,
        startCol
    };
}

Token Lexer::number()
{
    int startCol = column;

    std::string value;

    while (isdigit(peek()))
    {
        value += advance();
    }

    return
    {
        MyTokenType::NUMBER,
        value,
        line,
        startCol
    };
}

Token Lexer::charConst()
{
    int startCol = column;

    std::string value;

    advance(); // skip opening '

    if (peek() == '\\')
    {
        value += advance();
        value += advance();
    }
    else
    {
        value += advance();
    }

    if (peek() == '\'')
    {
        advance();

        return
        {
            MyTokenType::CHAR_CONST,
            value,
            line,
            startCol
        };
    }

    return
    {
        MyTokenType::UNKNOWN,
        value,
        line,
        startCol
    };
}

Token Lexer::opOrPunct()
{
    int startCol = column;

    std::string two = "";

    two += peek();
    two += peekNext();

    // Multi-character operators

    if (
        two == "==" ||
        two == "!=" ||
        two == ">=" ||
        two == "<="
    )
    {
        advance();
        advance();

        return
        {
            MyTokenType::OPERATOR,
            two,
            line,
            startCol
        };
    }

    char c = advance();

    // Single-character operators

    if (
        c == '+' ||
        c == '-' ||
        c == '*' ||
        c == '/' ||
        c == '%' ||
        c == '=' ||
        c == '<' ||
        c == '>'
    )
    {
        return
        {
            MyTokenType::OPERATOR,
            std::string(1, c),
            line,
            startCol
        };
    }

    // Punctuation

    if (
        c == ';' ||
        c == ',' ||
        c == '.' ||
        c == '(' ||
        c == ')' ||
        c == '{' ||
        c == '}' ||
        c == '[' ||
        c == ']'
    )
    {
        return
        {
            MyTokenType::PUNCTUATION,
            std::string(1, c),
            line,
            startCol
        };
    }

    return
    {
        MyTokenType::UNKNOWN,
        std::string(1, c),
        line,
        startCol
    };
}

std::vector<Token> Lexer::tokenize()
{
    std::vector<Token> tokens;

    while (peek() != '\0')
    {
        skipWhitespace();

        if (peek() == '\0')
        {
            break;
        }

        // Comments

        if (
            peek() == '/' &&
            peekNext() == '/'
        )
        {
            skipComment();
            continue;
        }

        if (isalpha(peek()))
        {
            tokens.push_back(
                identifier()
            );
        }
        else if (isdigit(peek()))
        {
            tokens.push_back(
                number()
            );
        }
        else if (peek() == '\'')
        {
            tokens.push_back(
                charConst()
            );
        }
        else
        {
            tokens.push_back(
                opOrPunct()
            );
        }
    }

    // =====================================
    // EOF TOKEN FOR PREDICTIVE PARSER
    // =====================================

    tokens.push_back(
    {
        MyTokenType::END_OF_FILE,
        "$",
        line,
        column
    });

    return tokens;
}