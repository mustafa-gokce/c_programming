#include <stdio.h>

#include "Minutes.h"

static int checkCount = 0;  // checks that ran
static int failedCount = 0; // checks that failed

/*
 * Check that two numbers are the same.
 */
static void checkInt(int expected, int actual, int line)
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
    printf("checks: %d, failed: %d\n", checkCount, failedCount);
    if (failedCount != 0) {
        return 1;
    }
    return 0;
}

int main(void)
{
    // midnight, and half past one
    checkInt(0, getMinutes(0, 0), 35);
    checkInt(90, getMinutes(1, 30), 36);

    // times that no day has
    checkInt(-1, getMinutes(25, 0), 39);
    checkInt(-1, getMinutes(12, 60), 40);

    // the counts and the exit code
    return testResult();
}
