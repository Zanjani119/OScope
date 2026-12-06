#ifndef SCHEDULER_H
#define SCHEDULER_H

#include "Process.h"
#include "ScheduleResult.h"

#include <vector>

class Scheduler
{
public:
    virtual ~Scheduler() = default;

    virtual ScheduleResult schedule(
        const std::vector<Process>& processes
    ) const = 0;

protected:
    static void calculateMetrics(
        const std::vector<Process>& processes,
        ScheduleResult& result
    );
};

#endif