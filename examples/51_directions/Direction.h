#ifndef DIRECTIONS_DIRECTION_H
#define DIRECTIONS_DIRECTION_H

enum DirectionType {
    DIRECTION_NORTH = 0,
    DIRECTION_EAST,
    DIRECTION_SOUTH,
    DIRECTION_WEST,
    DIRECTION_COUNT
};

/*
 * Get the name of a direction.
 * A number that is no direction gives "unknown".
 */
const char *getDirectionName(enum DirectionType direction);

/*
 * Get the opposite of a direction.
 * A number that is no direction gives DIRECTION_COUNT.
 */
enum DirectionType getOppositeDirection(enum DirectionType direction);

#endif // DIRECTIONS_DIRECTION_H
