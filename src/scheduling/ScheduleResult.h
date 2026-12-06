#ifndef SCHEDULERESULT_H
#define SCHEDULERESULT_H

#include <string>
#include <vector>

struct GanttSegment
{
    int pid = -1;
    std::string processName;

    int startTime = 0;
    int endTime = 0;

    // PID -1 represents CPU idle time.
};

struct ProcessMetrics
{
    int pid = 0;
    std::string name;

    int completionTime = 0;
    int turnaroundTime = 0;
    int waitingTime = 0;
    int responseTime = 0;
};

struct ScheduleResult
{
    std::vector<GanttSegment> timeline;
    std::vector<ProcessMetrics> processMetrics;

    double averageWaitingTime = 0.0;
    double averageTurnaroundTime = 0.0;
    double averageResponseTime = 0.0;

    double cpuUtilization = 0.0;
    double throughput = 0.0;

    int contextSwitches = 0;
    int totalExecutionTime = 0;
};

#endif
