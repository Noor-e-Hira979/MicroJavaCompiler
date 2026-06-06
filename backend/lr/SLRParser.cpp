#include "SLRParser.h"

#include <sstream>
#include <iostream>

SLRParser::SLRParser(
    const std::vector<Token>& tokens
)
{
    this->tokens = tokens;

    current = 0;

    table.build();
}

std::string
SLRParser::tokenToGrammarSymbol(
    const Token& token
)
{
    switch(token.type)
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

std::string
SLRParser::stackToString()
{
    std::stack<int> temp =
        stateStack;

    std::vector<int> items;

    while(!temp.empty())
    {
        items.push_back(
            temp.top()
        );

        temp.pop();
    }

    std::stringstream ss;

    for(
        int i =
            (int)items.size()-1;
        i >= 0;
        i--
    )
    {
        ss << items[i];

        if(i > 0)
        {
            ss << " ";
        }
    }

    return ss.str();
}

std::string
SLRParser::remainingInput()
{
    std::stringstream ss;

    for(
        size_t i = current;
        i < tokens.size();
        i++
    )
    {
        ss
            << tokenToGrammarSymbol(
                tokens[i]
            );

        if(i+1 < tokens.size())
        {
            ss << " ";
        }
    }

    return ss.str();
}

void
SLRParser::addTrace(
    const std::string& action
)
{
    SLRParseStep step;

    step.stack =
        stackToString();

    step.input =
        remainingInput();

    step.action =
        action;

    trace.push_back(step);
}

const std::vector<SLRParseStep>&
SLRParser::getTrace() const
{
    return trace;
}
const std::vector<std::string>&
SLRParser::getErrors() const
{
    return errors;
}
bool SLRParser::parse()
{
    trace.clear();
    errors.clear();
    current = 0;

    while(!stateStack.empty())
        stateStack.pop();

    while(!symbolStack.empty())
        symbolStack.pop();

    stateStack.push(0);

    std::cout
        << "\n========== SLR PARSER ==========\n";

    while(true)
    {
        int state =
            stateStack.top();

        std::string lookahead =
            tokenToGrammarSymbol(
                tokens[current]
            );

        // =====================================
        // DEBUG
        // =====================================

        std::cout
            << "\n----------------------------------"
            << "\nSTATE      : "
            << state
            << "\nLOOKAHEAD  : "
            << lookahead
            << std::endl;

        auto key =
            std::make_pair(
                state,
                lookahead
            );

        if(
            table.action.find(key)
            ==
            table.action.end()
        )
        {
            addTrace(
                "ERROR"
            );

            std::cout
                << "\nNO ACTION ENTRY FOUND!"
                << "\nSTATE      : "
                << state
                << "\nLOOKAHEAD  : "
                << lookahead
                << std::endl;

            std::string msg =
                "Line " +
                std::to_string(tokens[current].line) +
                ", Column " +
                std::to_string(tokens[current].column) +
                ": Syntax Error near token '" +
                tokens[current].lexeme +
                "'";

            errors.push_back(msg);

            std::cout
                << msg
                << std::endl;

            return false;

            
        }

        std::string act =
            table.action[key];

        std::cout
            << "ACTION     : "
            << act
            << std::endl;

        addTrace(act);

        // =====================================
        // ACCEPT
        // =====================================

        if(act == "acc")
        {
            std::cout
                << "\nACCEPTED\n";

            return true;
        }

        // =====================================
        // SHIFT
        // =====================================

        if(act[0] == 's')
        {
            int nextState =
                std::stoi(
                    act.substr(1)
                );

            std::cout
                << "SHIFT TO   : "
                << nextState
                << std::endl;

            symbolStack.push(
                lookahead
            );

            stateStack.push(
                nextState
            );

            current++;

            continue;
        }

        // =====================================
        // REDUCE
        // =====================================

        if(act[0] == 'r')
        {
            int prodNo =
                std::stoi(
                    act.substr(1)
                );

            auto production =
                table.grammar
                .productionList[
                    prodNo
                ];

            std::cout
                << "REDUCE BY  : "
                << production.first
                << " -> ";

            for(auto s : production.second)
            {
                std::cout
                    << s
                    << " ";
            }

            std::cout
                << std::endl;

            std::string lhs =
                production.first;

            auto rhs =
                production.second;

            if(
                !(rhs.size()==1
                &&
                rhs[0]=="EPS")
            )
            {
                for(
                    size_t i=0;
                    i<rhs.size();
                    i++
                )
                {
                    if(!symbolStack.empty())
                        symbolStack.pop();

                    if(!stateStack.empty())
                        stateStack.pop();
                }
            }

            int topState =
                stateStack.top();

            symbolStack.push(lhs);

            auto gotoKey =
                std::make_pair(
                    topState,
                    lhs
                );

            if(
                table.goTo.find(
                    gotoKey
                )
                ==
                table.goTo.end()
            )
            {
                std::cout
                    << "\nMISSING GOTO!"
                    << "\nSTATE : "
                    << topState
                    << "\nLHS   : "
                    << lhs
                    << std::endl;

                return false;
            }

            int gotoState =
                table.goTo[
                    gotoKey
                ];

            std::cout
                << "GOTO STATE : "
                << gotoState
                << std::endl;

            stateStack.push(
                gotoState
            );

            continue;
        }
    }
}