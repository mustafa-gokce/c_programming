#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>

// room for one line of text
#define LINE_SIZE 100

/*
 * Print the first line of a file.
 * The result says whether it worked.
 */
static bool printFirstLine(const char *fileName);

int main(int argc, char *argv[])
{
    // no argument: this source file
    const char *fileName = "main.c";
    if (argc > 1) {
        fileName = argv[1];
    }

    // one message for every failure
    if (!printFirstLine(fileName)) {
        fprintf(stderr, "Cannot read %s.\n", fileName);
        return 1;
    }
    return 0;
}

static bool printFirstLine(const char *fileName)
{
    // set before the first goto: no jump skips them
    bool isPrinted = false;
    char *line = NULL;

    // first: open the file
    FILE *file = fopen(fileName, "r");
    if (file == NULL) {
        goto done;
    }

    // second: ask for memory
    line = malloc(LINE_SIZE);
    if (line == NULL) {
        goto closeFile;
    }

    // third: read the first line
    if (fgets(line, LINE_SIZE, file) == NULL) {
        goto freeLine;
    }
    printf("%s", line);
    isPrinted = true;

    // clean up: the last one first
freeLine:
    free(line);
closeFile:
    fclose(file);
done:
    return isPrinted;
}
