#ifndef MEMORY_FUNCTIONS_READINGS_H
#define MEMORY_FUNCTIONS_READINGS_H

/*
 * Put a reading in front, the oldest one at the end is lost.
 * The array has at least one element.
 */
void addReading(int readings[], int count, int reading);

/*
 * Set all readings to 0.
 */
void clearReadings(int readings[], int count);

#endif // MEMORY_FUNCTIONS_READINGS_H
