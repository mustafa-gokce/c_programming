#ifndef CARDS_CARD_H
#define CARDS_CARD_H

#include <stdbool.h>

#include "Settings.h"

/*
 * One card with both of its sides.
 */
struct Card
{
    char question[TEXT_SIZE]; // what is asked
    char answer[TEXT_SIZE];   // what is expected
};

/*
 * Read a card from a line with the form question;answer.
 * The result is false when the line is not a card.
 */
bool parseCard(const char *line, struct Card *card);

#endif // CARDS_CARD_H
