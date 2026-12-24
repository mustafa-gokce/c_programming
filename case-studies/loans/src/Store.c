#include "../include/Store.h"

#include <stdio.h>

bool saveText(const struct LoanList *list, const char *path)
{
    // "w" replaces an old file
    FILE *file = fopen(path, "w");
    if (file == NULL) {
        return false;
    }

    // after a failed line, the file is still open
    bool isWritten = true;
    for (int index = 0; index < list->count; ++index) {
        const struct Loan *loan = &list->loans[index];
        const int length = fprintf(file, "%s;%s;%d\n", loan->name, loan->thing, loan->day);
        if (length < 0) {
            isWritten = false;
        }
    }

    // a full disk may show only now
    if (fclose(file) != 0) {
        isWritten = false;
    }
    return isWritten;
}
