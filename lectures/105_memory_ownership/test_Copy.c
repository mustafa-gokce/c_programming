#include <stdlib.h>

#include "testing.h"

#include "Copy.h"

/*
 * The copy has the same text.
 */
static void testSameText(void)
{
    // memory must be there, without it this check fails and is counted
    char *copy = copyText("csv");
    if (copy == NULL) {
        CHECK_TRUE(copy != NULL);
        return;
    }

    // the text must be the same
    CHECK_TEXT(copy, "csv");
    free(copy);
}

/*
 * The copy stays when the original changes.
 */
static void testOwnMemory(void)
{
    // memory must be there
    char original[] = "csv";
    char *copy = copyText(original);
    if (copy == NULL) {
        CHECK_TRUE(copy != NULL);
        return;
    }

    // change the original, the copy must stay
    original[0] = 't';
    CHECK_TEXT(copy, "csv");
    free(copy);
}

int main(void)
{
    // run every test
    testSameText();
    testOwnMemory();

    // tell the result
    return testResult();
}
