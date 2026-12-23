#include <stdio.h>
#include <string.h>

#include "Line.h"

// room for 19 characters and '\0'
#define NAME_SIZE 20

/*
 * Print the top or bottom of the frame.
*/
static void printBorder(int length);

int main(void)
{
    // one badge for each name
    char name[NAME_SIZE] = "";
    int result = LINE_READ;
    while (result != LINE_END) {
        printf("Name: ");
        result = readLine(name, NAME_SIZE, stdin);
        if (result == LINE_TOO_LONG) {
            fprintf(stderr, "Name too long.\n");
        }

        // the name in its frame
        if (result == LINE_READ) {
            const int length = (int) strlen(name);
            printBorder(length);
            printf("| %s |\n", name);
            printBorder(length);
        }
    }

    // end the line of the last question
    printf("\n");
    return 0;
}

static void printBorder(const int length)
{
    printf("+-");
    for (int index = 0; index < length; ++index) {
        printf("-");
    }
    printf("-+\n");
}
