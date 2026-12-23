#include "testing.h"

#include "Cipher.h"

/*
 * A letter moves three places forward.
 */
static void testLetters(void)
{
    char text[] = "Cab";
    shiftText(text, SHIFT);
    CHECK_TEXT(text, "Fde");
}

/*
 * After Z the alphabet goes on at A.
 */
static void testAroundTheEnd(void)
{
    char text[] = "XYZ xyz";
    shiftText(text, SHIFT);
    CHECK_TEXT(text, "ABC abc");
}

/*
 * Blanks, digits and other characters stay as they are.
 */
static void testOtherCharacters(void)
{
    char text[] = "12 + 30 = 42!";
    shiftText(text, SHIFT);
    CHECK_TEXT(text, "12 + 30 = 42!");
}

/*
 * A text that is encrypted and decrypted is the same again.
 */
static void testRoundTrip(void)
{
    // both shifts together are once around the alphabet, so each letter is back
    char text[] = "Meet at Zoo Road 9.";
    shiftText(text, SHIFT);
    shiftText(text, LETTER_COUNT - SHIFT);
    CHECK_TEXT(text, "Meet at Zoo Road 9.");
}

int main(void)
{
    // run every test
    testLetters();
    testAroundTheEnd();
    testOtherCharacters();
    testRoundTrip();

    // tell the result
    return testResult();
}
