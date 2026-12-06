
#include "FCFS.h"

#include <algorithm>

ScheduleResult FCFS::schedule(
    const std::vector<Process>& processes
) const
{
    ScheduleResult result;

    if (processes.empty())
        return result;

    std::vector<Process> sortedProcesses = processes;

    std::stable_sort(
        sortedProcesses.begin(),
        sortedProcesses.end(),
        [](const Process& a, const Process& b)
        {
            if (a.arrivalTime != b.arrivalTime)
                return a.arrivalTime < b.arrivalTime;

            return a.pid < b.pid;
        }
    );

    int currentTime = 0;

    for (const Process& process : sortedProcesses)
    {
        if (currentTime < process.arrivalTime)
        {
            result.timeline.push_back({
                -1,
                "Idle",
                currentTime,
                process.arrivalTime
            });

            currentTime = process.arrivalTime;
        }

        int startTime = currentTime;
        int endTime = startTime + process.burstTime;

        result.timeline.push_back({
            process.pid,
            process.name,
            startTime,
            endTime
        });

        currentTime = endTime;
    }

    calculateMetrics(processes, result);

    return result;
}
