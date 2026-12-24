#include "Save.h"

#include <stddef.h>
#include <stdio.h>

#include "Line.h"
#include "Number.h"
#include "Words.h"
#include "World.h"

// room for the line of a save file
#define SAVE_SIZE 32

// the room and the key
#define SAVE_COUNT 2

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

bool loadGame(struct Game *game, const char *path)
{
    // a missing file cannot be opened
    FILE *file = fopen(path, "r");
    if (file == NULL) {
        return false;
    }

    // the save is one line
    char line[SAVE_SIZE] = "";
    const int result = readLine(line, SAVE_SIZE, file);
    fclose(file);
    if (result != LINE_READ) {
        return false;
    }

    // one more, to notice a third word
    char *words[SAVE_COUNT + 1] = {NULL};
    const int count = splitWords(line, words, SAVE_COUNT + 1);
    if (count != SAVE_COUNT) {
        return false;
    }

    // both words must be numbers
    int room = 0;
    int key = 0;
    if (!readNumber(words[0], &room) || !readNumber(words[1], &key)) {
        return false;
    }

    // no such room, or no such answer
    if (room < 0 || room >= ROOM_COUNT || key < 0 || key > 1) {
        return false;
    }

    // the lamp room needs the key
    if (room == ROOM_LAMP && key == 0) {
        return false;
    }

    // the values are right: change the game
    game->place = &rooms[room];
    game->hasKey = key != 0;
    return true;
}
