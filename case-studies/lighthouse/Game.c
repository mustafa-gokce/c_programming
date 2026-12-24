#include "Game.h"

#include <stddef.h>
#include <string.h>

/*
 * Check whether the player is in the room of an item and the item is still there.
 */
static bool isItemHere(const struct Game *game, const enum RoomType room, const unsigned int item)
{
    return game->place == &rooms[room] && (game->items & item) == 0;
}

/*
 * Get the description of the room, with the item that is here.
 */
static const char *look(const struct Game *game)
{
    // the kitchen while the key is there
    if (isItemHere(game, ROOM_KITCHEN, ITEM_KEY)) {
        return "You are in the kitchen. There is a key.";
    }

    // the beach while the shell is there
    if (isItemHere(game, ROOM_BEACH, ITEM_SHELL)) {
        return "You are on the beach. There is a shell.";
    }
    return game->place->description;
}

/*
 * Take the item of this room if it is here, and get the answer.
 */
static const char *takeItem(struct Game *game,
                            const enum RoomType room,
                            const unsigned int item,
                            const char *success,
                            const char *failure)
{
    // wrong room, or taken already
    if (!isItemHere(game, room, item)) {
        return failure;
    }

    // set the bit of the item
    game->items |= item;
    return success;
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
    if (next == &rooms[ROOM_LAMP] && (game->items & ITEM_KEY) == 0) {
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
        return takeItem(game, ROOM_KITCHEN, ITEM_KEY, "You take the key.", "There is no key here.");
    }

    // pick up the shell
    if (strcmp(line, "take shell") == 0) {
        return takeItem(game,
                        ROOM_BEACH,
                        ITEM_SHELL,
                        "You take the shell.",
                        "There is no shell here.");
    }
    return "I do not know this word.";
}
