#ifndef TESTING_H
#define TESTING_H

#include <stdio.h>

// add the file and line of a check
#define CHECK_INT(expected, actual) checkInt((expected), (actual), __FILE__, __LINE__)

static int checkCount = 0;  // checks that ran
static int failedCount = 0; // checks that failed

/*
 * Check that two numbers are the same.
 */
static void checkInt(int expected, int actual, const char file[], int line)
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
    printf("checks: %d, failed: %d\n", checkCount, failedCount);
    if (failedCount != 0) {
        return 1;
    }
    return 0;
}

#endif // TESTING_H
