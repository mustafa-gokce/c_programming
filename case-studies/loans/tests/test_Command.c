#include "../include/Command.h"
#include "testing.h"

// room for the longest line of the test
#define LINE_SIZE 24

/*
 * The line of an add command makes a loan.
 */
static void testAdd(void)
{
    // splitWords writes into this array
    struct LoanList list = {0};
    char line[] = "add anna drill 12";
    runCommand(&list, line);

    // one loan with the three values
    CHECK_INT(1, list.count);
    CHECK_TEXT("anna", list.loans[0].name);
    CHECK_TEXT("drill", list.loans[0].thing);
    CHECK_INT(12, list.loans[0].day);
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
    char invalid[][LINE_SIZE] = {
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

    // still only the first loan
    CHECK_INT(1, list.count);
    CHECK_TEXT("anna", list.loans[0].name);
    freeLoans(&list);
}

/*
 * The command back counts from 1, and a wrong line removes nothing.
 */
static void testBack(void)
{
    // two loans, four wrong lines, then number 1
    struct LoanList list = {0};
    char lines[][LINE_SIZE] = {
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

    // only the loan of ben stays
    CHECK_INT(1, list.count);
    CHECK_TEXT("ben", list.loans[0].name);
    freeLoans(&list);
}

int main(void)
{
    // run the tests
    testAdd();
    testInvalidLines();
    testBack();

    // the counts and the exit code
    return testResult();
}
