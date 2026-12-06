
#include "MemorySimulator.h"

#include "algorithms/FIFO.h"
#include "algorithms/LRU.h"
#include "algorithms/Optimal.h"

#include <stdexcept>

MemorySimulationResult MemorySimulator::run(
    const std::vector<int>& referenceString,
    int frameCount,
    ReplacementAlgorithm algorithm
) const
{
    if (referenceString.empty())
        throw std::invalid_argument("Reference string cannot be empty.");

    if (frameCount <= 0)
        throw std::invalid_argument("Frame count must be positive.");

    for (int page : referenceString)
    {
        if (page < 0)
            throw std::invalid_argument(
                "Page numbers cannot be negative."
            );
    }

    std::vector<PageReplacementStep> steps;

    switch (algorithm)
{
    case ReplacementAlgorithm::FIFO:
    {
        FIFO scheduler;
        steps = scheduler.simulate(referenceString, frameCount);
        break;
    }

    case ReplacementAlgorithm::LRU:
    {
        LRU scheduler;
        steps = scheduler.simulate(referenceString, frameCount);
        break;
    }

    case ReplacementAlgorithm::OPTIMAL:
    {
        Optimal scheduler;
        steps = scheduler.simulate(referenceString, frameCount);
        break;
    }
}

    MemorySimulationResult result;

    result.steps = steps;

    for (const auto& step : steps)
    {
        if (step.hit)
            result.totalHits++;

        if (step.pageFault)
            result.totalFaults++;
    }

    int totalReferences = static_cast<int>(referenceString.size());

    result.hitRatio =
        static_cast<double>(result.totalHits) / totalReferences;

    result.faultRatio =
        static_cast<double>(result.totalFaults) / totalReferences;

    return result;
}
