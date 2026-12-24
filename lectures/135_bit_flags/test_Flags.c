#include "testing.h"

#include "Flags.h"

/*
 * Setting a bit keeps the other bits.
 */
static void testSet(void)
{
    unsigned int style = FLAG_BOLD;
    style |= FLAG_UNDERLINED;
    CHECK_INT(style, 5);
}

/*
 * Clearing a bit keeps the other bits.
 */
static void testClear(void)
{
    unsigned int style = FLAG_BOLD | FLAG_UNDERLINED;
    style &= ~FLAG_BOLD;
    CHECK_INT(style, FLAG_UNDERLINED);
}

/*
 * Toggling a bit two times gives the old value.
 */
static void testToggle(void)
{
    unsigned int style = FLAG_UNDERLINED;
    style ^= FLAG_ITALIC;
    CHECK_INT(style, 6);
    style ^= FLAG_ITALIC;
    CHECK_INT(style, 4);
}

/*
 * The operators & and | work on bits, && and || answer yes or no.
 */
static void testLogical(void)
{
    const unsigned int bold = FLAG_BOLD;
    const unsigned int italic = FLAG_ITALIC;
    CHECK_INT(bold & italic, 0);
    CHECK_INT(bold && italic, 1);
    CHECK_INT(bold | italic, 3);
    CHECK_INT(bold || italic, 1);
}

int main(void)
{
    // run every test
    testSet();
    testClear();
    testToggle();
    testLogical();

    // tell the result
    return testResult();
}
