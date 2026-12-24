#include <stdbool.h>
#include <stdio.h>
#include <string.h>

#include "Game.h"
#include "Line.h"
#include "Save.h"
#include "World.h"

// room for 31 characters and '\0'
#define LINE_SIZE 32

// the saved game
#define SAVE_FILE "game.sav"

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

        // the game goes into a file
        if (strcmp(line, "save") == 0) {
            if (!saveGame(&game, SAVE_FILE)) {
                fprintf(stderr, "Cannot save the game.\n");
                continue;
            }
            printf("Game saved.\n");
            continue;
        }

        // the game comes from the file
        if (strcmp(line, "load") == 0) {
            if (!loadGame(&game, SAVE_FILE)) {
                fprintf(stderr, "Cannot load the game.\n");
                continue;
            }
            printf("Game loaded.\n");
            continue;
        }

        // any other line is for the game
        printf("%s\n", play(&game, line));

        // the lamp room: the player wins
        if (game.place == &rooms[ROOM_LAMP]) {
            printf("You switch on the lamp. You win!\n");
            break;
        }
    }
    return 0;
}
