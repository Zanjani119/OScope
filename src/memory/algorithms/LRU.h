
#ifndef LRU_H
#define LRU_H

#include "../models/PageReplacementStep.h"

#include <vector>

class LRU
{
public:
    std::vector<PageReplacementStep> simulate(
        const std::vector<int>& referenceString,
        int frameCount
    ) const;
};

#endif
