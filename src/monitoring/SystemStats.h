
#ifndef SYSTEMSTATS_H
#define SYSTEMSTATS_H

#include <cstdint>
#include <vector>

struct SystemStats
{
    // CPU
    double cpuUsage = 0.0;
    double userCpuUsage = 0.0;
    double systemCpuUsage = 0.0;
    double idleCpuUsage = 0.0;

    std::vector<double> perCoreUsage;

    // Memory
    double memoryUsage = 0.0;
    double usedMemoryGB = 0.0;
    double totalMemoryGB = 0.0;
    double freeMemoryGB = 0.0;
    double compressedMemoryGB = 0.0;
    double pageFaultsPerSecond = 0.0;

    // Disk
    double diskUsage = 0.0;
    double usedDiskGB = 0.0;
    double totalDiskGB = 0.0;

    // Network
    double downloadSpeedMBps = 0.0;
    double uploadSpeedMBps = 0.0;

    std::uint64_t bytesReceived = 0;
    std::uint64_t bytesSent = 0;

    std::uint64_t packetsReceived = 0;
    std::uint64_t packetsSent = 0;

    std::uint64_t receiveErrors = 0;
    std::uint64_t transmitErrors = 0;
    std::uint64_t droppedPackets = 0;
};

#endif
