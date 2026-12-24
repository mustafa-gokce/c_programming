#include "testing.h"

#include "../include/Loan.h"

/*
 * Valid values make a loan.
 */
static void testValidLoan(void)
{
    struct Loan loan = {0};
    CHECK_TRUE(makeLoan("anna", "drill", 12, &loan));
    CHECK_TEXT(loan.name, "anna");
    CHECK_TEXT(loan.thing, "drill");
    CHECK_INT(loan.day, 12);
}

/*
 * A wrong name, thing or day is refused, and the loan stays as it was.
 */
static void testRefused(void)
{
    // 24 letters leave no room for '\0'
    const char *tooLong = "abcdefghijklmnopqrstuvwx";

    // check an empty name, one that is too long, a semicolon and two days that no year has
    struct Loan loan = {0};
    CHECK_TRUE(!makeLoan("", "drill", 12, &loan));
    CHECK_TRUE(!makeLoan(tooLong, "drill", 12, &loan));
    CHECK_TRUE(!makeLoan("anna", "dr;ill", 12, &loan));
    CHECK_TRUE(!makeLoan("anna", "drill", 0, &loan));
    CHECK_TRUE(!makeLoan("anna", "drill", 367, &loan));
    CHECK_TEXT(loan.name, "");
}

/*
 * No old byte stays behind the end of a name or a thing.
 */
static void testClearedBytes(void)
{
    // make a loan with long texts
    struct Loan loan = {0};
    CHECK_TRUE(makeLoan("alexander", "screwdriver", 12, &loan));

    // make a loan with short texts, no old byte must stay
    CHECK_TRUE(makeLoan("bo", "saw", 20, &loan));
    CHECK_INT(loan.name[5], '\0');
    CHECK_INT(loan.thing[5], '\0');
}

int main(void)
{
    // run every test
    testValidLoan();
    testRefused();
    testClearedBytes();

    // tell the result
    return testResult();
}
