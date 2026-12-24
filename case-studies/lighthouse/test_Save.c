#include <stdbool.h>
#include <stddef.h>
#include <stdio.h>

#include "Save.h"
#include "World.h"
#include "testing.h"

// the files in the table of damaged files
#define DAMAGED_COUNT 9

/*
 * A game that is saved and loaded is the same again.
 */
static void testSaveAndLoad(void)
{
    // save a game in the kitchen
    const struct Game saved = {&rooms[ROOM_KITCHEN], true};
    CHECK_TRUE(saveGame(&saved, "test.sav"));

    // load it into a new game
    struct Game loaded = {&rooms[ROOM_BEACH], false};
    CHECK_TRUE(loadGame(&loaded, "test.sav"));
    CHECK_TRUE(loaded.place == saved.place);
    CHECK_INT(saved.hasKey, loaded.hasKey);
}

/*
 * A missing file is reported, and the game stays as it was.
 */
static void testMissingFile(void)
{
    struct Game game = {&rooms[ROOM_HALL], true};
    CHECK_TRUE(!loadGame(&game, "missing.sav"));
    CHECK_TRUE(game.place == &rooms[ROOM_HALL]);
    CHECK_INT(true, game.hasKey);
}

/*
 * A damaged file is refused, and the game stays as it was.
 */
static void testDamagedFiles(void)
{
    // each text breaks one rule
    const char *texts[DAMAGED_COUNT] = {
        "",        // empty file
        "2\n",     // no key
        "2 1 0\n", // a third word
        "two 1\n", // not a number
        "-1 0\n",  // room too small
        "4 0\n",   // room too large
        "2 -1\n",  // key too small
        "2 2\n",   // key too large
        "3 0\n",   // lamp room, no key
    };

    // one loop for all of them
    for (int index = 0; index < DAMAGED_COUNT; ++index) {
        // write the damaged file
        FILE *file = fopen("damaged.sav", "w");
        if (file == NULL) {
            CHECK_TRUE(file != NULL);
            return;
        }
        fputs(texts[index], file);
        fclose(file);

        // the game must not change
        struct Game game = {&rooms[ROOM_BEACH], false};
        CHECK_TRUE(!loadGame(&game, "damaged.sav"));
        CHECK_TRUE(game.place == &rooms[ROOM_BEACH]);
        CHECK_INT(false, game.hasKey);
    }
}

int main(void)
{
    // run the tests
    testSaveAndLoad();
    testMissingFile();
    testDamagedFiles();

    // the counts and the exit code
    return testResult();
}
