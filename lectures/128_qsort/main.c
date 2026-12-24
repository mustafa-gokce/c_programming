#include <stdio.h>
#include <stdlib.h>

#include "Compare.h"

#define NUMBER_COUNT 5  // numbers to sort
#define MACHINE_COUNT 4 // machines to sort

int main(void)
{
    // sort the numbers
    int numbers[NUMBER_COUNT] = {40, 7, 100, 23, 7};
    qsort(numbers, NUMBER_COUNT, sizeof(numbers[0]), compareNumbers);

    // print the numbers in one line
    printf("numbers:");
    for (int index = 0; index < NUMBER_COUNT; ++index) {
        printf(" %d", numbers[index]);
    }
    printf("\n");

    // sort the machines
    struct Machine machines[MACHINE_COUNT] = {
        {"press", 480},
        {"lathe", 40},
        {"saw", 104},
        {"drill", 40},
    };
    qsort(machines, MACHINE_COUNT, sizeof(machines[0]), compareMachines);

    // print one machine in each line
    for (int index = 0; index < MACHINE_COUNT; ++index) {
        printf("%s: %d hours\n", machines[index].name, machines[index].hours);
    }
    return 0;
}
