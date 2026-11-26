#include "count_ones.hpp"

#include <iostream>

int count_ones_nonrec()
{
    int count = 0;                 // (1)
    int prev = -1;                 // (2)
    int x = -1;                    // (3)

    while (x != 0 || prev != 0)    // (4)
    {
        prev = x;                  // (5)
        std::cin >> x;             // (6)
        if (x == 1)                // (7)
            count += 1;            // (8)
    }

    return count;                  // (9)
}

int count_ones_rec()
{
    int x;
    std::cin >> x;                 // (1)

    if (x == 0)                    // (2)
    {
        std::cin >> x;             // (3)
        if (x == 0)                // (4)
            return 0;              // (5)
    }

    int r = count_ones_rec();      // (6)
    return r + (x == 1 ? 1 : 0);   // (7)
}