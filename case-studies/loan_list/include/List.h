#ifndef LOANS_LIST_H
#define LOANS_LIST_H

#include <stdbool.h>

#include "Loan.h"

/*
 * A list of loans that grows.
 */
struct LoanList
{
    struct Loan *loans; // array on the heap
    int count;          // loans in use
    int capacity;       // loans that fit
};

/*
 * Add a copy of a loan at the end of the list.
 * A full list gets a larger array.
 * Without memory the result is false.
 */
bool addLoan(struct LoanList *list, const struct Loan *loan);

/*
 * Remove the loan at an index, and move the later ones forward.
 * An index without a loan changes nothing, and the result is false.
 */
bool removeLoan(struct LoanList *list, int index);

/*
 * Sort the loans by day, and by name on the same day.
 */
void sortLoans(struct LoanList *list);

/*
 * Free the array and empty the list.
 */
void freeLoans(struct LoanList *list);

#endif // LOANS_LIST_H
