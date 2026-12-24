#include <string.h>

#include "testing.h"

#include "Length.h"

/*
 * An empty text has the length 0.
 */
static void testEmptyText(void)
{
    CHECK_INT(getLength(""), 0);
}

/*
 * One letter has the length 1.
 */
static void testOneLetter(void)
{
    CHECK_INT(getLength("a"), 1);
}

/*
 * A sentence has the same length as with strlen.
 */
static void testSentence(void)
{
    const char text[] = "The file is saved.";
    CHECK_INT(getLength(text), (int) strlen(text));
}

int main(void)
{
    // run every test
    testEmptyText();
    testOneLetter();
    testSentence();

    // tell the result
    return testResult();
}
