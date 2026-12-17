#ifndef GAME_H
#define GAME_H

#include "player.h"

typedef enum {
    GAME_PLAYING,
    GAME_WON,
    GAME_LOST
} GameStatus;

typedef struct Game Game;

//Owner: Adam
//creates a game and its components.
Game *game_create(int width, int height, int mine_count, const char *player_name);

//Owner: Adam
//frees the game and everything it owns.
void game_destroy(Game *game);

//Owner: Adam
//runs the game until the player quits.
void game_run(Game *game);

//Owner: Adam
//processes a player action.
void game_process_move(Game *game, PlayerAction action, int row, int col);

//Owner: Adam
//starts a new round.
void game_reset(Game *game);

//Owner: Adam
//returns the current game status.
GameStatus game_status(const Game *game);

#endif
