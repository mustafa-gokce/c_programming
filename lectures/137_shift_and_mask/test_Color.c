#include "testing.h"

#include "Color.h"

/*
 * Each part comes from its own byte.
 */
static void testParts(void)
{
    const uint32_t color = 0xFF8020;
    CHECK_INT(getRed(color), 255);
    CHECK_INT(getGreen(color), 128);
    CHECK_INT(getBlue(color), 32);
}

/*
 * The three parts give one number.
 */
static void testColor(void)
{
    CHECK_INT(getColor(255, 128, 32), 0xFF8020);
}

int main(void)
{
    // run every test
    testParts();
    testColor();

    // tell the result
    return testResult();
}
