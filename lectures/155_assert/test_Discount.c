#include "testing.h"

#include "Discount.h"

/*
 * The discount is taken from the price.
 */
static void testDiscount(void)
{
    CHECK_INT(getReducedPrice(2000, 25), 1500);
}

/*
 * Both limits are allowed.
 */
static void testLimits(void)
{
    CHECK_INT(getReducedPrice(2000, 0), 2000);
    CHECK_INT(getReducedPrice(2000, 100), 0);
}

int main(void)
{
    // run every test
    testDiscount();
    testLimits();

    // tell the result
    return testResult();
}
