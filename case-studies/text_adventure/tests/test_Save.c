#include <stdbool.h>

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

int main(void)
{
    // run every test
    testSaveAndLoad();
    testMissingFile();

    // tell the result
    return testResult();
}
