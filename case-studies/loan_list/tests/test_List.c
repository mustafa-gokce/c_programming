#include "testing.h"

#include "../include/List.h"

/*
 * The first loan gets an array of two.
 */
static void testFirstLoan(void)
{
    struct LoanList list = {0};
    const struct Loan loan = {"anna", "drill", 12};
    CHECK_TRUE(addLoan(&list, &loan));
    CHECK_INT(list.count, 1);
    CHECK_INT(list.capacity, 2);
    CHECK_TEXT(list.loans[0].thing, "drill");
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
    CHECK_INT(list.count, 5);
    CHECK_INT(list.capacity, 8);
    CHECK_INT(list.loans[0].day, 1);
    CHECK_INT(list.loans[4].day, 5);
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
    CHECK_INT(list.count, 0);
    CHECK_INT(list.capacity, 0);
}

int main(void)
{
    // run every test
    testFirstLoan();
    testListGrows();
    testFreeLoans();

    // tell the result
    return testResult();
}
