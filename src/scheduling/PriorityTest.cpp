#include "algorithms/Priority.h"
#include <iostream>
#include <vector>

int main()
{
    std::vector<Process> processes = {
        {1, "P1", 0, 7, 3},
        {2, "P2", 2, 4, 1},
        {3, "P3", 4, 1, 4},
        {4, "P4", 5, 4, 2}
    };

    Priority scheduler;
    ScheduleResult result = scheduler.schedule(processes);

    std::cout << "\nPRIORITY SCHEDULING\n";

    for (const auto& s : result.timeline)
    {
        std::cout << s.processName << " ["
                  << s.startTime << "-"
                  << s.endTime << "]\n";
    }

    std::cout << "\nAverage Waiting Time: "
              << result.averageWaitingTime << "\n";

    std::cout << "Average Turnaround Time: "
              << result.averageTurnaroundTime << "\n";

    std::cout << "Average Response Time: "
              << result.averageResponseTime << "\n";
}