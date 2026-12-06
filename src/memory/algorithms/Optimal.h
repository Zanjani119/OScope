
#ifndef OPTIMAL_H
#define OPTIMAL_H

#include "../models/PageReplacementStep.h"

#include <vector>

class Optimal
{
public:
    std::vector<PageReplacementStep> simulate(
        const std::vector<int>& referenceString,
        int frameCount
    ) const;
};

#endif
