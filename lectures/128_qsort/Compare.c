#include "Compare.h"

#include <string.h>

int compareNumbers(const void *first, const void *second)
{
    // read both elements as numbers
    const int *firstNumber = first;
    const int *secondNumber = second;

    // the smaller number comes first
    if (*firstNumber < *secondNumber) {
        return -1;
    }

    // the larger number comes last
    if (*firstNumber > *secondNumber) {
        return 1;
    }

    // both numbers are the same, any order is right
    return 0;
}

int compareMachines(const void *first, const void *second)
{
    // read both elements as machines
    const struct Machine *firstMachine = first;
    const struct Machine *secondMachine = second;

    // fewer hours come first
    if (firstMachine->hours != secondMachine->hours) {
        return compareNumbers(&firstMachine->hours, &secondMachine->hours);
    }

    // the name decides when the hours are the same
    return strcmp(firstMachine->name, secondMachine->name);
}
