#include "Range.h"
#include "testing.h"

/*
 * Many values give the smallest and the largest one.
 */
static void testManyValues(void)
{
    const int values[] = {4, -2, 7, 1};
    int smallest = 0;
    int largest = 0;
    CHECK_TRUE(getRange(values, 4, &smallest, &largest));
    CHECK_INT(-2, smallest);
    CHECK_INT(7, largest);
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
    CHECK_INT(5, smallest);
    CHECK_INT(5, largest);
}

/*
 * No value gives false and changes nothing.
 */
static void testNoValue(void)
{
    const int values[] = {5};
    int smallest = 10;
    int largest = 20;
    CHECK_TRUE(!getRange(values, 0, &smallest, &largest));
    CHECK_INT(10, smallest);
    CHECK_INT(20, largest);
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
    CHECK_INT(-12, smallest);
    CHECK_INT(-3, largest);
}

int main(void)
{
    // run the tests
    testManyValues();
    testOneValue();
    testNoValue();
    testBelowZero();

    // the counts and the exit code
    return testResult();
}
