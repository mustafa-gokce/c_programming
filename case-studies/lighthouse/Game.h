#ifndef LIGHTHOUSE_GAME_H
#define LIGHTHOUSE_GAME_H

#include <stdbool.h>

#include "World.h"

enum WalkType {
    WALK_DONE = 0,
    WALK_WALL,
    WALK_LOCKED
};

struct Game
{
    const struct Room *place; // where the player is
    bool hasKey;              // the player has the key
};

/*
 * Walk to the next room in this direction.
 * The player stays at a wall and at the locked door of the lamp room.
 */
enum WalkType walk(struct Game *game, enum DirectionType way);

/*
 * Answer one line of the player: a direction, look or take key.
 * It prints nothing, so that a test can check the answer.
 */
const char *play(struct Game *game, const char *line);

#endif // LIGHTHOUSE_GAME_H
