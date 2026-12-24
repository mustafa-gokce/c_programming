#include "Game.h"
#include "testing.h"

/*
 * The way north leads from the beach to the hall.
 */
static void testOpenWay(void)
{
    struct Game game = {&rooms[ROOM_BEACH], false};
    CHECK_INT(true, walk(&game, DIRECTION_NORTH));
    CHECK_TRUE(game.place == &rooms[ROOM_HALL]);
}

/*
 * Without a way to the west the player stays on the beach.
 */
static void testNoWay(void)
{
    struct Game game = {&rooms[ROOM_BEACH], false};
    CHECK_INT(false, walk(&game, DIRECTION_WEST));
    CHECK_TRUE(game.place == &rooms[ROOM_BEACH]);
}

/*
 * The word of a direction moves the player and describes the room.
 */
static void testDirectionWord(void)
{
    struct Game game = {&rooms[ROOM_BEACH], false};
    CHECK_TEXT("You are in the hall.", play(&game, "north"));
}

/*
 * A direction without a way gets its own answer.
 */
static void testNoWayAnswer(void)
{
    struct Game game = {&rooms[ROOM_BEACH], false};
    CHECK_TEXT("There is no way.", play(&game, "west"));
}

/*
 * The word look describes the room of the player.
 */
static void testLook(void)
{
    struct Game game = {&rooms[ROOM_BEACH], false};
    CHECK_TEXT("You are on the beach.", play(&game, "look"));
}

/*
 * An unknown word and an empty line are not understood.
 */
static void testUnknownWord(void)
{
    struct Game game = {&rooms[ROOM_BEACH], false};
    CHECK_TEXT("I do not know this word.", play(&game, "jump"));
    CHECK_TEXT("I do not know this word.", play(&game, ""));
}

/*
 * In the kitchen the player takes the key only once.
 */
static void testTakeKeyOnce(void)
{
    struct Game game = {&rooms[ROOM_KITCHEN], false};
    CHECK_TEXT("You take the key.", play(&game, "take key"));
    CHECK_TEXT("There is no key here.", play(&game, "take key"));
}

/*
 * On the beach there is no key to take.
 */
static void testNoKeyOnBeach(void)
{
    struct Game game = {&rooms[ROOM_BEACH], false};
    CHECK_TEXT("There is no key here.", play(&game, "take key"));
}

/*
 * The word look names the key in the kitchen.
 */
static void testLookAtKey(void)
{
    struct Game game = {&rooms[ROOM_KITCHEN], false};
    CHECK_TEXT("You are in the kitchen. There is a key.", play(&game, "look"));
}

int main(void)
{
    // run the tests
    testOpenWay();
    testNoWay();
    testDirectionWord();
    testNoWayAnswer();
    testLook();
    testUnknownWord();
    testTakeKeyOnce();
    testNoKeyOnBeach();
    testLookAtKey();

    // the counts and the exit code
    return testResult();
}
