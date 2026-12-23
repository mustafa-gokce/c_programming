#include <stdio.h>

#include "Minutes.h"

static int checkCount = 0;  // checks that ran
static int failedCount = 0; // checks that failed

/*
 * Check that two numbers are the same.
 */
static void checkInt(const int actual, const int expected, const int line)
{
    ++checkCount;
    if (actual != expected) {
        ++failedCount;
        printf("line %d: failed: expected %d, got %d\n", line, expected, actual);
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
    checkInt(getMinutes(0, 0), 0, 40);
    checkInt(getMinutes(1, 30), 90, 41);

    // check times that no day has
    checkInt(getMinutes(25, 0), -1, 44);
    checkInt(getMinutes(12, 60), -1, 45);

    // tell the result
    return testResult();
}
