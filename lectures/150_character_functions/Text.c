#include "Text.h"

#include <ctype.h>

void makeUpperCase(char *text)
{
    // toupper needs a number from 0 to 255, and a char can be below 0
    for (char *place = text; *place != '\0'; ++place) {
        *place = (char) toupper((unsigned char) *place);
    }
}
