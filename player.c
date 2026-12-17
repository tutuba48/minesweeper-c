#include "player.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

struct Player {
    char name[PLAYER_NAME_MAX + 1];
    long start_time;
};

Player *player_create(const char *name) {
    Player *player = malloc(sizeof(Player));
    //if memory allocation fails, malloc return NULL
    if (player == NULL) {
        return NULL;
    }

    strncpy(player->name, name, PLAYER_NAME_MAX);
    player->name[PLAYER_NAME_MAX] = '\0'; //ensure the string terminates

    player->start_time = 0; //initialize timer

    return player;
}

void player_destroy(Player *player) {
    //check the pinter if the pointer is NULL there is no player object to destroy
    if (player == NULL) {
        return;
    }

    free(player); //release memory
}

const char *player_name(const Player *player) {
    return player->name;
}

void player_start_timer(Player *player) {
    player->start_time = time(NULL);
}

int player_elapsed_seconds(const Player *player) {
    if (player->start_time == 0) {
        return 0;
    }

    return time(NULL) - player->start_time;
}


PlayerAction player_get_input(const Player *player, int *row, int *col) {
    //local variables
    char input[100]; //stores the entire commande
    char command; //stores the selected letter
    char extra; //detects unwanted additional characters
    int r; //temporarily stores the entered row
    int c; //temporarily stores the entered column
    int result; //stores how many values were successfully extracted

    while (1) {
        printf("%s, enter a command: ", player_name(player));

        if (fgets(input, sizeof(input), stdin) == NULL) {
            return ACTION_QUIT;
        }

        result = sscanf(input, " %c %d %d %c", &command, &r, &c, &extra);

        if (result == 3 && r > 0 && c > 0) {
            if (command == 'r') {
                *row = r - 1;
                *col = c - 1;

                return ACTION_REVEAL;
            }

            if (command == 'f') {
                *row = r - 1;
                *col = c - 1;

                return ACTION_FLAG;
            }
        }

        if (sscanf(input, " %c %c", &command, &extra) == 1) {
            if (command == 'n') {
                return ACTION_RESET;
            }

            if (command == 'q') {
                return ACTION_QUIT;
            }
        }

        printf("Invalid command. Try again.\n");
    }
}
