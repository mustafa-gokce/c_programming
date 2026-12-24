#ifndef LIST_LIST_H
#define LIST_LIST_H

#include <stdbool.h>

/*
 * A list of numbers that grows.
 */
struct List
{
    int *values;  // array on the heap
    int count;    // elements in use
    int capacity; // elements that fit
};

/*
 * Add a value at the end of the list.
 * A full list gets a larger array.
 * Without memory the result is false.
 */
bool addValue(struct List *list, int value);

/*
 * Free the array and empty the list.
 */
void freeList(struct List *list);

#endif // LIST_LIST_H
