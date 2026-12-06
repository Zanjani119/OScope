
#ifndef MEMORYSIMULATOR_H
#define MEMORYSIMULATOR_H

#include "models/PageReplacementStep.h"

#include <vector>
#include <string>

enum class ReplacementAlgorithm
{
    FIFO,
    LRU,
    OPTIMAL
};

struct MemorySimulationResult
{
    std::vector<PageReplacementStep> steps;

    int totalHits = 0;
    int totalFaults = 0;

    double hitRatio = 0.0;
    double faultRatio = 0.0;
};

class MemorySimulator
{
public:
    MemorySimulationResult run(
        const std::vector<int>& referenceString,
        int frameCount,
        ReplacementAlgorithm algorithm
    ) const;
};

#endif
