#include <stdio.h>

#include "Frost.h"

// one temperature for each day
#define DAY_COUNT 7

int main(void)
{
    // a week of frost, degrees Celsius
    const int week[DAY_COUNT] = {-6, -4, -9, -5, -3, -8, -7};

    // the warmest day of the week
    printf("Warmest: %d\n", getWarmest(week, DAY_COUNT));
    return 0;
}
