#ifndef LIGHTHOUSE_WORLD_H
#define LIGHTHOUSE_WORLD_H

/*
 * The ways out of a room, and how many there are.
 */
enum DirectionType {
    DIRECTION_NORTH = 0, // up on a map
    DIRECTION_EAST,      // right on a map
    DIRECTION_SOUTH,     // down on a map
    DIRECTION_WEST,      // left on a map
    DIRECTION_COUNT,     // number of directions
};

/*
 * The index of each room, and how many there are.
 */
enum RoomType {
    ROOM_BEACH = 0,   // the game starts here
    ROOM_HALL = 1,    // between the other rooms
    ROOM_KITCHEN = 2, // one door, to the hall
    ROOM_LAMP = 3,    // top of the lighthouse
    ROOM_COUNT,       // number of rooms
};

/*
 * One room with its exits.
 */
struct Room
{
    const char *description;                   // text for the player
    const struct Room *exits[DIRECTION_COUNT]; // neighbours, NULL: no way
};

/*
 * The rooms of the game, World.c defines them.
 */
extern const struct Room Rooms[ROOM_COUNT];

#endif // LIGHTHOUSE_WORLD_H
