#include <stdio.h>

#include "Meeting.h"

#define MEETING_LENGTH 90 // minutes from start to end

int main(void)
{
    // name the members, the end is left out and becomes 0
    struct Meeting meeting = {.title = "planning", .start = {.hour = 9, .minute = 45}};

    // calculate the end and show the meeting
    meeting.end = addMinutes(meeting.start, MEETING_LENGTH);
    printf("%s: %02d:%02d to %02d:%02d\n",
           meeting.title,
           meeting.start.hour,
           meeting.start.minute,
           meeting.end.hour,
           meeting.end.minute);

    // give the start another value in one line
    meeting.start = (struct Clock){.hour = 10, .minute = 30};
    meeting.end = addMinutes(meeting.start, MEETING_LENGTH);

    // compare with a time that has no variable
    if (isSameTime(meeting.end, (struct Clock){.hour = 12})) {
        printf("The new end is noon.\n");
    }
    return 0;
}
