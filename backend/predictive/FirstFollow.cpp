#include "FirstFollow.h"
#include <iostream>

FirstFollow::FirstFollow()
{
}

bool FirstFollow::isNonTerminal(
    const std::string& symbol
)
{
    return grammar.productions.find(symbol)
        != grammar.productions.end();
}

// =====================================
// FIRST(symbol)
// =====================================

std::set<std::string>
FirstFollow::first(
    const std::string& symbol
)
{
    std::set<std::string> result;

    // =========================
    // EPSILON
    // =========================

    if (symbol == "EPS")
    {
        result.insert("EPS");
        return result;
    }

    // =========================
    // TERMINAL
    // =========================

    if (!isNonTerminal(symbol))
    {
        result.insert(symbol);
        return result;
    }

    // =========================
    // ALREADY COMPUTED
    // =========================

    if (firstSets.find(symbol)
        != firstSets.end())
    {
        return firstSets[symbol];
    }

    // Temporary insert to avoid recursion loops

    firstSets[symbol] = {};

    // =========================
    // FOR EACH PRODUCTION
    // =========================

    for (auto production :
         grammar.productions[symbol])
    {
        bool nullable = true;

        for (auto part : production)
        {
            auto partFirst = first(part);

            for (auto item : partFirst)
            {
                if (item != "EPS")
                {
                    result.insert(item);
                }
            }

            if (partFirst.find("EPS")
                == partFirst.end())
            {
                nullable = false;
                break;
            }
        }

        if (nullable)
        {
            result.insert("EPS");
        }
    }

    firstSets[symbol] = result;

    return result;
}

// =====================================
// COMPUTE ALL FIRST SETS
// =====================================

void FirstFollow::computeFirstSets()
{
    firstSets.clear();

    for (auto rule :
         grammar.productions)
    {
        first(rule.first);
    }
}

// =====================================
// FIRST OF SEQUENCE
// =====================================

std::set<std::string>
FirstFollow::firstOfSequence(
    const std::vector<std::string>& seq,
    int start
)
{
    std::set<std::string> result;

    bool nullable = true;

    for (int i = start;
         i < (int)seq.size();
         i++)
    {
        auto f = first(seq[i]);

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
// COMPUTE FOLLOW SETS
// =====================================

void FirstFollow::computeFollowSets()
{
    followSets.clear();

    // Start Symbol

    followSets["Program"].insert("$");

    bool changed = true;

    while (changed)
    {
        changed = false;

        for (auto rule :
             grammar.productions)
        {
            std::string A = rule.first;

            for (auto production :
                 rule.second)
            {
                for (int i = 0;
                     i < (int)production.size();
                     i++)
                {
                    std::string B =
                        production[i];

                    if (!isNonTerminal(B))
                    {
                        continue;
                    }

                    // =========================
                    // A -> α B β
                    // =========================

                    if (i + 1 < production.size())
                    {
                        auto firstBeta =
                            firstOfSequence(
                                production,
                                i + 1
                            );

                        for (auto x :
                             firstBeta)
                        {
                            if (x != "EPS")
                            {
                                if (
                                    followSets[B]
                                        .insert(x)
                                        .second
                                )
                                {
                                    changed = true;
                                }
                            }
                        }

                        if (
                            firstBeta.find("EPS")
                            != firstBeta.end()
                        )
                        {
                            for (auto x :
                                 followSets[A])
                            {
                                if (
                                    followSets[B]
                                        .insert(x)
                                        .second
                                )
                                {
                                    changed = true;
                                }
                            }
                        }
                    }

                    // =========================
                    // A -> α B
                    // =========================

                    else
                    {
                        for (auto x :
                             followSets[A])
                        {
                            if (
                                followSets[B]
                                    .insert(x)
                                    .second
                            )
                            {
                                changed = true;
                            }
                        }
                    }
                }
            }
        }
    }
}

// =====================================
// PRINT FIRST SETS
// =====================================

void FirstFollow::printFirstSets()
{
    std::cout
        << "\n========== FIRST SETS ==========\n";

    for (auto entry : firstSets)
    {
        std::cout
            << "FIRST("
            << entry.first
            << ") = { ";

        for (auto item :
             entry.second)
        {
            std::cout
                << item
                << " ";
        }

        std::cout
            << "}"
            << std::endl;
    }

    std::cout
        << "================================\n";
}

// =====================================
// PRINT FOLLOW SETS
// =====================================

void FirstFollow::printFollowSets()
{
    std::cout
        << "\n========== FOLLOW SETS ==========\n";

    for (auto entry : followSets)
    {
        std::cout
            << "FOLLOW("
            << entry.first
            << ") = { ";

        for (auto item :
             entry.second)
        {
            std::cout
                << item
                << " ";
        }

        std::cout
            << "}"
            << std::endl;
    }

    std::cout
        << "=================================\n";
}