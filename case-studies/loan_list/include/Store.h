#ifndef LOANS_STORE_H
#define LOANS_STORE_H

#include <stdbool.h>

#include "List.h"

/*
 * Write each loan of the list as one line into the file at path.
 * The result is false when the file cannot be opened or written.
 */
bool saveText(const struct LoanList *list, const char *path);

#endif // LOANS_STORE_H
