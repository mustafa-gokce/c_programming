#include <stdio.h>
#include <string.h>

#include "../include/Store.h"
#include "testing.h"

/*
 * A valid line makes a loan with its three values.
 */
static void testValidLine(void)
{
    struct Loan loan = {0};
    CHECK_TRUE(readLoan("anna;drill;12", &loan));
    CHECK_TEXT("anna", loan.name);
    CHECK_TEXT("drill", loan.thing);
    CHECK_INT(12, loan.day);
}

/*
 * A line in a wrong format is refused.
 */
static void testWrongFormat(void)
{
    // no day, no number, one semicolon too many
    struct Loan loan = {0};
    CHECK_TRUE(!readLoan("ben;tent", &loan));
    CHECK_TRUE(!readLoan("ben;tent;x", &loan));
    CHECK_TRUE(!readLoan("ben;tent;40;", &loan));
}

/*
 * A line with a wrong value is refused.
 */
static void testWrongValue(void)
{
    // the format is right, but no year has day 400
    struct Loan loan = {0};
    CHECK_TRUE(!readLoan("ben;tent;400", &loan));
}

/*
 * Only a file that is good from start to end replaces the list.
 */
static void testLoadText(void)
{
    // saveText does not check: line 2 gets day 400
    struct Loan loans[] = {{"ben", "tent", 20}, {"eva", "saw", 400}};
    const struct LoanList damaged = {loans, 2, 2};
    CHECK_TRUE(saveText(&damaged, "wrong.txt"));

    // a wrong line 2, and a folder as the file
    struct LoanList list = {0};
    const struct Loan old = {"anna", "drill", 12};
    CHECK_TRUE(addLoan(&list, &old));
    CHECK_INT(2, loadText(&list, "wrong.txt"));
    CHECK_INT(LOAD_NO_FILE, loadText(&list, "."));
    CHECK_TEXT("anna", list.loans[0].name);

    // a file with the first loan only
    const struct LoanList good = {loans, 1, 1};
    CHECK_TRUE(saveText(&good, "good.txt"));
    CHECK_INT(LOAD_DONE, loadText(&list, "good.txt"));
    CHECK_INT(1, list.count);
    CHECK_TEXT("ben", list.loans[0].name);
    freeLoans(&list);
}

/*
 * A binary file starts with the signature and the count.
 */
static void testSaveBytes(void)
{
    // export two loans
    struct Loan loans[] = {{"ben", "tent", 20}, {"eva", "saw", 30}};
    const struct LoanList list = {loans, 2, 2};
    CHECK_TRUE(saveBytes(&list, "two.bin"));

    // open the file for reading
    FILE *file = fopen("two.bin", "rb");
    if (file == NULL) {
        CHECK_TRUE(file != NULL);
        return;
    }

    // the signature and the count
    char signature[] = "----";
    int count = 0;
    CHECK_INT(4, (int) fread(signature, 1, 4, file));
    CHECK_INT(1, (int) fread(&count, sizeof(count), 1, file));
    CHECK_TEXT("LOA1", signature);
    CHECK_INT(2, count);
    fclose(file);
}

/*
 * An empty list can be exported too.
 */
static void testSaveEmpty(void)
{
    const struct LoanList empty = {0};
    CHECK_TRUE(saveBytes(&empty, "empty.bin"));
}

/*
 * Write a binary file that has only a signature and a count.
 */
static void writeStart(const char *path, const char *signature, const int count)
{
    FILE *file = fopen(path, "wb");
    if (file == NULL) {
        CHECK_TRUE(file != NULL);
        return;
    }
    CHECK_INT(1, (int) fwrite(signature, 4, 1, file));
    CHECK_INT(1, (int) fwrite(&count, sizeof(count), 1, file));
    fclose(file);
}

/*
 * Only a binary file that can be loaded replaces the list.
 */
static void testLoadBytes(void)
{
    // export one loan, and load it
    struct Loan loans[] = {{"eva", "saw", 30}};
    const struct LoanList saved = {loans, 1, 1};
    struct LoanList list = {0};
    CHECK_TRUE(saveBytes(&saved, "one.bin"));
    CHECK_TRUE(loadBytes(&list, "one.bin"));

    // wrong signature, too short, a count below 0
    writeStart("other.bin", "LOA2", 0);
    writeStart("short.bin", "LOA1", 2000000000);
    writeStart("minus.bin", "LOA1", -1);
    CHECK_TRUE(!loadBytes(&list, "other.bin"));
    CHECK_TRUE(!loadBytes(&list, "short.bin"));
    CHECK_TRUE(!loadBytes(&list, "minus.bin"));

    // the loan of the good file is still there
    CHECK_INT(1, list.count);
    CHECK_TEXT("eva", list.loans[0].name);
    freeLoans(&list);
}

/*
 * A binary file with a damaged loan is refused.
 */
static void testDamagedLoan(void)
{
    // 24 letters x leave no room for '\0'
    struct Loan loans[] = {{"ben", "tent", 20}};
    const struct LoanList damaged = {loans, 1, 1};
    memset(loans[0].name, 'x', TEXT_SIZE);
    CHECK_TRUE(saveBytes(&damaged, "name.bin"));

    // a good name, but no year has day 400
    snprintf(loans[0].name, TEXT_SIZE, "ben");
    loans[0].day = 400;
    CHECK_TRUE(saveBytes(&damaged, "day.bin"));

    // both files are refused
    struct LoanList list = {0};
    CHECK_TRUE(!loadBytes(&list, "name.bin"));
    CHECK_TRUE(!loadBytes(&list, "day.bin"));
    freeLoans(&list);
}

int main(void)
{
    // run the tests
    testValidLine();
    testWrongFormat();
    testWrongValue();
    testLoadText();
    testSaveBytes();
    testSaveEmpty();
    testLoadBytes();
    testDamagedLoan();

    // the counts and the exit code
    return testResult();
}
