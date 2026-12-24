#include "LogLine.h"

#include <string.h>

#define ERROR_START "ERROR;" // first field of an error, with its semicolon
#define SEPARATOR ";"        // character between two fields

bool isErrorLine(const char *line)
{
    // compare only as many characters as the first field has
    return strncmp(line, ERROR_START, strlen(ERROR_START)) == 0;
}

int splitFields(char *line, char *fields[], const int limit)
{
    // give the line to the first call, NULL to all others, so they go on
    int count = 0;
    char *field = strtok(line, SEPARATOR);
    while (field != NULL && count < limit) {
        fields[count] = field;
        ++count;
        field = strtok(NULL, SEPARATOR);
    }

    // expose how many fields were found
    return count;
}
