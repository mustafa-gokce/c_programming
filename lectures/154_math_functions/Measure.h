#ifndef MATH_FUNCTIONS_MEASURE_H
#define MATH_FUNCTIONS_MEASURE_H

#include <stdbool.h>

/*
 * Get the distance between two opposite corners of a wall.
 */
double getDiagonal(double width, double height);

/*
 * Check whether two values are nearly the same.
 */
bool isNear(double first, double second);

#endif // MATH_FUNCTIONS_MEASURE_H
