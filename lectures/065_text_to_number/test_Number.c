#include "testing.h"

#include "Number.h"

/*
 * A whole number is accepted, also with a minus and with spaces in front of it.
 */
static void testNumber(void)
{
    int number = 0;
    CHECK_TRUE(readNumber("12", &number));
    CHECK_INT(number, 12);
    CHECK_TRUE(readNumber("-1", &number));
    CHECK_INT(number, -1);
    CHECK_TRUE(readNumber(" 12", &number));
}

/*
 * A number with more behind it is refused.
 */
static void testMoreBehind(void)
{
    int number = 0;
    CHECK_TRUE(!readNumber("12abc", &number));
    CHECK_TRUE(!readNumber("3.7", &number));
    CHECK_TRUE(!readNumber("12 13", &number));
    CHECK_TRUE(!readNumber("12 ", &number));
}

/*
 * A string without a number is refused.
 */
static void testNoNumber(void)
{
    int number = 0;
    CHECK_TRUE(!readNumber("abc", &number));
    CHECK_TRUE(!readNumber("", &number));
}

/*
 * A number that is too large for an int is refused.
 */
static void testTooLarge(void)
{
    int number = 0;
    CHECK_TRUE(!readNumber("99999999999", &number));
}

int main(void)
{
    // run every test
    testNumber();
    testMoreBehind();
    testNoNumber();
    testTooLarge();

    // tell the result
    return testResult();
}
