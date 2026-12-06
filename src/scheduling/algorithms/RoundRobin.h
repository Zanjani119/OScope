#ifndef ROUNDROBIN_H
#define ROUNDROBIN_H

#include "../Scheduler.h"

class RoundRobin : public Scheduler
{
public:
    explicit RoundRobin(int timeQuantum = 2);

    ScheduleResult schedule(
        const std::vector<Process>& processes
    ) const override;

private:
    int timeQuantum;
};

#endif