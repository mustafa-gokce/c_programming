#ifndef FIND_VALUES_H
#define FIND_VALUES_H

/*
 * Get the address of the first element with the wanted value.
 * The result is NULL when no element has this value.
 */
const int *getValuePlace(const int values[], int count, int wanted);

#endif // FIND_VALUES_H
