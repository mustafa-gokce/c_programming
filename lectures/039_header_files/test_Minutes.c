#include "testing.h"

#include "Minutes.h"

int main(void)
{
    // check midnight, and half past one
    CHECK_INT(getMinutes(0, 0), 0);
    CHECK_INT(getMinutes(1, 30), 90);

    // check times that no day has
    CHECK_INT(getMinutes(25, 0), -1);
    CHECK_INT(getMinutes(12, 60), -1);

    // tell the result
    return testResult();
}
