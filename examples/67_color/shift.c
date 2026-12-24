#include <stdint.h>
#include <stdio.h>

// wrong on purpose: 40 is too far for 32 bits
int main(void)
{
    const uint32_t one = 1;
    const int places = 40;
    printf("%u\n", one << places);
    return 0;
}
