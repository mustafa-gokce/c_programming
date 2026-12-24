#ifndef DIRECTIONS_DIRECTION_H
#define DIRECTIONS_DIRECTION_H

/*
 * The four directions, and how many there are.
 */
enum DirectionType {
    DIRECTION_NORTH = 0, // up on a map
    DIRECTION_EAST,      // right on a map
    DIRECTION_SOUTH,     // down on a map
    DIRECTION_WEST,      // left on a map
    DIRECTION_COUNT,     // number of directions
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
