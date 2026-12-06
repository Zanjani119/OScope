
#ifndef PROCESSMONITOR_H
#define PROCESSMONITOR_H

#include <vector>
#include <memory>

#include "processes/ProcessInfo.h"
#include "../platform/ProcessProvider.h"

class ProcessMonitor
{
public:
    explicit ProcessMonitor(std::unique_ptr<ProcessProvider> provider);

    std::vector<ProcessInfo> refreshProcesses();

    const std::vector<ProcessInfo>& getProcesses() const;

private:
    std::unique_ptr<ProcessProvider> provider;
    std::vector<ProcessInfo> processes;
};

#endif
