#include "../include/Save.h"

#include <stddef.h>
#include <stdio.h>

#include "../include/World.h"
#include "Line.h"
#include "Number.h"
#include "Words.h"

#define SAVE_SIZE 32 // room for 31 characters and '\0', the line of a save file
#define SAVE_COUNT 2 // the room and the key

/*
 * Read the two numbers of the save file at path.
 * The result is false when it has no line of two numbers.
 */
static bool readSave(const char *path, int *room, int *key)
{
    // file must open
    FILE *file = fopen(path, "r");
    if (file == NULL) {
        return false;
    }

    // file must start with one whole line
    char line[SAVE_SIZE] = "";
    const enum LineType result = readLine(line, SAVE_SIZE, file);
    fclose(file);
    if (result != LINE_READ) {
        return false;
    }

    // line must have two words, the array has room to notice a third one
    char *words[SAVE_COUNT + 1] = {NULL};
    const int count = splitWords(line, words, SAVE_COUNT + 1);
    if (count != SAVE_COUNT) {
        return false;
    }

    // room must be a number
    if (!readNumber(words[0], room)) {
        return false;
    }

    // key must be a number
    if (!readNumber(words[1], key)) {
        return false;
    }

    // both numbers are there
    return true;
}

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

bool loadGame(struct Game *game, const char *path)
{
    // file must hold two numbers
    int room = 0;
    int key = 0;
    if (!readSave(path, &room, &key)) {
        return false;
    }

    // change the game, the format is right
    game->place = &Rooms[room];
    game->keyTaken = key != 0;

    // the saved game goes on
    return true;
}
