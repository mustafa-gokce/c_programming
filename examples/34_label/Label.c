#include "Label.h"

#include <stdio.h>

int getLabel(char label[], const int size, const char name[], const int number)
{
    // snprintf writes at most size characters, '\0' included
    return snprintf(label, size, "%s (%d)", name, number);
}
