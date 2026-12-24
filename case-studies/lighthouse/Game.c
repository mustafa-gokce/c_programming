#include "Game.h"

#include <stddef.h>
#include <string.h>

/*
 * Check whether the player is in the kitchen and the key is still there.
 */
static bool isKeyHere(const struct Game *game)
{
    return game->place == &rooms[ROOM_KITCHEN] && !game->hasKey;
}

/*
 * Get the description of the room, with the key if it is here.
 */
static const char *look(const struct Game *game)
{
    // the kitchen while the key is there
    if (isKeyHere(game)) {
        return "You are in the kitchen. There is a key.";
    }
    return game->place->description;
}

/*
 * Take the key if it is here, and get the answer.
 */
static const char *takeKey(struct Game *game)
{
    // wrong room, or taken already
    if (!isKeyHere(game)) {
        return "There is no key here.";
    }

    // now the player has it
    game->hasKey = true;
    return "You take the key.";
}

/*
 * Walk in this direction and get the answer.
 */
static const char *answerWalk(struct Game *game, const enum DirectionType way)
{
    // each result has its own answer
    switch (walk(game, way)) {
    case WALK_WALL: {
        return "There is no way.";
    }
    case WALK_LOCKED: {
        return "The door is locked.";
    }
    case WALK_DONE: {
        break;
    }
    }
    return look(game);
}

enum WalkType walk(struct Game *game, const enum DirectionType way)
{
    // the room behind this exit
    const struct Room *next = game->place->exits[way];

    // no way: the player stays
    if (next == NULL) {
        return WALK_WALL;
    }

    // the lamp room needs the key
    if (next == &rooms[ROOM_LAMP] && !game->hasKey) {
        return WALK_LOCKED;
    }

    // move the player
    game->place = next;
    return WALK_DONE;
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
            return answerWalk(game, way);
        }
    }

    // show the room again
    if (strcmp(line, "look") == 0) {
        return look(game);
    }

    // pick up the key
    if (strcmp(line, "take key") == 0) {
        return takeKey(game);
    }
    return "I do not know this word.";
}
