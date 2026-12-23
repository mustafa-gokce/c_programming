#include "Values.h"
#include "testing.h"

/*
 * A value that is there two times gives the address of the first one.
 */
static void testFirstPlace(void)
{
    const int values[] = {12, 30, 8, 30};
    CHECK_TRUE(getValuePlace(values, 4, 30) == &values[1]);
}

/*
 * A value that is not there gives NULL.
 */
static void testMissingValue(void)
{
    const int values[] = {12, 30, 8, 30};
    CHECK_TRUE(getValuePlace(values, 4, 50) == NULL);
}

int main(void)
{
    // run the tests
    testFirstPlace();
    testMissingValue();

    // the counts and the exit code
    return testResult();
}
