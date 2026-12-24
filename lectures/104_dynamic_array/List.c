#include "List.h"

#include <stdlib.h>

#define FIRST_CAPACITY 2 // room of a new list

bool addValue(struct List *list, const int value)
{
    // a full list needs more room
    if (list->count == list->capacity) {
        // double the capacity, the first array has room for two
        int capacity = FIRST_CAPACITY;
        if (list->capacity > 0) {
            capacity = 2 * list->capacity;
        }

        // new memory must be there, NULL must not replace the old address
        int *values = realloc(list->values, capacity * sizeof(*values));
        if (values == NULL) {
            return false;
        }

        // keep the larger array
        list->values = values;
        list->capacity = capacity;
    }

    // put the value into the first free element
    list->values[list->count] = value;
    ++list->count;

    // the value is in the list
    return true;
}

void freeList(struct List *list)
{
    free(list->values);
    list->values = NULL;
    list->count = 0;
    list->capacity = 0;
}
