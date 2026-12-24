#include <stddef.h>
#include <stdio.h>

/*
 * One value that a sensor has measured.
 */
struct Reading
{
    const char sensor;  // letter of the sensor
    const int minute;   // minute of the day
    const char unit;    // letter of the unit
    const double value; // the measured number
};

/*
 * The same members, the largest first.
 */
struct CompactReading
{
    const double value; // the measured number
    const int minute;   // minute of the day
    const char sensor;  // letter of the sensor
    const char unit;    // letter of the unit
};

int main(void)
{
    // print the bytes from the start of the struct to each member
    printf("sensor: %zu\n", offsetof(struct Reading, sensor));
    printf("minute: %zu\n", offsetof(struct Reading, minute));
    printf("unit: %zu\n", offsetof(struct Reading, unit));
    printf("value: %zu\n", offsetof(struct Reading, value));

    // print the bytes of the whole struct in both orders
    printf("size: %zu\n", sizeof(struct Reading));
    printf("compact size: %zu\n", sizeof(struct CompactReading));
    return 0;
}
