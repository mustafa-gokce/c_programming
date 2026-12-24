#include "Copy.h"

#include <stdlib.h>
#include <string.h>

char *copyText(const char *text)
{
    // one byte more for '\0'
    const int length = (int) strlen(text);
    char *copy = malloc(length + 1);
    if (copy == NULL) {
        return NULL;
    }

    // <= copies '\0' too
    for (int index = 0; index <= length; ++index) {
        copy[index] = text[index];
    }
    return copy;
}
