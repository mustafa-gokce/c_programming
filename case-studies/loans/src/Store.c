#include "../include/Store.h"

#include <stdio.h>
#include <string.h>

#include "Line.h"

// name, thing and day
#define VALUE_COUNT 3

// room for 63 characters and '\0'
#define LINE_SIZE 64

// the first four bytes of a binary file
#define SIGNATURE "LOA1"
#define SIGNATURE_SIZE 4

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

bool saveBytes(const struct LoanList *list, const char *path)
{
    // "wb" writes the bytes unchanged
    FILE *file = fopen(path, "wb");
    if (file == NULL) {
        return false;
    }

    // the signature, then the count
    const size_t markCount = fwrite(SIGNATURE, SIGNATURE_SIZE, 1, file);
    const size_t totalCount = fwrite(&list->count, sizeof(list->count), 1, file);
    bool isWritten = markCount == 1 && totalCount == 1;

    // an empty list may have no array
    if (list->count > 0) {
        const size_t count = (size_t) list->count;
        if (fwrite(list->loans, sizeof(*list->loans), count, file) != count) {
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

/*
 * Add the loan of each line of the file to the list.
 * The first failure ends the reading.
 */
static int readLines(FILE *file, struct LoanList *list)
{
    // read the first line
    char line[LINE_SIZE] = "";
    int result = readLine(line, LINE_SIZE, file);

    // the number counts the lines from 1
    int number = 1;
    while (result != LINE_END) {
        // too long, or not a loan
        struct Loan loan = {0};
        if (result == LINE_TOO_LONG || !readLoan(line, &loan)) {
            return number;
        }
        if (!addLoan(list, &loan)) {
            return LOAD_NO_MEMORY;
        }
        ++number;
        result = readLine(line, LINE_SIZE, file);
    }

    // a read error ends the loop too
    if (ferror(file)) {
        return LOAD_NO_FILE;
    }
    return LOAD_DONE;
}

int loadText(struct LoanList *list, const char *path)
{
    // nothing to free yet
    FILE *file = fopen(path, "r");
    if (file == NULL) {
        return LOAD_NO_FILE;
    }

    // a second list: the old loans stay
    struct LoanList loaded = {0};
    const int result = readLines(file, &loaded);
    fclose(file);

    // free the half-filled list
    if (result != LOAD_DONE) {
        freeLoans(&loaded);
        return result;
    }

    // swap: the new list replaces the old one
    freeLoans(list);
    *list = loaded;
    return LOAD_DONE;
}

/*
 * Check a loan that was read as bytes.
 */
static bool isGoodLoan(const struct Loan *loan)
{
    // without '\0' a text has no end
    if (memchr(loan->name, '\0', TEXT_SIZE) == NULL) {
        return false;
    }
    if (memchr(loan->thing, '\0', TEXT_SIZE) == NULL) {
        return false;
    }

    // the same rules as for the user
    struct Loan checked = {0};
    return makeLoan(&checked, loan->name, loan->thing, loan->day);
}

/*
 * Add the loans of a binary file to the list.
 * The first failure ends the reading.
 */
static bool readLoans(FILE *file, struct LoanList *list)
{
    // the signature comes first
    char signature[SIGNATURE_SIZE] = "";
    if (fread(signature, SIGNATURE_SIZE, 1, file) != 1) {
        return false;
    }
    if (memcmp(signature, SIGNATURE, SIGNATURE_SIZE) != 0) {
        return false;
    }

    // then the number of loans
    int count = 0;
    if (fread(&count, sizeof(count), 1, file) != 1 || count < 0) {
        return false;
    }

    // one by one: count may be wrong
    for (int index = 0; index < count; ++index) {
        struct Loan loan = {0};
        if (fread(&loan, sizeof(loan), 1, file) != 1) {
            return false;
        }
        if (!isGoodLoan(&loan)) {
            return false;
        }
        if (!addLoan(list, &loan)) {
            return false;
        }
    }
    return true;
}

bool loadBytes(struct LoanList *list, const char *path)
{
    // "rb" reads the bytes unchanged
    FILE *file = fopen(path, "rb");
    if (file == NULL) {
        return false;
    }

    // a second list, as in loadText
    struct LoanList loaded = {0};
    const bool isRead = readLoans(file, &loaded);
    fclose(file);

    // free the half-filled list
    if (!isRead) {
        freeLoans(&loaded);
        return false;
    }

    // the new list replaces the old one
    freeLoans(list);
    *list = loaded;
    return true;
}
