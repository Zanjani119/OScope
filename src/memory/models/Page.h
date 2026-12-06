
#ifndef PAGE_H
#define PAGE_H

struct Page
{
    int pageNumber;

    explicit Page(int number = 0)
        : pageNumber(number)
    {
    }
};

#endif
