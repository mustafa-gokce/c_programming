#include "Compare.h"
#include "testing.h"

/*
 * The smaller number comes first.
 */
static void testSmallerNumber(void)
{
    const int small = 7;
    const int large = 40;
    CHECK_TRUE(compareNumbers(&small, &large) < 0);
    CHECK_TRUE(compareNumbers(&large, &small) > 0);
}

/*
 * For two equal numbers the result is 0.
 */
static void testSameNumber(void)
{
    const int first = 7;
    const int second = 7;
    CHECK_INT(0, compareNumbers(&first, &second));
}

/*
 * The machine with fewer hours comes first.
 */
static void testFewerHours(void)
{
    const struct Machine saw = {"saw", 104};
    const struct Machine press = {"press", 480};
    CHECK_TRUE(compareMachines(&saw, &press) < 0);
}

/*
 * With the same hours, the names give the order.
 */
static void testSameHours(void)
{
    const struct Machine drill = {"drill", 40};
    const struct Machine lathe = {"lathe", 40};
    CHECK_TRUE(compareMachines(&drill, &lathe) < 0);
}

int main(void)
{
    // run the tests
    testSmallerNumber();
    testSameNumber();
    testFewerHours();
    testSameHours();

    // the counts and the exit code
    return testResult();
}
