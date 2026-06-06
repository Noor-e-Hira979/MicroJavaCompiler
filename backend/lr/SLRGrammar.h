#pragma once

#include <map>
#include <vector>
#include <string>

class SLRGrammar
{
public:

    std::map<
        std::string,
        std::vector<
            std::vector<std::string>
        >
    > productions;

    std::vector<
        std::pair<
            std::string,
            std::vector<std::string>
        >
    > productionList;

    SLRGrammar();

    void loadGrammar();
};