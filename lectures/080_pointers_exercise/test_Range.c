#include "testing.h"

#include "Range.h"

/*
 * Many values give the smallest and the largest one.
 */
static void testManyValues(void)
{
    const int values[] = {4, -2, 7, 1};
    int smallest = 0;
    int largest = 0;
    CHECK_TRUE(getRange(values, 4, &smallest, &largest));
    CHECK_INT(smallest, -2);
    CHECK_INT(largest, 7);
}

/*
 * One value is the smallest and the largest.
 */
static void testOneValue(void)
{
    const int values[] = {5};
    int smallest = 0;
    int largest = 0;
    CHECK_TRUE(getRange(values, 1, &smallest, &largest));
    CHECK_INT(smallest, 5);
    CHECK_INT(largest, 5);
}

/*
 * Without values the result is false, and nothing changes.
 */
static void testNoValue(void)
{
    const int values[] = {5};
    int smallest = 10;
    int largest = 20;
    CHECK_TRUE(!getRange(values, 0, &smallest, &largest));
    CHECK_INT(smallest, 10);
    CHECK_INT(largest, 20);
}

/*
 * Values that are all below zero give a range below zero.
 */
static void testBelowZero(void)
{
    const int values[] = {-8, -3, -12};
    int smallest = 0;
    int largest = 0;
    CHECK_TRUE(getRange(values, 3, &smallest, &largest));
    CHECK_INT(smallest, -12);
    CHECK_INT(largest, -3);
}

int main(void)
{
    // run every test
    testManyValues();
    testOneValue();
    testNoValue();
    testBelowZero();

    // tell the result
    return testResult();
}
