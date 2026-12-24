#include "testing.h"

#include "../include/Store.h"

/*
 * A valid line makes a loan with its three values.
 */
static void testValidLine(void)
{
    struct Loan loan = {0};
    CHECK_TRUE(readLoan("anna;drill;12", &loan));
    CHECK_TEXT(loan.name, "anna");
    CHECK_TEXT(loan.thing, "drill");
    CHECK_INT(loan.day, 12);
}

/*
 * A line in a wrong format is refused.
 */
static void testWrongFormat(void)
{
    // check a line without a day, a day that is no number and one semicolon too many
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
    // run every test
    testValidLine();
    testWrongFormat();
    testWrongValue();

    // tell the result
    return testResult();
}
