
#ifndef MACOSSYSTEMINFOPROVIDER_H
#define MACOSSYSTEMINFOPROVIDER_H

#include "SystemInfoProvider.h"

#include <vector>
#include <cstdint>
#include <chrono>

class MacOSSystemInfoProvider : public SystemInfoProvider
{
public:
    SystemStats getSystemStats() override;

private:
    // CPU history
    unsigned long long previousTotalTicks = 0;
    unsigned long long previousUserTicks = 0;
    unsigned long long previousSystemTicks = 0;
    unsigned long long previousIdleTicks = 0;

    std::vector<unsigned long long> previousCoreTotalTicks;
    std::vector<unsigned long long> previousCoreIdleTicks;

    bool firstCpuReading = true;

    // Memory history
    std::uint64_t previousPageFaults = 0;
    std::chrono::steady_clock::time_point previousMemorySampleTime;
    bool hasPreviousMemorySample = false;

    // Network history
    std::uint64_t previousBytesReceived = 0;
    std::uint64_t previousBytesSent = 0;

    std::chrono::steady_clock::time_point previousNetworkSampleTime;
    bool hasPreviousNetworkSample = false;
};

#endif
