#include "../include/List.h"

#include <stdlib.h>

#define FIRST_CAPACITY 2 // room of a new list

#if !defined(LIST_TEST_REALLOC)
#define LIST_TEST_REALLOC realloc // a test can put its own function here
#endif

bool addLoan(struct LoanList *list, const struct Loan *loan)
{
    // a full list needs more room
    if (list->count == list->capacity) {
        // double the capacity, the first array has room for two
        int capacity = FIRST_CAPACITY;
        if (list->capacity > 0) {
            capacity = 2 * list->capacity;
        }

        // new memory must be there, NULL must not replace the old address
        struct Loan *loans = LIST_TEST_REALLOC(list->loans, capacity * sizeof(*loans));
        if (loans == NULL) {
            return false;
        }

        // keep the larger array
        list->loans = loans;
        list->capacity = capacity;
    }

    // copy the loan into the first free element
    list->loans[list->count] = *loan;
    ++list->count;

    // the loan is in the list
    return true;
}

void freeLoans(struct LoanList *list)
{
    free(list->loans);
    list->loans = NULL;
    list->count = 0;
    list->capacity = 0;
}
