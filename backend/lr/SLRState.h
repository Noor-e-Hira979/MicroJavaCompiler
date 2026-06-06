#pragma once

#include <set>

#include "LRItem.h"

struct SLRState
{
    int id;

    std::set<LRItem> items;

    bool operator==(const SLRState& other) const
    {
        return items == other.items;
    }
};