#include "testing.h"

#include "../include/Game.h"

/*
 * One line of the player and the answer that must come.
 */
struct PlayCase
{
    const enum RoomType room; // room of the player
    const unsigned int items; // the items that the player has
    const char *line;         // what the player types
    const char *answer;       // what the game says
};

/*
 * The way north leads from the beach to the hall.
 */
static void testOpenWay(void)
{
    struct Game game = {&Rooms[ROOM_BEACH], 0};
    CHECK_INT(walk(&game, DIRECTION_NORTH), WALK_DONE);
    CHECK_TRUE(game.place == &Rooms[ROOM_HALL]);
}

/*
 * Without a way to the west the player stays on the beach.
 */
static void testNoWay(void)
{
    struct Game game = {&Rooms[ROOM_BEACH], 0};
    CHECK_INT(walk(&game, DIRECTION_WEST), WALK_WALL);
    CHECK_TRUE(game.place == &Rooms[ROOM_BEACH]);
}

/*
 * The game answers a direction, the word look and a word that it does not know.
 * It also says that a key is not here.
 */
static void testAnswers(void)
{
    // each game starts in a room, the last line is empty
    const struct PlayCase cases[] = {
        {ROOM_BEACH, 0, "north", "You are in the hall."},
        {ROOM_BEACH, 0, "west", "There is no way."},
        {ROOM_BEACH, 0, "look", "You are on the beach. There is a shell."},
        {ROOM_BEACH, ITEM_FLAG_SHELL, "look", "You are on the beach."},
        {ROOM_KITCHEN, 0, "look", "You are in the kitchen. There is a key."},
        {ROOM_BEACH, 0, "take key", "There is no key here."},
        {ROOM_BEACH, 0, "jump", "I do not know this word."},
        {ROOM_BEACH, 0, "", "I do not know this word."},
    };

    // iterate over cases, each one starts a game of its own
    const int caseCount = (int) (sizeof(cases) / sizeof(cases[0]));
    for (int index = 0; index < caseCount; ++index) {
        struct Game game = {&Rooms[cases[index].room], cases[index].items};
        CHECK_TEXT(play(&game, cases[index].line), cases[index].answer);
    }
}

/*
 * In the kitchen the player takes the key only once.
 */
static void testTakeKeyOnce(void)
{
    struct Game game = {&Rooms[ROOM_KITCHEN], 0};
    CHECK_TEXT(play(&game, "take key"), "You take the key.");
    CHECK_TEXT(play(&game, "take key"), "There is no key here.");
}

/*
 * Without the key the door of the lamp room stays locked.
 */
static void testLockedDoor(void)
{
    struct Game game = {&Rooms[ROOM_HALL], 0};
    CHECK_TEXT(play(&game, "north"), "The door is locked.");
    CHECK_TRUE(game.place == &Rooms[ROOM_HALL]);
}

/*
 * With the key the player walks into the lamp room.
 */
static void testKeyOpensDoor(void)
{
    struct Game game = {&Rooms[ROOM_HALL], ITEM_FLAG_KEY};
    CHECK_INT(walk(&game, DIRECTION_NORTH), WALK_DONE);
}

/*
 * On the beach the player takes the shell only once.
 */
static void testTakeShellOnce(void)
{
    struct Game game = {&Rooms[ROOM_BEACH], 0};
    CHECK_TEXT(play(&game, "take shell"), "You take the shell.");
    CHECK_TEXT(play(&game, "take shell"), "There is no shell here.");
}

/*
 * Taking the key keeps the shell.
 */
static void testKeyKeepsShell(void)
{
    struct Game game = {&Rooms[ROOM_KITCHEN], ITEM_FLAG_SHELL};
    play(&game, "take key");
    CHECK_INT(game.items, ITEM_FLAG_KEY | ITEM_FLAG_SHELL);
}

/*
 * The shell does not open the door of the lamp room.
 */
static void testShellOpensNoDoor(void)
{
    struct Game game = {&Rooms[ROOM_HALL], ITEM_FLAG_SHELL};
    CHECK_INT(walk(&game, DIRECTION_NORTH), WALK_LOCKED);
}

int main(void)
{
    // run every test
    testOpenWay();
    testNoWay();
    testAnswers();
    testTakeKeyOnce();
    testLockedDoor();
    testKeyOpensDoor();
    testTakeShellOnce();
    testKeyKeepsShell();
    testShellOpensNoDoor();

    // tell the result
    return testResult();
}
