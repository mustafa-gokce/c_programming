#include "Rules.h"

int countIf(const int values[], const int count, bool (*rule)(int))
{
    // ask the rule about each value
    int matches = 0;
    for (int index = 0; index < count; ++index) {
        if (rule(values[index])) {
            ++matches;
        }
    }
    return matches;
}

bool isEven(const int value)
{
    return value % 2 == 0;
}

bool isNegative(const int value)
{
    return value < 0;
}
