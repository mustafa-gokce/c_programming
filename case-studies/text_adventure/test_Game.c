#include "testing.h"

#include "Game.h"

/*
 * The way north leads from the beach to the hall.
 */
static void testOpenWay(void)
{
    struct Game game = {&Rooms[ROOM_BEACH]};
    CHECK_TRUE(walk(&game, DIRECTION_NORTH));
    CHECK_TRUE(game.place == &Rooms[ROOM_HALL]);
}

/*
 * Without a way to the west the player stays on the beach.
 */
static void testNoWay(void)
{
    struct Game game = {&Rooms[ROOM_BEACH]};
    CHECK_TRUE(!walk(&game, DIRECTION_WEST));
    CHECK_TRUE(game.place == &Rooms[ROOM_BEACH]);
}

int main(void)
{
    // run every test
    testOpenWay();
    testNoWay();

    // tell the result
    return testResult();
}
