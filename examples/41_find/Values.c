#include "Values.h"

#include <stddef.h>

const int *getValuePlace(const int values[], const int count, const int wanted)
{
    // stop at the first match
    for (int index = 0; index < count; ++index) {
        if (values[index] == wanted) {
            return &values[index];
        }
    }
    return NULL;
}
