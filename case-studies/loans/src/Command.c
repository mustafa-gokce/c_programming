#include "../include/Command.h"

#include <stdio.h>
#include <string.h>

#include "Number.h"
#include "Words.h"

// the words add, name, thing and day
#define ADD_COUNT 4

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

void runCommand(struct LoanList *list, char *line)
{
    // split the line into words
    char *words[WORD_LIMIT] = {NULL};
    const int count = splitWords(line, words, WORD_LIMIT);

    // the first word names the command
    if (count == 0 || strcmp(words[0], "add") != 0) {
        fprintf(stderr, "Unknown command.\n");
        return;
    }
    runAdd(list, words, count);
}
