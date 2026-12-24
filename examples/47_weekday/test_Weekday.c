#include "Weekday.h"
#include "testing.h"

/*
 * The first name of the array gives 0.
 */
static void testFirstDay(void)
{
    CHECK_INT(0, getDayNumber("Monday"));
}

/*
 * The last name of the array gives 6.
 */
static void testLastDay(void)
{
    CHECK_INT(6, getDayNumber("Sunday"));
}

/*
 * A string that is not in the array gives -1.
 */
static void testUnknownName(void)
{
    CHECK_INT(-1, getDayNumber("Holiday"));
}

int main(void)
{
    // run the tests
    testFirstDay();
    testLastDay();
    testUnknownName();

    // the counts and the exit code
    return testResult();
}
