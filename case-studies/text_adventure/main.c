#include <stdbool.h>
#include <stdio.h>
#include <string.h>

#include "Line.h"
#include "include/Game.h"
#include "include/Save.h"
#include "include/Settings.h"
#include "include/World.h"

/*
 * Run one command of the player and get whether the game goes on.
 */
static bool runCommand(struct Game *game, const char *line);

/*
 * Save the game and tell the player whether it worked.
 */
static void runSave(const struct Game *game);

/*
 * Load the game and tell the player whether it worked.
 */
static void runLoad(struct Game *game);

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

        // game must go on
        if (!runCommand(&game, line)) {
            break;
        }
    }
    return 0;
}

static bool runCommand(struct Game *game, const char *line)
{
    // check the word quit
    if (strcmp(line, "quit") == 0) {
        return false;
    }

    // check the word save
    if (strcmp(line, "save") == 0) {
        runSave(game);
        return true;
    }

    // check the word load
    if (strcmp(line, "load") == 0) {
        runLoad(game);
        return true;
    }

    // give any other line to the game
    printf("%s\n", play(game, line));

    // check the lamp room, it ends the game
    if (game->place == &Rooms[ROOM_LAMP]) {
        printf("You switch on the lamp. You win!\n");
        return false;
    }

    // the game goes on
    return true;
}

static void runSave(const struct Game *game)
{
    // game must be in the file
    if (!saveGame(game, SAVE_FILE)) {
        fprintf(stderr, "Cannot save the game.\n");
        return;
    }

    // notify the user
    printf("Game saved.\n");
}

static void runLoad(struct Game *game)
{
    // file must hold a game
    if (!loadGame(game, SAVE_FILE)) {
        fprintf(stderr, "Cannot load the game.\n");
        return;
    }

    // notify the user
    printf("Game loaded.\n");
}
