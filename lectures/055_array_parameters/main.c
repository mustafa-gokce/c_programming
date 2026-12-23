#include <stdio.h>

#include "Rain.h"

#define DAY_COUNT 7 // days of the week

int main(void)
{
    // rain in mm, one value for each day
    const int rain[DAY_COUNT] = {4, 0, 12, 7, 0, 3, 9};

    // print both results, each function gets array and count
    printf("sum: %d mm\n", getSum(rain, DAY_COUNT));
    printf("largest: %d mm\n", getLargest(rain, DAY_COUNT));
    return 0;
}
