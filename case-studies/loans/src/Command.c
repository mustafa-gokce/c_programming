#include "../include/Command.h"

#include <stdio.h>
#include <string.h>

#include "../include/Store.h"
#include "Number.h"
#include "Words.h"

// the words add, name, thing and day
#define ADD_COUNT 4

// the word back and a number
#define BACK_COUNT 2

// the word save and a file name
#define SAVE_COUNT 2

// the word load and a file name
#define LOAD_COUNT 2

// the word export and a file name
#define EXPORT_COUNT 2

// the word import and a file name
#define IMPORT_COUNT 2

// one more, to notice a line that is too long
#define WORD_LIMIT 5

/*
 * Add the loan that the words describe.
 */
static void runAdd(struct LoanList *list, char *words[], const int count)
{
    // a word is missing or too many
    if (count != ADD_COUNT) {
        fprintf(stderr, "Use: add NAME THING DAY\n");
        return;
    }

    // the last word is the day
    int day = 0;
    if (!readNumber(words[3], &day)) {
        fprintf(stderr, "The day is not a number.\n");
        return;
    }

    // makeLoan checks the values
    struct Loan loan = {0};
    if (!makeLoan(&loan, words[1], words[2], day)) {
        fprintf(stderr, "Invalid name, thing or day.\n");
        return;
    }

    // the list may have no memory left
    if (!addLoan(list, &loan)) {
        fprintf(stderr, "Not enough memory.\n");
    }
}

/*
 * Print the loans, one row for each.
 */
static void printLoans(const struct LoanList *list)
{
    for (int index = 0; index < list->count; ++index) {
        // the user counts from 1
        const struct Loan *loan = &list->loans[index];
        printf("%2d ", index + 1);

        // - puts a text at the left of its column
        printf("%-12s %-12s", loan->name, loan->thing);
        printf(" day %3d\n", loan->day);
    }
}

/*
 * Remove the loan of a thing that is back.
 */
static void runBack(struct LoanList *list, char *words[], const int count)
{
    // the word back and a number, counted from 1
    int number = 0;
    if (count != BACK_COUNT || !readNumber(words[1], &number) || number < 1) {
        fprintf(stderr, "Use: back NUMBER\n");
        return;
    }

    // the array starts at index 0
    if (!removeLoan(list, number - 1)) {
        fprintf(stderr, "No loan has this number.\n");
    }
}

/*
 * Save the loans into the file that the words name.
 */
static void runSave(const struct LoanList *list, char *words[], const int count)
{
    // the second word is the file name
    if (count != SAVE_COUNT) {
        fprintf(stderr, "Use: save FILE\n");
        return;
    }

    // a missing folder or a full disk
    if (!saveText(list, words[1])) {
        fprintf(stderr, "Cannot write the file.\n");
    }
}

/*
 * Load the loans from the file that the words name.
 */
static void runLoad(struct LoanList *list, char *words[], const int count)
{
    // the second word is the file name
    if (count != LOAD_COUNT) {
        fprintf(stderr, "Use: load FILE\n");
        return;
    }

    // after LOAD_DONE nothing is printed
    const int result = loadText(list, words[1]);
    if (result == LOAD_NO_FILE) {
        fprintf(stderr, "Cannot read the file.\n");
    }
    if (result == LOAD_NO_MEMORY) {
        fprintf(stderr, "Not enough memory.\n");
    }
    if (result > 0) {
        fprintf(stderr, "Line %d is wrong.\n", result);
    }
}

/*
 * Export the loans as bytes into the file that the words name.
 */
static void runExport(const struct LoanList *list, char *words[], const int count)
{
    // the second word is the file name
    if (count != EXPORT_COUNT) {
        fprintf(stderr, "Use: export FILE\n");
        return;
    }

    // the same message as for save
    if (!saveBytes(list, words[1])) {
        fprintf(stderr, "Cannot write the file.\n");
    }
}

/*
 * Import the loans from the binary file that the words name.
 */
static void runImport(struct LoanList *list, char *words[], const int count)
{
    // the second word is the file name
    if (count != IMPORT_COUNT) {
        fprintf(stderr, "Use: import FILE\n");
        return;
    }

    // one message for each failure
    if (!loadBytes(list, words[1])) {
        fprintf(stderr, "Cannot read this file.\n");
    }
}

void runCommand(struct LoanList *list, char *line)
{
    // split the line into words
    char *words[WORD_LIMIT] = {NULL};
    const int count = splitWords(line, words, WORD_LIMIT);

    // list is a command of one word
    if (count == 1 && strcmp(words[0], "list") == 0) {
        printLoans(list);
        return;
    }

    // sort changes the order of the list
    if (count == 1 && strcmp(words[0], "sort") == 0) {
        sortLoans(list);
        return;
    }

    // back removes a loan
    if (count > 0 && strcmp(words[0], "back") == 0) {
        runBack(list, words, count);
        return;
    }

    // save writes the loans into a file
    if (count > 0 && strcmp(words[0], "save") == 0) {
        runSave(list, words, count);
        return;
    }

    // load reads the loans from a file
    if (count > 0 && strcmp(words[0], "load") == 0) {
        runLoad(list, words, count);
        return;
    }

    // export writes a binary file
    if (count > 0 && strcmp(words[0], "export") == 0) {
        runExport(list, words, count);
        return;
    }

    // import reads a binary file
    if (count > 0 && strcmp(words[0], "import") == 0) {
        runImport(list, words, count);
        return;
    }

    // the first word names the command
    if (count == 0 || strcmp(words[0], "add") != 0) {
        fprintf(stderr, "Unknown command.\n");
        return;
    }
    runAdd(list, words, count);
}
