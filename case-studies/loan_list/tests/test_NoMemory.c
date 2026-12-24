#include <stdlib.h>

#include "testing.h"

/*
 * Work like realloc, but fail at the second call.
 * The caller frees it.
 */
static void *failingRealloc(void *memory, size_t size);

#define LIST_TEST_REALLOC failingRealloc // our function takes the place of realloc
#include "../src/List.c"

static int callCount = 0; // calls of failingRealloc

static void *failingRealloc(void *memory, const size_t size)
{
    // the second call must fail
    ++callCount;
    if (callCount == 2) {
        return NULL;
    }

    // every other call must get its memory
    void *larger = realloc(memory, size);
    if (larger == NULL) {
        return NULL;
    }

    // expose the memory, the caller frees it
    return larger;
}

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
    CHECK_INT(list.count, 2);
    CHECK_INT(list.capacity, 2);
    CHECK_TEXT(list.loans[0].thing, "drill");
    CHECK_TEXT(list.loans[1].thing, "tent");
    freeLoans(&list);
}

int main(void)
{
    // run every test
    testNoMemory();

    // tell the result
    return testResult();
}
