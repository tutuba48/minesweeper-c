#include <stdio.h>
#include <string.h>
#include "game.h"

//needs to be replaced with #include "board.h" (arthur replace this with a file or function you have)
#define MAX_WIDTH 30
#define MAX_HEIGHT 30

// Owner: Adam
// Reads and validates a number.
static int read_number(const char *prompt, int min, int max, int *number) {
    char input[100];
    char extra;

    while (1) {
        printf("%s", prompt);

        if (fgets(input, sizeof(input), stdin) == NULL) {
            return 0;
        }

        if (sscanf(input, "%4d %c", number, &extra) == 1) {
            if (*number >= min && *number <= max) {
                return 1;
            }
        }

        printf("Enter a number between %d and %d.\n", min, max);
    }
}

// Owner: Adam
int main(void) {
    char name[PLAYER_NAME_MAX + 2];
    int width;
    int height;
    int mine_count;

    printf("Welcome to Minesweeper!\n");

    // Read the player's name.
    while (1) {
        printf("Enter your name: ");

        if (fgets(name, sizeof(name), stdin) == NULL) {
            return 1;
        }

        name[strcspn(name, "\n")] = '\0';

        if (strlen(name) > 0 && strlen(name) <= PLAYER_NAME_MAX) {
            break;
        }

        printf("Invalid name.\n");
    }

    // Read and validate board dimensions.
    do {
        if (!read_number("Enter board width: ", 1, MAX_WIDTH, &width)) {
            return 1;
        }

        if (!read_number("Enter board height: ", 1, MAX_HEIGHT, &height)) {
            return 1;
        }

        if (width * height < 2) {
            printf("The board needs at least two tiles.\n");
        }

    } while (width * height < 2);

    // Read and validate the number of mines.
    if (!read_number("Enter number of mines: ", 1, width * height - 1, &mine_count)) {
        return 1;
    }

    // Create the game.
    Game *game = game_create(width, height, mine_count, name);

    if (game == NULL) {
        printf("Failed to create the game.\n");
        return 1;
    }

    // Run the game.
    game_run(game);

    // Release allocated memory.
    game_destroy(game);

    return 0;
}


