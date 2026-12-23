#ifndef RANGE_RANGE_H
#define RANGE_RANGE_H

#include <stdbool.h>

/*
 * Get the smallest and the largest value.
 * An array without values gives false and changes nothing.
 */
bool getRange(const int values[], int count, int *smallest, int *largest);

#endif // RANGE_RANGE_H
