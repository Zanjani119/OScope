
#ifndef FCFS_H
#define FCFS_H

#include "../Scheduler.h"

class FCFS : public Scheduler
{
public:
    ScheduleResult schedule(
        const std::vector<Process>& processes
    ) const override;
};

#endif
