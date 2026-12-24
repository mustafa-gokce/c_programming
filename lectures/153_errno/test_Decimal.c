#include "testing.h"

#include "Decimal.h"

/*
 * A valid text gives its number.
 */
static void testNumber(void)
{
    // a double may be a little off, so the number only has to be near 2.5
    double number = 0;
    CHECK_TRUE(readDecimal("2.5", &number));
    CHECK_TRUE(number > 2.4 && number < 2.6);
}

/*
 * A text without a number, or with more behind it, is refused.
 */
static void testOtherText(void)
{
    double number = 0;
    CHECK_TRUE(!readDecimal("", &number));
    CHECK_TRUE(!readDecimal("rate", &number));
    CHECK_TRUE(!readDecimal("1,08", &number));
}

/*
 * A number that is too large is refused, and the next one is right again.
 */
static void testTooLarge(void)
{
    double number = 0;
    CHECK_TRUE(!readDecimal("1e999", &number));
    CHECK_TRUE(readDecimal("1.08", &number));
}

int main(void)
{
    // run every test
    testNumber();
    testOtherText();
    testTooLarge();

    // tell the result
    return testResult();
}
