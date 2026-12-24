#include <stdio.h>
#include <string.h>

#include "LogLine.h"

#define FIELD_COUNT 3 // level, program and message

int main(void)
{
    // check the start of one line of a log
    char line[] = "ERROR;backup;disk full";
    if (isErrorLine(line)) {
        printf("an error\n");
    }

    // search a word in the whole line
    const char *place = strstr(line, "disk");
    if (place != NULL) {
        printf("found: %s\n", place);
    }

    // split the line and show its fields
    char *fields[FIELD_COUNT] = {NULL};
    const int count = splitFields(line, fields, FIELD_COUNT);
    for (int index = 0; index < count; ++index) {
        printf("field %d: %s\n", index, fields[index]);
    }

    // show the line, strtok has changed it
    printf("line: %s\n", line);
    return 0;
}
