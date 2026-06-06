#pragma once

#include <map>
#include <vector>
#include <string>

class Grammar
{
public:

    std::map<
        std::string,
        std::vector<std::vector<std::string>>
    > productions;

    Grammar();

    void loadGrammar();
};