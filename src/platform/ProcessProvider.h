
#ifndef PROCESSPROVIDER_H
#define PROCESSPROVIDER_H

#include <vector>

#include "../monitoring/processes/ProcessInfo.h"

class ProcessProvider
{
public:
    virtual ~ProcessProvider() = default;

    virtual std::vector<ProcessInfo> getProcesses() = 0;
};

#endif
