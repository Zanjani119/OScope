#include "algorithms/RoundRobin.h"

#include <iostream>
#include <vector>
#include <iomanip>

int main()
{
    std::vector<Process> processes = {
        {1, "P1", 0, 5, 1},
        {2, "P2", 1, 4, 2},
        {3, "P3", 2, 2, 3}
    };

    int quantum = 2;

    RoundRobin scheduler(quantum);

    ScheduleResult result = scheduler.schedule(processes);

    std::cout << "\nROUND ROBIN SCHEDULING\n";
    std::cout << "Time Quantum: " << quantum << "\n\n";

    for (const auto& s : result.timeline)
    {
        std::cout << s.processName << " ["
                  << s.startTime << "-"
                  << s.endTime << "]\n";
    }

    std::cout << "\nPROCESS METRICS\n";

    for (const auto& m : result.processMetrics)
    {
        std::cout << m.name
                  << " | CT: " << m.completionTime
                  << " | TAT: " << m.turnaroundTime
                  << " | WT: " << m.waitingTime
                  << " | RT: " << m.responseTime
                  << "\n";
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
}