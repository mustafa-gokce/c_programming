#include "Minutes.h"
#include "testing.h"

int main(void)
{
    // midnight, and half past one
    CHECK_INT(0, getMinutes(0, 0));
    CHECK_INT(90, getMinutes(1, 30));

    // times that no day has
    CHECK_INT(-1, getMinutes(25, 0));
    CHECK_INT(-1, getMinutes(12, 60));

    // from before midnight to after it
    const int evening = getMinutes(23, 50);
    const int night = getMinutes(0, 20);
    CHECK_INT(30, getDuration(evening, night));

    // the borders of a day
    const int dayStart = getMinutes(0, 0);
    const int dayEnd = getMinutes(23, 59);
    CHECK_INT(1, getDuration(dayEnd, dayStart));
    CHECK_INT(1439, getDuration(dayStart, dayEnd));
    CHECK_INT(0, getDuration(dayEnd, dayEnd));

    // the counts and the exit code
    return testResult();
}
