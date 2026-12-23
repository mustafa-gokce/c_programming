#include "Label.h"

#include <stdio.h>

int getLabel(char label[], const int size, const char name[], const int number)
{
    // build the label, snprintf writes at most size characters with '\0'
    return snprintf(label, size, "%s (%d)", name, number);
}
