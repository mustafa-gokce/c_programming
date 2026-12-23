#include "Rain.h"
#include "testing.h"

#define VALUE_COUNT 3

/*
 * Several values give their sum and the largest one.
 */
static void testSeveralValues(void)
{
    // the largest one is in the middle
    int values[VALUE_COUNT] = {4, 12, 7};
    CHECK_INT(23, getSum(values, VALUE_COUNT));
    CHECK_INT(12, getLargest(values, VALUE_COUNT));
}

/*
 * One value is the sum and the largest one.
 */
static void testOneValue(void)
{
    // an array with one element
    int values[1] = {5};
    CHECK_INT(5, getSum(values, 1));
    CHECK_INT(5, getLargest(values, 1));
}

/*
 * No values give the sum 0 and the largest -1.
 */
static void testNoValues(void)
{
    // with count 0 no element is read
    int values[1] = {5};
    CHECK_INT(0, getSum(values, 0));
    CHECK_INT(-1, getLargest(values, 0));
}

/*
 * Three values are reversed, and the middle one stays.
 */
static void testReverseOddCount(void)
{
    // the array of this test changes
    int values[VALUE_COUNT] = {4, 12, 7};
    reverse(values, VALUE_COUNT);
    CHECK_INT(7, values[0]);
    CHECK_INT(12, values[1]);
    CHECK_INT(4, values[2]);
}

/*
 * Two values change places, and the value behind them stays.
 */
static void testReverseEvenCount(void)
{
    // count 2 leaves the third element alone
    int values[VALUE_COUNT] = {4, 12, 7};
    reverse(values, 2);
    CHECK_INT(12, values[0]);
    CHECK_INT(4, values[1]);
    CHECK_INT(7, values[2]);
}

int main(void)
{
    // many, one, none
    testSeveralValues();
    testOneValue();
    testNoValues();

    // odd and even count
    testReverseOddCount();
    testReverseEvenCount();

    // the counts and the exit code
    return testResult();
}
