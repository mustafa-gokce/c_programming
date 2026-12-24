#include "Game.h"

#include <stddef.h>
#include <string.h>

/*
 * Get the description of the room where the player is.
 */
static const char *look(const struct Game *game)
{
    // expose the text of the room
    return game->place->description;
}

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

const char *play(struct Game *game, const char *line)
{
    // the word for each direction
    const char *words[DIRECTION_COUNT] = {
        [DIRECTION_NORTH] = "north",
        [DIRECTION_EAST] = "east",
        [DIRECTION_SOUTH] = "south",
        [DIRECTION_WEST] = "west",
    };

    // look for the line in the words of the directions
    for (int way = 0; way < DIRECTION_COUNT; ++way) {
        if (strcmp(line, words[way]) == 0) {
            // room must have this exit
            if (!walk(game, way)) {
                return "There is no way.";
            }

            // show the room that was reached
            return look(game);
        }
    }

    // check the word look
    if (strcmp(line, "look") == 0) {
        return look(game);
    }

    // no word of the game fits
    return "I do not know this word.";
}
