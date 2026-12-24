#include "testing.h"

#include "../include/Card.h"

/*
 * A line with two texts makes a card.
 */
static void testCard(void)
{
    struct Card card = {0};
    CHECK_TRUE(parseCard("water;agua", &card));
    CHECK_TEXT(card.question, "water");
    CHECK_TEXT(card.answer, "agua");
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
    // run every test
    testCard();
    testNotACard();

    // tell the result
    return testResult();
}
