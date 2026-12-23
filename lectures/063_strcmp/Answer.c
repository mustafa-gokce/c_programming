#include "Answer.h"

#include <string.h>

bool isYes(const char answer[])
{
    // check the whole word, strcmp gives 0 for equal strings
    if (strcmp(answer, "yes") == 0) {
        return true;
    }

    // check the short form too
    return strcmp(answer, "y") == 0;
}
