#include "Weekday.h"

#include <string.h>

#define DAY_COUNT 7 // the number of days in a week

int getDayNumber(const char *text)
{
    // each element points to a name
    const char *names[DAY_COUNT] = {
        "Monday",
        "Tuesday",
        "Wednesday",
        "Thursday",
        "Friday",
        "Saturday",
        "Sunday",
    };

    // iterate over names and compare each one with the text
    for (int index = 0; index < DAY_COUNT; ++index) {
        if (strcmp(text, names[index]) == 0) {
            return index;
        }
    }

    // the text is no day of the week
    return -1;
}
