#include <stdio.h>
#include <stdlib.h>

#include "Decimal.h"
#include "Line.h"

#define ARGUMENT_COUNT 2 // the program and its file
#define LINE_SIZE 40     // room for 39 characters and '\0'

#define RATE_MESSAGE "Line 1 of %s is not a rate.\n" // answer when the file has no number

/*
 * Open a file for reading, or end the program with a message.
 * The caller closes the file.
 */
static FILE *openFile(const char *fileName);

int main(int argc, char *argv[])
{
    // name of the file must be given
    if (argc != ARGUMENT_COUNT) {
        fprintf(stderr, "Usage: %s FILE\n", argv[0]);
        return 1;
    }

    // get an open file, without one the program ends here
    const char *fileName = argv[1];
    FILE *file = openFile(fileName);

    // first line must be complete
    char line[LINE_SIZE] = "";
    const enum LineType result = readLine(line, LINE_SIZE, file);
    fclose(file);
    if (result != LINE_READ) {
        fprintf(stderr, RATE_MESSAGE, fileName);
        return 1;
    }

    // line must be one decimal number
    double rate = 0;
    if (!readDecimal(line, &rate)) {
        fprintf(stderr, RATE_MESSAGE, fileName);
        return 1;
    }

    // change some euros into dollars
    const double euros = 50;
    printf("%.0f euros are %.2f dollars\n", euros, euros * rate);
    return 0;
}

static FILE *openFile(const char *fileName)
{
    // file must open, errno has the reason and perror prints it
    FILE *file = fopen(fileName, "r");
    if (file == NULL) {
        perror(fileName);
        exit(EXIT_FAILURE);
    }

    // expose the open file
    return file;
}
