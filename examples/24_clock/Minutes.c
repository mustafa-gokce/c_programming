#include "Minutes.h"

#include <stdbool.h>

/*
 * Check whether a day has this time.
 */
static bool isTime(int hour, int minute);

int getMinutes(const int hour, const int minute)
{
    // no such time
    if (!isTime(hour, minute)) {
        return -1;
    }

    // every hour has 60 minutes
    const int minutes = hour * 60 + minute;
    return minutes;
}

int getDuration(const int from, const int to)
{
    // over midnight, the end is on the next day
    if (to < from) {
        return to - from + MINUTES_OF_DAY;
    }
    return to - from;
}

static bool isTime(const int hour, const int minute)
{
    // a day goes from 00:00 to 23:59
    const bool isHour = hour >= 0 && hour < 24;
    const bool isMinute = minute >= 0 && minute < 60;
    return isHour && isMinute;
}
