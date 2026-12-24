#include "Compare.h"

#include <string.h>

int compareNumbers(const void *first, const void *second)
{
    const int *firstNumber = first;
    const int *secondNumber = second;

    // less than 0, more than 0, or 0 when both are the same
    if (*firstNumber < *secondNumber) {
        return -1;
    }
    if (*firstNumber > *secondNumber) {
        return 1;
    }
    return 0;
}

int compareMachines(const void *first, const void *second)
{
    const struct Machine *firstMachine = first;
    const struct Machine *secondMachine = second;

    // fewer hours come first
    if (firstMachine->hours != secondMachine->hours) {
        return compareNumbers(&firstMachine->hours, &secondMachine->hours);
    }

    // with the same hours the name decides
    return strcmp(firstMachine->name, secondMachine->name);
}
