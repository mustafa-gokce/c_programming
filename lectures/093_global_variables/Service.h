#ifndef MACHINE_TABLE_SERVICE_H
#define MACHINE_TABLE_SERVICE_H

#include "Table.h"

/*
 * Count the machines of the table that are due for a service.
 */
int countServiceDue(void);

/*
 * Set the time since the last service back to zero.
 */
void serviceMachine(struct Machine *machine);

#endif // MACHINE_TABLE_SERVICE_H
