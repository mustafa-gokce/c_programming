#include "List.h"
#include "testing.h"

/*
 * The first value gets an array of two.
 */
static void testFirstValue(void)
{
    struct List list = {0};
    CHECK_TRUE(addValue(&list, 10));
    CHECK_INT(1, list.count);
    CHECK_INT(2, list.capacity);
    freeList(&list);
}

/*
 * A full list doubles and keeps its values.
 */
static void testListGrows(void)
{
    struct List list = {0};
    for (int index = 0; index < 5; ++index) {
        CHECK_TRUE(addValue(&list, 10 + index));
    }
    CHECK_INT(5, list.count);
    CHECK_INT(8, list.capacity);
    CHECK_INT(10, list.values[0]);
    CHECK_INT(14, list.values[4]);
    freeList(&list);
}

/*
 * A freed list is empty again.
 */
static void testFreeList(void)
{
    struct List list = {0};
    CHECK_TRUE(addValue(&list, 10));
    freeList(&list);
    CHECK_TRUE(list.values == NULL);
    CHECK_INT(0, list.count);
    CHECK_INT(0, list.capacity);
}

int main(void)
{
    // run the tests
    testFirstValue();
    testListGrows();
    testFreeList();

    // the counts and the exit code
    return testResult();
}
