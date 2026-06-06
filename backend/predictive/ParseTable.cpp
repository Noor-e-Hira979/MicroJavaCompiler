#include "ParseTable.h"
#include <iostream>

ParseTable::ParseTable()
{
    ff.computeFirstSets();
    ff.computeFollowSets();
}

// =====================================
// FIRST OF A PRODUCTION
// Example:
// Expr -> Term ExprTail
// =====================================

std::set<std::string>
ParseTable::firstOfProduction(
    const std::vector<std::string>& production
)
{
    std::set<std::string> result;

    bool nullable = true;

    for (auto symbol : production)
    {
        auto f = ff.first(symbol);

        for (auto item : f)
        {
            if (item != "EPS")
            {
                result.insert(item);
            }
        }

        if (f.find("EPS") == f.end())
        {
            nullable = false;
            break;
        }
    }

    if (nullable)
    {
        result.insert("EPS");
    }

    return result;
}

// =====================================
// BUILD PARSE TABLE
// =====================================

void ParseTable::build()
{
    for (auto rule : grammar.productions)
    {
        std::string nonTerminal =
            rule.first;

        for (auto production :
             rule.second)
        {
            auto firstSet =
                firstOfProduction(
                    production
                );

            // FIRST(alpha)

            for (auto terminal :
                 firstSet)
            {
                if (terminal == "EPS")
                    continue;

                table[
                    {
                        nonTerminal,
                        terminal
                    }
                ] = production;
            }

            // EPS case

            if (firstSet.find("EPS")
                != firstSet.end())
            {
                for (auto follow :
                     ff.followSets[
                         nonTerminal
                     ])
                {
                    table[
                        {
                            nonTerminal,
                            follow
                        }
                    ] = production;
                }
            }
        }
    }
}

// =====================================
// PRINT PARSE TABLE
// =====================================

void ParseTable::print()
{
    std::cout
        << "\n========== PARSE TABLE ==========\n";

    for (auto entry : table)
    {
        std::cout
            << "M["
            << entry.first.first
            << ", "
            << entry.first.second
            << "] = ";

        for (auto symbol :
             entry.second)
        {
            std::cout
                << symbol
                << " ";
        }

        std::cout
            << std::endl;
    }

    std::cout
        << "=================================\n";
}
// =====================================
// TEST LOOKUP
// =====================================

void ParseTable::testLookup(
    const std::string& nonTerminal,
    const std::string& terminal
)
{
    auto key =
        std::make_pair(
            nonTerminal,
            terminal
        );

    if (table.find(key) == table.end())
    {
        std::cout
            << "\nNo entry found for M["
            << nonTerminal
            << ", "
            << terminal
            << "]"
            << std::endl;

        return;
    }

    std::cout
        << "\nM["
        << nonTerminal
        << ", "
        << terminal
        << "] = ";

    for (auto symbol : table[key])
    {
        std::cout
            << symbol
            << " ";
    }

    std::cout << std::endl;
}

// =====================================
// CHECK NON TERMINAL
// =====================================

bool ParseTable::isNonTerminal(
    const std::string& symbol
)
{
    return grammar.productions.find(symbol)
        != grammar.productions.end();
}

// =====================================
// TABLE ENTRY EXISTS ?
// =====================================

bool ParseTable::hasEntry(
    const std::string& nonTerminal,
    const std::string& terminal
)
{
    return table.find(
        {
            nonTerminal,
            terminal
        }
    ) != table.end();
}

// =====================================
// GET PRODUCTION
// =====================================

std::vector<std::string>
ParseTable::getProduction(
    const std::string& nonTerminal,
    const std::string& terminal
)
{
    return table[
        {
            nonTerminal,
            terminal
        }
    ];
}