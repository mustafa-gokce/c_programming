#include "Line.h"

#include <string.h>

enum LineType readLine(char line[], const int size, FILE *file)
{
    // input must have another line
    if (fgets(line, size, file) == NULL) {
        return LINE_END;
    }

    // check the last character, a whole line ends with a new line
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

    // no character must be lost
    if (count > 0) {
        return LINE_TOO_LONG;
    }

    // the line was read completely
    return LINE_READ;
}
