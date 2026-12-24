#include "Machine.h"

#include <stddef.h>
#include <string.h>

bool isServiceDue(const struct Machine *machine)
{
    return machine->timeSinceService >= machine->serviceInterval;
}

void addHours(struct Machine *machine, const int hours)
{
    machine->timeSinceService = machine->timeSinceService + hours;
}

int countServiceDue(const struct Machine machines[], const int count)
{
    // count the machines that need a service
    int dueCount = 0;
    for (int index = 0; index < count; ++index) {
        if (isServiceDue(&machines[index])) {
            ++dueCount;
        }
    }

    // expose the number of machines
    return dueCount;
}

const struct Machine *getMachineWithName(const struct Machine machines[],
                                         const int count,
                                         const char *name)
{
    // iterate over machines and compare each name
    for (int index = 0; index < count; ++index) {
        if (strcmp(machines[index].name, name) == 0) {
            return &machines[index];
        }
    }

    // no machine has this name
    return NULL;
}
