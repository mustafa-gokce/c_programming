#include "Service.h"

#include "Table.h"

int countServiceDue(void)
{
    // count the machines that need a service
    int dueCount = 0;
    for (int index = 0; index < MACHINE_COUNT; ++index) {
        const struct Machine *machine = &machines[index];
        if (machine->timeSinceService >= machine->serviceInterval) {
            ++dueCount;
        }
    }

    // expose the number of machines
    return dueCount;
}

void serviceMachine(struct Machine *machine)
{
    machine->timeSinceService = 0;
}
