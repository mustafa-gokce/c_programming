#include "../include/Command.h"

#include <stdio.h>
#include <string.h>

#include "../include/Store.h"
#include "Number.h"
#include "Words.h"

#define ADD_COUNT 4                // the words add, name, thing and day
#define BACK_COUNT 2               // the word back and a number
#define SAVE_COUNT 2               // the word save and a file name
#define LOAD_COUNT 2               // the word load and a file name
#define EXPORT_COUNT 2             // the word export and a file name
#define IMPORT_COUNT 2             // the word import and a file name
#define WORD_LIMIT (ADD_COUNT + 1) // one more, to notice a line that is too long

#define UNKNOWN_MESSAGE "Unknown command.\n"     // answer to a line without a command
#define BACK_MESSAGE "Use: back NUMBER\n"        // answer to a wrong line with back
#define MEMORY_MESSAGE "Not enough memory.\n"    // answer when no loan can be added
#define WRITE_MESSAGE "Cannot write the file.\n" // answer when saving fails
#define READ_MESSAGE "Cannot read the file.\n"   // answer when loading fails

/*
 * Add the loan that the words describe.
 */
static void runAdd(struct LoanList *list, char *words[], const int count)
{
    // line must have a name, a thing and a day
    if (count != ADD_COUNT) {
        fprintf(stderr, "Use: add NAME THING DAY\n");
        return;
    }

    // last word must be a number, it is the day
    int day = 0;
    if (!readNumber(words[3], &day)) {
        fprintf(stderr, "The day is not a number.\n");
        return;
    }

    // name, thing and day must be valid
    struct Loan loan = {0};
    if (!makeLoan(words[1], words[2], day, &loan)) {
        fprintf(stderr, "Invalid name, thing or day.\n");
        return;
    }

    // list must have memory for the loan
    if (!addLoan(list, &loan)) {
        fprintf(stderr, MEMORY_MESSAGE);
    }
}

/*
 * Print the loans, one row for each.
 */
static void printLoans(const struct LoanList *list)
{
    for (int index = 0; index < list->count; ++index) {
        // print the number of the loan, the user counts from 1
        const struct Loan *loan = &list->loans[index];
        printf("%2d ", index + 1);

        // print the values, - puts a text at the left of its column
        printf("%-12s %-12s", loan->name, loan->thing);
        printf(" day %3d\n", loan->day);
    }
}

/*
 * Remove the loan of a thing that is back.
 */
static void runBack(struct LoanList *list, char *words[], const int count)
{
    // line must have a second word
    if (count != BACK_COUNT) {
        fprintf(stderr, BACK_MESSAGE);
        return;
    }

    // second word must be a number
    int number = 0;
    if (!readNumber(words[1], &number)) {
        fprintf(stderr, BACK_MESSAGE);
        return;
    }

    // number must be positive, the user counts from 1
    if (number < 1) {
        fprintf(stderr, BACK_MESSAGE);
        return;
    }

    // list must have this loan, its array starts at index 0
    if (!removeLoan(list, number - 1)) {
        fprintf(stderr, "No loan has this number.\n");
    }
}

/*
 * Save the loans into the file that the words name.
 */
static void runSave(const struct LoanList *list, char *words[], const int count)
{
    // line must have the name of a file
    if (count != SAVE_COUNT) {
        fprintf(stderr, "Use: save FILE\n");
        return;
    }

    // file must take the loans, its folder may be missing or the disk full
    if (!saveText(list, words[1])) {
        fprintf(stderr, WRITE_MESSAGE);
    }
}

/*
 * Load the loans from the file that the words name.
 */
static void runLoad(struct LoanList *list, char *words[], const int count)
{
    // line must have the name of a file
    if (count != LOAD_COUNT) {
        fprintf(stderr, "Use: load FILE\n");
        return;
    }

    // load the file, each result but LOAD_DONE has its own message
    int wrongLine = 0;
    switch (loadText(list, words[1], &wrongLine)) {
    case LOAD_DONE: {
        break;
    }
    case LOAD_NO_FILE: {
        fprintf(stderr, READ_MESSAGE);
        break;
    }
    case LOAD_NO_MEMORY: {
        fprintf(stderr, MEMORY_MESSAGE);
        break;
    }
    case LOAD_WRONG_LINE: {
        fprintf(stderr, "Line %d is wrong.\n", wrongLine);
        break;
    }
    }
}

/*
 * Export the loans as bytes into the file that the words name.
 */
static void runExport(const struct LoanList *list, char *words[], const int count)
{
    // line must have the name of a file
    if (count != EXPORT_COUNT) {
        fprintf(stderr, "Use: export FILE\n");
        return;
    }

    // file must take the loans, with the same message as for save
    if (!saveBytes(list, words[1])) {
        fprintf(stderr, WRITE_MESSAGE);
    }
}

/*
 * Import the loans from the binary file that the words name.
 */
static void runImport(struct LoanList *list, char *words[], const int count)
{
    // line must have the name of a file
    if (count != IMPORT_COUNT) {
        fprintf(stderr, "Use: import FILE\n");
        return;
    }

    // file must hold valid loans, one message stands for each failure
    if (!loadBytes(list, words[1])) {
        fprintf(stderr, READ_MESSAGE);
    }
}

void runCommand(struct LoanList *list, char *line)
{
    // line must have a word, splitWords cuts it into words
    char *words[WORD_LIMIT] = {NULL};
    const int count = splitWords(line, words, WORD_LIMIT);
    if (count == 0) {
        fprintf(stderr, UNKNOWN_MESSAGE);
        return;
    }

    // check the word list, it stands alone
    if (count == 1 && strcmp(words[0], "list") == 0) {
        printLoans(list);
        return;
    }

    // check the word sort, it stands alone
    if (count == 1 && strcmp(words[0], "sort") == 0) {
        sortLoans(list);
        return;
    }

    // check the word back
    if (strcmp(words[0], "back") == 0) {
        runBack(list, words, count);
        return;
    }

    // check the word save
    if (strcmp(words[0], "save") == 0) {
        runSave(list, words, count);
        return;
    }

    // check the word load
    if (strcmp(words[0], "load") == 0) {
        runLoad(list, words, count);
        return;
    }

    // check the word export
    if (strcmp(words[0], "export") == 0) {
        runExport(list, words, count);
        return;
    }

    // check the word import
    if (strcmp(words[0], "import") == 0) {
        runImport(list, words, count);
        return;
    }

    // first word must be add
    if (strcmp(words[0], "add") != 0) {
        fprintf(stderr, UNKNOWN_MESSAGE);
        return;
    }

    // add the loan
    runAdd(list, words, count);
}
