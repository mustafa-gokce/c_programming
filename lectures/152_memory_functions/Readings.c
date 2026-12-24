#include "Readings.h"

#include <string.h>

void addReading(int readings[], const int count, const int reading)
{
    // move all but the last one, the old and the new place overlap
    memmove(readings + 1, readings, (count - 1) * sizeof(readings[0]));

    // keep the reading in front
    readings[0] = reading;
}

void clearReadings(int readings[], const int count)
{
    // memset fills bytes, so the size is in bytes too
    memset(readings, 0, count * sizeof(readings[0]));
}
