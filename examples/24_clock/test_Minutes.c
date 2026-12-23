#include "Minutes.h"
#include "testing.h"

int main(void)
{
    // midnight, and half past one
    CHECK_INT(0, getMinutes(0, 0));
    CHECK_INT(90, getMinutes(1, 30));

    // times that no day has
    CHECK_INT(-1, getMinutes(25, 0));
    CHECK_INT(-1, getMinutes(12, 60));

    // the counts and the exit code
    return testResult();
}
