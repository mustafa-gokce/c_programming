#include <stdlib.h>

/*
 * Work like realloc, but fail at the second call.
 * The caller frees it.
 */
static void *failingRealloc(void *memory, size_t size);

// our function takes the place of realloc
#define LIST_REALLOC failingRealloc
#include "../src/List.c"
#include "testing.h"

static int callCount = 0; // calls of failingRealloc

/*
 * Without memory the old loans stay in the list.
 */
static void testNoMemory(void)
{
    // two loans fill the first array
    struct LoanList list = {0};
    const struct Loan anna = {"anna", "drill", 12};
    const struct Loan ben = {"ben", "tent", 40};
    CHECK_TRUE(addLoan(&list, &anna));
    CHECK_TRUE(addLoan(&list, &ben));

    // the third loan needs a larger array
    CHECK_TRUE(!addLoan(&list, &anna));
    CHECK_INT(2, list.count);
    CHECK_INT(2, list.capacity);
    CHECK_TEXT("drill", list.loans[0].thing);
    CHECK_TEXT("tent", list.loans[1].thing);
    freeLoans(&list);
}

int main(void)
{
    // run the test
    testNoMemory();

    // the counts and the exit code
    return testResult();
}

static void *failingRealloc(void *memory, size_t size)
{
    // no memory at the second call
    ++callCount;
    if (callCount == 2) {
        return NULL;
    }
    return realloc(memory, size);
}
