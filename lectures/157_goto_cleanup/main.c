#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>

#define LINE_SIZE 100 // room for 99 characters and '\0', one line of text

/*
 * Print the first line of a file.
 * The result says whether it worked.
 */
static bool printFirstLine(const char *fileName);

int main(int argc, char *argv[])
{
    // take this source file when no name is given
    const char *fileName = "main.c";
    if (argc > 1) {
        fileName = argv[1];
    }

    // first line must be printed, every failure has one message
    if (!printFirstLine(fileName)) {
        fprintf(stderr, "Cannot read %s.\n", fileName);
        return 1;
    }
    return 0;
}

static bool printFirstLine(const char *fileName)
{
    // set both before the first goto, so that no jump skips them
    bool printed = false;
    char *line = NULL;

    // file must open
    FILE *file = fopen(fileName, "r");
    if (file == NULL) {
        goto done;
    }

    // memory must be there
    line = malloc(LINE_SIZE);
    if (line == NULL) {
        goto closeFile;
    }

    // line must be read
    if (fgets(line, LINE_SIZE, file) == NULL) {
        goto freeLine;
    }

    // print the line
    printf("%s", line);
    printed = true;

    // clean up, the last one first
freeLine:
    free(line);
closeFile:
    fclose(file);
done:
    return printed;
}
