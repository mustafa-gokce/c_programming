#include <stdbool.h>
#include <stdio.h>
#include <string.h>

#include "Game.h"
#include "Line.h"
#include "World.h"

// room for 31 characters and '\0'
#define LINE_SIZE 32

int main(void)
{
    // the player starts on the beach
    struct Game game = {&rooms[ROOM_BEACH], false};
    printf("%s\n", play(&game, "look"));

    // one answer for each line
    char line[LINE_SIZE] = "";
    while (true) {
        // no new line: print it now
        printf("Command: ");
        fflush(stdout);
        const int result = readLine(line, LINE_SIZE, stdin);

        // the input has ended
        if (result == LINE_END) {
            printf("\n");
            break;
        }

        // too long: ask again
        if (result == LINE_TOO_LONG) {
            fprintf(stderr, "Line too long.\n");
            continue;
        }

        // the player stops the game
        if (strcmp(line, "quit") == 0) {
            break;
        }
        printf("%s\n", play(&game, line));

        // the lamp room: the player wins
        if (game.place == &rooms[ROOM_LAMP]) {
            printf("You switch on the lamp. You win!\n");
            break;
        }
    }
    return 0;
}
