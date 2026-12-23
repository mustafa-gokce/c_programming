#include <stdio.h>

int getMinutes(const int hour, const int minute)
{
    // turn the hours into minutes
    const int minutes = hour * 60 + minute;

    // expose the minutes since midnight
    return minutes;
}

int getDuration(const int from, const int to)
{
    // expose the minutes from start to end
    return to - from;
}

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
    return 0;
}
