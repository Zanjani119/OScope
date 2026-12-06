
#ifndef SYSTEMINFOPROVIDER_H
#define SYSTEMINFOPROVIDER_H

#include "../monitoring/SystemStats.h"

class SystemInfoProvider
{
public:
    virtual ~SystemInfoProvider() = default;

    virtual SystemStats getSystemStats() = 0;
};

#endif