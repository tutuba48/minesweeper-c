#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include "board.h"

struct Board {
    Tile *tiles[MAX_HEIGHT][MAX_WIDTH]; /* grid of tiles; only width x height are used */
    int width;                          /* number of columns */
    int height;                         /* number of rows */
    int mine_count;                     /* total number of mines */
};

// Owner: Arthur
// Counts the mines in the 8 tiles around (row, col).
// It is static: only board.c can use it, so it is not in board.h.
static int count_mines_around(const Board *board, int row, int col) {
    int count = 0;

    // look at the 3 x 3 square around the tile
    for (int r = row - 1; r <= row + 1; r++) {
        for (int c = col - 1; c <= col + 1; c++) {
            // skip the tile itself
            if (r == row && c == col) {
                continue;
            }

            // only count positions that are inside the board
            if (board_is_valid(board, r, c) && tile_has_mine(board->tiles[r][c])) {
                count++;
            }
        }
    }

    return count;
}

// Owner: Arthur
Board *board_create(int width, int height, int mine_count) {
    // the board must fit in the tiles array
    if (width < 1 || width > MAX_WIDTH || height < 1 || height > MAX_HEIGHT) {
        return NULL;
    }

    // at least 1 mine, and at least 1 safe tile for the first move
    if (mine_count < 1 || mine_count > width * height - 1) {
        return NULL;
    }

    Board *board = malloc(sizeof(Board));

    if (board == NULL) {
        return NULL;
    }

    board->width = width;
    board->height = height;
    board->mine_count = mine_count;

    // first set every tile to NULL, so board_destroy is safe if we stop halfway
    for (int r = 0; r < height; r++) {
        for (int c = 0; c < width; c++) {
            board->tiles[r][c] = NULL;
        }
    }

    // then create the tiles one by one
    for (int r = 0; r < height; r++) {
        for (int c = 0; c < width; c++) {
            board->tiles[r][c] = tile_create();

            // no memory: free the tiles we already made and the board itself
            if (board->tiles[r][c] == NULL) {
                board_destroy(board);
                return NULL;
            }
        }
    }

    // start the random numbers once, so every game gets different mines
    srand(time(NULL));

    return board;
}

// Owner: Arthur
void board_destroy(Board *board) {
    // nothing to free if there is no board
    if (board == NULL) {
        return;
    }

    // the board owns its tiles, so it frees them first
    for (int r = 0; r < board->height; r++) {
        for (int c = 0; c < board->width; c++) {
            tile_destroy(board->tiles[r][c]);
        }
    }

    free(board);
}

// Owner: Arthur
void board_reset(Board *board) {
    // same tiles, but covered again, without mines and flags
    for (int r = 0; r < board->height; r++) {
        for (int c = 0; c < board->width; c++) {
            tile_reset(board->tiles[r][c]);
        }
    }
}

// Owner: Arthur
void board_place_mines(Board *board, int safe_row, int safe_col) {
    int placed = 0;

    // keep choosing random tiles until all mines are placed
    while (placed < board->mine_count) {
        int row = rand() % board->height;
        int col = rand() % board->width;
        Tile *tile = board->tiles[row][col];

        // never on the first chosen tile, and never two mines on one tile
        if ((row == safe_row && col == safe_col) || tile_has_mine(tile)) {
            continue;
        }

        tile_place_mine(tile);
        placed++;
    }

    // now save in every tile how many mines are around it
    for (int r = 0; r < board->height; r++) {
        for (int c = 0; c < board->width; c++) {
            tile_set_adjacent_mines(board->tiles[r][c], count_mines_around(board, r, c));
        }
    }
}

// Owner: Arthur
int board_is_valid(const Board *board, int row, int col) {
    if (row < 0 || row >= board->height) {
        return 0;
    }

    if (col < 0 || col >= board->width) {
        return 0;
    }

    return 1;
}

// Owner: Arthur
Tile *board_tile(const Board *board, int row, int col) {
    if (!board_is_valid(board, row, col)) {
        return NULL;
    }

    // the board keeps owning the tile: the caller only borrows it
    return board->tiles[row][col];
}

// Owner: Arthur
int board_all_safe_revealed(const Board *board) {
    for (int r = 0; r < board->height; r++) {
        for (int c = 0; c < board->width; c++) {
            Tile *tile = board->tiles[r][c];

            // one safe tile still covered -> not won yet
            if (!tile_has_mine(tile) && !tile_is_revealed(tile)) {
                return 0;
            }
        }
    }

    return 1;
}

// Owner: Arthur
void board_reveal_all_mines(Board *board) {
    for (int r = 0; r < board->height; r++) {
        for (int c = 0; c < board->width; c++) {
            Tile *tile = board->tiles[r][c];

            if (tile_has_mine(tile)) {
                // tile_reveal refuses flagged tiles, so remove the flag first
                if (tile_is_flagged(tile)) {
                    tile_toggle_flag(tile);
                }

                tile_reveal(tile);
            }
        }
    }
}

// Owner: Arthur
void board_display(const Board *board) {
    int flags = 0;

    // column numbers start at 1, like the commands the player types
    printf("\n    ");
    for (int c = 0; c < board->width; c++) {
        printf("%3d", c + 1);
    }
    printf("\n");

    for (int r = 0; r < board->height; r++) {
        // row number
        printf("%4d", r + 1);

        for (int c = 0; c < board->width; c++) {
            Tile *tile = board->tiles[r][c];

            if (tile_is_flagged(tile)) {
                printf("  F");    // flag
                flags++;
            } else if (!tile_is_revealed(tile)) {
                printf("  #");    // covered
            } else if (tile_has_mine(tile)) {
                printf("  *");    // mine (only shown when the player loses)
            } else if (tile_adjacent_mines(tile) == 0) {
                printf("  .");    // uncovered, no mines around
            } else {
                printf("%3d", tile_adjacent_mines(tile));
            }
        }
        printf("\n");
    }

    printf("Mines left: %d\n", board->mine_count - flags);
}
