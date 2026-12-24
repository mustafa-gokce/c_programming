#include "testing.h"

#include "LogLine.h"

#define FIELD_LIMIT 3 // room in the array of fields

/*
 * Only the first field decides.
 */
static void testErrorLine(void)
{
    CHECK_TRUE(isErrorLine("ERROR;backup;disk full"));
    CHECK_TRUE(!isErrorLine("INFO;backup;ERROR;"));
    CHECK_TRUE(!isErrorLine("ERR"));
}

/*
 * Every field is a string of its own.
 */
static void testFields(void)
{
    char line[] = "ERROR;backup;disk full";
    char *fields[FIELD_LIMIT] = {NULL};
    CHECK_INT(splitFields(line, fields, FIELD_LIMIT), 3);
    CHECK_TEXT(fields[0], "ERROR");
    CHECK_TEXT(fields[1], "backup");
    CHECK_TEXT(fields[2], "disk full");
}

/*
 * An empty field is skipped.
 */
static void testEmptyField(void)
{
    char line[] = "INFO;;started";
    char *fields[FIELD_LIMIT] = {NULL};
    CHECK_INT(splitFields(line, fields, FIELD_LIMIT), 2);
    CHECK_TEXT(fields[1], "started");
}

/*
 * A line without a character has no field.
 */
static void testEmptyLine(void)
{
    char line[] = "";
    char *fields[FIELD_LIMIT] = {NULL};
    CHECK_INT(splitFields(line, fields, FIELD_LIMIT), 0);
}

/*
 * No more fields are kept than the array has room for.
 */
static void testLimit(void)
{
    char line[] = "INFO;backup;started";
    char *fields[FIELD_LIMIT] = {NULL};
    CHECK_INT(splitFields(line, fields, FIELD_LIMIT - 1), 2);
    CHECK_TRUE(fields[2] == NULL);
}

int main(void)
{
    // run every test
    testErrorLine();
    testFields();
    testEmptyField();
    testEmptyLine();
    testLimit();

    // tell the result
    return testResult();
}
