#include "Cipher.h"

/*
 * Move one letter of the alphabet that starts with the letter first.
 */
static char shiftLetter(char letter, char first, int shift);

void shiftText(char text[], const int shift)
{
    // look at each character up to '\0'
    for (int index = 0; text[index] != '\0'; ++index) {
        const char character = text[index];
        if (character >= 'A' && character <= 'Z') {
            text[index] = shiftLetter(character, 'A', shift);
        } else if (character >= 'a' && character <= 'z') {
            text[index] = shiftLetter(character, 'a', shift);
        }
    }
}

static char shiftLetter(const char letter, const char first, const int shift)
{
    // the place in the alphabet, 0 for A
    const int place = letter - first;

    // % goes back to the start after the last letter
    return (char) (first + (place + shift) % LETTER_COUNT);
}
