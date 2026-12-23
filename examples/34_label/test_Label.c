#include "Label.h"
#include "testing.h"

/*
 * A label that fits is written completely.
 */
static void testFits(void)
{
    char label[LABEL_SIZE] = "";
    CHECK_INT(10, getLabel(label, LABEL_SIZE, "tape", 250));
    CHECK_TEXT("tape (250)", label);
}

/*
 * A label that is too long is cut off, and the result is its whole length.
 */
static void testCutOff(void)
{
    char label[LABEL_SIZE] = "";
    CHECK_INT(17, getLabel(label, LABEL_SIZE, "hammer drill", 12));
    CHECK_TEXT("hammer dril", label);
}

int main(void)
{
    // run the tests
    testFits();
    testCutOff();

    // the counts and the exit code
    return testResult();
}
