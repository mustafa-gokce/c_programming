#include <stdio.h>
#include <string.h>

#include "Readings.h"

#define READING_COUNT 5 // temperatures that are kept

/*
 * Print a name and all readings in one line.
 */
static void printReadings(const char *name, const int readings[], int count);

int main(void)
{
    // the first temperature is the newest one
    int readings[READING_COUNT] = {20, 22, 19, 18, 21};

    // keep a copy, an array cannot be copied with =
    int saved[READING_COUNT] = {0};
    memcpy(saved, readings, sizeof(saved));

    // add a temperature, the copy stays as it is
    addReading(readings, READING_COUNT, 23);
    printReadings("saved", saved, READING_COUNT);
    printReadings("now", readings, READING_COUNT);

    // clear the array
    clearReadings(readings, READING_COUNT);
    printReadings("cleared", readings, READING_COUNT);
    return 0;
}

static void printReadings(const char *name, const int readings[], const int count)
{
    printf("%s:", name);
    for (int index = 0; index < count; ++index) {
        printf(" %d", readings[index]);
    }
    printf("\n");
}
