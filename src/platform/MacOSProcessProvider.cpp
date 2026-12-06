
#include "MacOSProcessProvider.h"
#include <sys/mount.h>
#include <sys/statvfs.h>

#include <libproc.h>
#include <sys/proc_info.h>

#include <vector>
#include <chrono>

std::vector<ProcessInfo> MacOSProcessProvider::getProcesses()
{
    std::vector<ProcessInfo> processes;

    auto currentSampleTime = std::chrono::steady_clock::now();

    double elapsedSeconds = 0.0;

    if (hasPreviousSample)
    {
        elapsedSeconds =
            std::chrono::duration<double>(
                currentSampleTime - previousSampleTime
            ).count();
    }

    int processCount = proc_listpids(
        PROC_ALL_PIDS,
        0,
        nullptr,
        0
    );

    if (processCount <= 0)
        return processes;

    std::vector<pid_t> processIds(
        static_cast<std::size_t>(processCount) + 1
    );

    int bytesReturned = proc_listpids(
        PROC_ALL_PIDS,
        0,
        processIds.data(),
        static_cast<int>(processIds.size() * sizeof(pid_t))
    );

    if (bytesReturned <= 0)
        return processes;

    std::size_t actualCount =
        static_cast<std::size_t>(bytesReturned) / sizeof(pid_t);

    std::unordered_map<int, unsigned long long> currentCpuTimes;

    for (std::size_t i = 0; i < actualCount; i++)
    {
        pid_t pid = processIds[i];

        if (pid <= 0)
            continue;

        ProcessInfo process;
        process.pid = pid;

        // Retrieve process name.
        char processName[PROC_PIDPATHINFO_MAXSIZE] = {};

        int nameLength = proc_name(
            pid,
            processName,
            sizeof(processName)
        );

        if (nameLength > 0)
            process.name = processName;
        else
            process.name = "Unknown";

        // Retrieve process memory, threads and CPU time.
        struct proc_taskinfo taskInfo {};

        int taskInfoSize = proc_pidinfo(
            pid,
            PROC_PIDTASKINFO,
            0,
            &taskInfo,
            sizeof(taskInfo)
        );

        if (taskInfoSize == sizeof(taskInfo))
        {
            process.memoryBytes = taskInfo.pti_resident_size;

            process.threadCount = taskInfo.pti_threadnum;

            unsigned long long currentCpuTime =
                taskInfo.pti_total_user +
                taskInfo.pti_total_system;

            currentCpuTimes[pid] = currentCpuTime;

            auto previous = previousCpuTimes.find(pid);

            if (previous != previousCpuTimes.end()
                && elapsedSeconds > 0.0
                && currentCpuTime >= previous->second)
            {
                unsigned long long cpuDifference =
                    currentCpuTime - previous->second;

                process.cpuUsage =
                    (static_cast<double>(cpuDifference)
                    / 1000000000.0)
                    / elapsedSeconds * 100.0;
            }
        }

        processes.push_back(process);
    }

    previousCpuTimes = std::move(currentCpuTimes);
    previousSampleTime = currentSampleTime;
    hasPreviousSample = true;

    return processes;
}
