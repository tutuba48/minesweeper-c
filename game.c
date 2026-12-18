#include <stdio.h>
#include <stdlib.h>
#include "game.h"
#include "board.h"
#include "player.h"
#include "auto_uncoverer.h"

struct Game {
    Board *board; //stores the address of the board objects
    Player *player; //stores the address of the player object we implemented during phase 1 
    AutoUncoverer *uncoverer; //stores the address of the AutoUncoverer object
    GameStatus status; //stors current game conditions using the enumerations
    int mines_placed;
};


Game *game_create(int width, int height, int mine_count, const char *player_name) {

    Game *game = malloc(sizeof(Game));

    if (game == NULL) {
        return NULL;
    }

    game->board = NULL;
    game->player = NULL;
    game->uncoverer = NULL;

    game->board = board_create(width, height, mine_count);

    if (game->board == NULL) {
        game_destroy(game);
        return NULL;
    }

    game->player = player_create(player_name);

    if (game->player == NULL) {
        game_destroy(game);
        return NULL;
    }

    game->uncoverer = auto_uncoverer_create();

    if (game->uncoverer == NULL) {
        game_destroy(game);
        return NULL;
    }

    game->status = GAME_PLAYING;
    game->mines_placed = 0;

    return game;
}


void game_destroy(Game *game) {
    //checks if game exists
    if (game == NULL) { 
        return;
    }

    board_destroy(game->board);
    player_destroy(game->player);
    auto_uncoverer_destroy(game->uncoverer);

    free(game);
}

GameStatus game_status(const Game *game) {
    return game->status;
}


void game_reset(Game *game) {
    board_reset(game->board);
    game->status = GAME_PLAYING;
    game->mines_placed = 0;
}


void game_process_move(Game *game, PlayerAction action, int row, int col) {

    if (action == ACTION_RESET) {
        game_reset(game);
        return;
    }

    if (action == ACTION_QUIT) {
        return;
    }

    if (game->status != GAME_PLAYING) {
        printf("Round ended. Enter n or q.\n");
        return;
    }

    if (!board_is_valid(game->board, row, col)) {
        printf("Invalid position.\n");
        return;
    }

    Tile *tile = board_tile(game->board, row, col);

    if (action == ACTION_FLAG) {
        if (tile_toggle_flag(tile) == 0) {
            printf("Cannot flag this tile.\n");
        }

        return;
    }

    if (action != ACTION_REVEAL) {
        return;
    }

    if (tile_is_flagged(tile) || tile_is_revealed(tile)) {
        printf("Cannot reveal this tile.\n");
        return;
    }

    if (game->mines_placed == 0) {
        board_place_mines(game->board, row, col);
        player_start_timer(game->player);
        game->mines_placed = 1;
    }

    if (tile_reveal(tile) == 0) {
        return;
    }

    if (tile_has_mine(tile)) {
        game->status = GAME_LOST;
        board_reveal_all_mines(game->board);

        printf("Game over! You hit a mine.\n");
        return;
    }

    if (tile_adjacent_mines(tile) == 0) {
        auto_uncoverer_run(game->uncoverer, game->board, row, col);
    }

    if (board_all_safe_revealed(game->board)) {
        game->status = GAME_WON;

        printf("Congratulations, %s! You won!\n", player_name(game->player));

        printf("Time: %d seconds\n", player_elapsed_seconds(game->player));
    }
}


void game_run(Game *game) {
    int row = 0;
    int col = 0;
    PlayerAction action;

    printf("Welcome to Minesweeper, %s!\n",
           player_name(game->player));

    printf("Commands:\n");
    printf("r row col - Reveal a tile\n");
    printf("f row col - Flag a tile\n");
    printf("n - New round\n");
    printf("q - Quit\n");

    while (1) {
        board_display(game->board);

        action = player_get_input(game->player, &row, &col);

        if (action == ACTION_QUIT) {
            break;
        }

        game_process_move(game, action, row, col);
    }

    printf("Thanks for playing, %s!\n", player_name(game->player));
}



