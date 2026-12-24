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
