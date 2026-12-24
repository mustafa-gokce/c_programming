#ifndef LIGHTHOUSE_GAME_H
#define LIGHTHOUSE_GAME_H

#include "World.h"

/*
 * One bit for each item, the save file holds these numbers.
 */
enum ItemFlagType {
    ITEM_FLAG_KEY = 0x01,   // the key of the lamp room
    ITEM_FLAG_SHELL = 0x02, // the shell from the beach
};

#define ITEM_ALL (ITEM_FLAG_KEY | ITEM_FLAG_SHELL) // every item of the game

/*
 * The result of one step.
 */
enum WalkType {
    WALK_DONE = 0,   // the player is in the next room
    WALK_WALL = 1,   // no way in this direction
    WALK_LOCKED = 2, // the key is missing
};

/*
 * The state of the game.
 */
struct Game
{
    const struct Room *place; // where the player is
    unsigned int items;       // a bit for each item taken
};

/*
 * Walk to the next room in this direction.
 * The player stays at a wall and at the locked door of the lamp room.
 */
enum WalkType walk(struct Game *game, enum DirectionType way);

/*
 * Answer one line of the player: a direction, look, take key or take shell.
 * It prints nothing, so that a test can check the answer.
 */
const char *play(struct Game *game, const char *line);

#endif // LIGHTHOUSE_GAME_H
