#include <stdio.h>

#define NAME_SIZE 16

struct Machine
{
    char name[NAME_SIZE]; // text for the output
    int serviceInterval;  // hours between two services
    int timeSinceService; // hours since the last service
};

int main(void)
{
    // a machine with its start values
    struct Machine press = {"press", 500, 480};

    // add the hours of one shift
    press.timeSinceService = press.timeSinceService + 8;
    printf("%s: %d of %d hours\n", press.name, press.timeSinceService, press.serviceInterval);

    // copy the whole struct, then change only the copy
    struct Machine copy = press;
    copy.timeSinceService = 0;

    // each struct has its own members
    printf("press %d\n", press.timeSinceService);
    printf("copy  %d\n", copy.timeSinceService);
    return 0;
}
