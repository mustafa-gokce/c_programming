#include "Flags.h"
#include "testing.h"

/*
 * Setting a bit keeps the other bits.
 */
static void testSet(void)
{
    unsigned int style = FLAG_BOLD;
    style |= FLAG_UNDERLINED;
    CHECK_INT(5, style);
}

/*
 * Clearing a bit keeps the other bits.
 */
static void testClear(void)
{
    unsigned int style = FLAG_BOLD | FLAG_UNDERLINED;
    style &= ~FLAG_BOLD;
    CHECK_INT(FLAG_UNDERLINED, style);
}

/*
 * Toggling a bit two times gives the old value.
 */
static void testToggle(void)
{
    unsigned int style = FLAG_UNDERLINED;
    style ^= FLAG_ITALIC;
    CHECK_INT(6, style);
    style ^= FLAG_ITALIC;
    CHECK_INT(4, style);
}

/*
 * & and | work on bits, && and || answer yes or no.
 */
static void testLogical(void)
{
    const unsigned int bold = FLAG_BOLD;
    const unsigned int italic = FLAG_ITALIC;
    CHECK_INT(0, bold & italic);
    CHECK_INT(1, bold && italic);
    CHECK_INT(3, bold | italic);
    CHECK_INT(1, bold || italic);
}

int main(void)
{
    testSet();
    testClear();
    testToggle();
    testLogical();
    return testResult();
}
