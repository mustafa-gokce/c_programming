#include <stddef.h>
#include <stdio.h>

// one value that a sensor has measured
struct Reading
{
    char sensor;  // letter of the sensor
    int minute;   // minute of the day
    char unit;    // letter of the unit
    double value; // the measured number
};

// the same members, the largest first
struct CompactReading
{
    double value; // the measured number
    int minute;   // minute of the day
    char sensor;  // letter of the sensor
    char unit;    // letter of the unit
};

int main(void)
{
    // bytes from the start of the struct to each member
    printf("sensor: %zu\n", offsetof(struct Reading, sensor));
    printf("minute: %zu\n", offsetof(struct Reading, minute));
    printf("unit: %zu\n", offsetof(struct Reading, unit));
    printf("value: %zu\n", offsetof(struct Reading, value));

    // bytes of the whole struct in both orders
    printf("size: %zu\n", sizeof(struct Reading));
    printf("compact size: %zu\n", sizeof(struct CompactReading));
    return 0;
}
