#ifndef LOANS_STORE_H
#define LOANS_STORE_H

#include <stdbool.h>

#include "List.h"

/*
 * Write each loan of the list as one line into the file at path.
 * The result is false when the file cannot be opened or written.
 */
bool saveText(const struct LoanList *list, const char *path);

/*
 * Read the loan in one line of the form name;thing;day.
 * The result is false when the line or one of its values is not valid.
 */
bool readLoan(const char *line, struct Loan *loan);

#endif // LOANS_STORE_H
