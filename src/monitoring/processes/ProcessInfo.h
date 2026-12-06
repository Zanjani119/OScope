
#ifndef PROCESSINFO_H
#define PROCESSINFO_H

#include <cstdint>
#include <string>

struct ProcessInfo
{
    int pid = 0;

    std::string name;

    double cpuUsage = 0.0;

    std::uint64_t memoryBytes = 0;

    std::uint32_t threadCount = 0;
};

#endif
