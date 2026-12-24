#include <stdio.h>

#include "Flags.h"

int main(void)
{
    // start without a style, all bits are 0
    unsigned int style = 0;

    // set two bits with |
    style |= FLAG_BOLD;
    style |= FLAG_UNDERLINED;
    printf("after set %u\n", style);

    // clear a bit with & and ~
    style &= ~FLAG_BOLD;
    printf("after clear %u\n", style);

    // toggle a bit with ^
    style ^= FLAG_ITALIC;
    printf("after toggle %u\n", style);

    // test a bit with &
    if ((style & FLAG_ITALIC) != 0) {
        printf("italic is on\n");
    }
    return 0;
}
