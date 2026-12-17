#ifndef PLAYER_H
#define PLAYER_H

#define PLAYER_NAME_MAX 32 //defines the maximum lenght of the players name 

typedef enum {
    ACTION_REVEAL, //reveal a tile
    ACTION_FLAG, //place or remove a flage
    ACTION_RESET, //restart the game
    ACTION_QUIT //quit the game 
} PlayerAction;

typedef struct Player Player;

//Owner: Adam
Player *player_create(const char *name); //alocate and initialize a player

//Owner: Adam
void player_destroy(Player *player); //free the allocated memory

//Owner: Adam
const char *player_name(const Player *player); //retrieve the players name

//Owner: Adam
PlayerAction player_get_input(const Player *player, int *row, int *col); //read the players comand 

//Owner: Adam
void player_start_timer(Player *player); //record the starting time 

//Owner: Adam
int player_elapsed_seconds(const Player *player); //calculate elapsed time

#endif
