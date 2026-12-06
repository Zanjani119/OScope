
#ifndef FIFO_H
#define FIFO_H

#include "../models/PageReplacementStep.h"

#include <vector>

class FIFO
{
public:
    std::vector<PageReplacementStep> simulate(
        const std::vector<int>& referenceString,
        int frameCount
    ) const;
};

#endif
