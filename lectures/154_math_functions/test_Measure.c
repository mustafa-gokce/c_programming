#include "testing.h"

#include "Measure.h"

/*
 * A wall of 3 by 4 metres has a diagonal of 5 metres.
 */
static void testDiagonal(void)
{
    CHECK_TRUE(isNear(getDiagonal(3, 4), 5));
    CHECK_TRUE(isNear(getDiagonal(0, 4), 4));
}

/*
 * A very small difference does not count, in both directions.
 */
static void testNear(void)
{
    CHECK_TRUE(isNear(0.1 + 0.2, 0.3));
    CHECK_TRUE(isNear(0.3, 0.1 + 0.2));
}

/*
 * A difference of 0.01 is larger than the tolerance.
 */
static void testNotNear(void)
{
    CHECK_TRUE(!isNear(2.5, 2.51));
    CHECK_TRUE(!isNear(2.51, 2.5));
}

int main(void)
{
    // run every test
    testDiagonal();
    testNear();
    testNotNear();

    // tell the result
    return testResult();
}
