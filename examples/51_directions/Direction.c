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

enum DirectionType getOppositeDirection(const enum DirectionType direction)
{
    enum DirectionType opposite = DIRECTION_COUNT;

    // one case for each value, and no default
    switch (direction) {
    case DIRECTION_NORTH: {
        opposite = DIRECTION_SOUTH;
        break;
    }
    case DIRECTION_EAST: {
        opposite = DIRECTION_WEST;
        break;
    }
    case DIRECTION_SOUTH: {
        opposite = DIRECTION_NORTH;
        break;
    }
    case DIRECTION_WEST: {
        opposite = DIRECTION_EAST;
        break;
    }
    case DIRECTION_COUNT: {
        break;
    }
    }
    return opposite;
}
