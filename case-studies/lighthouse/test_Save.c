#include <stdbool.h>

#include "Save.h"
#include "World.h"
#include "testing.h"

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

int main(void)
{
    // run the tests
    testSaveAndLoad();
    testMissingFile();

    // the counts and the exit code
    return testResult();
}
