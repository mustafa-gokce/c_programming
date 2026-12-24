#include "Game.h"

#include <stddef.h>

bool walk(struct Game *game, const enum DirectionType way)
{
    // the room behind this exit
    const struct Room *next = game->place->exits[way];

    // no way: the player stays
    if (next == NULL) {
        return false;
    }

    // move the player
    game->place = next;
    return true;
}
