#include "../include/World.h"

#include <stddef.h>

// exits in this order: north, east, south, west
const struct Room Rooms[ROOM_COUNT] = {
    [ROOM_BEACH] = {"You are on the beach.", {&Rooms[ROOM_HALL], NULL, NULL, NULL}},
    [ROOM_HALL] = {"You are in the hall.",
                   {&Rooms[ROOM_LAMP], &Rooms[ROOM_KITCHEN], &Rooms[ROOM_BEACH], NULL}},
    [ROOM_KITCHEN] = {"You are in the kitchen.", {NULL, NULL, NULL, &Rooms[ROOM_HALL]}},
    [ROOM_LAMP] = {"You are in the lamp room.", {NULL, NULL, &Rooms[ROOM_HALL], NULL}},
};
