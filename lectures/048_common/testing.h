#ifndef TESTING_H
#define TESTING_H

#include <stdbool.h>
#include <stdio.h>
#include <string.h>

/*
 * Check a value and tell its file and line when it is wrong.
 * The tested value stands first, the expected one behind it.
 */
#define CHECK_INT(actual, expected) checkInt((actual), (expected), __FILE__, __LINE__)
#define CHECK_TEXT(actual, expected) checkText((actual), (expected), __FILE__, __LINE__)
#define CHECK_TRUE(condition) checkTrue((condition), #condition, __FILE__, __LINE__)

static int checkCount = 0;  // checks that ran
static int failedCount = 0; // checks that failed

/*
 * Check that two numbers are the same.
 */
static inline void checkInt(const int actual, const int expected, const char file[], const int line)
{
    ++checkCount;
    if (actual != expected) {
        ++failedCount;
        printf("%s:%d: failed: expected %d, got %d\n", file, line, expected, actual);
    }
}

/*
 * Check that two strings are the same.
 */
static inline void checkText(const char actual[],
                             const char expected[],
                             const char file[],
                             const int line)
{
    ++checkCount;
    if (strcmp(actual, expected) != 0) {
        ++failedCount;
        printf("%s:%d: failed: expected \"%s\", got \"%s\"\n", file, line, expected, actual);
    }
}

/*
 * Check that a condition is true.
 */
static inline void checkTrue(const bool result,
                             const char condition[],
                             const char file[],
                             const int line)
{
    ++checkCount;
    if (!result) {
        ++failedCount;
        printf("%s:%d: failed: %s\n", file, line, condition);
    }
}

/*
 * Print how many checks failed, return the result of the program.
 */
static inline int testResult(void)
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

#endif // TESTING_H
