#include "../include/Loan.h"

#include <stdio.h>
#include <string.h>

/*
 * Check the name or the thing of a loan.
 */
static bool isValidText(const char *text)
{
    // not empty, and short enough for the array
    const int length = (int) strlen(text);
    if (length == 0 || length >= TEXT_SIZE) {
        return false;
    }

    // a saved line will use ; between the values
    return strchr(text, ';') == NULL;
}

bool makeLoan(struct Loan *loan, const char *name, const char *thing, const int day)
{
    // check all values before the loan changes
    if (!isValidText(name) || !isValidText(thing)) {
        return false;
    }
    if (day < 1 || day > MAXIMUM_DAY) {
        return false;
    }

    // export writes all bytes: zero them
    const struct Loan empty = {0};
    *loan = empty;

    // fill the loan
    snprintf(loan->name, TEXT_SIZE, "%s", name);
    snprintf(loan->thing, TEXT_SIZE, "%s", thing);
    loan->day = day;
    return true;
}
