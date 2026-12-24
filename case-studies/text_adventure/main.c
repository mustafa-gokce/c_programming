#include <stdbool.h>
#include <stdio.h>
#include <string.h>

#include "Game.h"
#include "Line.h"
#include "World.h"

#define LINE_SIZE 32 // room for 31 characters and '\0'

int main(void)
{
    // the player starts on the beach
    struct Game game = {&Rooms[ROOM_BEACH], false};
    printf("%s\n", play(&game, "look"));

    // answer each line
    char line[LINE_SIZE] = "";
    while (true) {
        // print the prompt at once, it has no new line
        printf("Command: ");
        fflush(stdout);

        // input must have another line
        const enum LineType result = readLine(line, LINE_SIZE, stdin);
        if (result == LINE_END) {
            printf("\n");
            break;
        }

        // line must fit into the array
        if (result == LINE_TOO_LONG) {
            fprintf(stderr, "Line too long.\n");
            continue;
        }

        // check the word quit
        if (strcmp(line, "quit") == 0) {
            break;
        }

        // give any other line to the game
        printf("%s\n", play(&game, line));

        // check the lamp room, it ends the game
        if (game.place == &Rooms[ROOM_LAMP]) {
            printf("You switch on the lamp. You win!\n");
            break;
        }
    }
    return 0;
}
