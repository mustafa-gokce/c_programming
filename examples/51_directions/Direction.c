#include "Direction.h"

const char *getDirectionName(const enum DirectionType direction)
{
    // any number can arrive here
    if (direction >= DIRECTION_COUNT) {
        return "unknown";
    }

    // each name stands at its direction
    const char *names[DIRECTION_COUNT] = {
        [DIRECTION_NORTH] = "north",
        [DIRECTION_EAST] = "east",
        [DIRECTION_SOUTH] = "south",
        [DIRECTION_WEST] = "west",
    };
    return names[direction];
}
