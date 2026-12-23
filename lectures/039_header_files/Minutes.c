#include "Minutes.h"

#include <stdbool.h>

/*
 * Check whether a day has this time.
 */
static bool isTime(const int hour, const int minute)
{
    // a day goes from 00:00 to 23:59
    const bool validHour = hour >= 0 && hour < HOURS_OF_DAY;
    const bool validMinute = minute >= 0 && minute < MINUTES_OF_HOUR;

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
    const int minutes = hour * MINUTES_OF_HOUR + minute;

    // expose the minutes since midnight
    return minutes;
}

int getDuration(const int from, const int to)
{
    // an end before the start is on the next day
    if (to < from) {
        return to - from + MINUTES_OF_DAY;
    }

    // expose the minutes from start to end
    return to - from;
}
