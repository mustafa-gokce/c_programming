#include "Game.h"
#include "testing.h"

/*
 * The way north leads from the beach to the hall.
 */
static void testOpenWay(void)
{
    struct Game game = {&rooms[ROOM_BEACH]};
    CHECK_INT(true, walk(&game, DIRECTION_NORTH));
    CHECK_TRUE(game.place == &rooms[ROOM_HALL]);
}

/*
 * Without a way to the west the player stays on the beach.
 */
static void testNoWay(void)
{
    struct Game game = {&rooms[ROOM_BEACH]};
    CHECK_INT(false, walk(&game, DIRECTION_WEST));
    CHECK_TRUE(game.place == &rooms[ROOM_BEACH]);
}

int main(void)
{
    // run the tests
    testOpenWay();
    testNoWay();

    // the counts and the exit code
    return testResult();
}
