#include <stdbool.h>
#include <stdio.h>

// the program's name and one file
#define ARGUMENT_COUNT 2

int main(int argc, char *argv[])
{
    // the name of the file is needed
    if (argc != ARGUMENT_COUNT) {
        fprintf(stderr, "Usage: %s FILE\n", argv[0]);
        return 1;
    }

    // argv[1] is the first argument
    const char *fileName = argv[1];
    FILE *file = fopen(fileName, "r");
    if (file == NULL) {
        fprintf(stderr, "Cannot open %s.\n", fileName);
        return 1;
    }

    // a number before each line
    int lineNumber = 0;
    bool isLineStart = true;
    int character = fgetc(file);
    while (character != EOF) {
        if (isLineStart) {
            ++lineNumber;
            printf("%3d ", lineNumber);
        }

        // show it; a new line ends the line
        printf("%c", character);
        isLineStart = character == '\n';
        character = fgetc(file);
    }

    // the end of the file, or an error?
    if (ferror(file) != 0) {
        fprintf(stderr, "Cannot read %s.\n", fileName);
        fclose(file);
        return 1;
    }

    // close the file
    fclose(file);
    return 0;
}
