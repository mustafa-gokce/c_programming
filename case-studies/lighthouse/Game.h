#ifndef LIGHTHOUSE_GAME_H
#define LIGHTHOUSE_GAME_H

#include <stdbool.h>

#include "World.h"

// one bit for each item
#define ITEM_KEY 0x01
#define ITEM_SHELL 0x02
#define ITEM_ALL (ITEM_KEY | ITEM_SHELL)

enum WalkType {
    WALK_DONE = 0,
    WALK_WALL,
    WALK_LOCKED
};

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
