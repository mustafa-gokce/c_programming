#ifndef LIGHTHOUSE_SAVE_H
#define LIGHTHOUSE_SAVE_H

#include <stdbool.h>

#include "Game.h"

/*
 * Write the room and the items of the game into the file at path.
 * The result is false when the file cannot be opened or written.
 */
bool saveGame(const struct Game *game, const char *path);

/*
 * Read the room and the items from the file at path into the game.
 * The result is false when no line of two numbers can be read.
 * It is false, too, when the numbers make no possible game.
 * Then the game is not changed.
 */
bool loadGame(struct Game *game, const char *path);

#endif // LIGHTHOUSE_SAVE_H
