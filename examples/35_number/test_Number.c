#include "Number.h"
#include "testing.h"

/*
 * A whole number is accepted, also with a minus and with spaces in front of it.
 */
static void testNumber(void)
{
    int number = 0;
    CHECK_INT(true, readNumber("12", &number));
    CHECK_INT(12, number);
    CHECK_INT(true, readNumber("-1", &number));
    CHECK_INT(-1, number);
    CHECK_INT(true, readNumber(" 12", &number));
}

/*
 * A number with more behind it is refused.
 */
static void testMoreBehind(void)
{
    int number = 0;
    CHECK_INT(false, readNumber("12abc", &number));
    CHECK_INT(false, readNumber("3.7", &number));
    CHECK_INT(false, readNumber("12 13", &number));
    CHECK_INT(false, readNumber("12 ", &number));
}

/*
 * A string without a number is refused.
 */
static void testNoNumber(void)
{
    int number = 0;
    CHECK_INT(false, readNumber("abc", &number));
    CHECK_INT(false, readNumber("", &number));
}

/*
 * A number that is too large for an int is refused.
 */
static void testTooLarge(void)
{
    int number = 0;
    CHECK_INT(false, readNumber("99999999999", &number));
}

int main(void)
{
    // run the tests
    testNumber();
    testMoreBehind();
    testNoNumber();
    testTooLarge();

    // the counts and the exit code
    return testResult();
}
