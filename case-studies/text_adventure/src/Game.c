#include "../include/Game.h"

#include <stdbool.h>
#include <stddef.h>
#include <string.h>

/*
 * Check whether the player is in the room of an item and the item is still there.
 */
static bool isItemHere(const struct Game *game,
                       const enum RoomType room,
                       const enum ItemFlagType item)
{
    return game->place == &Rooms[room] && (game->items & item) == 0;
}

/*
 * Get the description of the room, with the item that is here.
 */
static const char *look(const struct Game *game)
{
    // look for the key
    if (isItemHere(game, ROOM_KITCHEN, ITEM_FLAG_KEY)) {
        return "You are in the kitchen. There is a key.";
    }

    // look for the shell
    if (isItemHere(game, ROOM_BEACH, ITEM_FLAG_SHELL)) {
        return "You are on the beach. There is a shell.";
    }

    // every other text belongs to its room
    return game->place->description;
}

/*
 * Take the item of this room if it is here, and get the answer.
 */
static const char *takeItem(struct Game *game,
                            const enum RoomType room,
                            const enum ItemFlagType item,
                            const char *success,
                            const char *failure)
{
    // item must be here
    if (!isItemHere(game, room, item)) {
        return failure;
    }

    // set the bit of the item
    game->items |= item;

    // the player holds the item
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
    if (next == &Rooms[ROOM_LAMP] && (game->items & ITEM_FLAG_KEY) == 0) {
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
        return takeItem(game,
                        ROOM_KITCHEN,
                        ITEM_FLAG_KEY,
                        "You take the key.",
                        "There is no key here.");
    }

    // check the words take shell
    if (strcmp(line, "take shell") == 0) {
        return takeItem(game,
                        ROOM_BEACH,
                        ITEM_FLAG_SHELL,
                        "You take the shell.",
                        "There is no shell here.");
    }

    // no word of the game fits
    return "I do not know this word.";
}
