#ifndef LIGHTHOUSE_WORLD_H
#define LIGHTHOUSE_WORLD_H

enum DirectionType {
    DIRECTION_NORTH = 0,
    DIRECTION_EAST,
    DIRECTION_SOUTH,
    DIRECTION_WEST,
    DIRECTION_COUNT
};

enum RoomType {
    ROOM_BEACH = 0,
    ROOM_HALL,
    ROOM_KITCHEN,
    ROOM_LAMP,
    ROOM_COUNT
};

struct Room
{
    const char *description;             // text for the player
    struct Room *exits[DIRECTION_COUNT]; // neighbours, NULL: no way
};

// declaration: defined in World.c
extern struct Room rooms[ROOM_COUNT];

#endif // LIGHTHOUSE_WORLD_H
