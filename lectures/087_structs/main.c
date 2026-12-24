#include <stdio.h>

#define NAME_SIZE 16  // room for 15 characters and '\0'
#define SHIFT_HOURS 8 // hours of one shift

/*
 * One machine and its hours.
 */
struct Machine
{
    const char name[NAME_SIZE]; // text for the output
    const int serviceInterval;  // hours between two services
    int timeSinceService;       // hours since the last service
};

int main(void)
{
    // a machine with its start values
    struct Machine press = {"press", 500, 480};

    // add the hours of one shift
    press.timeSinceService = press.timeSinceService + SHIFT_HOURS;
    printf("%s: %d of %d hours\n", press.name, press.timeSinceService, press.serviceInterval);

    // copy the whole struct, then change only the copy
    struct Machine copy = press;
    copy.timeSinceService = 0;

    // print both, each struct has its own members
    printf("press %d\n", press.timeSinceService);
    printf("copy  %d\n", copy.timeSinceService);
    return 0;
}
