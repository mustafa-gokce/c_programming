#include "Words.h"
#include "testing.h"

// the size of the array of words
#define WORD_LIMIT 4

/*
 * Each word of a line becomes a string.
 */
static void testThreeWords(void)
{
    char line[] = "copy old.txt new.txt";
    char *words[WORD_LIMIT] = {NULL};

    // three words, each one ends
    CHECK_INT(3, splitWords(line, words, WORD_LIMIT));
    CHECK_TEXT("copy", words[0]);
    CHECK_TEXT("old.txt", words[1]);
    CHECK_TEXT("new.txt", words[2]);
}

/*
 * More spaces do not make more words.
 */
static void testManySpaces(void)
{
    char line[] = "  list   all ";
    char *words[WORD_LIMIT] = {NULL};

    // spaces in front, between and behind
    CHECK_INT(2, splitWords(line, words, WORD_LIMIT));
    CHECK_TEXT("list", words[0]);
    CHECK_TEXT("all", words[1]);
}

/*
 * An empty line has no words.
 */
static void testEmptyLine(void)
{
    char line[] = "";
    char *words[WORD_LIMIT] = {NULL};

    // nothing to find
    CHECK_INT(0, splitWords(line, words, WORD_LIMIT));
}

/*
 * The array is full after four of five words.
 */
static void testTooManyWords(void)
{
    char line[] = "a b c d e";
    char *words[WORD_LIMIT] = {NULL};

    // the fourth word ends like the others
    CHECK_INT(4, splitWords(line, words, WORD_LIMIT));
    CHECK_TEXT("d", words[3]);
}

int main(void)
{
    // run the tests
    testThreeWords();
    testManySpaces();
    testEmptyLine();
    testTooManyWords();

    // the counts and the exit code
    return testResult();
}
