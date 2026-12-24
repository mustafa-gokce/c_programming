#include "testing.h"

#include "Readings.h"

/*
 * The added reading stands in front and the oldest one is gone.
 */
static void testAddReading(void)
{
    int readings[] = {20, 22, 19};
    addReading(readings, 3, 23);
    CHECK_INT(readings[0], 23);
    CHECK_INT(readings[1], 20);
    CHECK_INT(readings[2], 22);
}

/*
 * With one element nothing moves.
 */
static void testOneElement(void)
{
    int readings[] = {20, 22};
    addReading(readings, 1, 23);
    CHECK_INT(readings[0], 23);
    CHECK_INT(readings[1], 22);
}

/*
 * Only as many elements as the count says become 0.
 */
static void testClearReadings(void)
{
    int readings[] = {20, 22, 19, 18};
    clearReadings(readings, 3);
    CHECK_INT(readings[0], 0);
    CHECK_INT(readings[1], 0);
    CHECK_INT(readings[2], 0);
    CHECK_INT(readings[3], 18);
}

int main(void)
{
    // run every test
    testAddReading();
    testOneElement();
    testClearReadings();

    // tell the result
    return testResult();
}
