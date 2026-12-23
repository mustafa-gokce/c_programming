#include "Lockers.h"

/*
 * Check whether there is a locker with this number.
 */
static bool isLockerNumber(int count, int number);

int getFreeLocker(const bool taken[], const int count)
{
    // the first locker that is not taken
    for (int index = 0; index < count; ++index) {
        if (!taken[index]) {
            return index;
        }
    }
    return -1;
}

bool takeLocker(bool taken[], const int count, const int number)
{
    // nothing changes for a wrong number
    if (!isLockerNumber(count, number)) {
        return false;
    }
    taken[number] = true;
    return true;
}

bool giveLocker(bool taken[], const int count, const int number)
{
    // nothing changes for a wrong number
    if (!isLockerNumber(count, number)) {
        return false;
    }
    taken[number] = false;
    return true;
}

static bool isLockerNumber(const int count, const int number)
{
    // from 0 to one below the count
    return number >= 0 && number < count;
}
