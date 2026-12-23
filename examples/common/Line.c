#include "Line.h"

#include <string.h>

int readLine(char line[], const int size, FILE *file)
{
    // no line at all: the input has ended
    if (fgets(line, size, file) == NULL) {
        return LINE_END;
    }

    // a new line at the end: remove it
    const int length = (int) strlen(line);
    if (length > 0 && line[length - 1] == '\n') {
        line[length - 1] = '\0';
        return LINE_READ;
    }

    // discard the rest of this line
    int count = 0;
    int character = fgetc(file);
    while (character != '\n' && character != EOF) {
        ++count;
        character = fgetc(file);
    }

    // characters were lost: too long
    if (count > 0) {
        return LINE_TOO_LONG;
    }
    return LINE_READ;
}
