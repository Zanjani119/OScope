
#include "ProcessMonitor.h"

ProcessMonitor::ProcessMonitor()
{
}

std::vector<ProcessInfo> ProcessMonitor::refreshProcesses()
{
    processes = provider.getProcesses();

    return processes;
}

const std::vector<ProcessInfo>& ProcessMonitor::getProcesses() const
{
    return processes;
}
