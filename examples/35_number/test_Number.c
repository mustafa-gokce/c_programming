#include "Number.h"
#include "testing.h"

/*
 * A whole number is accepted, also with a minus and with blanks around it.
 */
static void testNumber(void)
{
    CHECK_INT(true, isNumber("12"));
    CHECK_INT(true, isNumber("-1"));
    CHECK_INT(true, isNumber(" 12 "));
}

/*
 * A number with more behind it is refused.
 */
static void testMoreBehind(void)
{
    CHECK_INT(false, isNumber("12abc"));
    CHECK_INT(false, isNumber("3.7"));
    CHECK_INT(false, isNumber("12 13"));
}

/*
 * A string without a number is refused.
 */
static void testNoNumber(void)
{
    CHECK_INT(false, isNumber("abc"));
    CHECK_INT(false, isNumber(""));
}

int main(void)
{
    // run the tests
    testNumber();
    testMoreBehind();
    testNoNumber();

    // the counts and the exit code
    return testResult();
}
