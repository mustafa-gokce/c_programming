#include "Number.h"

#include <limits.h>
#include <stdlib.h>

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
