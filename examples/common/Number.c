#include "Number.h"

#include <limits.h>
#include <stdio.h>
#include <stdlib.h>

bool isNumber(const char text[])
{
    // ask for a number and one character more
    int number = 0;
    char extra = '\0';
    const int count = sscanf(text, "%d %c", &number, &extra);

    // only the number was there
    return count == 1;
}

bool readNumber(const char *text, int *number)
{
    // convert, end shows where it stopped
    char *end = NULL;
    const long long value = strtoll(text, &end, 10);

    // there was no number
    if (end == text) {
        return false;
    }

    // there is more behind the number
    if (*end != '\0') {
        return false;
    }

    // the number does not fit in an int
    if (value < INT_MIN || value > INT_MAX) {
        return false;
    }

    // hand the number back
    *number = (int) value;
    return true;
}
