#ifndef LOANS_LOAN_H
#define LOANS_LOAN_H

#include <stdbool.h>

#include "Settings.h"

#define MAXIMUM_DAY 366 // the last day of a leap year

/*
 * One thing that somebody has borrowed.
 */
struct Loan
{
    char name[TEXT_SIZE];  // who has it
    char thing[TEXT_SIZE]; // what it is
    int day;               // day of the year
};

/*
 * Make a loan from a name, a thing and a day.
 * The result is false when a value is not valid, and the loan stays as it was.
 */
bool makeLoan(const char *name, const char *thing, int day, struct Loan *loan);

#endif // LOANS_LOAN_H
