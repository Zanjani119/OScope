#include "RoundRobin.h"

#include <algorithm>
#include <queue>

RoundRobin::RoundRobin(int timeQuantum)
    : timeQuantum(timeQuantum > 0 ? timeQuantum : 2)
{
}

ScheduleResult RoundRobin::schedule(
    const std::vector<Process>& processes
) const
{
    ScheduleResult result;

    if (processes.empty())
        return result;

    std::vector<Process> sorted = processes;

    std::stable_sort(
        sorted.begin(),
        sorted.end(),
        [](const Process& a, const Process& b)
        {
            if (a.arrivalTime != b.arrivalTime)
                return a.arrivalTime < b.arrivalTime;

            return a.pid < b.pid;
        }
    );

    std::queue<int> readyQueue;
    std::vector<int> remaining;

    for (const auto& p : sorted)
        remaining.push_back(p.burstTime);

    int currentTime = 0;
    int nextProcess = 0;

    while (nextProcess < static_cast<int>(sorted.size()) ||
           !readyQueue.empty())
    {
        if (readyQueue.empty())
        {
            if (currentTime < sorted[nextProcess].arrivalTime)
            {
                result.timeline.push_back({
                    -1,
                    "Idle",
                    currentTime,
                    sorted[nextProcess].arrivalTime
                });

                currentTime = sorted[nextProcess].arrivalTime;
            }

            while (nextProcess < static_cast<int>(sorted.size()) &&
                   sorted[nextProcess].arrivalTime <= currentTime)
            {
                readyQueue.push(nextProcess);
                nextProcess++;
            }
        }

        int index = readyQueue.front();
        readyQueue.pop();

        int executionTime = std::min(
            timeQuantum,
            remaining[index]
        );

        int startTime = currentTime;
        int endTime = currentTime + executionTime;

        result.timeline.push_back({
            sorted[index].pid,
            sorted[index].name,
            startTime,
            endTime
        });

        currentTime = endTime;
        remaining[index] -= executionTime;

        while (nextProcess < static_cast<int>(sorted.size()) &&
               sorted[nextProcess].arrivalTime <= currentTime)
        {
            readyQueue.push(nextProcess);
            nextProcess++;
        }

        if (remaining[index] > 0)
            readyQueue.push(index);
    }

    calculateMetrics(processes, result);

    return result;
}