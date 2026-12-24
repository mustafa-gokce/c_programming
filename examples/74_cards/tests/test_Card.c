#include "../include/Card.h"
#include "testing.h"

/*
 * A line with two texts makes a card.
 */
static void testCard(void)
{
    struct Card card = {0};
    CHECK_TRUE(parseCard("water;agua", &card));
    CHECK_TEXT("water", card.question);
    CHECK_TEXT("agua", card.answer);
}

/*
 * A line without exactly two texts is refused.
 */
static void testNotACard(void)
{
    struct Card card = {0};
    CHECK_TRUE(!parseCard("water", &card));
    CHECK_TRUE(!parseCard("water;", &card));
    CHECK_TRUE(!parseCard("water;agua;mar", &card));
}

int main(void)
{
    // run the tests
    testCard();
    testNotACard();

    // the counts and the exit code
    return testResult();
}
