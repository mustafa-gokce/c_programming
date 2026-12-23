#include "Minutes.h"

int getMinutes(const int hour, const int minute)
{
    const int minutes = hour * 60 + minute;
    return minutes;
}

int getDuration(const int from, const int to)
{
    return to - from;
}
