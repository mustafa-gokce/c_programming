#define MINUTES_OF_HOUR 60 // minutes in one hour

/*
 * Turn hours into minutes.
 * The brackets around hours keep a sum like 1 + 1 together.
 */
#define MINUTES(hours) ((hours) * MINUTES_OF_HOUR)

int main(void)
{
    // expose the minutes as the exit status
    return MINUTES(2);
}
