#include "Frost.h"
#include "testing.h"

/*
 * In a week below zero, the warmest day is below zero too.
 */
static void testWeekBelowZero(void)
{
    const int temperatures[] = {-5, -3, -8};
    CHECK_INT(-3, getWarmest(temperatures, 3));
}

int main(void)
{
    // run the test
    testWeekBelowZero();

    // the counts and the exit code
    return testResult();
}
