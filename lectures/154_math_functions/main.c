#include <math.h>
#include <stdio.h>

#include "Measure.h"

int main(void)
{
    // lay a cable from corner to corner of a wall, in metres
    const double width = 4;
    const double height = 2;
    const double diagonal = getDiagonal(width, height);
    printf("diagonal: %.3f\n", diagonal);

    // make a whole number in three ways, each result is still a double
    printf("floor: %.0f\n", floor(diagonal));
    printf("round: %.0f\n", round(diagonal));
    printf("ceil: %.0f\n", ceil(diagonal));

    // let the price grow by 3 percent each year
    const double price = 80;
    const double growth = 1.03;
    const int yearCount = 5;
    printf("price in %d years: %.2f\n", yearCount, price * pow(growth, yearCount));

    // add two numbers that are stored with a tiny error
    const double first = 0.1;
    const double second = 0.2;
    const double sum = first + second;
    printf("sum: %.17f\n", sum);

    // compare the sum with a tolerance
    if (isNear(sum, 0.3)) {
        printf("nearly the same\n");
    }
    return 0;
}
