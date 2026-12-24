#include "Game.h"
#include "testing.h"

/*
 * The way north leads from the beach to the hall.
 */
static void testOpenWay(void)
{
    struct Game game = {&rooms[ROOM_BEACH], 0};
    CHECK_INT(WALK_DONE, walk(&game, DIRECTION_NORTH));
    CHECK_TRUE(game.place == &rooms[ROOM_HALL]);
}

/*
 * Without a way to the west the player stays on the beach.
 */
static void testNoWay(void)
{
    struct Game game = {&rooms[ROOM_BEACH], 0};
    CHECK_INT(WALK_WALL, walk(&game, DIRECTION_WEST));
    CHECK_TRUE(game.place == &rooms[ROOM_BEACH]);
}

/*
 * The word of a direction moves the player and describes the room.
 */
static void testDirectionWord(void)
{
    struct Game game = {&rooms[ROOM_BEACH], 0};
    CHECK_TEXT("You are in the hall.", play(&game, "north"));
}

/*
 * A direction without a way gets its own answer.
 */
static void testNoWayAnswer(void)
{
    struct Game game = {&rooms[ROOM_BEACH], 0};
    CHECK_TEXT("There is no way.", play(&game, "west"));
}

/*
 * The word look describes the room of the player.
 */
static void testLook(void)
{
    struct Game game = {&rooms[ROOM_BEACH], ITEM_SHELL};
    CHECK_TEXT("You are on the beach.", play(&game, "look"));
}

/*
 * An unknown word and an empty line are not understood.
 */
static void testUnknownWord(void)
{
    struct Game game = {&rooms[ROOM_BEACH], 0};
    CHECK_TEXT("I do not know this word.", play(&game, "jump"));
    CHECK_TEXT("I do not know this word.", play(&game, ""));
}

/*
 * In the kitchen the player takes the key only once.
 */
static void testTakeKeyOnce(void)
{
    struct Game game = {&rooms[ROOM_KITCHEN], 0};
    CHECK_TEXT("You take the key.", play(&game, "take key"));
    CHECK_TEXT("There is no key here.", play(&game, "take key"));
}

/*
 * On the beach there is no key to take.
 */
static void testNoKeyOnBeach(void)
{
    struct Game game = {&rooms[ROOM_BEACH], 0};
    CHECK_TEXT("There is no key here.", play(&game, "take key"));
}

/*
 * The word look names the key in the kitchen.
 */
static void testLookAtKey(void)
{
    struct Game game = {&rooms[ROOM_KITCHEN], 0};
    CHECK_TEXT("You are in the kitchen. There is a key.", play(&game, "look"));
}

/*
 * Without the key the door of the lamp room stays locked.
 */
static void testLockedDoor(void)
{
    struct Game game = {&rooms[ROOM_HALL], 0};
    CHECK_TEXT("The door is locked.", play(&game, "north"));
    CHECK_TRUE(game.place == &rooms[ROOM_HALL]);
}

/*
 * With the key the player walks into the lamp room.
 */
static void testKeyOpensDoor(void)
{
    struct Game game = {&rooms[ROOM_HALL], ITEM_KEY};
    CHECK_INT(WALK_DONE, walk(&game, DIRECTION_NORTH));
}

/*
 * The word look names the shell on the beach.
 */
static void testLookAtShell(void)
{
    struct Game game = {&rooms[ROOM_BEACH], 0};
    CHECK_TEXT("You are on the beach. There is a shell.", play(&game, "look"));
}

/*
 * On the beach the player takes the shell only once.
 */
static void testTakeShellOnce(void)
{
    struct Game game = {&rooms[ROOM_BEACH], 0};
    CHECK_TEXT("You take the shell.", play(&game, "take shell"));
    CHECK_TEXT("There is no shell here.", play(&game, "take shell"));
}

/*
 * Taking the key keeps the shell.
 */
static void testKeyKeepsShell(void)
{
    struct Game game = {&rooms[ROOM_KITCHEN], ITEM_SHELL};
    play(&game, "take key");
    CHECK_INT(ITEM_KEY | ITEM_SHELL, game.items);
}

/*
 * The shell does not open the door of the lamp room.
 */
static void testShellOpensNoDoor(void)
{
    struct Game game = {&rooms[ROOM_HALL], ITEM_SHELL};
    CHECK_INT(WALK_LOCKED, walk(&game, DIRECTION_NORTH));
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
    testLockedDoor();
    testKeyOpensDoor();
    testLookAtShell();
    testTakeShellOnce();
    testKeyKeepsShell();
    testShellOpensNoDoor();

    // the counts and the exit code
    return testResult();
}
