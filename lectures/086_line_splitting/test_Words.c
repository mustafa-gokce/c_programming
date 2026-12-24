#include "testing.h"

#include "Words.h"

#define WORD_LIMIT 4 // the size of the array of words

/*
 * Each word of a line becomes a string.
 */
static void testThreeWords(void)
{
    // a line, and room for four words
    char line[] = "copy old.txt new.txt";
    char *words[WORD_LIMIT] = {NULL};

    // check the three words, each one must end
    CHECK_INT(splitWords(line, words, WORD_LIMIT), 3);
    CHECK_TEXT(words[0], "copy");
    CHECK_TEXT(words[1], "old.txt");
    CHECK_TEXT(words[2], "new.txt");
}

/*
 * More spaces do not make more words.
 */
static void testManySpaces(void)
{
    // more spaces than words
    char line[] = "  list   all ";
    char *words[WORD_LIMIT] = {NULL};

    // check the two words, no space belongs to them
    CHECK_INT(splitWords(line, words, WORD_LIMIT), 2);
    CHECK_TEXT(words[0], "list");
    CHECK_TEXT(words[1], "all");
}

/*
 * An empty line has no words.
 */
static void testEmptyLine(void)
{
    // a line without a character
    char line[] = "";
    char *words[WORD_LIMIT] = {NULL};

    // there must be no word
    CHECK_INT(splitWords(line, words, WORD_LIMIT), 0);
}

/*
 * The array is full after four of five words.
 */
static void testTooManyWords(void)
{
    // one word more than the array can hold
    char line[] = "a b c d e";
    char *words[WORD_LIMIT] = {NULL};

    // the fourth word ends like the others
    CHECK_INT(splitWords(line, words, WORD_LIMIT), 4);
    CHECK_TEXT(words[3], "d");
}

int main(void)
{
    // run every test
    testThreeWords();
    testManySpaces();
    testEmptyLine();
    testTooManyWords();

    // tell the result
    return testResult();
}
