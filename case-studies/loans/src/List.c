#include "../include/List.h"

#include <stdlib.h>

#define FIRST_CAPACITY 2

// a test can put its own function here
#ifndef LIST_REALLOC
#define LIST_REALLOC realloc
#endif

bool addLoan(struct LoanList *list, const struct Loan *loan)
{
    // a full list needs more room
    if (list->count == list->capacity) {
        int capacity = FIRST_CAPACITY;
        if (list->capacity > 0) {
            capacity = 2 * list->capacity;
        }

        // NULL must not replace the old address
        struct Loan *loans = LIST_REALLOC(list->loans, capacity * sizeof(*loans));
        if (loans == NULL) {
            return false;
        }
        list->loans = loans;
        list->capacity = capacity;
    }

    // copy the loan into the first free element
    list->loans[list->count] = *loan;
    ++list->count;
    return true;
}

bool removeLoan(struct LoanList *list, const int index)
{
    // only a loan in use can be removed
    if (index < 0 || index >= list->count) {
        return false;
    }

    // each later loan moves one index forward
    for (int place = index; place < list->count - 1; ++place) {
        list->loans[place] = list->loans[place + 1];
    }
    --list->count;
    return true;
}

void freeLoans(struct LoanList *list)
{
    free(list->loans);
    list->loans = NULL;
    list->count = 0;
    list->capacity = 0;
}
