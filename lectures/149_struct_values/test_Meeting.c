#include "testing.h"

#include "Meeting.h"

/*
 * The minutes go on into the next hour.
 */
static void testNextHour(void)
{
    const struct Clock start = {.hour = 9, .minute = 45};
    const struct Clock end = addMinutes(start, 90);
    CHECK_INT(end.hour, 11);
    CHECK_INT(end.minute, 15);
}

/*
 * After midnight the hours start at 0 again.
 */
static void testOverMidnight(void)
{
    const struct Clock start = {.hour = 23, .minute = 50};
    CHECK_TRUE(isSameTime(addMinutes(start, 30), (struct Clock){.hour = 0, .minute = 20}));
}

/*
 * Two times are the same only when both members are.
 */
static void testBothMembers(void)
{
    const struct Clock time = {.hour = 9, .minute = 45};
    CHECK_TRUE(isSameTime(time, (struct Clock){.hour = 9, .minute = 45}));
    CHECK_TRUE(!isSameTime(time, (struct Clock){.hour = 9, .minute = 0}));
    CHECK_TRUE(!isSameTime(time, (struct Clock){.hour = 10, .minute = 45}));
}

int main(void)
{
    // run every test
    testNextHour();
    testOverMidnight();
    testBothMembers();

    // tell the result
    return testResult();
}
