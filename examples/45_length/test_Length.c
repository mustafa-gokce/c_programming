#include <string.h>

#include "Length.h"
#include "testing.h"

/*
 * An empty text has the length 0.
 */
static void testEmptyText(void)
{
    CHECK_INT(0, getLength(""));
}

/*
 * One letter has the length 1.
 */
static void testOneLetter(void)
{
    CHECK_INT(1, getLength("a"));
}

/*
 * A sentence has the same length as with strlen.
 */
static void testSentence(void)
{
    const char text[] = "The file is saved.";
    CHECK_INT((int) strlen(text), getLength(text));
}

int main(void)
{
    // run the tests
    testEmptyText();
    testOneLetter();
    testSentence();

    // the counts and the exit code
    return testResult();
}
