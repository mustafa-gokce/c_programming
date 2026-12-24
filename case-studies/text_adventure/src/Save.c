#include "../include/Save.h"

#include <stdio.h>

#include "../include/World.h"

bool saveGame(const struct Game *game, const char *path)
{
    // file must open, "w" replaces an old save
    FILE *file = fopen(path, "w");
    if (file == NULL) {
        return false;
    }

    // write the index of the room, not its address
    const int room = (int) (game->place - Rooms);
    const bool written = fprintf(file, "%d %d\n", room, game->keyTaken) >= 0;

    // file must close, a full disk may show only now
    if (fclose(file) != 0) {
        return false;
    }

    // expose whether the line was written
    return written;
}
