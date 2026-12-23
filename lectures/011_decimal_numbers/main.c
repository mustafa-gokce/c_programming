#include <stdio.h>

int main(void)
{
    int distance = 27;
    int minutes = 90;
    double hours = (double) minutes / 60;
    double speed = distance / hours;
    printf("hours: %.1f\n", hours);
    printf("speed: %.1f km/h\n", speed);
    return 0;
}
