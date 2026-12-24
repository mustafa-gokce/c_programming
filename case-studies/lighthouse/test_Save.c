#include <stdbool.h>
#include <stddef.h>
#include <stdio.h>

#include "Save.h"
#include "World.h"
#include "testing.h"

// the files in the table of damaged files
#define DAMAGED_COUNT 9

/*
 * Write the text into a new file at path, return false when it cannot be opened.
 */
static bool writeText(const char *path, const char *text)
{
    FILE *file = fopen(path, "w");
    if (file == NULL) {
        return false;
    }
    fputs(text, file);
    fclose(file);
    return true;
}

/*
 * A game that is saved and loaded is the same again.
 */
static void testSaveAndLoad(void)
{
    // save a game in the kitchen
    const struct Game saved = {&rooms[ROOM_KITCHEN], ITEM_KEY | ITEM_SHELL};
    CHECK_TRUE(saveGame(&saved, "test.sav"));

    // load it into a new game
    struct Game loaded = {&rooms[ROOM_BEACH], 0};
    CHECK_TRUE(loadGame(&loaded, "test.sav"));
    CHECK_TRUE(loaded.place == saved.place);
    CHECK_INT(saved.items, loaded.items);
}

/*
 * A missing file is reported, and the game stays as it was.
 */
static void testMissingFile(void)
{
    struct Game game = {&rooms[ROOM_HALL], ITEM_KEY};
    CHECK_TRUE(!loadGame(&game, "missing.sav"));
    CHECK_TRUE(game.place == &rooms[ROOM_HALL]);
    CHECK_INT(ITEM_KEY, game.items);
}

/*
 * A damaged file is refused, and the game stays as it was.
 */
static void testDamagedFiles(void)
{
    // each text breaks one rule
    const char *texts[DAMAGED_COUNT] = {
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

    // one loop for all of them
    for (int index = 0; index < DAMAGED_COUNT; ++index) {
        // write the damaged file
        CHECK_TRUE(writeText("damaged.sav", texts[index]));

        // the game must not change
        struct Game game = {&rooms[ROOM_BEACH], 0};
        CHECK_TRUE(!loadGame(&game, "damaged.sav"));
        CHECK_TRUE(game.place == &rooms[ROOM_BEACH]);
        CHECK_INT(0, game.items);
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
    struct Game game = {&rooms[ROOM_BEACH], 0};
    CHECK_TRUE(loadGame(&game, "old.sav"));
    CHECK_TRUE(game.place == &rooms[ROOM_KITCHEN]);
    CHECK_INT(ITEM_KEY, game.items);
}

int main(void)
{
    // run the tests
    testSaveAndLoad();
    testMissingFile();
    testDamagedFiles();
    testOldFile();

    // the counts and the exit code
    return testResult();
}
