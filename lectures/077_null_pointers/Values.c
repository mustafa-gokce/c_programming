#include "Values.h"

#include <stddef.h>

const int *getValuePlace(const int values[], const int count, const int wanted)
{
    // iterate over values, the first match wins
    for (int index = 0; index < count; ++index) {
        if (values[index] == wanted) {
            return &values[index];
        }
    }

    // no element has this value
    return NULL;
}
