#include "../include/Store.h"

#include <stdio.h>

#define VALUE_COUNT 3 // name, thing and day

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

bool readLoan(const char *line, struct Loan *loan)
{
    // NOTE: %23[^;] reads at most TEXT_SIZE - 1 characters, change both together
    char name[TEXT_SIZE] = "";
    char thing[TEXT_SIZE] = "";
    int day = 0;

    // line must hold three values, %c finds a character behind the day
    char rest = '\0';
    const int count = sscanf(line, "%23[^;];%23[^;];%3d%c", name, thing, &day, &rest);
    if (count != VALUE_COUNT) {
        return false;
    }

    // makeLoan checks the values, with the same rules as for the user
    return makeLoan(name, thing, day, loan);
}
