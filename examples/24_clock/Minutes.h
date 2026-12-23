#ifndef CLOCK_MINUTES_H
#define CLOCK_MINUTES_H

#include "Day.h"

/*
 * Get the minutes since midnight.
 * A result is below MINUTES_OF_DAY.
 * A time that no day has gives -1.
 */
int getMinutes(int hour, int minute);

/*
 * Get the minutes from start to end.
 * An end before the start is on the next day.
 */
int getDuration(int from, int to);

#endif // CLOCK_MINUTES_H
