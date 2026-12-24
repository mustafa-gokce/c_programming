#include <stdio.h>
#include <string.h>

#include "Line.h"
#include "include/Card.h"

// room for 63 characters and '\0'
#define LINE_SIZE 64

// the program and its file
#define ARGUMENT_COUNT 2

/*
 * Ask each card of the file and count the right answers.
 */
static void askCards(FILE *file);

int main(int argc, char *argv[])
{
    // the name of the file is an argument
    if (argc != ARGUMENT_COUNT) {
        fprintf(stderr, "usage: %s FILE\n", argv[0]);
        return 1;
    }

    // open the file of the cards
    FILE *file = fopen(argv[1], "r");
    if (file == NULL) {
        fprintf(stderr, "Cannot read %s.\n", argv[1]);
        return 1;
    }
    askCards(file);
    fclose(file);
    return 0;
}

static void askCards(FILE *file)
{
    int askedCount = 0;
    int rightCount = 0;

    // a line that is too long is not a card either
    char line[LINE_SIZE] = "";
    while (readLine(line, LINE_SIZE, file) != LINE_END) {
        struct Card card = {0};
        if (!parseCard(line, &card)) {
            fprintf(stderr, "Not a card: %s\n", line);
            continue;
        }

        // no new line: print the question now
        printf("%s: ", card.question);
        fflush(stdout);
        char answer[LINE_SIZE] = "";
        if (readLine(answer, LINE_SIZE, stdin) == LINE_END) {
            printf("\n");
            break;
        }

        // compare the two texts
        ++askedCount;
        if (strcmp(answer, card.answer) == 0) {
            ++rightCount;
            printf("Right.\n");
        } else {
            printf("Wrong, it is %s.\n", card.answer);
        }
    }
    printf("%d of %d\n", rightCount, askedCount);
}
