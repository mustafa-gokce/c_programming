#include "testing.h"

#include "Minutes.h"

int main(void)
{
    // check midnight, and half past one
    CHECK_INT(getMinutes(0, 0), 0);
    CHECK_INT(getMinutes(1, 30), 90);

    // check times that no day has
    CHECK_INT(getMinutes(25, 0), -1);
    CHECK_INT(getMinutes(12, 60), -1);

    // check a duration from before midnight to after it
    const int evening = getMinutes(23, 50);
    const int night = getMinutes(0, 20);
    CHECK_INT(getDuration(evening, night), 30);

    // check the borders of a day
    const int dayStart = getMinutes(0, 0);
    const int dayEnd = getMinutes(23, 59);
    CHECK_INT(getDuration(dayEnd, dayStart), 1);
    CHECK_INT(getDuration(dayStart, dayEnd), 1439);
    CHECK_INT(getDuration(dayEnd, dayEnd), 0);

    // tell the result
    return testResult();
}
