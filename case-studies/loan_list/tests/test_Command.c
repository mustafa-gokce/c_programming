#include "testing.h"

#include "../include/Command.h"

#define TEST_LINE_SIZE 24 // room for 23 characters and '\0', enough for each line of the test

/*
 * The line of an add command makes a loan.
 */
static void testAdd(void)
{
    // splitWords writes into this array
    struct LoanList list = {0};
    char line[] = "add anna drill 12";
    runCommand(&list, line);

    // the list must have one loan with the three values
    CHECK_INT(list.count, 1);
    CHECK_TEXT(list.loans[0].name, "anna");
    CHECK_TEXT(list.loans[0].thing, "drill");
    CHECK_INT(list.loans[0].day, 12);
    freeLoans(&list);
}

/*
 * An invalid line leaves the list as it was.
 */
static void testInvalidLines(void)
{
    // start with one loan
    struct LoanList list = {0};
    char line[] = "add anna drill 12";
    runCommand(&list, line);

    // empty, unknown, short, no number, no such day, long
    char invalid[][TEST_LINE_SIZE] = {
        "",
        "lend ben tent 20",
        "add ben tent",
        "add ben tent x",
        "add ben tent 400",
        "add ben tent 20 now",
    };
    const int invalidCount = (int) (sizeof(invalid) / sizeof(invalid[0]));
    for (int index = 0; index < invalidCount; ++index) {
        runCommand(&list, invalid[index]);
    }

    // the list must still have only the first loan
    CHECK_INT(list.count, 1);
    CHECK_TEXT(list.loans[0].name, "anna");
    freeLoans(&list);
}

/*
 * The command back counts from 1, and a wrong line removes nothing.
 */
static void testBack(void)
{
    // two loans, four wrong lines, then number 1
    struct LoanList list = {0};
    char lines[][TEST_LINE_SIZE] = {
        "add anna drill 12",
        "add ben tent 20",
        "back",
        "back x",
        "back 0",
        "back 3",
        "back 1",
    };
    const int lineCount = (int) (sizeof(lines) / sizeof(lines[0]));
    for (int index = 0; index < lineCount; ++index) {
        runCommand(&list, lines[index]);
    }

    // only the loan of ben must stay
    CHECK_INT(list.count, 1);
    CHECK_TEXT(list.loans[0].name, "ben");
    freeLoans(&list);
}

int main(void)
{
    // run every test
    testAdd();
    testInvalidLines();
    testBack();

    // tell the result
    return testResult();
}
