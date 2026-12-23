#include "Range.h"

bool getRange(const int values[], const int count, int *smallest, int *largest)
{
    // there must be at least one value
    if (count <= 0) {
        return false;
    }

    // start with the first value
    *smallest = values[0];
    *largest = values[0];

    // compare with the other values
    for (int index = 1; index < count; ++index) {
        if (values[index] < *smallest) {
            *smallest = values[index];
        }
        if (values[index] > *largest) {
            *largest = values[index];
        }
    }

    // both results are set
    return true;
}
