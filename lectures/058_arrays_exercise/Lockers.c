#include "Lockers.h"

/*
 * Check whether there is a locker with this number.
 */
static bool isLockerNumber(const int count, const int number)
{
    // number must be from 0 to one below the count
    return number >= 0 && number < count;
}

int getFreeLocker(const bool taken[], const int count)
{
    // check one locker after the other
    for (int index = 0; index < count; ++index) {
        if (!taken[index]) {
            return index;
        }
    }

    // every locker is taken
    return -1;
}

bool takeLocker(bool taken[], const int count, const int number)
{
    // there must be a locker with this number
    if (!isLockerNumber(count, number)) {
        return false;
    }

    // take the locker
    taken[number] = true;

    // the locker is taken now, also when it was taken before
    return true;
}

bool giveLocker(bool taken[], const int count, const int number)
{
    // there must be a locker with this number
    if (!isLockerNumber(count, number)) {
        return false;
    }

    // give the locker back
    taken[number] = false;

    // the locker is free again
    return true;
}
