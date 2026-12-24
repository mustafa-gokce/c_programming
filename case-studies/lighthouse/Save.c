#include "Save.h"

#include <stdio.h>

#include "World.h"

bool saveGame(const struct Game *game, const char *path)
{
    // "w" replaces an old save
    FILE *file = fopen(path, "w");
    if (file == NULL) {
        return false;
    }

    // the index, not the address
    const int room = (int) (game->place - rooms);
    const int length = fprintf(file, "%d %d\n", room, game->hasKey);

    // a full disk may show only now
    if (fclose(file) != 0 || length < 0) {
        return false;
    }
    return true;
}
