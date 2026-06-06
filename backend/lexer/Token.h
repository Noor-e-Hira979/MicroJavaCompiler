#ifndef TOKEN_H
#define TOKEN_H

#include <string>

// ✅ renamed to avoid Windows conflict
enum class MyTokenType {
    KEYWORD,
    IDENTIFIER,
    NUMBER,
    CHAR_CONST,
    OPERATOR,
    PUNCTUATION,
    END_OF_FILE,
    UNKNOWN
};

struct Token {
    MyTokenType type;
    std::string lexeme;
    int line;
    int column;
};

inline std::string tokenTypeToString(MyTokenType type) {
    switch (type) {
        case MyTokenType::KEYWORD: return "KEYWORD";
        case MyTokenType::IDENTIFIER: return "IDENTIFIER";
        case MyTokenType::NUMBER: return "NUMBER";
        case MyTokenType::CHAR_CONST: return "CHAR_CONST";
        case MyTokenType::OPERATOR: return "OPERATOR";
        case MyTokenType::PUNCTUATION: return "PUNCTUATION";
        default: return "UNKNOWN";
    }
}

#endif