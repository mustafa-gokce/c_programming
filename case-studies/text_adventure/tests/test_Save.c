#include <stdbool.h>
#include <stddef.h>
#include <stdio.h>

#include "testing.h"

#include "../include/Save.h"
#include "../include/World.h"

/*
 * Write the text into a new file at path.
 * The result is false when the file cannot be opened.
 */
static bool writeText(const char *path, const char *text)
{
    // file must open, an old one is replaced
    FILE *file = fopen(path, "w");
    if (file == NULL) {
        return false;
    }

    // write the text
    fputs(text, file);
    fclose(file);

    // the file has the text
    return true;
}

/*
 * A game that is saved and loaded is the same again.
 */
static void testSaveAndLoad(void)
{
    // save a game in the kitchen
    const struct Game saved = {&Rooms[ROOM_KITCHEN], ITEM_FLAG_KEY | ITEM_FLAG_SHELL};
    CHECK_TRUE(saveGame(&saved, "test.sav"));

    // load it into a new game
    struct Game loaded = {&Rooms[ROOM_BEACH], 0};
    CHECK_TRUE(loadGame(&loaded, "test.sav"));
    CHECK_TRUE(loaded.place == saved.place);
    CHECK_INT(loaded.items, saved.items);
}

/*
 * A missing file is reported, and the game stays as it was.
 */
static void testMissingFile(void)
{
    struct Game game = {&Rooms[ROOM_HALL], ITEM_FLAG_KEY};
    CHECK_TRUE(!loadGame(&game, "missing.sav"));
    CHECK_TRUE(game.place == &Rooms[ROOM_HALL]);
    CHECK_INT(game.items, ITEM_FLAG_KEY);
}

/*
 * A damaged file is refused, and the game stays as it was.
 */
static void testDamagedFiles(void)
{
    // each text breaks one rule
    const char *texts[] = {
        "",        // empty file
        "2\n",     // no items
        "2 1 0\n", // a third word
        "two 1\n", // not a number
        "-1 0\n",  // room too small
        "4 0\n",   // room too large
        "2 -1\n",  // items too small
        "2 4\n",   // a bit without an item
        "3 2\n",   // lamp room, shell, no key
    };

    // iterate over texts
    const int textCount = (int) (sizeof(texts) / sizeof(texts[0]));
    for (int index = 0; index < textCount; ++index) {
        // write the damaged file
        CHECK_TRUE(writeText("damaged.sav", texts[index]));

        // the game must not change
        struct Game game = {&Rooms[ROOM_BEACH], 0};
        CHECK_TRUE(!loadGame(&game, "damaged.sav"));
        CHECK_TRUE(game.place == &Rooms[ROOM_BEACH]);
        CHECK_INT(game.items, 0);
    }
}

/*
 * A file of the old program gives the player the key and no shell.
 */
static void testOldFile(void)
{
    // the old program wrote 1 for the key
    CHECK_TRUE(writeText("old.sav", "2 1\n"));

    // 1 is the bit of the key
    struct Game game = {&Rooms[ROOM_BEACH], 0};
    CHECK_TRUE(loadGame(&game, "old.sav"));
    CHECK_TRUE(game.place == &Rooms[ROOM_KITCHEN]);
    CHECK_INT(game.items, ITEM_FLAG_KEY);
}

int main(void)
{
    // run every test
    testSaveAndLoad();
    testMissingFile();
    testDamagedFiles();
    testOldFile();

    // tell the result
    return testResult();
}
