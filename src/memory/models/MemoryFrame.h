
#ifndef MEMORYFRAME_H
#define MEMORYFRAME_H

struct MemoryFrame
{
    int frameNumber;
    int pageNumber;

    explicit MemoryFrame(int number = 0)
        : frameNumber(number),
          pageNumber(-1)
    {
    }

    bool isEmpty() const
    {
        return pageNumber == -1;
    }
};

#endif
