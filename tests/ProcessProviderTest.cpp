
#include "../src/platform/MacOSProcessProvider.h"

#include <iostream>
#include <iomanip>
#include <algorithm>
#include <thread>
#include <chrono>
#include <vector>

int main()
{
    MacOSProcessProvider provider;

    std::cout << "Collecting first process snapshot...\n";

    provider.getProcesses();

    std::cout << "Waiting for CPU measurements...\n";

    std::this_thread::sleep_for(
        std::chrono::seconds(1)
    );

    std::vector<ProcessInfo> processes =
        provider.getProcesses();

    // Sort processes by CPU usage.
    std::sort(
        processes.begin(),
        processes.end(),
        [](const ProcessInfo &a, const ProcessInfo &b)
        {
            return a.cpuUsage > b.cpuUsage;
        }
    );

    std::cout << "\n";
    std::cout << std::left
              << std::setw(35) << "PROCESS"
              << std::setw(12) << "PID"
              << std::setw(12) << "CPU %"
              << std::setw(15) << "MEMORY MB"
              << "THREADS\n";

    std::cout << std::string(85, '-') << "\n";

    int displayed = 0;

    for (const ProcessInfo &process : processes)
    {
        double memoryMB =
            process.memoryBytes / (1024.0 * 1024.0);

        std::cout << std::left
                  << std::setw(35) << process.name.substr(0, 34)
                  << std::setw(12) << process.pid
                  << std::setw(12) << std::fixed
                  << std::setprecision(2) << process.cpuUsage
                  << std::setw(15) << std::setprecision(2)
                  << memoryMB
                  << process.threadCount << "\n";

        displayed++;

        if (displayed >= 20)
            break;
    }

    std::cout << "\nTotal processes collected: "
              << processes.size() << "\n";

    return 0;
}
