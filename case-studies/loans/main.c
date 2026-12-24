#include <stdbool.h>
#include <stdio.h>
#include <string.h>

#include "Line.h"
#include "include/Command.h"
#include "include/List.h"

// room for 63 characters and '\0'
#define LINE_SIZE 64

int main(void)
{
    // the list is empty at the start
    struct LoanList list = {0};
    char line[LINE_SIZE] = "";
    while (true) {
        // no new line: print it now
        printf("> ");
        fflush(stdout);
        const int result = readLine(line, LINE_SIZE, stdin);

        // the input has ended
        if (result == LINE_END) {
            printf("\n");
            break;
        }

        // too long: ask again
        if (result == LINE_TOO_LONG) {
            fprintf(stderr, "Line too long.\n");
            continue;
        }

        // the user stops the program
        if (strcmp(line, "quit") == 0) {
            break;
        }
        runCommand(&list, line);
    }
    freeLoans(&list);
    return 0;
}
