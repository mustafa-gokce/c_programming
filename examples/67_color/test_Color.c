#include "Color.h"
#include "testing.h"

/*
 * Each part comes from its own byte.
 */
static void testParts(void)
{
    const uint32_t color = 0xFF8020;
    CHECK_INT(255, getRed(color));
    CHECK_INT(128, getGreen(color));
    CHECK_INT(32, getBlue(color));
}

/*
 * The three parts give one number.
 */
static void testColor(void)
{
    CHECK_INT(0xFF8020, getColor(255, 128, 32));
}

int main(void)
{
    testParts();
    testColor();
    return testResult();
}
