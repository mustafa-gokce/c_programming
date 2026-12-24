#include <stdio.h>

#include "Machine.h"

#define MACHINE_COUNT 3

int main(void)
{
    // the machines with their start values
    const struct Machine machines[MACHINE_COUNT] = {
        {"press", 500, 500},
        {"drill", 200, 40},
        {"saw", 100, 104},
    };

    // name each machine that needs a service
    for (int index = 0; index < MACHINE_COUNT; ++index) {
        if (isServiceDue(&machines[index])) {
            printf("%s: service is due\n", machines[index].name);
        }
    }

    // count these machines
    const int dueCount = countServiceDue(machines, MACHINE_COUNT);
    printf("due: %d of %d\n", dueCount, MACHINE_COUNT);

    // look up one machine by its name
    const struct Machine *drill = getMachineWithName(machines, MACHINE_COUNT, "drill");
    if (drill == NULL) {
        fprintf(stderr, "no drill in the list\n");
        return 1;
    }
    printf("%s: %d of %d hours\n", drill->name, drill->timeSinceService, drill->serviceInterval);
    return 0;
}
