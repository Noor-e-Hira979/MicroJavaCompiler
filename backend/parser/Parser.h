#pragma once

#include <vector>
#include <string>
#include "../lexer/Token.h"

struct Node {
    std::string name;
    std::vector<Node*> children;

    Node(std::string n) : name(n) {}
};

class Parser {
private:
    std::vector<Token> tokens;
    int current;

    std::vector<std::string> errors;

    // =====================
    // Helpers
    // =====================
    Token peek();
    Token advance();

    bool check(std::string lex);
    bool match(std::string lex);
    bool isType(std::string lex);

    void addError(std::string msg);

    // =====================
    // Grammar Productions
    // =====================
    Node* parseProgram();

    Node* parseConstDecl();
    Node* parseVarDecl();
    Node* parseClassDecl();

    Node* parseMethodDecl();
    Node* parseFormPars();

    Node* parseType();

    Node* parseBlock();
    Node* parseStatement();

    Node* parseActPars();

    Node* parseCondition();

    // Expressions
    Node* parseExpression();
    // Node* parseEquality();
    // Node* parseComparison();
    Node* parseTerm();
    Node* parseFactor();
    Node* parsePrimary();

    // Designators
    Node* parseDesignator();

    // Operators
    Node* parseRelop();
    Node* parseAddop();
    Node* parseMulop();

public:
    Parser(const std::vector<Token>& tokens);

    Node* parse();

    std::vector<std::string> getErrors() {
        return errors;
    }
};