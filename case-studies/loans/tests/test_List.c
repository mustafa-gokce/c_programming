#include "../include/List.h"
#include "testing.h"

/*
 * The first loan gets an array of two.
 */
static void testFirstLoan(void)
{
    struct LoanList list = {0};
    const struct Loan loan = {"anna", "drill", 12};
    CHECK_TRUE(addLoan(&list, &loan));
    CHECK_INT(1, list.count);
    CHECK_INT(2, list.capacity);
    CHECK_TEXT("drill", list.loans[0].thing);
    freeLoans(&list);
}

/*
 * A full list doubles and keeps its loans.
 */
static void testListGrows(void)
{
    struct LoanList list = {0};
    struct Loan loan = {"ben", "tent", 0};
    for (int day = 1; day <= 5; ++day) {
        loan.day = day;
        CHECK_TRUE(addLoan(&list, &loan));
    }
    CHECK_INT(5, list.count);
    CHECK_INT(8, list.capacity);
    CHECK_INT(1, list.loans[0].day);
    CHECK_INT(5, list.loans[4].day);
    freeLoans(&list);
}

/*
 * A freed list is empty again.
 */
static void testFreeLoans(void)
{
    struct LoanList list = {0};
    const struct Loan loan = {"anna", "drill", 12};
    CHECK_TRUE(addLoan(&list, &loan));
    freeLoans(&list);
    CHECK_TRUE(list.loans == NULL);
    CHECK_INT(0, list.count);
    CHECK_INT(0, list.capacity);
}

int main(void)
{
    // run the tests
    testFirstLoan();
    testListGrows();
    testFreeLoans();

    // the counts and the exit code
    return testResult();
}
