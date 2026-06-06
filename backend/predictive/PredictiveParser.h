#pragma once

#include <vector>
#include <stack>
#include <string>

#include "../lexer/Token.h"
#include "ParseTable.h"

// =====================================
// PARSE TREE NODE
// =====================================

struct ParseTreeNode
{
    std::string name;

    std::vector<ParseTreeNode*> children;

    ParseTreeNode(
        const std::string& n
    )
        : name(n)
    {
    }
};

// =====================================
// STACK ENTRY
// =====================================

struct StackEntry
{
    std::string symbol;

    ParseTreeNode* node;
};

// =====================================
// TRACE STEP FOR UI
// =====================================

struct ParseStep
{
    std::string stack;
    std::string input;
    std::string action;
};

class PredictiveParser
{
private:

    std::vector<Token> tokens;

    size_t current;

    ParseTable parseTable;

    std::stack<StackEntry> parseStack;

    ParseTreeNode* root;

    std::vector<ParseStep> trace;

    std::string tokenToGrammarSymbol(
        const Token& token
    );

    bool isNonTerminal(
        const std::string& symbol
    );

    std::string stackToString();

    std::string remainingInput();

    void addTrace(
        const std::string& action
    );

public:

    PredictiveParser(
        const std::vector<Token>& tokens
    );

    bool parse();

    ParseTreeNode* getRoot() const;

    const std::vector<ParseStep>&
    getTrace() const;
};