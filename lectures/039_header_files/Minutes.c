#include "Minutes.h"

#include <stdbool.h>

/*
 * Check whether a day has this time.
 */
static bool isTime(const int hour, const int minute)
{
    // a day goes from 00:00 to 23:59
    const bool validHour = hour >= 0 && hour < 24;
    const bool validMinute = minute >= 0 && minute < 60;

    // expose whether both are right
    return validHour && validMinute;
}

int getMinutes(const int hour, const int minute)
{
    // a day must have this time
    if (!isTime(hour, minute)) {
        return -1;
    }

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
