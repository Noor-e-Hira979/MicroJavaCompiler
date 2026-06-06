#pragma once

#include <vector>
#include <stack>
#include <string>

#include "../lexer/Token.h"
#include "SLRTable.h"

struct SLRParseStep
{
    std::string stack;
    std::string input;
    std::string action;
};

class SLRParser
{
private:

    std::vector<Token> tokens;

    size_t current;

    SLRTable table;

    std::stack<int> stateStack;

    std::stack<std::string> symbolStack;

    std::vector<SLRParseStep> trace;

    // =========================
    // NEW: ERROR STORAGE
    // =========================
    std::vector<std::string> errors;

    std::string tokenToGrammarSymbol(
        const Token& token
    );

    std::string stackToString();

    std::string remainingInput();

    void addTrace(
        const std::string& action
    );

public:

    SLRParser(
        const std::vector<Token>& tokens
    );

    bool parse();

    const std::vector<SLRParseStep>&
    getTrace() const;

    // =========================
    // NEW: GET ERRORS
    // =========================
    const std::vector<std::string>&
    getErrors() const;
};