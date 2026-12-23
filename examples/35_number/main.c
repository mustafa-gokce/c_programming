#include <stdio.h>

#include "Line.h"
#include "Number.h"

// room for 18 characters, Enter, '\0'
#define LINE_SIZE 20

int main(void)
{
    // ask until the answer is a number
    char line[LINE_SIZE] = "";
    bool isValid = false;
    while (!isValid) {
        printf("Floor: ");
        const int result = readLine(line, LINE_SIZE, stdin);
        if (result == LINE_END) {
            fprintf(stderr, "No floor.\n");
            return 1;
        }

        // first the whole line, then the number
        isValid = result == LINE_READ && isNumber(line);
        if (!isValid) {
            fprintf(stderr, "Not a number.\n");
        }
    }

    // the line holds a number
    printf("Going to floor %s.\n", line);
    return 0;
}
