
#ifndef MACOSPROCESSPROVIDER_H
#define MACOSPROCESSPROVIDER_H

#include <vector>
#include <unordered_map>
#include <chrono>

#include "../monitoring/processes/ProcessInfo.h"

class MacOSProcessProvider
{
public:
    std::vector<ProcessInfo> getProcesses();

private:
    std::unordered_map<int, unsigned long long> previousCpuTimes;

    std::chrono::steady_clock::time_point previousSampleTime;

    bool hasPreviousSample = false;
};

#endif
