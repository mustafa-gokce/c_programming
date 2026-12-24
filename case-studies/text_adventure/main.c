#include <stdio.h>

#include "World.h"

int main(void)
{
    // the player starts on the beach
    const struct Room *place = &Rooms[ROOM_BEACH];
    printf("%s\n", place->description);

    // follow the pointer to the north
    place = place->exits[DIRECTION_NORTH];
    printf("%s\n", place->description);

    // follow the pointer to the east
    place = place->exits[DIRECTION_EAST];
    printf("%s\n", place->description);
    return 0;
}
