#include <stdbool.h>
#include <stdio.h>

#define ARGUMENT_COUNT 2 // the program's name and one file

/*
 * Print each line of a file with its number.
 */
static void printLines(FILE *file);

int main(int argc, char *argv[])
{
    // name of the file must be given
    if (argc != ARGUMENT_COUNT) {
        fprintf(stderr, "Usage: %s FILE\n", argv[0]);
        return 1;
    }

    // file must open, argv[1] is the first argument
    const char *fileName = argv[1];
    FILE *file = fopen(fileName, "r");
    if (file == NULL) {
        fprintf(stderr, "Cannot open %s.\n", fileName);
        return 1;
    }

    // print the lines with their numbers
    printLines(file);

    // file must be read up to its end
    if (ferror(file) != 0) {
        fprintf(stderr, "Cannot read %s.\n", fileName);
        fclose(file);
        return 1;
    }

    // close the file
    fclose(file);
    return 0;
}

static void printLines(FILE *file)
{
    // print a number before each line
    int lineNumber = 0;
    bool lineStarted = true;
    int character = fgetc(file);
    while (character != EOF) {
        // print the number at the start of a line
        if (lineStarted) {
            ++lineNumber;
            printf("%3d ", lineNumber);
        }

        // show the character, a new line ends the line
        printf("%c", character);
        lineStarted = character == '\n';
        character = fgetc(file);
    }
}
