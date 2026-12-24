#include "../include/Command.h"

#include <stdio.h>
#include <string.h>

#include "../include/Store.h"
#include "Number.h"
#include "Words.h"

#define ADD_COUNT 4                // the words add, name, thing and day
#define WORD_LIMIT (ADD_COUNT + 1) // one more, to notice a line that is too long
#define COMMAND_COUNT 9            // the elements of the table of commands

#define BACK_USAGE "back NUMBER"              // words to type for the command back
#define UNKNOWN_MESSAGE "Unknown command.\n"  // answer to a line without a command
#define USAGE_MESSAGE "Use: %s\n"             // answer to wrong or missing words, shows the usage
#define MEMORY_MESSAGE "Not enough memory.\n" // answer when no loan can be added
#define WRITE_MESSAGE "Cannot write the file.\n" // answer when saving fails
#define READ_MESSAGE "Cannot read the file.\n"   // answer when loading fails

/*
 * One command of the program.
 */
struct Command
{
    const char *name;                                  // the first word of a line
    const int wordCount;                               // words of a complete line
    void (*run)(struct LoanList *list, char *words[]); // its function
    const char *usage;                                 // the words to type
};

/*
 * Add the loan that the words describe.
 */
static void runAdd(struct LoanList *list, char *words[])
{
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
static void runList(struct LoanList *list, char *words[])
{
    // every command has the same parameters, the words are not needed
    (void) words;

    // print one row for each loan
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
 * Sort the loans by day and name.
 */
static void runSort(struct LoanList *list, char *words[])
{
    // every command has the same parameters, the words are not needed
    (void) words;

    // sort the list itself
    sortLoans(list);
}

/*
 * Remove the loan of a thing that is back.
 */
static void runBack(struct LoanList *list, char *words[])
{
    // second word must be a number
    int number = 0;
    if (!readNumber(words[1], &number)) {
        fprintf(stderr, USAGE_MESSAGE, BACK_USAGE);
        return;
    }

    // number must be positive, the user counts from 1
    if (number < 1) {
        fprintf(stderr, USAGE_MESSAGE, BACK_USAGE);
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
static void runSave(struct LoanList *list, char *words[])
{
    // file must take the loans, its folder may be missing or the disk full
    if (!saveText(list, words[1])) {
        fprintf(stderr, WRITE_MESSAGE);
    }
}

/*
 * Load the loans from the file that the words name.
 */
static void runLoad(struct LoanList *list, char *words[])
{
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
static void runExport(struct LoanList *list, char *words[])
{
    // file must take the loans, with the same message as for save
    if (!saveBytes(list, words[1])) {
        fprintf(stderr, WRITE_MESSAGE);
    }
}

/*
 * Import the loans from the binary file that the words name.
 */
static void runImport(struct LoanList *list, char *words[])
{
    // file must hold valid loans, one message stands for each failure
    if (!loadBytes(list, words[1])) {
        fprintf(stderr, READ_MESSAGE);
    }
}

/*
 * Print the usage of each command.
 */
static void runHelp(struct LoanList *list, char *words[]);

// one element for each command
static const struct Command Commands[COMMAND_COUNT] = {
    {"add", ADD_COUNT, runAdd, "add NAME THING DAY"},
    {"list", 1, runList, "list"},
    {"sort", 1, runSort, "sort"},
    {"back", 2, runBack, BACK_USAGE},
    {"save", 2, runSave, "save FILE"},
    {"load", 2, runLoad, "load FILE"},
    {"export", 2, runExport, "export FILE"},
    {"import", 2, runImport, "import FILE"},
    {"help", 1, runHelp, "help"},
};

static void runHelp(struct LoanList *list, char *words[])
{
    // every command has the same parameters, the list and the words are not needed
    (void) list;
    (void) words;

    // print one row for each element of the table
    for (int index = 0; index < COMMAND_COUNT; ++index) {
        printf("%s\n", Commands[index].usage);
    }

    // print quit too, main handles it, so it is not in the table
    printf("quit\n");
}

/*
 * Get the command with this name.
 * The result is NULL when the table has none.
 */
static const struct Command *getCommandWithName(const char *name)
{
    // iterate over commands and compare each name
    for (int index = 0; index < COMMAND_COUNT; ++index) {
        if (strcmp(name, Commands[index].name) == 0) {
            return &Commands[index];
        }
    }

    // the table has no such command
    return NULL;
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

    // command must be in the table
    const struct Command *command = getCommandWithName(words[0]);
    if (command == NULL) {
        fprintf(stderr, UNKNOWN_MESSAGE);
        return;
    }

    // line must have every word of the command, and no other
    if (count != command->wordCount) {
        fprintf(stderr, USAGE_MESSAGE, command->usage);
        return;
    }

    // run the command
    command->run(list, words);
}
