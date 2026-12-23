#ifndef LOCKERS_LOCKERS_H
#define LOCKERS_LOCKERS_H

#include <stdbool.h>

#define LOCKER_COUNT 8

/*
 * Get the number of the first free locker.
 * The first locker has the number 0.
 * No free locker gives -1.
 */
int getFreeLocker(const bool taken[], int count);

/*
 * Set a locker to taken.
 * A number without a locker gives false.
 */
bool takeLocker(bool taken[], int count, int number);

/*
 * Set a locker to free.
 * A number without a locker gives false.
 */
bool giveLocker(bool taken[], int count, int number);

#endif // LOCKERS_LOCKERS_H
