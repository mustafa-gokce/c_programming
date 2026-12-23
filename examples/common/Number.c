#include "Number.h"

#include <stdio.h>

bool isNumber(const char text[])
{
    // ask for a number and one character more
    int number = 0;
    char extra = '\0';
    const int count = sscanf(text, "%d %c", &number, &extra);

    // only the number was there
    return count == 1;
}
