#include "Game.h"

#include <stddef.h>

bool walk(struct Game *game, const enum DirectionType way)
{
    // room must have this exit
    const struct Room *next = game->place->exits[way];
    if (next == NULL) {
        return false;
    }

    // move the player
    game->place = next;

    // the player is in the next room
    return true;
}
