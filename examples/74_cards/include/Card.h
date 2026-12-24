#ifndef CARDS_CARD_H
#define CARDS_CARD_H

#include <stdbool.h>

// room for 23 characters and '\0'
#define TEXT_SIZE 24

struct Card
{
    char question[TEXT_SIZE]; // what is asked
    char answer[TEXT_SIZE];   // what is expected
};

/*
 * Read a card from a line with the form question;answer.
 * The answer is false when the line is not a card.
 */
bool parseCard(const char *line, struct Card *card);

#endif // CARDS_CARD_H
