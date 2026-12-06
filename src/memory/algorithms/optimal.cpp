
#include "Optimal.h"

#include <algorithm>
#include <stdexcept>
#include <string>

std::vector<PageReplacementStep> Optimal::simulate(
    const std::vector<int>& referenceString,
    int frameCount
) const
{
    if (frameCount <= 0)
        throw std::invalid_argument("Frame count must be positive.");

    std::vector<PageReplacementStep> steps;

    std::vector<int> frames(frameCount, -1);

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
                // Use empty frame
                index = static_cast<int>(
                    std::distance(frames.begin(), emptyFrame)
                );

                step.explanation =
                    "Page " + std::to_string(requestedPage) +
                    " loaded into an empty frame.";
            }
            else
            {
                int farthestUse = -1;

                index = 0;

                for (int frame = 0; frame < frameCount; frame++)
                {
                    int nextUse = -1;

                    for (size_t j = i + 1;
                         j < referenceString.size();
                         j++)
                    {
                        if (referenceString[j] == frames[frame])
                        {
                            nextUse = static_cast<int>(j);
                            break;
                        }
                    }

                    // Page never used again
                    if (nextUse == -1)
                    {
                        index = frame;
                        break;
                    }

                    if (nextUse > farthestUse)
                    {
                        farthestUse = nextUse;
                        index = frame;
                    }
                }

                step.evictedPage = frames[index];
                step.replacedFrameIndex = index;

                step.explanation =
                    "Page " + std::to_string(frames[index]) +
                    " was replaced because its next use is farthest in the future.";
            }

            frames[index] = requestedPage;
        }

        step.frames = frames;

        steps.push_back(step);
    }

    return steps;
}
