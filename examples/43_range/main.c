#include <stdio.h>

#include "Range.h"

// the number of temperatures
#define READING_COUNT 4

int main(void)
{
    // temperatures of one day in degrees
    const int temperatures[READING_COUNT] = {4, -2, 7, 1};

    // the function writes into these two
    int smallest = 0;
    int largest = 0;

    // false means that there is no result
    if (!getRange(temperatures, READING_COUNT, &smallest, &largest)) {
        fprintf(stderr, "no temperatures\n");
        return 1;
    }
    printf("lowest %d, highest %d\n", smallest, largest);
    return 0;
}
