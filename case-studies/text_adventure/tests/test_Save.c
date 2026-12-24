#include <stdbool.h>
#include <stddef.h>
#include <stdio.h>

#include "testing.h"

#include "../include/Save.h"
#include "../include/World.h"

/*
 * A game that is saved and loaded is the same again.
 */
static void testSaveAndLoad(void)
{
    // save a game in the kitchen
    const struct Game saved = {&Rooms[ROOM_KITCHEN], true};
    CHECK_TRUE(saveGame(&saved, "test.sav"));

    // load it into a new game
    struct Game loaded = {&Rooms[ROOM_BEACH], false};
    CHECK_TRUE(loadGame(&loaded, "test.sav"));
    CHECK_TRUE(loaded.place == saved.place);
    CHECK_TRUE(loaded.keyTaken == saved.keyTaken);
}

/*
 * A missing file is reported, and the game stays as it was.
 */
static void testMissingFile(void)
{
    struct Game game = {&Rooms[ROOM_HALL], true};
    CHECK_TRUE(!loadGame(&game, "missing.sav"));
    CHECK_TRUE(game.place == &Rooms[ROOM_HALL]);
    CHECK_TRUE(game.keyTaken);
}

/*
 * A damaged file is refused, and the game stays as it was.
 */
static void testDamagedFiles(void)
{
    // each text breaks one rule
    const char *texts[] = {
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

    // iterate over texts
    const int textCount = (int) (sizeof(texts) / sizeof(texts[0]));
    for (int index = 0; index < textCount; ++index) {
        // file must open, an old one is replaced
        FILE *file = fopen("damaged.sav", "w");
        if (file == NULL) {
            CHECK_TRUE(file != NULL);
            return;
        }

        // write the damaged text
        fputs(texts[index], file);
        fclose(file);

        // the game must not change
        struct Game game = {&Rooms[ROOM_BEACH], false};
        CHECK_TRUE(!loadGame(&game, "damaged.sav"));
        CHECK_TRUE(game.place == &Rooms[ROOM_BEACH]);
        CHECK_TRUE(!game.keyTaken);
    }
}

int main(void)
{
    // run every test
    testSaveAndLoad();
    testMissingFile();
    testDamagedFiles();

    // tell the result
    return testResult();
}
