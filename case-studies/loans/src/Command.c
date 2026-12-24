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

// the elements of the table of commands
#define COMMAND_COUNT 9

struct Command
{
    const char *name;                                             // the first word of a line
    void (*run)(struct LoanList *list, char *words[], int count); // its function
    const char *usage;                                            // the words to type
};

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
static void runList(struct LoanList *list, char *words[], const int count)
{
    // every command has the same parameters
    (void) words;
    if (count != 1) {
        fprintf(stderr, "Use: list\n");
        return;
    }

    // one row for each loan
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
 * Sort the loans by day and name.
 */
static void runSort(struct LoanList *list, char *words[], const int count)
{
    // the words are not needed here
    (void) words;
    if (count != 1) {
        fprintf(stderr, "Use: sort\n");
        return;
    }
    sortLoans(list);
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
static void runSave(struct LoanList *list, char *words[], const int count)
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
static void runExport(struct LoanList *list, char *words[], const int count)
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

/*
 * Print the usage of each command.
 */
static void runHelp(struct LoanList *list, char *words[], int count);

// one element for each command
static const struct Command commands[COMMAND_COUNT] = {
    {"add", runAdd, "add NAME THING DAY"},
    {"list", runList, "list"},
    {"sort", runSort, "sort"},
    {"back", runBack, "back NUMBER"},
    {"save", runSave, "save FILE"},
    {"load", runLoad, "load FILE"},
    {"export", runExport, "export FILE"},
    {"import", runImport, "import FILE"},
    {"help", runHelp, "help"},
};

static void runHelp(struct LoanList *list, char *words[], const int count)
{
    // help needs no list and no words
    (void) list;
    (void) words;
    if (count != 1) {
        fprintf(stderr, "Use: help\n");
        return;
    }

    // one row for each element of the table
    for (int index = 0; index < COMMAND_COUNT; ++index) {
        printf("%s\n", commands[index].usage);
    }

    // main handles quit, so it is not in the table
    printf("quit\n");
}

void runCommand(struct LoanList *list, char *line)
{
    // split the line into words
    char *words[WORD_LIMIT] = {NULL};
    const int count = splitWords(line, words, WORD_LIMIT);

    // an empty line has no first word
    for (int index = 0; count > 0 && index < COMMAND_COUNT; ++index) {
        if (strcmp(words[0], commands[index].name) == 0) {
            commands[index].run(list, words, count);
            return;
        }
    }
    fprintf(stderr, "Unknown command.\n");
}
