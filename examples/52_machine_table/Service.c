#include "Service.h"

#include "Table.h"

int countServiceDue(void)
{
    int dueCount = 0;
    for (int index = 0; index < MACHINE_COUNT; ++index) {
        const struct Machine *machine = &machines[index];
        if (machine->timeSinceService >= machine->serviceInterval) {
            ++dueCount;
        }
    }
    return dueCount;
}

void serviceMachine(struct Machine *machine)
{
    machine->timeSinceService = 0;
}
