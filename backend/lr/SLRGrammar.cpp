#include "SLRGrammar.h"

#include "../predictive/Grammar.h"

SLRGrammar::SLRGrammar()
{
    loadGrammar();
}

void SLRGrammar::loadGrammar()
{
    Grammar g;

    productions =
        g.productions;

    productionList.push_back(
    {
        "S'",
        {"Program"}
    });

    for(auto rule : productions)
    {
        for(auto prod : rule.second)
        {
            productionList.push_back(
            {
                rule.first,
                prod
            });
        }
    }
}