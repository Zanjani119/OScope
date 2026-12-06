
#ifndef MACOSPROCESSPROVIDER_H
#define MACOSPROCESSPROVIDER_H

#include "ProcessProvider.h"

#include <vector>
#include <unordered_map>
#include <chrono>

class MacOSProcessProvider : public ProcessProvider
{
public:
    std::vector<ProcessInfo> getProcesses() override;

private:
    std::unordered_map<int, unsigned long long> previousCpuTimes;

    std::chrono::steady_clock::time_point previousSampleTime;

    bool hasPreviousSample = false;
};

#endif
