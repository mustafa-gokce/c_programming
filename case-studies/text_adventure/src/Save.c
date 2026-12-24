#include "../include/Save.h"

#include <stddef.h>
#include <stdio.h>

#include "../include/World.h"
#include "Line.h"
#include "Number.h"
#include "Words.h"

#define SAVE_SIZE 32 // room for 31 characters and '\0', the line of a save file
#define SAVE_COUNT 2 // the room and the items

/*
 * Read the two numbers of the save file at path.
 * The result is false when it has no line of two numbers.
 */
static bool readSave(const char *path, int *room, int *items)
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

    // items must be a number
    if (!readNumber(words[1], items)) {
        return false;
    }

    // both numbers are there
    return true;
}

/*
 * Check whether the player can reach a game with these numbers.
 */
static bool isPossible(const int room, const int items)
{
    // room must be in the table
    if (room < 0 || room >= ROOM_COUNT) {
        return false;
    }

    // each bit must belong to an item, any other bit is larger than all items together
    if (items < 0 || items > ITEM_ALL) {
        return false;
    }

    // player must have the key for the lamp room
    if (room == ROOM_LAMP && (items & ITEM_FLAG_KEY) == 0) {
        return false;
    }

    // the numbers follow the rules of the game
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
    const bool written = fprintf(file, "%d %u\n", room, game->items) >= 0;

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
    int items = 0;
    if (!readSave(path, &room, &items)) {
        return false;
    }

    // numbers must make a possible game
    if (!isPossible(room, items)) {
        return false;
    }

    // change the game, the values are right
    game->place = &Rooms[room];
    game->items = items;

    // the saved game goes on
    return true;
}
