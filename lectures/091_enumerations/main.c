#include <stdio.h>

#include "Direction.h"

int main(void)
{
    // print the name of each direction, the enum counts them
    for (int index = 0; index < DIRECTION_COUNT; ++index) {
        printf("%s\n", getDirectionName(index));
    }
    return 0;
}
