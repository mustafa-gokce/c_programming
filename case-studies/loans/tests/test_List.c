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

    // a middle one: the later ones move forward
    CHECK_TRUE(removeLoan(&list, 1));
    CHECK_INT(3, list.count);
    CHECK_INT(3, list.loans[1].day);
    CHECK_INT(4, list.loans[2].day);

    // the first one: days 3 and 4 stay
    CHECK_TRUE(removeLoan(&list, 0));
    CHECK_INT(3, list.loans[0].day);

    // the last one: nothing moves
    CHECK_TRUE(removeLoan(&list, 1));
    CHECK_INT(1, list.count);
    CHECK_INT(3, list.loans[0].day);

    // only index 0 has a loan now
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
    CHECK_INT(0, list.count);
    CHECK_INT(0, list.capacity);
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

    // day 12 first, ben before eva
    CHECK_TEXT("ben", list.loans[0].name);
    CHECK_TEXT("eva", list.loans[1].name);
    CHECK_TEXT("anna", list.loans[2].name);
}

int main(void)
{
    // run the tests
    testFirstLoan();
    testListGrows();
    testRemoveLoan();
    testSortLoans();
    testFreeLoans();

    // the counts and the exit code
    return testResult();
}
