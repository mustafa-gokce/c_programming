#include <stdio.h>

#include "Minutes.h"

int main(void)
{
    // get the minutes since midnight
    const int start = getMinutes(9, 0);
    const int end = getMinutes(10, 30);

    // get the duration, both results go into the call
    const int duration = getDuration(start, end);

    // show the duration in two forms
    printf("%d minutes\n", duration);
    printf("%d h %d min\n", duration / 60, duration % 60);

    // ask for a time that no day has
    const int late = getMinutes(25, 0);
    printf("25:00 gives %d\n", late);
    return 0;
}
