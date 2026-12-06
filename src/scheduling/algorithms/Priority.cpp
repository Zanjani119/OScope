#include "Priority.h"
#include <algorithm>

ScheduleResult Priority::schedule(
    const std::vector<Process>& processes
) const
{
    ScheduleResult result;

    std::vector<Process> pending = processes;
    int currentTime = 0;

    while (!pending.empty())
    {
        int selectedIndex = -1;

        for (int i = 0; i < static_cast<int>(pending.size()); i++)
        {
            const Process& p = pending[i];

            if (p.arrivalTime > currentTime)
                continue;

            if (selectedIndex == -1 ||
                p.priority < pending[selectedIndex].priority ||
                (p.priority == pending[selectedIndex].priority &&
                 p.arrivalTime < pending[selectedIndex].arrivalTime))
            {
                selectedIndex = i;
            }
        }

        if (selectedIndex == -1)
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

        Process p = pending[selectedIndex];

        result.timeline.push_back({
            p.pid,
            p.name,
            currentTime,
            currentTime + p.burstTime
        });

        currentTime += p.burstTime;
        pending.erase(pending.begin() + selectedIndex);
    }

    calculateMetrics(processes, result);

    return result;
}