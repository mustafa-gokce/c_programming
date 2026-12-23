#include "Minutes.h"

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
