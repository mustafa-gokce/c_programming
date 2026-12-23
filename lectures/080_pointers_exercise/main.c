#include <stdio.h>

#include "Range.h"

#define READING_COUNT 4 // the number of temperatures

int main(void)
{
    // temperatures of one day in degrees
    const int temperatures[READING_COUNT] = {4, -2, 7, 1};

    // there must be a result, the function writes it into these two
    int smallest = 0;
    int largest = 0;
    if (!getRange(temperatures, READING_COUNT, &smallest, &largest)) {
        fprintf(stderr, "No temperatures.\n");
        return 1;
    }

    // print both results
    printf("lowest %d, highest %d\n", smallest, largest);
    return 0;
}
