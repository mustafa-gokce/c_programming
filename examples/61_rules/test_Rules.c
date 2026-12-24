#include "Rules.h"
#include "testing.h"

/*
 * A call through a pointer runs the function that it points to.
 */
static void testCallThroughPointer(void)
{
    bool (*rule)(int) = isEven;
    CHECK_TRUE(rule(4));

    // the same pointer, another function
    rule = isNegative;
    CHECK_TRUE(!rule(4));
}

/*
 * The rule decides which values are counted.
 */
static void testCountWithRule(void)
{
    const int values[] = {4, -7, 0, -2, 9};
    CHECK_INT(3, countIf(values, 5, isEven));
    CHECK_INT(2, countIf(values, 5, isNegative));
}

int main(void)
{
    // run the tests
    testCallThroughPointer();
    testCountWithRule();

    // the counts and the exit code
    return testResult();
}
