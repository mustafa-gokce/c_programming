#include "Measure.h"

#include <math.h>

#define TOLERANCE 0.001 // two values that differ by less count as equal

double getDiagonal(const double width, const double height)
{
    return sqrt(width * width + height * height);
}

bool isNear(const double first, const double second)
{
    // fabs takes the minus sign away
    return fabs(first - second) < TOLERANCE;
}
