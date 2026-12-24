#include <stdio.h>

#include "Machine.h"

int main(void)
{
    // a machine with its start values
    struct Machine press = {"press", 500, 480};

    // add the hours of one shift
    addHours(&press, 8);
    printf("%s: %d of %d hours\n", press.name, press.timeSinceService, press.serviceInterval);

    // add three more shifts and check for a service
    addHours(&press, 24);
    if (isServiceDue(&press)) {
        printf("%s: service is due\n", press.name);
    }
    return 0;
}
