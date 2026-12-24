#include <stdio.h>

#include "Service.h"
#include "Table.h"

int main(void)
{
    // count with the start values
    printf("service due: %d\n", countServiceDue());

    // give every machine of the table a service
    for (int index = 0; index < MACHINE_COUNT; ++index) {
        serviceMachine(&machines[index]);
    }

    // count again in the same table
    printf("after the service: %d\n", countServiceDue());
    return 0;
}
