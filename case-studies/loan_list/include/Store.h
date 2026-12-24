#ifndef LOANS_STORE_H
#define LOANS_STORE_H

#include <stdbool.h>

#include "List.h"

/*
 * Results of loading a text file.
 */
enum LoadType {
    LOAD_DONE = 0,       // every loan was read
    LOAD_NO_FILE = 1,    // the file cannot be read
    LOAD_NO_MEMORY = 2,  // there is not enough memory
    LOAD_WRONG_LINE = 3, // a line is too long or holds no valid loan
};

/*
 * Write each loan of the list as one line into the file at path.
 * The result is false when the file cannot be opened or written.
 */
bool saveText(const struct LoanList *list, const char *path);

/*
 * Write the signature, the count and the loans as bytes.
 * The result is false when the file cannot be opened or written.
 */
bool saveBytes(const struct LoanList *list, const char *path);

/*
 * Read the loan in one line of the form name;thing;day.
 * The result is false when the line or one of its values is not valid.
 */
bool readLoan(const char *line, struct Loan *loan);

/*
 * Load the file at path in place of the loans of the list.
 * Only LOAD_DONE changes the list.
 * After LOAD_WRONG_LINE the number of the first wrong line is in wrongLine.
 */
enum LoadType loadText(struct LoanList *list, const char *path, int *wrongLine);

/*
 * Load a binary file in place of the loans of the list.
 * The result is false when the file cannot be loaded.
 * Only true changes the list.
 */
bool loadBytes(struct LoanList *list, const char *path);

#endif // LOANS_STORE_H
