#ifndef MACHINES_MACHINE_H
#define MACHINES_MACHINE_H

#include <stdbool.h>

#define NAME_SIZE 16 // room for 15 characters and '\0'

/*
 * One machine and its hours.
 */
struct Machine
{
    const char name[NAME_SIZE]; // text for the output
    const int serviceInterval;  // hours between two services
    int timeSinceService;       // hours since the last service
};

/*
 * Check whether the service interval is reached.
 */
bool isServiceDue(const struct Machine *machine);

/*
 * Add hours of work to the time since the last service.
 */
void addHours(struct Machine *machine, int hours);

/*
 * Count the machines that are due for a service.
 */
int countServiceDue(const struct Machine machines[], int count);

/*
 * Get the machine with this name.
 * The result is NULL when there is none.
 */
const struct Machine *getMachineWithName(const struct Machine machines[],
                                         int count,
                                         const char *name);

#endif // MACHINES_MACHINE_H
