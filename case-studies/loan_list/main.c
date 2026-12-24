#include <stdbool.h>
#include <stdio.h>
#include <string.h>

#include "Line.h"
#include "include/Command.h"
#include "include/List.h"
#include "include/Settings.h"

int main(void)
{
    // the list is empty at the start
    struct LoanList list = {0};

    // run one command for each line
    char line[LINE_SIZE] = "";
    while (true) {
        // print the prompt at once, it has no new line
        printf("> ");
        fflush(stdout);

        // input must have another line
        const enum LineType result = readLine(line, LINE_SIZE, stdin);
        if (result == LINE_END) {
            printf("\n");
            break;
        }

        // line must fit into the array
        if (result == LINE_TOO_LONG) {
            fprintf(stderr, "Line too long.\n");
            continue;
        }

        // check the word quit
        if (strcmp(line, "quit") == 0) {
            break;
        }

        // run every other command
        runCommand(&list, line);
    }

    // free the loans
    freeLoans(&list);
    return 0;
}
