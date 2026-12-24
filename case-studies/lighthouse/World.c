#include "World.h"

#include <stddef.h>

// exits in this order: north, east, south, west
struct Room rooms[ROOM_COUNT] = {
    [ROOM_BEACH] = {"You are on the beach.", {&rooms[ROOM_HALL], NULL, NULL, NULL}},
    [ROOM_HALL] = {"You are in the hall.",
                   {&rooms[ROOM_LAMP], &rooms[ROOM_KITCHEN], &rooms[ROOM_BEACH], NULL}},
    [ROOM_KITCHEN] = {"You are in the kitchen.", {NULL, NULL, NULL, &rooms[ROOM_HALL]}},
    [ROOM_LAMP] = {"You are in the lamp room.", {NULL, NULL, &rooms[ROOM_HALL], NULL}},
};
