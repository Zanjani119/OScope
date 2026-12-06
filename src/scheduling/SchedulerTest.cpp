#include "algorithms/FCFS.h"

#include <iostream>
#include <vector>
#include <iomanip>

int main()
{
    std::vector<Process> processes = {
        {1, "P1", 0, 5, 1},
        {2, "P2", 2, 3, 2},
        {3, "P3", 4, 2, 3}
    };

    FCFS scheduler;
    ScheduleResult result = scheduler.schedule(processes);

    std::cout << "\nFCFS GANTT CHART\n";

    for (const auto& segment : result.timeline)
    {
        std::cout << "[" << segment.startTime
                  << "-" << segment.endTime << "] ";

        if (segment.pid == -1)
            std::cout << "Idle";
        else
            std::cout << segment.processName;

        std::cout << "\n";
    }

    std::cout << "\nPROCESS METRICS\n";

    std::cout << "PID\tCT\tTAT\tWT\tRT\n";

    for (const auto& metric : result.processMetrics)
    {
        std::cout << metric.pid << "\t"
                  << metric.completionTime << "\t"
                  << metric.turnaroundTime << "\t"
                  << metric.waitingTime << "\t"
                  << metric.responseTime << "\n";
    }

    std::cout << std::fixed << std::setprecision(2);

    std::cout << "\nAverage Waiting Time: "
              << result.averageWaitingTime << "\n";

    std::cout << "Average Turnaround Time: "
              << result.averageTurnaroundTime << "\n";

    std::cout << "Average Response Time: "
              << result.averageResponseTime << "\n";

    std::cout << "CPU Utilization: "
              << result.cpuUtilization << "%\n";

    return 0;
}