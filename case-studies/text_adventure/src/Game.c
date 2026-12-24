#include "../include/Game.h"

#include <stddef.h>
#include <string.h>

/*
 * Check whether the player is in the kitchen and the key is still there.
 */
static bool isKeyHere(const struct Game *game)
{
    return game->place == &Rooms[ROOM_KITCHEN] && !game->keyTaken;
}

/*
 * Get the description of the room, with the key if it is here.
 */
static const char *look(const struct Game *game)
{
    // look for the key
    if (isKeyHere(game)) {
        return "You are in the kitchen. There is a key.";
    }

    // every other text belongs to its room
    return game->place->description;
}

/*
 * Take the key if it is here, and get the answer.
 */
static const char *takeKey(struct Game *game)
{
    // key must be here
    if (!isKeyHere(game)) {
        return "There is no key here.";
    }

    // take the key
    game->keyTaken = true;

    // the player holds the key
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

    // show the room that was reached
    return look(game);
}

enum WalkType walk(struct Game *game, const enum DirectionType way)
{
    // room must have this exit
    const struct Room *next = game->place->exits[way];
    if (next == NULL) {
        return WALK_WALL;
    }

    // player must have the key for the lamp room
    if (next == &Rooms[ROOM_LAMP] && !game->keyTaken) {
        return WALK_LOCKED;
    }

    // move the player
    game->place = next;

    // the player is in the next room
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

    // look for the line in the words of the directions
    for (int way = 0; way < DIRECTION_COUNT; ++way) {
        if (strcmp(line, words[way]) == 0) {
            return answerWalk(game, way);
        }
    }

    // check the word look
    if (strcmp(line, "look") == 0) {
        return look(game);
    }

    // check the words take key
    if (strcmp(line, "take key") == 0) {
        return takeKey(game);
    }

    // no word of the game fits
    return "I do not know this word.";
}
