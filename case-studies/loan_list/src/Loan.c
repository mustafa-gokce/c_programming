#include "../include/Loan.h"

#include <stdio.h>
#include <string.h>

/*
 * Check the name or the thing of a loan.
 */
static bool isValidText(const char *text)
{
    // text must not be empty, and it must fit into the array
    const int length = (int) strlen(text);
    if (length == 0 || length >= TEXT_SIZE) {
        return false;
    }

    // text must not hold a ; because a saved line has it between the values
    return strchr(text, ';') == NULL;
}

bool makeLoan(const char *name, const char *thing, const int day, struct Loan *loan)
{
    // name must be valid
    if (!isValidText(name)) {
        return false;
    }

    // thing must be valid
    if (!isValidText(thing)) {
        return false;
    }

    // day must be a day of the year
    if (day < 1 || day > MAXIMUM_DAY) {
        return false;
    }

    // set every byte to zero, because export writes all of them
    const struct Loan empty = {0};
    *loan = empty;

    // fill the loan
    snprintf(loan->name, TEXT_SIZE, "%s", name);
    snprintf(loan->thing, TEXT_SIZE, "%s", thing);
    loan->day = day;

    // the loan is complete
    return true;
}
