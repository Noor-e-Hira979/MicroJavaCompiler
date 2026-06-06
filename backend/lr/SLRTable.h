#pragma once

#include <vector>
#include <map>
#include <set>
#include <string>

#include "SLRGrammar.h"
#include "SLRState.h"

#include "../predictive/FirstFollow.h"

class SLRTable
{
public:

    SLRGrammar grammar;

    FirstFollow ff;

    std::vector<SLRState> states;

    // ACTION[state, terminal]
    std::map<
        std::pair<int,std::string>,
        std::string
    > action;

    // GOTO[state, nonterminal]
    std::map<
        std::pair<int,std::string>,
        int
    > goTo;

    SLRTable();

    void build();

    void printStates();

    void printTable();

private:

    std::set<LRItem> closure(
        std::set<LRItem> items
    );

    std::set<LRItem> go(
        std::set<LRItem> items,
        const std::string& symbol
    );

    int findState(
        const std::set<LRItem>& items
    );

    bool isNonTerminal(
        const std::string& symbol
    );

    std::set<std::string> getAllSymbols();
};