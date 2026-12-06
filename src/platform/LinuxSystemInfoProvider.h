
#ifndef LINUXSYSTEMINFOPROVIDER_H
#define LINUXSYSTEMINFOPROVIDER_H

#include "SystemInfoProvider.h"

#include <cstdint>
#include <chrono>
#include <vector>

class LinuxSystemInfoProvider : public SystemInfoProvider
{
public:
    SystemStats getSystemStats() override;

private:
    std::uint64_t previousTotalTicks = 0;
    std::uint64_t previousIdleTicks = 0;

    std::vector<std::uint64_t> previousCoreTotalTicks;
    std::vector<std::uint64_t> previousCoreIdleTicks;

    std::uint64_t previousPageFaults = 0;

    std::uint64_t previousBytesReceived = 0;
    std::uint64_t previousBytesSent = 0;

    std::chrono::steady_clock::time_point previousSampleTime;

    bool firstCpuReading = true;
    bool hasPreviousSample = false;
};

#endif
