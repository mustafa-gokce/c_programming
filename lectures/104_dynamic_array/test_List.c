#include "testing.h"

#include "List.h"

/*
 * The first value gets an array of two.
 */
static void testFirstValue(void)
{
    struct List list = {0};
    CHECK_TRUE(addValue(&list, 10));
    CHECK_INT(list.count, 1);
    CHECK_INT(list.capacity, 2);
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
    CHECK_INT(list.count, 5);
    CHECK_INT(list.capacity, 8);
    CHECK_INT(list.values[0], 10);
    CHECK_INT(list.values[4], 14);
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
    CHECK_INT(list.count, 0);
    CHECK_INT(list.capacity, 0);
}

int main(void)
{
    // run every test
    testFirstValue();
    testListGrows();
    testFreeList();

    // tell the result
    return testResult();
}
