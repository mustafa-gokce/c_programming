#ifndef LOCKERS_LOCKERS_H
#define LOCKERS_LOCKERS_H

#include <stdbool.h>

#define LOCKER_COUNT 8 // lockers in the room

/*
 * Get the number of the first free locker.
 * The first locker has the number 0.
 * The result is -1 when no locker is free.
 */
int getFreeLocker(const bool taken[], int count);

/*
 * Set a locker to taken.
 * The result is false when no locker has this number.
 */
bool takeLocker(bool taken[], int count, int number);

/*
 * Set a locker to free.
 * The result is false when no locker has this number.
 */
bool giveLocker(bool taken[], int count, int number);

#endif // LOCKERS_LOCKERS_H
