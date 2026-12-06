
#include "../MemorySimulator.h"

#include <iostream>
#include <vector>

int main()
{
    MemorySimulator simulator;

    std::vector<int> referenceString = {
        7, 0, 1, 2, 0, 3, 0, 4, 2, 3, 0, 3, 2
    };

    int frameCount = 3;

    MemorySimulationResult result = simulator.run(
        referenceString,
        frameCount,
        ReplacementAlgorithm::OPTIMAL

    );

    std::cout << "OPTIMAL PAGE REPLACEMENT\n";
    std::cout << "--------------------------\n";

    for (const auto& step : result.steps)
    {
        std::cout << "Page " << step.requestedPage
                  << (step.hit ? " | HIT" : " | FAULT");

        if (step.evictedPage != -1)
        {
            std::cout << " | Replaced: " << step.evictedPage;
        }

        std::cout << " | Frames: ";

        for (int page : step.frames)
        {
            if (page == -1)
                std::cout << "- ";
            else
                std::cout << page << " ";
        }

        std::cout << "\n";
    }

    std::cout << "\nTotal Hits: "
              << result.totalHits << "\n";

    std::cout << "Total Page Faults: "
              << result.totalFaults << "\n";

    std::cout << "Hit Ratio: "
              << result.hitRatio * 100 << "%\n";

    std::cout << "Fault Ratio: "
              << result.faultRatio * 100 << "%\n";

    return 0;
}
