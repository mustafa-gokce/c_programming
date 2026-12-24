#include "Weekday.h"

#include <string.h>

// the number of days in a week
#define DAY_COUNT 7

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

    // compare with one name after another
    for (int index = 0; index < DAY_COUNT; ++index) {
        if (strcmp(text, names[index]) == 0) {
            return index;
        }
    }
    return -1;
}
