#include "../include/Store.h"

#include <stdio.h>
#include <string.h>

#include "Line.h"

#define VALUE_COUNT 3 // name, thing and day

#define SIGNATURE "LOA1"                       // first bytes of a binary file, loans in format 1
#define SIGNATURE_SIZE (sizeof(SIGNATURE) - 1) // bytes of the signature without its '\0'

/*
 * Add the loan of each line of the file to the list.
 * The first failure ends the reading.
 */
static enum LoadType readLines(FILE *file, struct LoanList *list, int *wrongLine)
{
    // read the first line
    char line[LINE_SIZE] = "";
    enum LineType result = readLine(line, LINE_SIZE, file);

    // iterate over lines, their numbers start at 1
    int number = 1;
    while (result != LINE_END) {
        // line must fit into the array
        if (result == LINE_TOO_LONG) {
            *wrongLine = number;
            return LOAD_WRONG_LINE;
        }

        // line must hold a valid loan
        struct Loan loan = {0};
        if (!readLoan(line, &loan)) {
            *wrongLine = number;
            return LOAD_WRONG_LINE;
        }

        // list must have memory for the loan
        if (!addLoan(list, &loan)) {
            return LOAD_NO_MEMORY;
        }

        // read the next line
        ++number;
        result = readLine(line, LINE_SIZE, file);
    }

    // file must be read up to its end, a failed read ends the loop too
    if (ferror(file) != 0) {
        return LOAD_NO_FILE;
    }

    // every line was read
    return LOAD_DONE;
}

/*
 * Check a loan that was read as bytes.
 */
static bool isGoodLoan(const struct Loan *loan)
{
    // name must have a '\0', without it a text has no end
    if (memchr(loan->name, '\0', TEXT_SIZE) == NULL) {
        return false;
    }

    // thing must have a '\0' too
    if (memchr(loan->thing, '\0', TEXT_SIZE) == NULL) {
        return false;
    }

    // make a second loan of the values, the same rules hold as for the user
    struct Loan checked = {0};
    const bool valid = makeLoan(loan->name, loan->thing, loan->day, &checked);

    // expose whether the values are valid
    return valid;
}

/*
 * Read the first bytes of a file, and get whether they are the signature.
 */
static bool readSignature(FILE *file)
{
    // file must have enough bytes
    char signature[SIGNATURE_SIZE] = "";
    if (fread(signature, SIGNATURE_SIZE, 1, file) != 1) {
        return false;
    }

    // expose whether the bytes are the same
    return memcmp(signature, SIGNATURE, SIGNATURE_SIZE) == 0;
}

/*
 * Add the loans of a binary file to the list.
 * The first failure ends the reading.
 */
static bool readLoans(FILE *file, struct LoanList *list)
{
    // file must start with the signature
    if (!readSignature(file)) {
        return false;
    }

    // number of loans must follow
    int count = 0;
    if (fread(&count, sizeof(count), 1, file) != 1) {
        return false;
    }

    // number of loans must not be negative
    if (count < 0) {
        return false;
    }

    // read the loans one by one, because count may be wrong
    for (int index = 0; index < count; ++index) {
        // loan must be complete
        struct Loan loan = {0};
        if (fread(&loan, sizeof(loan), 1, file) != 1) {
            return false;
        }

        // texts and day must be valid
        if (!isGoodLoan(&loan)) {
            return false;
        }

        // list must have memory for the loan
        if (!addLoan(list, &loan)) {
            return false;
        }
    }

    // every loan was read
    return true;
}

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

bool saveBytes(const struct LoanList *list, const char *path)
{
    // file must open, "wb" writes the bytes unchanged
    FILE *file = fopen(path, "wb");
    if (file == NULL) {
        return false;
    }

    // write the signature, then the count
    const bool signatureWritten = fwrite(SIGNATURE, SIGNATURE_SIZE, 1, file) == 1;
    const bool countWritten = fwrite(&list->count, sizeof(list->count), 1, file) == 1;
    bool written = signatureWritten && countWritten;

    // write the loans, an empty list may have no array
    if (list->count > 0) {
        const size_t count = (size_t) list->count;
        if (fwrite(list->loans, sizeof(*list->loans), count, file) != count) {
            written = false;
        }
    }

    // file must close, a full disk may show only now
    if (fclose(file) != 0) {
        written = false;
    }

    // expose whether every loan is in the file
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

enum LoadType loadText(struct LoanList *list, const char *path, int *wrongLine)
{
    // file must open
    FILE *file = fopen(path, "r");
    if (file == NULL) {
        return LOAD_NO_FILE;
    }

    // every line must be good, they go into a second list, so the old loans stay
    struct LoanList loaded = {0};
    const enum LoadType result = readLines(file, &loaded, wrongLine);
    fclose(file);
    if (result != LOAD_DONE) {
        freeLoans(&loaded);
        return result;
    }

    // replace the old list
    freeLoans(list);
    *list = loaded;

    // the list has the loans of the file
    return LOAD_DONE;
}

bool loadBytes(struct LoanList *list, const char *path)
{
    // file must open, "rb" reads the bytes unchanged
    FILE *file = fopen(path, "rb");
    if (file == NULL) {
        return false;
    }

    // every loan must be good, they go into a second list, so the old loans stay
    struct LoanList loaded = {0};
    const bool complete = readLoans(file, &loaded);
    fclose(file);
    if (!complete) {
        freeLoans(&loaded);
        return false;
    }

    // replace the old list
    freeLoans(list);
    *list = loaded;

    // the list has the loans of the file
    return true;
}
