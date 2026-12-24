#ifndef LOANS_LOAN_H
#define LOANS_LOAN_H

#include <stdbool.h>

// room for 23 characters and '\0'
#define TEXT_SIZE 24

// the last day of a leap year
#define MAXIMUM_DAY 366

struct Loan
{
    char name[TEXT_SIZE];  // who has it
    char thing[TEXT_SIZE]; // what it is
    int day;               // day of the year
};

/*
 * Make a loan from a name, a thing and a day.
 * The answer is false when a value is not valid.
 */
bool makeLoan(struct Loan *loan, const char *name, const char *thing, int day);

#endif // LOANS_LOAN_H
