#ifndef RANGE_RANGE_H
#define RANGE_RANGE_H

#include <stdbool.h>

/*
 * Get the smallest and the largest value.
 * The result is false when there are no values, and nothing changes.
 */
bool getRange(const int values[], int count, int *smallest, int *largest);

#endif // RANGE_RANGE_H
