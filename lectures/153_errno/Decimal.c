#include "Decimal.h"

#include <errno.h>
#include <stdlib.h>

bool readDecimal(const char *text, double *number)
{
    // start with 0, strtod sets errno only when it fails
    errno = 0;

    // text must start with a number, end points behind it
    char *end = NULL;
    const double value = strtod(text, &end);
    if (end == text) {
        return false;
    }

    // nothing must stand behind the number
    if (*end != '\0') {
        return false;
    }

    // number must fit in a double
    if (errno == ERANGE) {
        return false;
    }

    // hand the number back
    *number = value;

    // the text was a number
    return true;
}
