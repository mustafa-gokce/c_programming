#include <stdio.h>

#include "Minutes.h"

int main(void)
{
    // minutes since midnight
    const int start = getMinutes(9, 0);
    const int end = getMinutes(10, 30);

    // both results go into the next call
    const int duration = getDuration(start, end);

    // the answer in two forms
    printf("%d minutes\n", duration);
    printf("%d h %d min\n", duration / 60, duration % 60);
    return 0;
}
