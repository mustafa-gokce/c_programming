#include <stdio.h>

#include "Direction.h"

int main(void)
{
    // the enum counts the directions
    for (int index = 0; index < DIRECTION_COUNT; ++index) {
        printf("%s\n", getDirectionName(index));
    }
    return 0;
}
