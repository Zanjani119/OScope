
#ifndef PAGEREPLACEMENTSTEP_H
#define PAGEREPLACEMENTSTEP_H

#include <vector>
#include <string>

struct PageReplacementStep
{
    int timeStep = 0;
    int requestedPage = -1;

    std::vector<int> frames;

    bool hit = false;
    bool pageFault = false;

    int evictedPage = -1;
    int replacedFrameIndex = -1;

    std::string explanation;
};

#endif
