#include "testing.h"

#include "Rain.h"

#define VALUE_COUNT 3 // values of one test

/*
 * Several values give their sum and the largest one.
 */
static void testSeveralValues(void)
{
    // the largest one is in the middle
    const int values[VALUE_COUNT] = {4, 12, 7};
    CHECK_INT(getSum(values, VALUE_COUNT), 23);
    CHECK_INT(getLargest(values, VALUE_COUNT), 12);
}

/*
 * One value is the sum and the largest one.
 */
static void testOneValue(void)
{
    // an array with one element
    const int values[1] = {5};
    CHECK_INT(getSum(values, 1), 5);
    CHECK_INT(getLargest(values, 1), 5);
}

/*
 * Without values the sum is 0 and the largest value is -1.
 */
static void testNoValues(void)
{
    // with count 0 no element is read
    const int values[1] = {5};
    CHECK_INT(getSum(values, 0), 0);
    CHECK_INT(getLargest(values, 0), -1);
}

/*
 * Three values are reversed, and the middle one stays.
 */
static void testReverseOddCount(void)
{
    // the array of this test changes
    int values[VALUE_COUNT] = {4, 12, 7};
    reverse(values, VALUE_COUNT);
    CHECK_INT(values[0], 7);
    CHECK_INT(values[1], 12);
    CHECK_INT(values[2], 4);
}

/*
 * Two values change places, and the value behind them stays.
 */
static void testReverseEvenCount(void)
{
    // count 2 leaves the third element alone
    int values[VALUE_COUNT] = {4, 12, 7};
    reverse(values, 2);
    CHECK_INT(values[0], 12);
    CHECK_INT(values[1], 4);
    CHECK_INT(values[2], 7);
}

int main(void)
{
    // run every test
    testSeveralValues();
    testOneValue();
    testNoValues();
    testReverseOddCount();
    testReverseEvenCount();

    // tell the result
    return testResult();
}
