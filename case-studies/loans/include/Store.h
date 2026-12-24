#ifndef LOANS_STORE_H
#define LOANS_STORE_H

#include <stdbool.h>

#include "List.h"

// results of loadText, a line number is 1 or more
#define LOAD_DONE 0
#define LOAD_NO_FILE (-1)
#define LOAD_NO_MEMORY (-2)

/*
 * Write each loan of the list as one line into the file at path.
 * Return false when the file cannot be opened or written.
 */
bool saveText(const struct LoanList *list, const char *path);

/*
 * Write the signature, the count and the loans as bytes.
 * Return false when the file cannot be opened or written.
 */
bool saveBytes(const struct LoanList *list, const char *path);

/*
 * Read the loan in one line of the form name;thing;day.
 * Return false when the line or one of its values is not valid.
 */
bool readLoan(const char *line, struct Loan *loan);

/*
 * Load the file at path in place of the loans of the list.
 * The result is LOAD_DONE, a failure, or the first wrong line.
 * Only LOAD_DONE changes the list.
 */
int loadText(struct LoanList *list, const char *path);

/*
 * Load a binary file in place of the loans of the list.
 * Return false when the file cannot be loaded.
 * Only true changes the list.
 */
bool loadBytes(struct LoanList *list, const char *path);

#endif // LOANS_STORE_H
