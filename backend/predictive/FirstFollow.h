#pragma once

#include <map>
#include <set>
#include <string>
#include <vector>

#include "Grammar.h"

class FirstFollow
{
private:
    Grammar grammar;

    bool isNonTerminal(
        const std::string& symbol
    );

public:

    std::map<
        std::string,
        std::set<std::string>
    > firstSets;

    std::map<
        std::string,
        std::set<std::string>
    > followSets;

    FirstFollow();

    // FIRST
    std::set<std::string> first(
        const std::string& symbol
    );

    void computeFirstSets();

    void printFirstSets();

    // FOLLOW

    std::set<std::string> firstOfSequence(
        const std::vector<std::string>& seq,
        int start
    );

    void computeFollowSets();

    void printFollowSets();
};