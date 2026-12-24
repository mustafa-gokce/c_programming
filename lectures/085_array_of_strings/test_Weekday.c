#include "testing.h"

#include "Weekday.h"

/*
 * Every name of the week gives its number, from 0 for Monday to 6 for Sunday.
 */
static void testAllDays(void)
{
    // the index of each name is the number of the day
    const char *names[] = {
        "Monday",
        "Tuesday",
        "Wednesday",
        "Thursday",
        "Friday",
        "Saturday",
        "Sunday",
    };

    // iterate over names
    const int nameCount = (int) (sizeof(names) / sizeof(names[0]));
    for (int index = 0; index < nameCount; ++index) {
        CHECK_INT(getDayNumber(names[index]), index);
    }
}

/*
 * For a string that is not in the array the result is -1.
 */
static void testUnknownName(void)
{
    CHECK_INT(getDayNumber("Holiday"), -1);
}

int main(void)
{
    // run every test
    testAllDays();
    testUnknownName();

    // tell the result
    return testResult();
}
