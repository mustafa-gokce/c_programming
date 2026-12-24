#include "../include/Command.h"

#include <stdio.h>
#include <string.h>

#include "Number.h"
#include "Words.h"

#define ADD_COUNT 4                // the words add, name, thing and day
#define WORD_LIMIT (ADD_COUNT + 1) // one more, to notice a line that is too long

#define UNKNOWN_MESSAGE "Unknown command.\n" // answer to a line without a command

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
        fprintf(stderr, "Not enough memory.\n");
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

    // first word must be add
    if (strcmp(words[0], "add") != 0) {
        fprintf(stderr, UNKNOWN_MESSAGE);
        return;
    }

    // add the loan
    runAdd(list, words, count);
}
