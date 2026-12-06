
#include "LRU.h"

#include <algorithm>
#include <stdexcept>
#include <string>

std::vector<PageReplacementStep> LRU::simulate(
    const std::vector<int>& referenceString,
    int frameCount
) const
{
    if (frameCount <= 0)
        throw std::invalid_argument("Frame count must be positive.");

    std::vector<PageReplacementStep> steps;

    std::vector<int> frames(frameCount, -1);

    // Stores the last access time of each frame
    std::vector<int> lastUsed(frameCount, -1);

    for (size_t i = 0; i < referenceString.size(); i++)
    {
        int requestedPage = referenceString[i];

        PageReplacementStep step;

        step.timeStep = static_cast<int>(i) + 1;
        step.requestedPage = requestedPage;

        auto pagePosition = std::find(
            frames.begin(),
            frames.end(),
            requestedPage
        );

        if (pagePosition != frames.end())
        {
            // Page hit
            step.hit = true;

            int index = static_cast<int>(
                std::distance(frames.begin(), pagePosition)
            );

            lastUsed[index] = static_cast<int>(i);

            step.explanation =
                "Page " + std::to_string(requestedPage) +
                " is already in memory. Page hit.";
        }
        else
        {
            // Page fault
            step.pageFault = true;

            auto emptyFrame = std::find(
                frames.begin(),
                frames.end(),
                -1
            );

            int index;

            if (emptyFrame != frames.end())
            {
                // Load into empty frame
                index = static_cast<int>(
                    std::distance(frames.begin(), emptyFrame)
                );

                step.explanation =
                    "Page " + std::to_string(requestedPage) +
                    " loaded into an empty frame.";
            }
            else
            {
                // Find least recently used frame
                index = static_cast<int>(
                    std::distance(
                        lastUsed.begin(),
                        std::min_element(
                            lastUsed.begin(),
                            lastUsed.end()
                        )
                    )
                );

                step.evictedPage = frames[index];
                step.replacedFrameIndex = index;

                step.explanation =
                    "Page " + std::to_string(frames[index]) +
                    " was replaced by page " +
                    std::to_string(requestedPage) +
                    " because it was least recently used.";
            }

            frames[index] = requestedPage;
            lastUsed[index] = static_cast<int>(i);
        }

        step.frames = frames;

        steps.push_back(step);
    }

    return steps;
}
