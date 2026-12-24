#include "Copy.h"

#include <stdlib.h>
#include <string.h>

char *copyText(const char *text)
{
    // memory must be there, with one byte more for '\0'
    const int length = (int) strlen(text);
    char *copy = malloc(length + 1);
    if (copy == NULL) {
        return NULL;
    }

    // copy every character, <= takes '\0' too
    for (int index = 0; index <= length; ++index) {
        copy[index] = text[index];
    }

    // expose the copy, the caller frees it
    return copy;
}
