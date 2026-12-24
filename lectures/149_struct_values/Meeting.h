#ifndef STRUCT_VALUES_MEETING_H
#define STRUCT_VALUES_MEETING_H

#include <stdbool.h>

#define HOURS_OF_DAY 24    // hours in one day
#define MINUTES_OF_HOUR 60 // minutes in one hour

/*
 * One time of a day.
 */
struct Clock
{
    int hour;   // from 0 to 23
    int minute; // from 0 to 59
};

/*
 * One meeting with its start and its end.
 */
struct Meeting
{
    const char *title;  // text for the output
    struct Clock start; // time when it begins
    struct Clock end;   // time when it is over
};

/*
 * Get the time that comes some minutes later.
 * After 23:59 the next day begins.
 */
struct Clock addMinutes(struct Clock time, int minutes);

/*
 * Check whether two times are the same.
 */
bool isSameTime(struct Clock first, struct Clock second);

#endif // STRUCT_VALUES_MEETING_H
