#include "Length.h"

int getLength(const char *text)
{
    // move to the null terminator
    const char *end = text;
    while (*end != '\0') {
        ++end;
    }

    // the distance between the two
    return (int) (end - text);
}
