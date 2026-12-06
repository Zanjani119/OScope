#include "algorithms/SJF.h"
#include <iostream>
#include <vector>
#include <iomanip>

int main()
{
    std::vector<Process> processes = {
        {1, "P1", 0, 7, 1},
        {2, "P2", 2, 4, 2},
        {3, "P3", 4, 1, 3},
        {4, "P4", 5, 4, 4}
    };

    SJF scheduler;
    ScheduleResult result = scheduler.schedule(processes);

    for (const auto& s : result.timeline)
        std::cout << s.processName << " [" << s.startTime
                  << "-" << s.endTime << "]\n";

    std::cout << "\nAverage Waiting Time: "
              << result.averageWaitingTime << "\n";

    std::cout << "Average Turnaround Time: "
              << result.averageTurnaroundTime << "\n";

    std::cout << "Average Response Time: "
              << result.averageResponseTime << "\n";
}