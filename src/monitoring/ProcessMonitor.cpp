
#include "ProcessMonitor.h"

#include <utility>

ProcessMonitor::ProcessMonitor(std::unique_ptr<ProcessProvider> provider)
    : provider(std::move(provider))
{
}

std::vector<ProcessInfo> ProcessMonitor::refreshProcesses()
{
    if (!provider)
        return processes;

    processes = provider->getProcesses();

    return processes;
}

const std::vector<ProcessInfo>& ProcessMonitor::getProcesses() const
{
    return processes;
}
