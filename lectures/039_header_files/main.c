#include <stdio.h>

#include "Day.h"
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
    printf("%d h %d min\n", duration / MINUTES_OF_HOUR, duration % MINUTES_OF_HOUR);

    // show what is left of the day
    const int left = MINUTES_OF_DAY - end;
    printf("%d minutes left\n", left);

    // ask for a time that no day has
    const int late = getMinutes(25, 0);
    printf("25:00 gives %d\n", late);
    return 0;
}
