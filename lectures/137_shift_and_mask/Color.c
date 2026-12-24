#include "Color.h"

#define RED_SHIFT 16   // places between red and the right end
#define GREEN_SHIFT 8  // places between green and the right end
#define BYTE_MASK 0xFF // the eight bits on the right, all 1

int getRed(const uint32_t color)
{
    return (color >> RED_SHIFT) & BYTE_MASK;
}

int getGreen(const uint32_t color)
{
    return (color >> GREEN_SHIFT) & BYTE_MASK;
}

int getBlue(const uint32_t color)
{
    return color & BYTE_MASK;
}

uint32_t getColor(const int red, const int green, const int blue)
{
    // move red and green to the left
    const uint32_t redBits = (uint32_t) red << RED_SHIFT;
    const uint32_t greenBits = (uint32_t) green << GREEN_SHIFT;

    // join the three parts with |
    return redBits | greenBits | blue;
}
