#include <stdio.h>

#include "Line.h"
#include "Number.h"

// room for 19 characters and '\0'
#define LINE_SIZE 20

int main(void)
{
    // ask until the answer is a number
    char line[LINE_SIZE] = "";
    int number = 0;
    bool isValid = false;
    while (!isValid) {
        printf("Floor: ");
        const int result = readLine(line, LINE_SIZE, stdin);
        if (result == LINE_END) {
            fprintf(stderr, "No floor.\n");
            return 1;
        }

        // first the whole line, then the number
        isValid = result == LINE_READ && readNumber(line, &number);
        if (!isValid) {
            fprintf(stderr, "Not a number.\n");
        }
    }

    // the line was a number
    printf("Going to floor %d.\n", number);
    return 0;
}
