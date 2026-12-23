#include "testing.h"

#include "Rain.h"

#define VALUE_COUNT 3 // values of one test

/*
 * Several values give their sum and the largest one.
 */
static void testSeveralValues(void)
{
    // the largest one is in the middle
    int values[VALUE_COUNT] = {4, 12, 7};
    CHECK_INT(getSum(values, VALUE_COUNT), 23);
    CHECK_INT(getLargest(values, VALUE_COUNT), 12);
}

/*
 * One value is the sum and the largest one.
 */
static void testOneValue(void)
{
    // an array with one element
    int values[1] = {5};
    CHECK_INT(getSum(values, 1), 5);
    CHECK_INT(getLargest(values, 1), 5);
}

/*
 * Without values the sum is 0 and the largest value is -1.
 */
static void testNoValues(void)
{
    // with count 0 no element is read
    int values[1] = {5};
    CHECK_INT(getSum(values, 0), 0);
    CHECK_INT(getLargest(values, 0), -1);
}

int main(void)
{
    // run every test
    testSeveralValues();
    testOneValue();
    testNoValues();

    // tell the result
    return testResult();
}
