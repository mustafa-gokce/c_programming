#include "Number.h"

#include <limits.h>
#include <stdlib.h>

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
