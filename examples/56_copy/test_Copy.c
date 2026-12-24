#include <stdlib.h>

#include "Copy.h"
#include "testing.h"

/*
 * The copy has the same text.
 */
static void testSameText(void)
{
    char *copy = copyText("csv");
    CHECK_TEXT("csv", copy);
    free(copy);
}

/*
 * The copy stays when the original changes.
 */
static void testOwnMemory(void)
{
    char original[] = "csv";
    char *copy = copyText(original);
    original[0] = 't';
    CHECK_TEXT("csv", copy);
    free(copy);
}

int main(void)
{
    // run the tests
    testSameText();
    testOwnMemory();

    // the counts and the exit code
    return testResult();
}
