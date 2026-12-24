#include <stdio.h>
#include <string.h>

#include "Line.h"
#include "include/Card.h"
#include "include/Settings.h"

#define ARGUMENT_COUNT 2                 // the program and its file
#define READ_MESSAGE "Cannot read %s.\n" // answer when the file cannot be read

/*
 * Ask each card of the file and count the right answers.
 */
static void askCards(FILE *file);

int main(int argc, char *argv[])
{
    // name of the file must be given
    if (argc != ARGUMENT_COUNT) {
        fprintf(stderr, "Usage: %s FILE\n", argv[0]);
        return 1;
    }

    // file must open
    FILE *file = fopen(argv[1], "r");
    if (file == NULL) {
        fprintf(stderr, READ_MESSAGE, argv[1]);
        return 1;
    }

    // ask the cards of the file
    askCards(file);

    // file must be read up to its end
    if (ferror(file) != 0) {
        fprintf(stderr, READ_MESSAGE, argv[1]);
        fclose(file);
        return 1;
    }

    // close the file
    fclose(file);
    return 0;
}

static void askCards(FILE *file)
{
    // start without an answer
    int askedCount = 0;
    int rightCount = 0;

    // iterate over lines
    char line[LINE_SIZE] = "";
    while (readLine(line, LINE_SIZE, file) != LINE_END) {
        // line must be a card, one that is too long is none
        struct Card card = {0};
        if (!parseCard(line, &card)) {
            fprintf(stderr, "Not a card: %s.\n", line);
            continue;
        }

        // print the question at once, it has no new line
        printf("%s: ", card.question);
        fflush(stdout);

        // answer must be typed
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

    // show the result
    printf("%d of %d\n", rightCount, askedCount);
}
