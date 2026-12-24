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
    // text must start with a number, end points behind it
    char *end = NULL;
    const long long value = strtoll(text, &end, 10);
    if (end == text) {
        return false;
    }

    // nothing must stand behind the number
    if (*end != '\0') {
        return false;
    }

    // number must fit in an int
    if (value < INT_MIN || value > INT_MAX) {
        return false;
    }

    // hand the number back
    *number = (int) value;

    // the text was a number
    return true;
}
