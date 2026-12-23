#include <stdio.h>

int main(void)
{
    // the distance is in kilometres
    const int distance = 27;
    const int minutes = 90;
    const double hours = (double) minutes / 60;
    const double speed = distance / hours;
    printf("hours: %.1f\n", hours);
    printf("speed: %.1f km/h\n", speed);
    return 0;
}
