#ifndef COLOR_COLOR_H
#define COLOR_COLOR_H

#include <stdint.h>

/*
 * Get the red part of a color, 0 to 255.
 */
int getRed(uint32_t color);

/*
 * Get the green part of a color, 0 to 255.
 */
int getGreen(uint32_t color);

/*
 * Get the blue part of a color, 0 to 255.
 */
int getBlue(uint32_t color);

/*
 * Get the color with these three parts, each 0 to 255.
 */
uint32_t getColor(int red, int green, int blue);

#endif // COLOR_COLOR_H
