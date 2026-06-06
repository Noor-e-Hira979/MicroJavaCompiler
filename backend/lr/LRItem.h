#pragma once

#include <string>
#include <vector>

struct LRItem
{
    std::string lhs;

    std::vector<std::string> rhs;

    int dotPosition;

    bool operator<(const LRItem& other) const
    {
        if(lhs != other.lhs)
            return lhs < other.lhs;

        if(rhs != other.rhs)
            return rhs < other.rhs;

        return dotPosition < other.dotPosition;
    }

    bool operator==(const LRItem& other) const
    {
        return lhs == other.lhs &&
               rhs == other.rhs &&
               dotPosition == other.dotPosition;
    }
};