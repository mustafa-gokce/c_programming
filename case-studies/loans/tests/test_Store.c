#include "../include/Store.h"
#include "testing.h"

/*
 * A valid line makes a loan with its three values.
 */
static void testValidLine(void)
{
    struct Loan loan = {0};
    CHECK_TRUE(readLoan("anna;drill;12", &loan));
    CHECK_TEXT("anna", loan.name);
    CHECK_TEXT("drill", loan.thing);
    CHECK_INT(12, loan.day);
}

/*
 * A line in a wrong format is refused.
 */
static void testWrongFormat(void)
{
    // no day, no number, one semicolon too many
    struct Loan loan = {0};
    CHECK_TRUE(!readLoan("ben;tent", &loan));
    CHECK_TRUE(!readLoan("ben;tent;x", &loan));
    CHECK_TRUE(!readLoan("ben;tent;40;", &loan));
}

/*
 * A line with a wrong value is refused.
 */
static void testWrongValue(void)
{
    // the format is right, but no year has day 400
    struct Loan loan = {0};
    CHECK_TRUE(!readLoan("ben;tent;400", &loan));
}

int main(void)
{
    // run the tests
    testValidLine();
    testWrongFormat();
    testWrongValue();

    // the counts and the exit code
    return testResult();
}
