#include <stdio.h>

#include "Minutes.h"

/*
 * Check a value and tell its file and line when it is wrong.
 * The tested value stands first, the expected one behind it.
 */
#define CHECK_INT(actual, expected) checkInt((actual), (expected), __FILE__, __LINE__)

static int checkCount = 0;  // checks that ran
static int failedCount = 0; // checks that failed

/*
 * Check that two numbers are the same.
 */
static void checkInt(const int actual, const int expected, const char file[], const int line)
{
    ++checkCount;
    if (actual != expected) {
        ++failedCount;
        printf("%s:%d: failed: expected %d, got %d\n", file, line, expected, actual);
    }
}

/*
 * Print how many checks failed, return the result of the program.
 */
static int testResult(void)
{
    // show the numbers
    printf("checks: %d, failed: %d\n", checkCount, failedCount);

    // every check must have passed, else main gives 1 to the system
    if (failedCount != 0) {
        return 1;
    }

    // no check has failed
    return 0;
}

int main(void)
{
    // check midnight, and half past one
    CHECK_INT(getMinutes(0, 0), 0);
    CHECK_INT(getMinutes(1, 30), 90);

    // check times that no day has
    CHECK_INT(getMinutes(25, 0), -1);
    CHECK_INT(getMinutes(12, 60), -1);

    // tell the result
    return testResult();
}
