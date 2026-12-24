#include <stdio.h>

#include "Line.h"
#include "Number.h"

#define LINE_SIZE 20 // room for 19 characters and '\0'

int main(void)
{
    // ask until the answer is a number
    char line[LINE_SIZE] = "";
    int number = 0;
    bool valid = false;
    while (!valid) {
        // input must have another line
        printf("Floor: ");
        const enum LineType result = readLine(line, LINE_SIZE, stdin);
        if (result == LINE_END) {
            fprintf(stderr, "No floor.\n");
            return 1;
        }

        // check the whole line first, then the number
        valid = result == LINE_READ && readNumber(line, &number);
        if (!valid) {
            fprintf(stderr, "That is not a number.\n");
        }
    }

    // show the floor, the line was a number
    printf("Going to floor %d.\n", number);
    return 0;
}
