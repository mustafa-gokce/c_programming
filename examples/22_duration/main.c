#include <stdio.h>

int getMinutes(const int hour, const int minute)
{
    const int minutes = hour * 60 + minute;
    return minutes;
}

int getDuration(const int from, const int to)
{
    return to - from;
}

int main(void)
{
    // minutes since midnight
    const int start = getMinutes(9, 0);
    const int end = getMinutes(10, 30);

    // one result goes into a call
    const int duration = getDuration(start, end);

    // the answer in two forms
    printf("%d minutes\n", duration);
    printf("%d h %d min\n", duration / 60, duration % 60);
    return 0;
}
