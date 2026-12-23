#include "Lockers.h"
#include "testing.h"

/*
 * With all lockers free, the first one is found.
 */
static void testAllFree(void)
{
    // false in every element
    bool taken[LOCKER_COUNT] = {false};
    CHECK_INT(0, getFreeLocker(taken, LOCKER_COUNT));
}

/*
 * With all lockers taken, the result is -1.
 */
static void testAllTaken(void)
{
    // true in every element
    bool taken[LOCKER_COUNT] = {true, true, true, true, true, true, true, true};
    CHECK_INT(-1, getFreeLocker(taken, LOCKER_COUNT));
}

/*
 * With a count of 0, the result is -1.
 */
static void testCountZero(void)
{
    // the free elements do not count
    bool taken[LOCKER_COUNT] = {false};
    CHECK_INT(-1, getFreeLocker(taken, 0));
}

/*
 * A locker is taken and then free again.
 */
static void testTakeAndGive(void)
{
    // take the first locker
    bool taken[LOCKER_COUNT] = {false};
    CHECK_INT(true, takeLocker(taken, LOCKER_COUNT, 0));
    CHECK_INT(1, getFreeLocker(taken, LOCKER_COUNT));

    // give it back
    CHECK_INT(true, giveLocker(taken, LOCKER_COUNT, 0));
    CHECK_INT(0, getFreeLocker(taken, LOCKER_COUNT));
}

/*
 * A number without a locker is refused.
 */
static void testWrongNumber(void)
{
    // one below the first and one behind the last
    bool taken[LOCKER_COUNT] = {false};
    CHECK_INT(false, takeLocker(taken, LOCKER_COUNT, -1));
    CHECK_INT(false, takeLocker(taken, LOCKER_COUNT, LOCKER_COUNT));
    CHECK_INT(false, giveLocker(taken, LOCKER_COUNT, -1));
    CHECK_INT(false, giveLocker(taken, LOCKER_COUNT, LOCKER_COUNT));
}

int main(void)
{
    // the search
    testAllFree();
    testAllTaken();
    testCountZero();

    // take and give
    testTakeAndGive();
    testWrongNumber();

    // the counts and the exit code
    return testResult();
}
