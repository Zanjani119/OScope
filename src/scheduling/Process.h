#ifndef PROCESS_H
#define PROCESS_H

#include <string>

struct Process
{
    int pid = 0;
    std::string name;

    int arrivalTime = 0;
    int burstTime = 0;
    int priority = 1;
};

#endif
