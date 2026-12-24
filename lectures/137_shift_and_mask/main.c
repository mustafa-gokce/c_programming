#include <stdint.h>
#include <stdio.h>

#include "Color.h"

int main(void)
{
    // create a color, one byte each for red, green and blue
    const uint32_t color = 0xFF8020;

    // print the three parts
    printf("%d ", getRed(color));
    printf("%d ", getGreen(color));
    printf("%d\n", getBlue(color));
    return 0;
}
