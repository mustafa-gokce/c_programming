#include "testing.h"

#include "Text.h"

/*
 * Small letters become capital letters.
 */
static void testLetters(void)
{
    char text[] = "Room b";
    makeUpperCase(text);
    CHECK_TEXT(text, "ROOM B");
}

/*
 * Digits, spaces and other characters stay as they are.
 */
static void testOtherCharacters(void)
{
    char text[] = "12 + 30 = 42!";
    makeUpperCase(text);
    CHECK_TEXT(text, "12 + 30 = 42!");
}

/*
 * An empty string stays empty.
 */
static void testEmptyString(void)
{
    char text[] = "";
    makeUpperCase(text);
    CHECK_TEXT(text, "");
}

int main(void)
{
    // run every test
    testLetters();
    testOtherCharacters();
    testEmptyString();

    // tell the result
    return testResult();
}
