#include "Meeting.h"

struct Clock addMinutes(const struct Clock time, const int minutes)
{
    // count the minutes since midnight
    const int minutesSinceMidnight = time.hour * MINUTES_OF_HOUR + time.minute + minutes;

    // split them into an hour and a minute again
    const struct Clock later = {
        .hour = minutesSinceMidnight / MINUTES_OF_HOUR % HOURS_OF_DAY,
        .minute = minutesSinceMidnight % MINUTES_OF_HOUR,
    };

    // expose the later time
    return later;
}

bool isSameTime(const struct Clock first, const struct Clock second)
{
    return first.hour == second.hour && first.minute == second.minute;
}
