#ifndef PRIORITY_H
#define PRIORITY_H

#include "../Scheduler.h"

class Priority : public Scheduler
{
public:
    ScheduleResult schedule(
        const std::vector<Process>& processes
    ) const override;
};

#endif