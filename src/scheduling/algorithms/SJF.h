#ifndef SJF_H
#define SJF_H

#include "../Scheduler.h"

class SJF : public Scheduler
{
public:
    ScheduleResult schedule(
        const std::vector<Process>& processes
    ) const override;
};

#endif