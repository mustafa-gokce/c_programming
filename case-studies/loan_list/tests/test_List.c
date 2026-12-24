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
 * A middle, the first and the last loan can be removed, and no other.
 */
static void testRemoveLoan(void)
{
    // four loans fill the array, the days are 1 to 4
    struct LoanList list = {0};
    struct Loan loan = {"ben", "tent", 0};
    for (int day = 1; day <= 4; ++day) {
        loan.day = day;
        CHECK_TRUE(addLoan(&list, &loan));
    }

    // remove a middle one, the later ones must move forward
    CHECK_TRUE(removeLoan(&list, 1));
    CHECK_INT(list.count, 3);
    CHECK_INT(list.loans[1].day, 3);
    CHECK_INT(list.loans[2].day, 4);

    // remove the first one, days 3 and 4 must stay
    CHECK_TRUE(removeLoan(&list, 0));
    CHECK_INT(list.loans[0].day, 3);

    // remove the last one, nothing must move
    CHECK_TRUE(removeLoan(&list, 1));
    CHECK_INT(list.count, 1);
    CHECK_INT(list.loans[0].day, 3);

    // check the borders, only index 0 has a loan
    CHECK_TRUE(!removeLoan(&list, -1));
    CHECK_TRUE(!removeLoan(&list, 1));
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

/*
 * The day decides the order, and the name on the same day.
 */
static void testSortLoans(void)
{
    // two loans of day 12, their names out of order
    struct Loan loans[] = {{"anna", "saw", 30}, {"eva", "tent", 12}, {"ben", "drill", 12}};
    struct LoanList list = {loans, 3, 3};
    sortLoans(&list);

    // day 12 must come first, and ben before eva
    CHECK_TEXT(list.loans[0].name, "ben");
    CHECK_TEXT(list.loans[1].name, "eva");
    CHECK_TEXT(list.loans[2].name, "anna");
}

int main(void)
{
    // run every test
    testFirstLoan();
    testListGrows();
    testRemoveLoan();
    testSortLoans();
    testFreeLoans();

    // tell the result
    return testResult();
}
