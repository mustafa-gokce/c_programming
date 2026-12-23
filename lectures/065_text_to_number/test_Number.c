#include "testing.h"

#include "Number.h"

/*
 * A whole number is accepted, also with a minus and with blanks around it.
 */
static void testNumber(void)
{
    CHECK_INT(isNumber("12"), true);
    CHECK_INT(isNumber("-1"), true);
    CHECK_INT(isNumber(" 12 "), true);
}

/*
 * A number with more behind it is refused.
 */
static void testMoreBehind(void)
{
    CHECK_INT(isNumber("12abc"), false);
    CHECK_INT(isNumber("3.7"), false);
    CHECK_INT(isNumber("12 13"), false);
}

/*
 * A string without a number is refused.
 */
static void testNoNumber(void)
{
    CHECK_INT(isNumber("abc"), false);
    CHECK_INT(isNumber(""), false);
}

int main(void)
{
    // run every test
    testNumber();
    testMoreBehind();
    testNoNumber();

    // tell the result
    return testResult();
}
