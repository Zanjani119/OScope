
#include "FIFO.h"

#include <queue>
#include <algorithm>
#include <stdexcept>

std::vector<PageReplacementStep> FIFO::simulate(
    const std::vector<int>& referenceString,
    int frameCount
) const
{
    if (frameCount <= 0)
        throw std::invalid_argument("Frame count must be positive.");

    std::vector<PageReplacementStep> steps;

    std::vector<int> frames(frameCount, -1);

    std::queue<int> fifoQueue;

    for (size_t i = 0; i < referenceString.size(); i++)
    {
        int requestedPage = referenceString[i];

        PageReplacementStep step;

        step.timeStep = static_cast<int>(i) + 1;
        step.requestedPage = requestedPage;

        // Check whether page already exists
        auto it = std::find(
            frames.begin(),
            frames.end(),
            requestedPage
        );

        if (it != frames.end())
        {
            // Page hit
            step.hit = true;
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

            if (emptyFrame != frames.end())
            {
                // Use an empty frame
                int index = static_cast<int>(
                    std::distance(frames.begin(), emptyFrame)
                );

                frames[index] = requestedPage;
                fifoQueue.push(requestedPage);

                step.explanation =
                    "Page " + std::to_string(requestedPage) +
                    " loaded into an empty frame.";
            }
            else
            {
                // Replace the oldest page
                int victimPage = fifoQueue.front();

                fifoQueue.pop();

                auto victim = std::find(
                    frames.begin(),
                    frames.end(),
                    victimPage
                );

                int index = static_cast<int>(
                    std::distance(frames.begin(), victim)
                );

                step.evictedPage = victimPage;
                step.replacedFrameIndex = index;

                frames[index] = requestedPage;

                fifoQueue.push(requestedPage);

                step.explanation =
                    "Page " + std::to_string(victimPage) +
                    " was replaced by page " +
                    std::to_string(requestedPage) +
                    " using FIFO.";
            }
        }

        if (step.hit)
        {
            step.explanation =
                "Page " + std::to_string(requestedPage) +
                " is already in memory. Page hit.";
        }

        // Save memory state after this request
        step.frames = frames;

        steps.push_back(step);
    }

    return steps;
}
