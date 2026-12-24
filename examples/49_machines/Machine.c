#include "Machine.h"

bool isServiceDue(const struct Machine *machine)
{
    return machine->timeSinceService >= machine->serviceInterval;
}

void addHours(struct Machine *machine, const int hours)
{
    machine->timeSinceService = machine->timeSinceService + hours;
}
