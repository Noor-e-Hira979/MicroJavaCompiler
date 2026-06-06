#pragma once

#include <map>
#include <vector>
#include <string>
#include <set>

#include "Grammar.h"
#include "FirstFollow.h"

class ParseTable
{
private:

    Grammar grammar;
    FirstFollow ff;

public:

    std::map<
        std::pair<std::string, std::string>,
        std::vector<std::string>
    > table;

    ParseTable();

    std::set<std::string> firstOfProduction(
        const std::vector<std::string>& production
    );

    void build();

    void print();

    void testLookup(
        const std::string& nonTerminal,
        const std::string& terminal
    );

    // ==========================
    // NEW
    // ==========================

    bool isNonTerminal(
        const std::string& symbol
    );

    bool hasEntry(
        const std::string& nonTerminal,
        const std::string& terminal
    );

    std::vector<std::string> getProduction(
        const std::string& nonTerminal,
        const std::string& terminal
    );
};