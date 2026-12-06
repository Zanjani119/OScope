
#ifndef PROCESSMONITOR_H
#define PROCESSMONITOR_H

#include <vector>

#include "processes/ProcessInfo.h"
#include "../platform/MacOSProcessProvider.h"

class ProcessMonitor
{
public:
    ProcessMonitor();

    std::vector<ProcessInfo> refreshProcesses();

    const std::vector<ProcessInfo>& getProcesses() const;

private:
    MacOSProcessProvider provider;

    std::vector<ProcessInfo> processes;
};

#endif

#ifndef PROCESSMONITOR_H
#define PROCESSMONITOR_H

#include <vector>

#include "processes/ProcessInfo.h"
#include "../platform/MacOSProcessProvider.h"

class ProcessMonitor
{
public:
    ProcessMonitor();

    std::vector<ProcessInfo> refreshProcesses();

    const std::vector<ProcessInfo>& getProcesses() const;

private:
    MacOSProcessProvider provider;
    std::vector<ProcessInfo> processes;
};

#endif
