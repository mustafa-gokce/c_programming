#include "testing.h"

#include "Lockers.h"

/*
 * With all lockers free, the first one is found.
 */
static void testAllFree(void)
{
    // false in every element
    const bool taken[LOCKER_COUNT] = {false};
    CHECK_INT(getFreeLocker(taken, LOCKER_COUNT), 0);
}

/*
 * With all lockers taken, the result is -1.
 */
static void testAllTaken(void)
{
    // true in every element
    const bool taken[LOCKER_COUNT] = {true, true, true, true, true, true, true, true};
    CHECK_INT(getFreeLocker(taken, LOCKER_COUNT), -1);
}

/*
 * With a count of 0, the result is -1.
 */
static void testCountZero(void)
{
    // the free elements do not count
    const bool taken[LOCKER_COUNT] = {false};
    CHECK_INT(getFreeLocker(taken, 0), -1);
}

/*
 * A locker is taken and then free again.
 */
static void testTakeAndGive(void)
{
    // take the first locker
    bool taken[LOCKER_COUNT] = {false};
    CHECK_INT(takeLocker(taken, LOCKER_COUNT, 0), true);
    CHECK_INT(getFreeLocker(taken, LOCKER_COUNT), 1);

    // give it back
    CHECK_INT(giveLocker(taken, LOCKER_COUNT, 0), true);
    CHECK_INT(getFreeLocker(taken, LOCKER_COUNT), 0);
}

/*
 * A number without a locker is refused.
 */
static void testWrongNumber(void)
{
    // check one below the first and one behind the last
    bool taken[LOCKER_COUNT] = {false};
    CHECK_INT(takeLocker(taken, LOCKER_COUNT, -1), false);
    CHECK_INT(takeLocker(taken, LOCKER_COUNT, LOCKER_COUNT), false);
    CHECK_INT(giveLocker(taken, LOCKER_COUNT, -1), false);
    CHECK_INT(giveLocker(taken, LOCKER_COUNT, LOCKER_COUNT), false);
}

int main(void)
{
    // run every test
    testAllFree();
    testAllTaken();
    testCountZero();
    testTakeAndGive();
    testWrongNumber();

    // tell the result
    return testResult();
}
