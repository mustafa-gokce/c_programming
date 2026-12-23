#include "testing.h"

#include "Frost.h"

/*
 * In a week below zero, the warmest day is below zero too.
 */
static void testWeekBelowZero(void)
{
    const int temperatures[] = {-5, -3, -8};
    CHECK_INT(getWarmest(temperatures, 3), -3);
}

int main(void)
{
    // run every test
    testWeekBelowZero();

    // tell the result
    return testResult();
}
