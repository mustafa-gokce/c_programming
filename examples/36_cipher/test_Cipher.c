#include "Cipher.h"
#include "testing.h"

/*
 * A letter moves three places forward.
 */
static void testLetters(void)
{
    char text[] = "Cab";
    shiftText(text, SHIFT);
    CHECK_TEXT("Fde", text);
}

/*
 * After Z the alphabet goes on at A.
 */
static void testAroundTheEnd(void)
{
    char text[] = "XYZ xyz";
    shiftText(text, SHIFT);
    CHECK_TEXT("ABC abc", text);
}

/*
 * Blanks, digits and other characters stay as they are.
 */
static void testOtherCharacters(void)
{
    char text[] = "12 + 30 = 42!";
    shiftText(text, SHIFT);
    CHECK_TEXT("12 + 30 = 42!", text);
}

/*
 * A text that is encrypted and decrypted is the same again.
 */
static void testRoundTrip(void)
{
    char text[] = "Meet at Zoo Road 9.";
    shiftText(text, SHIFT);
    shiftText(text, LETTER_COUNT - SHIFT);
    CHECK_TEXT("Meet at Zoo Road 9.", text);
}

int main(void)
{
    // run the tests
    testLetters();
    testAroundTheEnd();
    testOtherCharacters();
    testRoundTrip();

    // the counts and the exit code
    return testResult();
}
