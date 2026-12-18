#ifndef BOARD_H
#define BOARD_H

#include "tile.h"

#define MAX_WIDTH 30  /* largest number of columns */
#define MAX_HEIGHT 30 /* largest number of rows */

typedef struct Board Board;

/* Creates a board of covered tiles without mines.
   Returns NULL if the size or the number of mines is not valid,
   or if there is no memory. Owner: Arthur */
Board *board_create(int width, int height, int mine_count);

/* Frees the board and all its tiles. Does nothing if board is NULL. Owner: Arthur */
void board_destroy(Board *board);

/* Makes every tile covered again, without mines and flags (for a new round). Owner: Arthur */
void board_reset(Board *board);

/* Puts the mines on random tiles, but never on (safe_row, safe_col).
   Then saves in every tile how many mines are around it. Owner: Arthur */
void board_place_mines(Board *board, int safe_row, int safe_col);

/* Returns 1 if (row, col) is inside the board, 0 if not. Owner: Arthur */
int board_is_valid(const Board *board, int row, int col);

/* Returns the tile at (row, col), or NULL if the position is not valid.
   The board owns the tile: the caller must not free it. Owner: Arthur */
Tile *board_tile(const Board *board, int row, int col);

/* Returns 1 if every tile without a mine is uncovered (the player won), 0 if not. Owner: Arthur */
int board_all_safe_revealed(const Board *board);

/* Uncovers every tile with a mine (used when the player loses). Owner: Arthur */
void board_reveal_all_mines(Board *board);

/* Prints the board and the number of mines left (mines - flags). Owner: Arthur */
void board_display(const Board *board);

#endif
