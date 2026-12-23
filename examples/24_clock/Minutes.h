#ifndef CLOCK_MINUTES_H
#define CLOCK_MINUTES_H

/*
 * Get the minutes since midnight.
 * A time that no day has gives -1.
 */
int getMinutes(int hour, int minute);

/*
 * Get the minutes from start to end.
 */
int getDuration(int from, int to);

#endif // CLOCK_MINUTES_H
