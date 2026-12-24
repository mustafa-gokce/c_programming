#include <stdbool.h>
#include <stdio.h>
#include <string.h>

#include "Line.h"

#define NAME_SIZE 20 // room for 19 characters and '\0'

/*
 * Print the top or bottom of the frame.
 */
static void printBorder(int length);

int main(void)
{
    // print one badge for each name
    char name[NAME_SIZE] = "";
    while (true) {
        // input must have another line
        printf("Name: ");
        const enum LineType result = readLine(name, NAME_SIZE, stdin);
        if (result == LINE_END) {
            printf("\n");
            break;
        }

        // name must fit into the array
        if (result == LINE_TOO_LONG) {
            fprintf(stderr, "Name too long.\n");
            continue;
        }

        // print the name in its frame
        const int length = (int) strlen(name);
        printBorder(length);
        printf("| %s |\n", name);
        printBorder(length);
    }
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
