#include "Direction.h"

const char *getDirectionName(const enum DirectionType direction)
{
    // direction must be in the table, in GCC this enum has no sign, so -1 is too large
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

    // expose the name
    return names[direction];
}

enum DirectionType getOppositeDirection(const enum DirectionType direction)
{
    // start with the result for a number that is no direction
    enum DirectionType opposite = DIRECTION_COUNT;

    // choose the opposite, with one case for each value and no default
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

    // expose the opposite direction
    return opposite;
}
