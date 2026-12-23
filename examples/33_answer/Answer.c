#include "Answer.h"

#include <string.h>

bool isYes(const char answer[])
{
    // strcmp gives 0 for equal strings
    if (strcmp(answer, "yes") == 0) {
        return true;
    }
    return strcmp(answer, "y") == 0;
}
