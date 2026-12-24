#include "testing.h"

#include "Rules.h"

/*
 * A call through a pointer runs the function that it points to.
 */
static void testCallThroughPointer(void)
{
    // give the pointer the address of a function
    bool (*rule)(int value) = isEven;
    CHECK_TRUE(rule(4));

    // give the same pointer another function
    rule = isNegative;
    CHECK_TRUE(!rule(4));
}

/*
 * The rule decides which values are counted.
 */
static void testCountWithRule(void)
{
    const int values[] = {4, -7, 0, -2, 9};
    CHECK_INT(countIf(values, 5, isEven), 3);
    CHECK_INT(countIf(values, 5, isNegative), 2);
}

int main(void)
{
    // run every test
    testCallThroughPointer();
    testCountWithRule();

    // tell the result
    return testResult();
}
