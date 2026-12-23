#include <stdio.h>

#include "Answer.h"
#include "Line.h"

// room for 8 characters, Enter and '\0'
#define ANSWER_SIZE 10

int main(void)
{
    // ask and read
    char answer[ANSWER_SIZE] = "";
    printf("Continue? ");
    if (readLine(answer, ANSWER_SIZE, stdin) != LINE_READ) {
        fprintf(stderr, "Please type a short answer.\n");
        return 1;
    }

    // show what was understood
    if (isYes(answer)) {
        printf("The answer is yes.\n");
    } else {
        printf("The answer is no.\n");
    }
    return 0;
}
