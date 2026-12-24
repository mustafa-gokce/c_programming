#include "../include/Loan.h"
#include "testing.h"

/*
 * Valid values make a loan.
 */
static void testValidLoan(void)
{
    struct Loan loan = {0};
    CHECK_TRUE(makeLoan(&loan, "anna", "drill", 12));
    CHECK_TEXT("anna", loan.name);
    CHECK_TEXT("drill", loan.thing);
    CHECK_INT(12, loan.day);
}

/*
 * A wrong name, thing or day is refused, and the loan stays as it was.
 */
static void testRefused(void)
{
    // 24 letters leave no room for '\0'
    const char *tooLong = "abcdefghijklmnopqrstuvwx";

    // empty, too long, semicolon, no such day
    struct Loan loan = {0};
    CHECK_TRUE(!makeLoan(&loan, "", "drill", 12));
    CHECK_TRUE(!makeLoan(&loan, tooLong, "drill", 12));
    CHECK_TRUE(!makeLoan(&loan, "anna", "dr;ill", 12));
    CHECK_TRUE(!makeLoan(&loan, "anna", "drill", 0));
    CHECK_TRUE(!makeLoan(&loan, "anna", "drill", 367));
    CHECK_TEXT("", loan.name);
}

/*
 * No old byte stays behind the end of a name or a thing.
 */
static void testClearedBytes(void)
{
    // an old loan with long texts
    struct Loan loan = {0};
    CHECK_TRUE(makeLoan(&loan, "alexander", "screwdriver", 12));

    // the new texts are shorter
    CHECK_TRUE(makeLoan(&loan, "bo", "saw", 20));
    CHECK_INT('\0', loan.name[5]);
    CHECK_INT('\0', loan.thing[5]);
}

int main(void)
{
    // run the tests
    testValidLoan();
    testRefused();
    testClearedBytes();

    // the counts and the exit code
    return testResult();
}
