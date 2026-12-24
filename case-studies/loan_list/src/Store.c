#include "../include/Store.h"

#include <stdio.h>

bool saveText(const struct LoanList *list, const char *path)
{
    // file must open, "w" replaces an old one
    FILE *file = fopen(path, "w");
    if (file == NULL) {
        return false;
    }

    // iterate over loans, the file stays open after a failed line
    bool written = true;
    for (int index = 0; index < list->count; ++index) {
        const struct Loan *loan = &list->loans[index];
        const int length = fprintf(file, "%s;%s;%d\n", loan->name, loan->thing, loan->day);
        if (length < 0) {
            written = false;
        }
    }

    // file must close, a full disk may show only now
    if (fclose(file) != 0) {
        written = false;
    }

    // expose whether every line is in the file
    return written;
}
