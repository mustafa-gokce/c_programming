#include <stdio.h>

int main(void)
{
    // the room is measured in metres
    const double length = 5.0;
    const double width = 4.0;
    const double height = 2.5;

    // litres for one square metre
    const double paintPerArea = 0.1;

    // calculate the area of the four walls, as two pairs, and the paint
    const double wallArea = 2 * (length + width) * height;
    const double paint = wallArea * paintPerArea;

    // print the area and the paint
    printf("walls: %.1f square metres\n", wallArea);
    printf("paint: %.1f litres\n", paint);
    return 0;
}
