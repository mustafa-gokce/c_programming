// a name for a number
#define MINUTES_OF_HOUR 60

// hours in brackets: 1 + 1 works too
#define MINUTES(hours) ((hours) * MINUTES_OF_HOUR)

int main(void)
{
    // the result is the exit status
    return MINUTES(2);
}
