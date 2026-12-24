#ifndef LIGHTHOUSE_SAVE_H
#define LIGHTHOUSE_SAVE_H

#include <stdbool.h>

#include "Game.h"

/*
 * Write the room and the key of the game into the file at path.
 * The result is false when the file cannot be opened or written.
 */
bool saveGame(const struct Game *game, const char *path);

#endif // LIGHTHOUSE_SAVE_H
