#include "PredictiveParser.h"

#include <iostream>
#include <sstream>
#include <vector>

// =====================================
// CONSTRUCTOR
// =====================================

PredictiveParser::PredictiveParser(
    const std::vector<Token>& tokens
)
{
    this->tokens = tokens;

    current = 0;

    root = nullptr;

    trace.clear();

    parseTable.build();
}

// =====================================
// TOKEN -> GRAMMAR SYMBOL
// =====================================

std::string
PredictiveParser::tokenToGrammarSymbol(
    const Token& token
)
{
    switch (token.type)
    {
        case MyTokenType::IDENTIFIER:
            return "ident";

        case MyTokenType::NUMBER:
            return "number";

        case MyTokenType::CHAR_CONST:
            return "charConst";

        case MyTokenType::END_OF_FILE:
            return "$";

        default:
            return token.lexeme;
    }
}

// =====================================
// CHECK NON TERMINAL
// =====================================

bool PredictiveParser::isNonTerminal(
    const std::string& symbol
)
{
    return parseTable.isNonTerminal(symbol);
}

// =====================================
// STACK -> STRING
// =====================================

std::string
PredictiveParser::stackToString()
{
    std::stack<StackEntry> temp =
        parseStack;

    std::vector<std::string> items;

    while (!temp.empty())
    {
        items.push_back(
            temp.top().symbol
        );

        temp.pop();
    }

    std::stringstream ss;

    for (
        int i =
            (int)items.size() - 1;
        i >= 0;
        i--
    )
    {
        ss << items[i];

        if (i > 0)
        {
            ss << " ";
        }
    }

    return ss.str();
}

// =====================================
// REMAINING INPUT
// =====================================

std::string
PredictiveParser::remainingInput()
{
    std::stringstream ss;

    for (
        size_t i = current;
        i < tokens.size();
        i++
    )
    {
        ss << tokenToGrammarSymbol(tokens[i]);

        if (i + 1 < tokens.size())
        {
            ss << " ";
        }
    }

    return ss.str();
}

// =====================================
// ADD TRACE ROW
// =====================================

void PredictiveParser::addTrace(
    const std::string& action
)
{
    ParseStep step;

    step.stack =
        stackToString();

    step.input =
        remainingInput();

    step.action =
        action;

    trace.push_back(step);
}

// =====================================
// GET ROOT
// =====================================

ParseTreeNode*
PredictiveParser::getRoot() const
{
    return root;
}

// =====================================
// TRACE ACCESSOR
// =====================================

const std::vector<ParseStep>&
PredictiveParser::getTrace() const
{
    return trace;
}

// =====================================
// PARSE
// =====================================

bool PredictiveParser::parse()
{
    current = 0;

    trace.clear();

    while (!parseStack.empty())
    {
        parseStack.pop();
    }

    root =
        new ParseTreeNode(
            "Program"
        );

    parseStack.push(
        {
            "$",
            nullptr
        }
    );

    parseStack.push(
        {
            "Program",
            root
        }
    );

    std::cout
        << "\n========== PREDICTIVE PARSER ==========\n";

    while (!parseStack.empty())
    {
        StackEntry entry =
            parseStack.top();

        parseStack.pop();

        std::string top =
            entry.symbol;

        ParseTreeNode* currentNode =
            entry.node;

        std::string lookahead;

        if (current < tokens.size())
        {
            lookahead =
                tokenToGrammarSymbol(
                    tokens[current]
                );
        }
        else
        {
            lookahead = "$";
        }

        std::cout
            << "\nSTACK TOP : "
            << top
            << "\nLOOKAHEAD : "
            << lookahead
            << std::endl;

        // =================================
        // ACCEPT
        // =================================

        if (top == "$")
        {
            if (lookahead == "$")
            {
                addTrace(
                    "ACCEPT : Input Accepted"
                );

                std::cout
                    << "\n===== ACCEPTED =====\n";

                return true;
            }

            addTrace(
                "REJECT : Unexpected input"
            );

            return false;
        }

        // =================================
        // TERMINAL
        // =================================

        if (!isNonTerminal(top))
        {
            if (top == lookahead)
            {
                if (currentNode)
                {
                    currentNode->name =
                        lookahead;
                }

                addTrace(
                    "MATCH : " +
                    lookahead
                );

                current++;

                continue;
            }

            addTrace(
                "ERROR : Expected " +
                top +
                " Found " +
                lookahead
            );

            return false;
        }

        // =================================
        // NON TERMINAL
        // =================================

        if (!parseTable.hasEntry(
                top,
                lookahead))
        {
            addTrace(
                "ERROR : No table entry"
            );

            return false;
        }

        auto production =
            parseTable.getProduction(
                top,
                lookahead
            );

        std::stringstream action;

        action
            << top
            << " -> ";

        for (auto symbol :
             production)
        {
            action
                << symbol
                << " ";
        }

        addTrace(
            action.str()
        );

        std::cout
            << action.str()
            << std::endl;

        std::vector<
            ParseTreeNode*
        > children;

        for (auto symbol :
             production)
        {
            ParseTreeNode* child =
                new ParseTreeNode(
                    symbol
                );

            children.push_back(
                child
            );

            if (currentNode)
            {
                currentNode
                    ->children
                    .push_back(
                        child
                    );
            }
        }

        for (
            int i =
                (int)production.size() - 1;
            i >= 0;
            i--
        )
        {
            if (
                production[i]
                == "EPS"
            )
            {
                continue;
            }

            parseStack.push(
                {
                    production[i],
                    children[i]
                }
            );
        }
    }

    addTrace(
        "REJECT : Stack empty"
    );

    return false;
}