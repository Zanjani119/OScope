#include "SJF.h"
#include <algorithm>

ScheduleResult SJF::schedule(
    const std::vector<Process>& processes
) const
{
    ScheduleResult result;

    std::vector<Process> pending = processes;
    int currentTime = 0;

    while (!pending.empty())
    {
        int shortestIndex = -1;

        for (int i = 0; i < static_cast<int>(pending.size()); i++)
        {
            const Process& p = pending[i];

            if (p.arrivalTime > currentTime)
                continue;

            if (shortestIndex == -1 ||
                p.burstTime < pending[shortestIndex].burstTime ||
                (p.burstTime == pending[shortestIndex].burstTime &&
                 p.arrivalTime < pending[shortestIndex].arrivalTime))
            {
                shortestIndex = i;
            }
        }

        if (shortestIndex == -1)
        {
            int nextArrival = pending[0].arrivalTime;

            for (const auto& p : pending)
                nextArrival = std::min(nextArrival, p.arrivalTime);

            result.timeline.push_back({
                -1, "Idle", currentTime, nextArrival
            });

            currentTime = nextArrival;
            continue;
        }

        Process p = pending[shortestIndex];

        result.timeline.push_back({
            p.pid,
            p.name,
            currentTime,
            currentTime + p.burstTime
        });

        currentTime += p.burstTime;
        pending.erase(pending.begin() + shortestIndex);
    }

    calculateMetrics(processes, result);
    return result;
}