#include "SLRTable.h"

#include <queue>
#include <iostream>

// =====================================
// CONSTRUCTOR
// =====================================

SLRTable::SLRTable()
{
    ff.computeFirstSets();
    ff.computeFollowSets();
}

// =====================================
// NON TERMINAL ?
// =====================================

bool SLRTable::isNonTerminal(
    const std::string& symbol
)
{
    return grammar.productions.find(symbol)
        != grammar.productions.end();
}

// =====================================
// FIND STATE
// =====================================

int SLRTable::findState(
    const std::set<LRItem>& items
)
{
    for(size_t i = 0;
        i < states.size();
        i++)
    {
        if(states[i].items == items)
        {
            return (int)i;
        }
    }

    return -1;
}

// =====================================
// GET ALL SYMBOLS
// =====================================

std::set<std::string>
SLRTable::getAllSymbols()
{
    std::set<std::string> symbols;

    for(auto rule :
        grammar.productions)
    {
        symbols.insert(
            rule.first
        );

        for(auto prod :
            rule.second)
        {
            for(auto s :
                prod)
            {
                if(s != "EPS")
                {
                    symbols.insert(s);
                }
            }
        }
    }

    return symbols;
}

// =====================================
// CLOSURE
// =====================================

std::set<LRItem>
SLRTable::closure(
    std::set<LRItem> items
)
{
    bool changed = true;

    while(changed)
    {
        changed = false;

        std::vector<LRItem> toAdd;

        for(auto item : items)
        {
            if(item.dotPosition >= (int)item.rhs.size())
            {
                continue;
            }

            std::string symbol =
                item.rhs[item.dotPosition];

            if(!isNonTerminal(symbol))
            {
                continue;
            }

            auto productions =
                grammar.productions[symbol];

            for(auto prod : productions)
            {
                LRItem newItem;

                newItem.lhs = symbol;

                // IMPORTANT:
                // Convert EPS production into empty RHS
                if(
                    prod.size() == 1
                    &&
                    prod[0] == "EPS"
                )
                {
                    newItem.rhs.clear();
                }
                else
                {
                    newItem.rhs = prod;
                }

                newItem.dotPosition = 0;

                if(
                    items.find(newItem)
                    ==
                    items.end()
                )
                {
                    toAdd.push_back(
                        newItem
                    );

                    changed = true;
                }
            }
        }

        for(auto item : toAdd)
        {
            items.insert(item);
        }
    }

    return items;
}

// =====================================
// GOTO
// =====================================

std::set<LRItem>
SLRTable::go(
    std::set<LRItem> items,
    const std::string& symbol
)
{
    std::set<LRItem> moved;

    for(auto item : items)
    {
        if(item.dotPosition
            >= (int)item.rhs.size())
        {
            continue;
        }

        if(item.rhs[
            item.dotPosition
        ] == symbol)
        {
            LRItem next =
                item;

            next.dotPosition++;

            moved.insert(
                next
            );
        }
    }

    return closure(moved);
}
// =====================================
// BUILD SLR TABLE
// =====================================

void SLRTable::build()
{
    states.clear();
    action.clear();
    goTo.clear();

    // -------------------------
    // Start Item
    // S' -> . Program
    // -------------------------

    LRItem startItem;

    startItem.lhs = "S'";

    startItem.rhs =
    {
        "Program"
    };

    startItem.dotPosition = 0;

    std::set<LRItem> startSet;

    startSet.insert(startItem);

    startSet =
        closure(startSet);

    SLRState startState;

    startState.id = 0;

    startState.items =
        startSet;

    states.push_back(
        startState
    );

    // -------------------------
    // Canonical Collection
    // -------------------------

    bool changed = true;

    while(changed)
    {
        changed = false;

        size_t currentCount =
            states.size();

        for(size_t i = 0;
            i < currentCount;
            i++)
        {
            auto symbols =
                getAllSymbols();

            for(auto symbol :
                symbols)
            {
                auto next =
                    go(
                        states[i].items,
                        symbol
                    );

                if(next.empty())
                {
                    continue;
                }

                int stateId =
                    findState(next);

                if(stateId == -1)
                {
                    SLRState s;

                    s.id =
                        (int)states.size();

                    s.items =
                        next;

                    states.push_back(s);

                    changed = true;
                }
            }
        }
    }

    // -------------------------
    // ACTION / GOTO
    // -------------------------

    for(size_t i = 0;
        i < states.size();
        i++)
    {
        auto symbols =
            getAllSymbols();

        // ---------------------
        // SHIFT / GOTO
        // ---------------------

        for(auto symbol :
            symbols)
        {
            auto next =
                go(
                    states[i].items,
                    symbol
                );

            if(next.empty())
            {
                continue;
            }

            int target =
                findState(next);

            if(target == -1)
            {
                continue;
            }

            if(isNonTerminal(symbol))
            {
                goTo[
                {
                    (int)i,
                    symbol
                }] = target;
            }
            else
            {
                action[
                {
                    (int)i,
                    symbol
                }]
                    =
                    "s" +
                    std::to_string(
                        target
                    );
            }
        }

        // ---------------------
        // REDUCE / ACCEPT
        // ---------------------

        for(auto item :
            states[i].items)
        {
            if(item.dotPosition
                != item.rhs.size())
            {
                continue;
            }

            // ACCEPT

            if(item.lhs == "S'")
            {
                action[
                {
                    (int)i,
                    "$"
                }]
                    = "acc";

                continue;
            }

            // FIND PRODUCTION NUMBER

            int productionIndex =
                -1;

            for(size_t p = 0;
                p < grammar.productionList.size();
                p++)
            {
                if(grammar.productionList[p].first
                    != item.lhs)
                {
                    continue;
                }

                std::vector<std::string> rhs =
                    grammar.productionList[p].second;

                // normalize EPS production
                if(rhs.size() == 1 &&
                rhs[0] == "EPS")
                {
                    rhs.clear();
                }

                if(rhs == item.rhs)
                {
                    productionIndex =
                        (int)p;

                    break;
    }
}

            if(productionIndex == -1)
            {
                continue;
            }

            // FOLLOW(lhs)

            auto follow =
                ff.followSets[
                    item.lhs
                ];

            for(auto terminal :
                follow)
            {
                auto key =
                    std::make_pair(
                        (int)i,
                        terminal
                    );

                std::string reduceAction =
                    "r" +
                    std::to_string(
                        productionIndex
                    );

                // conflict detection

                if(
                    action.find(key)
                    != action.end()
                )
                {
                    std::cout
                        << "\nSLR CONFLICT @ state "
                        << i
                        << " symbol "
                        << terminal
                        << "\nExisting = "
                        << action[key]
                        << "\nNew = "
                        << reduceAction
                        << std::endl;
                }

                action[key] =
                    reduceAction;
            }
        }
    }
}
// =====================================
// PRINT STATES
// =====================================

void SLRTable::printStates()
{
    std::cout
        << "\n========== SLR STATES ==========\n";

    for(auto state :
        states)
    {
        std::cout
            << "\nSTATE "
            << state.id
            << "\n";

        for(auto item :
            state.items)
        {
            std::cout
                << item.lhs
                << " -> ";

            if(item.rhs.empty())
            {
                std::cout
                    << item.lhs
                    << " -> ."
                    << std::endl;

                continue;
            }

            for(int i = 0;
                i <= (int)item.rhs.size();
                i++)
            {
                if(i ==
                    item.dotPosition)
                {
                    std::cout
                        << ". ";
                }

                if(i <
                    item.rhs.size())
                {
                    std::cout
                        << item.rhs[i]
                        << " ";
                }
            }

            std::cout
                << std::endl;
        }
    }
}

// =====================================
// PRINT TABLE
// =====================================

void SLRTable::printTable()
{
    std::cout
        << "\n========== ACTION ==========\n";

    for(auto entry :
        action)
    {
        std::cout
            << "ACTION["
            << entry.first.first
            << ", "
            << entry.first.second
            << "] = "
            << entry.second
            << std::endl;
    }

    std::cout
        << "\n========== GOTO ==========\n";

    for(auto entry :
        goTo)
    {
        std::cout
            << "GOTO["
            << entry.first.first
            << ", "
            << entry.first.second
            << "] = "
            << entry.second
            << std::endl;
    }
}

