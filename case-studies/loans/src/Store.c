#include "../include/Store.h"

#include <stdio.h>

// name, thing and day
#define VALUE_COUNT 3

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

bool readLoan(const char *line, struct Loan *loan)
{
    // %23[^;] takes up to 23 characters before a semicolon
    char name[TEXT_SIZE] = "";
    char thing[TEXT_SIZE] = "";
    int day = 0;
    char rest = '\0';
    const int count = sscanf(line, "%23[^;];%23[^;];%3d%c", name, thing, &day, &rest);

    // %c finds a character behind the day: 4 values
    if (count != VALUE_COUNT) {
        return false;
    }

    // the same rules as for the user
    return makeLoan(loan, name, thing, day);
}
