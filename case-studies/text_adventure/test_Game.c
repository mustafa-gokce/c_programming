#include "testing.h"

#include "Game.h"

/*
 * One line of the player and the answer that must come.
 */
struct PlayCase
{
    const char *line;   // what the player types
    const char *answer; // what the game says
};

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

/*
 * The game answers a direction, the word look, and a word that it does not know.
 */
static void testAnswers(void)
{
    // the player is on the beach, the last line is empty
    const struct PlayCase cases[] = {
        {"north", "You are in the hall."},
        {"west", "There is no way."},
        {"look", "You are on the beach."},
        {"jump", "I do not know this word."},
        {"", "I do not know this word."},
    };

    // iterate over cases, each one starts a game of its own
    const int caseCount = (int) (sizeof(cases) / sizeof(cases[0]));
    for (int index = 0; index < caseCount; ++index) {
        struct Game game = {&Rooms[ROOM_BEACH]};
        CHECK_TEXT(play(&game, cases[index].line), cases[index].answer);
    }
}

int main(void)
{
    // run every test
    testOpenWay();
    testNoWay();
    testAnswers();

    // tell the result
    return testResult();
}
