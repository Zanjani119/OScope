#include "Scheduler.h"

#include <algorithm>
#include <unordered_map>
#include <limits>

void Scheduler::calculateMetrics(
    const std::vector<Process>& processes,
    ScheduleResult& result
)
{
    result.processMetrics.clear();

    if (processes.empty() || result.timeline.empty())
        return;

    std::unordered_map<int, int> firstStart;
    std::unordered_map<int, int> completion;

    int totalBurst = 0;
    int totalTime = result.timeline.back().endTime;

    for (const Process& process : processes)
        totalBurst += process.burstTime;

    for (const GanttSegment& segment : result.timeline)
    {
        if (segment.pid == -1)
            continue;

        if (firstStart.find(segment.pid) == firstStart.end())
            firstStart[segment.pid] = segment.startTime;

        completion[segment.pid] = segment.endTime;
    }

    double totalWaiting = 0;
    double totalTurnaround = 0;
    double totalResponse = 0;

    for (const Process& process : processes)
    {
        if (completion.find(process.pid) == completion.end())
            continue;

        ProcessMetrics metrics;

        metrics.pid = process.pid;
        metrics.name = process.name;

        metrics.completionTime = completion[process.pid];

        metrics.turnaroundTime =
            metrics.completionTime - process.arrivalTime;

        metrics.waitingTime =
            metrics.turnaroundTime - process.burstTime;

        metrics.responseTime =
            firstStart[process.pid] - process.arrivalTime;

        totalWaiting += metrics.waitingTime;
        totalTurnaround += metrics.turnaroundTime;
        totalResponse += metrics.responseTime;

        result.processMetrics.push_back(metrics);
    }

    const int count = static_cast<int>(result.processMetrics.size());

    if (count == 0 || totalTime <= 0)
        return;

    result.averageWaitingTime = totalWaiting / count;
    result.averageTurnaroundTime = totalTurnaround / count;
    result.averageResponseTime = totalResponse / count;

    result.cpuUtilization =
        (static_cast<double>(totalBurst) / totalTime) * 100.0;

    result.throughput =
        static_cast<double>(count) / totalTime;

    result.totalExecutionTime = totalTime;

    result.contextSwitches = 0;

    for (size_t i = 1; i < result.timeline.size(); ++i)
    {
        int previousPID = result.timeline[i - 1].pid;
        int currentPID = result.timeline[i].pid;

        if (previousPID != -1 &&
            currentPID != -1 &&
            previousPID != currentPID)
        {
            result.contextSwitches++;
        }
    }
}