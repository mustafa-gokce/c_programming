#include "Game.h"

#include <stddef.h>
#include <string.h>

/*
 * Get the description of the room where the player is.
 */
static const char *look(const struct Game *game)
{
    return game->place->description;
}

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

const char *play(struct Game *game, const char *line)
{
    // the word for each direction
    const char *words[DIRECTION_COUNT] = {
        [DIRECTION_NORTH] = "north",
        [DIRECTION_EAST] = "east",
        [DIRECTION_SOUTH] = "south",
        [DIRECTION_WEST] = "west",
    };

    // is the line a direction?
    for (int way = 0; way < DIRECTION_COUNT; ++way) {
        if (strcmp(line, words[way]) == 0) {
            if (!walk(game, way)) {
                return "There is no way.";
            }
            return look(game);
        }
    }

    // show the room again
    if (strcmp(line, "look") == 0) {
        return look(game);
    }
    return "I do not know this word.";
}
