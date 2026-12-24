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

/*
 * Only a file that is good from start to end replaces the list.
 */
static void testLoadText(void)
{
    // saveText does not check: line 2 gets day 400
    struct Loan loans[] = {{"ben", "tent", 20}, {"eva", "saw", 400}};
    const struct LoanList damaged = {loans, 2, 2};
    CHECK_TRUE(saveText(&damaged, "wrong.txt"));

    // a wrong line 2, and a folder as the file
    struct LoanList list = {0};
    const struct Loan old = {"anna", "drill", 12};
    CHECK_TRUE(addLoan(&list, &old));
    CHECK_INT(2, loadText(&list, "wrong.txt"));
    CHECK_INT(LOAD_NO_FILE, loadText(&list, "."));
    CHECK_TEXT("anna", list.loans[0].name);

    // a file with the first loan only
    const struct LoanList good = {loans, 1, 1};
    CHECK_TRUE(saveText(&good, "good.txt"));
    CHECK_INT(LOAD_DONE, loadText(&list, "good.txt"));
    CHECK_INT(1, list.count);
    CHECK_TEXT("ben", list.loans[0].name);
    freeLoans(&list);
}

int main(void)
{
    // run the tests
    testValidLine();
    testWrongFormat();
    testWrongValue();
    testLoadText();

    // the counts and the exit code
    return testResult();
}
