#ifndef TESTING_H
#define TESTING_H

#include <stdbool.h>
#include <stdio.h>
#include <string.h>

// add the file and line of a check
#define CHECK_INT(expected, actual) checkInt((expected), (actual), __FILE__, __LINE__)
#define CHECK_TEXT(expected, actual) checkText((expected), (actual), __FILE__, __LINE__)
#define CHECK_TRUE(condition) checkTrue((condition), #condition, __FILE__, __LINE__)

static int checkCount = 0;  // checks that ran
static int failedCount = 0; // checks that failed

/*
 * Check that two numbers are the same.
 */
static inline void checkInt(int expected, int actual, const char file[], int line)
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
static inline void checkText(const char expected[], const char actual[], const char file[], int line)
{
    ++checkCount;
    if (strcmp(expected, actual) != 0) {
        ++failedCount;
        printf("%s:%d: failed: expected \"%s\", got \"%s\"\n", file, line, expected, actual);
    }
}

/*
 * Check that a condition is true.
 */
static inline void checkTrue(bool result, const char condition[], const char file[], int line)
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
    printf("checks: %d, failed: %d\n", checkCount, failedCount);
    if (failedCount != 0) {
        return 1;
    }
    return 0;
}

#endif // TESTING_H
