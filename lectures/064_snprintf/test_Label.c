#include "testing.h"

#include "Label.h"

/*
 * A label that fits is written completely.
 */
static void testFits(void)
{
    char label[LABEL_SIZE] = "";
    CHECK_INT(getLabel(label, LABEL_SIZE, "tape", 250), 10);
    CHECK_TEXT(label, "tape (250)");
}

/*
 * A label that is too long is cut off, and the result is its whole length.
 */
static void testCutOff(void)
{
    char label[LABEL_SIZE] = "";
    CHECK_INT(getLabel(label, LABEL_SIZE, "hammer drill", 12), 17);
    CHECK_TEXT(label, "hammer dril");
}

int main(void)
{
    // run every test
    testFits();
    testCutOff();

    // tell the result
    return testResult();
}
