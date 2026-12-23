#include <stdio.h>

#define SENSOR_COUNT 3      // sensors, one row for each
#define MEASUREMENT_COUNT 4 // measurements of one sensor

int main(void)
{
    // degrees Celsius, one row for each sensor
    int temperatures[SENSOR_COUNT][MEASUREMENT_COUNT] = {
        {21, 22, 24, 23},
        {18, 19, 21, 20},
        {25, 27, 30, 28},
    };

    // change the third measurement of the second sensor
    temperatures[1][2] = 17;

    // print one line for each sensor
    for (int sensor = 0; sensor < SENSOR_COUNT; ++sensor) {
        printf("sensor %d:", sensor);
        for (int measurement = 0; measurement < MEASUREMENT_COUNT; ++measurement) {
            printf("%4d", temperatures[sensor][measurement]);
        }
        printf("\n");
    }

    // print the bytes of the whole array and of one row
    printf("all bytes: %zu\n", sizeof(temperatures));
    printf("one row: %zu\n", sizeof(temperatures[0]));
    return 0;
}
