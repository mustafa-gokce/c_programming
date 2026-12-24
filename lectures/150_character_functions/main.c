#include <ctype.h>
#include <stdio.h>

#include "Text.h"

int main(void)
{
    // print a heading in capital letters
    char heading[] = "characters";
    makeUpperCase(heading);
    puts(heading);

    // start without a character
    int letterCount = 0;
    int digitCount = 0;
    int spaceCount = 0;
    int otherCount = 0;

    // read each character up to the end of the input
    int character = 0;
    while ((character = getchar()) != EOF) {
        if (isalpha(character) != 0) {
            ++letterCount;
        } else if (isdigit(character) != 0) {
            ++digitCount;
        } else if (isspace(character) != 0) {
            ++spaceCount;
        } else {
            ++otherCount;
        }
    }

    // show the four counts
    printf("letters: %d\n", letterCount);
    printf("digits: %d\n", digitCount);
    printf("spaces: %d\n", spaceCount);
    printf("others: %d\n", otherCount);
    return 0;
}
