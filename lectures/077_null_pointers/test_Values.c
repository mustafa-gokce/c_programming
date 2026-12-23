#include "testing.h"

#include "Values.h"

/*
 * A value that is there two times gives the address of the first one.
 */
static void testFirstPlace(void)
{
    const int values[] = {12, 30, 8, 30};
    CHECK_TRUE(getValuePlace(values, 4, 30) == &values[1]);
}

/*
 * For a value that is not there the result is NULL.
 */
static void testMissingValue(void)
{
    const int values[] = {12, 30, 8, 30};
    CHECK_TRUE(getValuePlace(values, 4, 50) == NULL);
}

int main(void)
{
    // run every test
    testFirstPlace();
    testMissingValue();

    // tell the result
    return testResult();
}
