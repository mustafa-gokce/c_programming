#include <stdint.h>
#include <stdio.h>

int main(void)
{
    // shift too far on purpose, the number has only 32 bits
    const uint32_t one = 1;
    const int placeCount = 40;
    printf("%u\n", one << placeCount);
    return 0;
}
