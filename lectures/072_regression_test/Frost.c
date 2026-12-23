#include "Frost.h"

int getWarmest(const int temperatures[], const int count)
{
    // keep the highest value seen so far
    int warmest = temperatures[0];
    for (int index = 0; index < count; ++index) {
        if (temperatures[index] > warmest) {
            warmest = temperatures[index];
        }
    }

    // expose the warmest temperature
    return warmest;
}
