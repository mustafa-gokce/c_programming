#ifndef CLOCK_MINUTES_H
#define CLOCK_MINUTES_H

/*
 * Get the minutes since midnight.
 * The result is -1 when no day has this time.
 */
int getMinutes(int hour, int minute);

/*
 * Get the minutes from start to end.
 */
int getDuration(int from, int to);

#endif // CLOCK_MINUTES_H
