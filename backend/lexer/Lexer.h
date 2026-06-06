#ifndef LEXER_H
#define LEXER_H

#include <vector>
#include <string>
#include <unordered_set>
#include "Token.h"

class Lexer {
private:
    std::string source;
    int pos;
    int line;
    int column;

    std::unordered_set<std::string> keywords;

    char peek();
    char advance();
    char peekNext();

    void skipWhitespace();
    void skipComment();

    Token identifier();
    Token number();
    Token charConst();
    Token opOrPunct();

public:
    Lexer(const std::string& src);
    std::vector<Token> tokenize();
};

#endif